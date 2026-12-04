/* Portable single-player Combat arena checkpoint. Original ov003 data tables
 * supplied by the local ROM; no turn-based battle globals or save writes. */
#include "combat_arena.h"
#include <stdlib.h>
#include <string.h>
static int abs_i(int v){return v<0?-v:v;}
static unsigned rng(CmArena *a){unsigned x=a->rng*4u+2u;x=(x*(x+1u))>>2;a->rng=x+((x&6u)>>1);return a->rng;}
int cm_arena_rules_decode(CmArenaRules *r,const uint8_t *p,size_t n,unsigned stage){
 if(!r||!p||n!=CM_ARENA_PACK_SIZE||memcmp(p,"AWDSCM02",8)||stage>=6)return 0;
 CmArenaRules t={0};memcpy(t.speed,p+8,sizeof(t.speed));memcpy(t.stats,p+8+sizeof(t.speed),sizeof(t.stats));p+=8+sizeof(t.speed)+sizeof(t.stats);
 for(unsigned i=0;i<8;++i){t.power_limit[i]=p[4*i]|(p[4*i+1]<<8);t.power_duration[i]=p[4*i+2]|(p[4*i+3]<<8);}p+=32+stage*(5+31*6);
 t.minutes=p[0];t.initial=p[1];t.aim_mode=p[2];t.enemy_co=p[3];t.count=p[4];if(t.aim_mode>2||!t.count||t.count>31||!t.initial||t.initial>15)return 0;
 for(unsigned i=0;i<t.count;++i){const uint8_t *s=p+5+6*i;if(!s[0]||s[0]>5)return 0;t.spawns[i]=(CmArenaSpawn){s[0],s[1],s[2],s[3],s[4],s[5]};}*r=t;return 1;
}
/* Ov003 row powers. Hawke scatter scheduling is separate from timed powers. */
static int powered(const CmArena *a,unsigned row,unsigned co){return row>=1&&row<=2&&a->power[row-1].co==co&&a->power[row-1].timer;}
int cm_arena_power_ready(const CmArena *a,unsigned row){if(!a||row<1||row>2||a->phase!=CM_ARENA_PLAY)return 0;const CmArenaPower *p=&a->power[row-1];return p->co>=1&&p->co<=7&&!p->timer&&!p->scatter_count&&a->rules.power_limit[p->co]&&p->charge>=a->rules.power_limit[p->co];}
void cm_arena_add_charge(CmArena *a,unsigned row,unsigned amount){if(!a||row<1||row>2)return;CmArenaPower *p=&a->power[row-1];if(p->timer||p->co>7)return;unsigned limit=a->rules.power_limit[p->co],v=p->charge+amount;p->charge=v>limit?limit:v;}
int cm_arena_activate_power(CmArena *a,unsigned row){if(!cm_arena_power_ready(a,row))return 0;CmArenaPower *p=&a->power[row-1];p->timer=a->rules.power_duration[p->co];if(p->co==1)for(unsigned i=0;i<CM_ARENA_UNITS;++i)if(a->units[i].hp&&a->units[i].team==row)a->units[i].hp=100;if(p->co==7){p->scatter_count=32;p->scatter_step=0;}if(!p->timer)p->charge=0;return 1;}
static void tick_powers(CmArena *a){for(unsigned i=0;i<2;++i){CmArenaPower *p=&a->power[i];if(p->timer&&!--p->timer)p->charge=0;}}
/* Overlay 3 area damage cannot kill, skips protected units and grants
 * 15 frames of protection after the hit. Coordinates are in 1/8 pixels. */
static void area_damage(CmArena *a,unsigned row,int x,int y,int radius){
 for(unsigned i=0;i<CM_ARENA_UNITS;++i){CmArenaUnit *u=&a->units[i];int dx=u->x/8-x/8,dy=u->y/8-y/8;
  if(!u->hp||u->team==row||u->safe||powered(a,u->team,1)||dx*dx+dy*dy>=radius*radius)continue;
  u->hp=u->hp>30?u->hp-30:1;u->safe=15;
 }
}
int cm_arena_spawn_item(CmArena *a,int x,int y){
 unsigned i=0;while(i<CM_ARENA_ITEMS&&a->items[i].timer)++i;if(i==CM_ARENA_ITEMS)return 0;
 unsigned k=rng(a)%6;if(!k)return 0;a->items[i]=(CmArenaItem){x,y,600,k};return 1;
}
static void update_pickups(CmArena *a){
 /* Retail solo scans only the controllable slot; enemy rows cannot collect. */
 CmArenaUnit *u=&a->units[0];
 for(unsigned i=0;i<CM_ARENA_ITEMS;++i){CmArenaItem *it=&a->items[i];if(!it->timer)continue;
  if(!u->hp||abs_i(u->x-it->x)>96||abs_i(u->y-it->y)>96){--it->timer;continue;}
  switch(it->kind){case 1:u->hp=u->hp>80?100:u->hp+20;break;case 2:u->safe=360;break;
   case 3:cm_arena_add_charge(a,u->team,100);break;case 4:area_damage(a,u->team,it->x,it->y,35);break;
   case 5:a->power[1].slow=420;break;}
  it->timer=0;++a->pickup_count;
 }
 for(unsigned i=0;i<2;++i)if(a->power[i].slow)--a->power[i].slow;
}
/* Scatter points follow Ov003_StepScatterSprites. Original sprite callback
 * timing is not yet reconstructed; native uses a short visible warning. */
static void update_scatter(CmArena *a){
 for(unsigned i=0;i<CM_ARENA_STRIKES;++i){CmArenaStrike *s=&a->strikes[i];if(s->timer&&!--s->timer)area_damage(a,s->team,s->x,s->y,24);}
 for(unsigned row=1;row<=2;++row){CmArenaPower *p=&a->power[row-1];if(!p->scatter_count)continue;
  if(p->scatter_step<4){++p->scatter_step;continue;}p->scatter_step=1;
  unsigned i=0;while(i<CM_ARENA_STRIKES&&a->strikes[i].timer)++i;if(i==CM_ARENA_STRIKES)continue;
  int x0=0,y0=0,x1=a->map.width*16-1,y1=a->map.height*16-1;CmArenaUnit *u=&a->units[0];
  if(u->hp&&u->team!=row){(void)rng(a);int x=u->x/8,y=u->y/8;if(x-128>x0)x0=x-128;if(y-128>y0)y0=y-128;if(x+128<x1)x1=x+128;if(y+128<y1)y1=y+128;}
  unsigned rx=rng(a),ry=rng(a);int x=x0+(x1>x0?(int)(rx%(unsigned)(x1-x0)):0),y=y0+(y1>y0?(int)(ry%(unsigned)(y1-y0)):0);
  a->strikes[i]=(CmArenaStrike){x*8,y*8,16,row};--p->scatter_count;
 }
}
static int info(const CmArena *a,int x,int y){if(x<0||y<0||x>=a->map.width*128||y>=a->map.height*128)return 0;return a->terrain[a->map.cells[(y/128)*a->map.width+x/128]];}
static int speed(const CmArena *a,unsigned k,int x,int y){unsigned t=info(a,x,y)&31;return k<6?a->rules.speed[k][t<23?t:0]:0;}
/* Retail L-shaped path checks exclude endpoints and corner. Temporary
 * collision flags from overlay 3 are not yet represented. */
static int path_tile(const CmArena *a,const CmArenaUnit *u,int x,int y){switch(info(a,x*128+64,y*128+64)&31){case 0:case 7:case 9:case 15:case 19:case 21:case 25:case 26:case 16:return 0;case 2:case 3:return u->kind<=2;default:return 1;}}
static int path_clear(const CmArena *a,const CmArenaUnit *u,int x,int y,int tx,int ty,int row_first){int sx=x<tx?1:-1,sy=y<ty?1:-1;for(int i=x+sx;x!=tx&&i!=tx;i+=sx)if(!path_tile(a,u,i,row_first?y:ty))return 0;for(int j=y+sy;y!=ty&&j!=ty;j+=sy)if(!path_tile(a,u,row_first?tx:x,j))return 0;return 1;}
int cm_arena_path_direction(const CmArena *a,const CmArenaUnit *u,const CmArenaUnit *v){int x=u->x/128,y=u->y/128,tx=v->x/128,ty=v->y/128;int dx=v->x-u->x,dy=v->y-u->y,h=dx<0?3:4,k=dy<0?1:2;if(x==tx||y==ty)return abs_i(dx)>abs_i(dy)?h:k;int horizontal=abs_i(tx-x)>abs_i(ty-y);if(path_clear(a,u,x,y,tx,ty,horizontal))return horizontal?h:k;if(path_clear(a,u,x,y,tx,ty,!horizontal))return horizontal?k:h;return 0;}
static int open_pos(const CmArena *a,const CmArenaUnit *u,int x,int y,unsigned kind){
 for(int dy=-48;dy<=48;dy+=96)for(int dx=-48;dx<=48;dx+=96)if(!speed(a,kind,x+dx,y+dy))return 0;
 for(unsigned j=0;j<CM_ARENA_UNITS;++j){const CmArenaUnit *v=&a->units[j];if(v!=u&&v->hp&&abs_i(v->x-x)<96&&abs_i(v->y-y)<96)return 0;}return 1;
}
static int spawn(CmArena *a,unsigned slot,unsigned kind,unsigned team,int tx,int ty,unsigned face,unsigned awake,unsigned wake,unsigned group){
 CmArenaUnit *u=&a->units[slot];for(int r=0;r<=a->map.width+a->map.height;++r)for(int dy=-r;dy<=r;++dy)for(int dx=-r;dx<=r;++dx){if(abs_i(dx)+abs_i(dy)!=r)continue;int x=(tx+dx)*128+64,y=(ty+dy)*128+64;if(!open_pos(a,u,x,y,kind))continue;
 *u=(CmArenaUnit){.x=x,.y=y,.kind=kind,.hp=100,.team=team,.facing=face,.awake=awake,.wake=wake,.group=group};return 1;}return 0;
}
/* Solo retail maintains the preset active-enemy limit (Ov003_UpdateSpawns).
 * Cell identity follows the spawn record, not the recyclable unit slot. */
static void fill_enemies(CmArena *a){
 unsigned active=0;for(unsigned i=1;i<CM_ARENA_UNITS;++i)active+=a->units[i].hp!=0;
 while(active<a->rules.initial && a->spawn_next<a->rules.count){
  unsigned i=1;while(i<CM_ARENA_UNITS&&a->units[i].hp)++i;if(i==CM_ARENA_UNITS)return;
  unsigned record=a->spawn_next;CmArenaSpawn *s=&a->rules.spawns[record];
  if(!spawn(a,i,s->kind,2,s->x,s->y,s->flags&7,(s->flags>>3)&1,s->wake,s->group))return;
  a->units[i].spawn_index=record;a->enemy_status[record]=1;
  a->units[i].ai_timer=(uint8_t)(i*16);a->units[i].shot_wait=a->rules.stats[s->kind][6];++a->spawn_next;++active;
 }
}
int cm_arena_init(CmArena *a,const PortCombatMap *m,const uint8_t *terrain,const CmArenaRules *r,const PortCombatSetup *s){
 if(!a||!m||!terrain||!r||!s||!port_cm_ready(s)||!m->width||!m->height||(unsigned)m->width*m->height>PORT_CM_MAP_CAPACITY||!r->count||r->count>31||!r->initial||r->initial>15)return 0;
 unsigned hq=0;memset(a,0,sizeof(*a));a->map=*m;a->rules=*r;memcpy(a->terrain,terrain,1024);memcpy(a->roster,s->cells,s->count);a->roster_count=s->count;a->rng=0x31527396u;
 for(unsigned i=0;i<(unsigned)m->width*m->height;++i){if(m->cells[i]>=1024)return 0;if(terrain[m->cells[i]]==40){a->hqx=i%m->width;a->hqy=i/m->width;hq=1;}}
 if(!hq)return 0;for(unsigned i=0;i<r->count;++i)if(r->spawns[i].kind<1||r->spawns[i].kind>5||r->spawns[i].x>=m->width||r->spawns[i].y>=m->height)return 0;
 a->power[0].co=s->co_slot+1;unsigned co=a->power[0].co,enemy=r->enemy_co;
 if(enemy==9)enemy=(co==1||co==6)?3:(co==2||co==5||co==7)?1:2;
 if(enemy==10)enemy=(co==1||co==5)?2:(co==2||co==4||co==7)?3:1;
 a->power[1].co=enemy<=7?enemy:0;fill_enemies(a);return a->spawn_next>0;
}
/* Overlay 3's reserve cursor is column-major: up/down wrap through the
 * roster; left/right jump to the other column and search asymmetrically. */
int cm_arena_select(CmArena *a,enum PortCombatDirection dir){
 if(!a||a->phase!=CM_ARENA_PLACE||!a->roster_count||a->roster_count>PORT_CM_UNIT_COUNT||a->selected>=a->roster_count)return 0;
 int old=a->selected,count=a->roster_count;
 if(dir==PORT_CM_UP||dir==PORT_CM_DOWN){int step=dir==PORT_CM_UP?-1:1;for(int n=1;n<count;++n){int i=(old+step*n+count)%count;if(!a->used[i]){a->selected=i;return 1;}}}
 else if(dir==PORT_CM_LEFT||dir==PORT_CM_RIGHT){
  if(old<10){for(int i=old+10;i<count;++i)if(!a->used[i]){a->selected=i;return 1;}for(int i=old+9;i>=10;--i)if(i<count&&!a->used[i]){a->selected=i;return 1;}}
  else {for(int i=old-10;i>=0;--i)if(!a->used[i]){a->selected=i;return 1;}for(int i=old-9;i<10&&i<count;++i)if(!a->used[i]){a->selected=i;return 1;}}
 }
 return 0;
}
/* Ov003Row_DrawCharge: one star per 200, four fill stages per star.
 * The retail wave table is 1,1,2,2,2,1,1 followed by 25 zeroes. */
unsigned cm_arena_gauge_cells(unsigned limit){return limit/200+(limit%200!=0);}
unsigned cm_arena_gauge_fill(unsigned limit,unsigned charge,unsigned cell){
 unsigned cells=cm_arena_gauge_cells(limit);if(!cells||cell>=cells)return 0;
 if(charge>=limit)return 3;unsigned top=cells*4-1,fill=(unsigned)((uint64_t)top*charge/limit),base=cell*4;
 return fill<=base?0:fill-base>=3?3:fill-base;
}
unsigned cm_arena_gauge_bob(unsigned frame,unsigned cell){static const uint8_t wave[32]={1,1,2,2,2,1,1};return wave[(frame-cell)&31];}
int cm_arena_place(CmArena *a){if(a->phase!=CM_ARENA_PLACE||a->selected>=a->roster_count||a->used[a->selected])return 0;
 if(!spawn(a,0,a->roster[a->selected],1,a->hqx,a->hqy,4,1,0,0))return 0;a->used[a->selected]=1;a->phase=CM_ARENA_PLAY;return 1;}
static void move(CmArena *a,CmArenaUnit *u,int dx,int dy){int s=speed(a,u->kind,u->x,u->y);if(powered(a,u->team,6))s=s*3/2;if(a->power[u->team-1].slow)s/=2;if(dx&&dy)s=(s*181+128)/256;if(!s)return;if(dx||dy){++u->walk;u->facing=dx<0?3:dx>0?4:dy<0?1:2;}
 if(dx&&open_pos(a,u,u->x+dx*s,u->y,u->kind))u->x+=dx*s;
 if(dy&&open_pos(a,u,u->x,u->y+dy*s,u->kind))u->y+=dy*s;}
static void fire(CmArena *a,CmArenaUnit *u,int dx,int dy){if(!u->hp||u->cooldown)return;unsigned n=0;while(n<CM_ARENA_SHOTS&&a->shots[n].life)++n;if(n==CM_ARENA_SHOTS)return;
 if(!dx&&!dy){dx=(u->facing==4)-(u->facing==3);dy=(u->facing==2)-(u->facing==1);}int s=a->rules.stats[u->kind][4]*16;int norm=abs_i(dx)>abs_i(dy)?abs_i(dx):abs_i(dy);if(!norm||!s)return;
 if(abs_i(dx)*2>abs_i(dy)&&abs_i(dy)*2>abs_i(dx))s=s*181/256;
 a->shots[n]=(CmArenaShot){u->x,u->y,dx*s/norm,dy*s/norm,a->rules.stats[u->kind][3],u->kind,u->team};u->cooldown=a->rules.stats[u->kind][2];u->claim_lock=30;}
void cm_arena_aim(CmArena *a,int x,int y){if(a->phase==CM_ARENA_PLAY)fire(a,&a->units[0],x-a->units[0].x,y-a->units[0].y);}
static int property(unsigned t){return t==6||t==8||t==10||t==11||t==14||t==22;}
static void claims(CmArena *a,CmArenaUnit *u){
 unsigned at=(unsigned)(u->y/128)*a->map.width+u->x/128,inf=a->terrain[a->map.cells[at]],t=inf&31,owner=inf>>5;
 if(at!=u->last_tile){u->claim=0;u->last_tile=at;}
 if(!property(t)||owner==u->team){u->claim=0;return;}
 for(unsigned i=0;i<16;++i){CmArenaUnit *v=&a->units[i];if(v!=u&&v->hp&&v->team!=u->team&&v->x/128==u->x/128&&v->y/128==u->y/128){u->claim=0;return;}}
 if(u->claim_lock)return;
 unsigned needed=30+a->rules.stats[u->kind][0]+256u*a->rules.stats[u->kind][1];++u->claim;if(u->claim>=30&&powered(a,u->team,3))++u->claim;if(u->claim<needed)return;
 /* Original Ov003_CaptureProperty codes, solo rows 1 and 2. */
 unsigned base=t==14?0x1c6:t==10?0x1c8:t==11?0x1c9:t==22?0x1ba:0x1c7;
 unsigned code=base+(u->team-1)*(t==22?1:5);if(a->terrain[code]>>5==u->team)a->map.cells[at]=code;u->claim=0;
 if(t==8&&owner&&owner!=u->team)a->phase=u->team==1?CM_ARENA_WIN:CM_ARENA_LOSE;
}
void cm_arena_step(CmArena *a,unsigned input){if(a->phase!=CM_ARENA_PLAY)return;++a->frames;CmArenaUnit *p=&a->units[0];tick_powers(a);if(input&CM_ARENA_POWER)cm_arena_activate_power(a,1);if(p->hp)cm_arena_activate_power(a,2);
 for(unsigned i=0;i<16;++i){CmArenaUnit *u=&a->units[i];if(!u->hp)continue;if(u->safe)--u->safe;if(u->cooldown)--u->cooldown;if(u->claim_lock)--u->claim_lock;if(u->kind<=2)u->kind=(info(a,u->x,u->y)&31)==3?2:1;unsigned t=info(a,u->x,u->y);if((t>>5)==u->team&&property(t&31)&&u->hp<100){if(++u->heal==36){++u->hp;u->heal=30;}}else u->heal=0;}
 move(a,p,!!(input&CM_ARENA_RIGHT)-!!(input&CM_ARENA_LEFT),!!(input&CM_ARENA_DOWN)-!!(input&CM_ARENA_UP));if((input&CM_ARENA_FIRE_PRESS)||(p->kind<=3&&(input&CM_ARENA_FIRE)))fire(a,p,0,0);
 /* Normal: patrol by facing, periodically turn and fire bursts. Hard/Brutal
  * pursuit is only a preliminary approximation of ov003_unit_update_ai. */
 for(unsigned i=1;i<16;++i){CmArenaUnit *u=&a->units[i];if(!u->hp)continue;int dx=p->x-u->x,dy=p->y-u->y,dist=dx*dx+dy*dy,range=u->wake*128;
  if(!u->awake){if(u->hp==100&&!(u->group&&u->group<8&&(a->wake_groups&(1u<<u->group)))&&dist>=range*range)continue;u->awake=1;if(u->group&&u->group<8)a->wake_groups|=(1u<<(u->group+1))-1;}
  int dir=0;if(a->difficulty&&dist<1024*1024&&(u->ai_timer&31)==0)dir=cm_arena_path_direction(a,u,p);
  if(dir)u->facing=dir;else if(!u->ai_timer)u->facing=1+(rng(a)&3);
  if(u->claim<30){int x=u->x,y=u->y;move(a,u,(u->facing==4)-(u->facing==3),(u->facing==2)-(u->facing==1));if(x==u->x&&y==u->y){u->facing=1+(rng(a)&3);move(a,u,(u->facing==4)-(u->facing==3),(u->facing==2)-(u->facing==1));}}
  if(!u->shot_wait&&!u->cooldown){unsigned reach=(a->rules.stats[u->kind][4]+1)*128;unsigned mode=a->difficulty==2?2:a->rules.aim_mode;int aim=dist<=(int)(reach*reach)&&(mode==2||(mode==1&&u->kind<=3));if(aim){int spread=abs_i(dx)>abs_i(dy)?abs_i(dx):abs_i(dy);if(spread>128)spread=128;if(spread){dx+=(int)(rng(a)%(2*spread))-spread;dy+=(int)(rng(a)%(2*spread))-spread;}}fire(a,u,aim?dx:0,aim?dy:0);if(++u->shot_count>=a->rules.stats[u->kind][5]){u->shot_count=0;u->shot_wait=a->rules.stats[u->kind][6];}}
  if(u->shot_wait)--u->shot_wait;++u->ai_timer;
 }
 for(unsigned i=0;i<16;++i)if(a->units[i].hp)claims(a,&a->units[i]);if(a->phase!=CM_ARENA_PLAY)return;
 for(unsigned i=0;i<CM_ARENA_SHOTS;++i){CmArenaShot *s=&a->shots[i];if(!s->life)continue;--s->life;int steps=(abs_i(s->vx)>abs_i(s->vy)?abs_i(s->vx):abs_i(s->vy))/32+1;int x=s->x,y=s->y;for(int j=1;j<=steps;++j){s->x=x+s->vx*j/steps;s->y=y+s->vy*j/steps;int t=info(a,s->x,s->y)&31;if(!t||t==3||t==15||t==16){s->life=0;break;}int hit=0;for(unsigned k=0;k<16;++k){CmArenaUnit *u=&a->units[k];if(!u->hp||u->team==s->team||abs_i(u->x-s->x)>48||abs_i(u->y-s->y)>48)continue;hit=1;s->life=0;if(!u->safe&&!powered(a,u->team,1)){int damage=a->rules.stats[s->kind][7+u->kind]+(int)(rng(a)&7)-3;if(powered(a,s->team,2))damage=damage*3/2;if(powered(a,s->team,4))damage=damage*(5+rng(a)%15)/10;if(powered(a,u->team,5))damage=damage*2/3;damage+=(int)(rng(a)&7)-3;if(damage<1)damage=1;unsigned charge=a->rules.stats[u->kind][damage>=u->hp?18:17];cm_arena_add_charge(a,s->team,charge);cm_arena_add_charge(a,u->team,charge*2/3);if(damage>=u->hp){u->hp=0;if(k){a->enemy_status[u->spawn_index]=2;++a->enemy_dead;if(++a->drop_count>=4&&cm_arena_spawn_item(a,u->x,u->y))a->drop_count=0;}}else{u->hp-=damage;u->safe=15;u->heal=0;}}break;}if(hit)break;}}
 update_pickups(a);update_scatter(a);fill_enemies(a);if(a->enemy_dead==a->rules.count){a->phase=CM_ARENA_WIN;return;}if(a->rules.minutes&&a->frames>=(unsigned)a->rules.minutes*3600){a->phase=CM_ARENA_LOSE;return;}if(!p->hp){for(unsigned i=0;i<a->roster_count;++i)if(!a->used[i]){a->selected=i;a->phase=CM_ARENA_PLACE;return;}a->phase=CM_ARENA_LOSE;}
}
