#include "game/visual_mode.h"
/* Software presentation of retail battle resources. DS data addresses below are
 * checked resource IDs into a read-only byte array, never host pointers.
 * Scene choreography/projection are native; not the full ov002 task/GX backend. */
#include "task_runtime.h"
#include "cutscene.h"
#include "combat_state.h"
#include "battle_flash.h"
#include "battle_actor.h"
#include "battle_timeline.h"
#include "battle_cell.h"
#include "battle_camera.h"
#include "battle_effects.h"
#include "battle_fighter.h"
#include "battle_transition.h"
#include "camera_state.h"
#include "map_view.h"
#include <stdint.h>
#include <limits.h>
#include "unit_audio.h"
#include "native-battle/cutscene_data.h"
#include "game/battle_scene.h"
#include "game/keypad.h"
#include "game/unit_stats.h"
#include "game/terrain.h"
#include "video.h"
#include "battle_menu.h"
#include "game/co_data.h"
extern char port_co_battle_names[CO_COUNT][4];
extern u8 port_co_palettes[CO_COUNT][32],port_co_faces[CO_COUNT-1][256];
const void *Text_Get(u32);
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
BattleScene data_ov002_0236bbc0;
BattleScene *Ov002_gBattleScene=&data_ov002_0236bbc0;
void BattleScene_FillFromCombat(MapUnit *,MapUnit *,Combatant *,Combatant *);
void Battle_PickSideVariants(void);
BOOL Battle_IsSideAir(int);
BOOL Battle_IsSideSea(int);
static int enabled,active,failed,map_transitions;
static unsigned phase,transition_frame;
static int reveal_done;
static MapUnit pre_units[2];static MapUnit *world_units[2];
static u32 last_scene[256*192];
static unsigned clock_frame,end_frame,projectile_pixels,incoming_pixels;
typedef struct Resource { u8 *bytes;size_t size;uint32_t table;unsigned idle,move,attack,react,death; } Resource;
typedef PortBattleActor Actor;
typedef struct Side {
 Resource image[3],hit,destruction,smoke,projectile,aux,start,trail;
 Actor actors[5][3],impact[16],blasts[5],smokes[5],aux_actors[5],trails[5],starter;
 unsigned impact_count;
 unsigned dead_mask,script_fire,script_hit,script_death;
 PortBattleCell cells[5];
 uint32_t projectile_params;
 u8 palette[64],flash_palette[64],effect_palette[64],ground_tiles[8192],ground_map[4096],ground_palette[64];
 u8 sky_tiles[32768],sky_map[2048],sky_palette[128];
 BattleLayout camera_layout;
 uint32_t record,layout,profile;
 unsigned figures,hp,attack_at,hit_at;
 int fighter,scale;
} Side;
static Side sides[2];
static u8 rail_image[2048],rail_palette[32];static unsigned rail_pixels;
static uint32_t rd32(uint32_t p);
static u32 battle_sound(unsigned s,unsigned event){return s<2 && event<6?rd32(rd32(sides[s].record+76)+event*4):0xffff;}
static void cell_event(void *,PortBattleCell *,unsigned);
static void reaction_reset(void);
static int side_moves(unsigned s){unsigned kind=PortBattle_FlashKind(s);return s==Ov002_gBattleScene->attackerSide && !sides[s].fighter && kind && kind!=3;}
unsigned PortBattle_FlashKind(unsigned side){return side<2?rd32(sides[side].record+72)>>((1+Ov002_gBattleScene->sides[side].usesSecondary)*8)&255:0;}
static int valid(uint32_t p,size_t n) {
 if(p<PORT_BATTLE_DATA_BASE || (size_t)(p-PORT_BATTLE_DATA_BASE)>PORT_BATTLE_DATA_SIZE || n>PORT_BATTLE_DATA_SIZE-(p-PORT_BATTLE_DATA_BASE)) {
  if(!failed){fprintf(stderr,"Battle bad resource %08x size %zu types %u/%u\n",p,n,BATTLE_SIDE_UNIT_TYPE(0),BATTLE_SIDE_UNIT_TYPE(1));port_task_fault("battle resource reference out of range");}
  failed=1;return 0;
 }
 return 1;
}
static unsigned rd8(uint32_t p) { return valid(p,1)?port_battle_data[p-PORT_BATTLE_DATA_BASE]:0; }
static unsigned rd16(uint32_t p) { return rd8(p)|(rd8(p+1)<<8); }
static int rs16(uint32_t p) { unsigned v=rd16(p);return v&32768?(int)v-65536:(int)v; }
static uint32_t rd32(uint32_t p) { return rd16(p)|((uint32_t)rd16(p+2)<<16); }
static const char *name_at(uint32_t p) {
 if(!valid(p,4))return "";
 if(!memchr(port_battle_data+p-PORT_BATTLE_DATA_BASE,0,4)) {failed=1;port_task_fault("invalid battle filename");return "";}
 return (const char *)(port_battle_data+p-PORT_BATTLE_DATA_BASE);
}
static int load_folder(const char *folder,const char *name,void *out,size_t capacity,size_t *size,int compressed) {
 const char *root=getenv("AWDS_FILES");char path[1024];FILE *f;long length;u8 *input;size_t used=0;
 if(!root)root="extract/files";
 if(!name[0] || strstr(name,"..") || strchr(name,'/') || strchr(name,'\\'))goto bad;
 if(snprintf(path,sizeof(path),"%s/%s/%s",root,folder,name)>=(int)sizeof(path))goto bad;
 f=fopen(path,"rb");if(!f)goto bad;
 if(fseek(f,0,SEEK_END) || (length=ftell(f))<=0 || length>1024*1024 || fseek(f,0,SEEK_SET)) {fclose(f);goto bad;}
 input=malloc((size_t)length);if(!input){fclose(f);goto bad;}
 if(fread(input,1,(size_t)length,f)!=(size_t)length){free(input);fclose(f);goto bad;}fclose(f);
 if(compressed) {
  if(port_lz77(input,(size_t)length,out,capacity,size,&used)){free(input);goto bad;}
 } else {if((size_t)length>capacity){free(input);goto bad;}memcpy(out,input,(size_t)length);*size=(size_t)length;}
 free(input);return 0;
 bad: fprintf(stderr,"Battle asset load failed: %s (capacity %zu, compressed %d)\n",name,capacity,compressed);
 failed=1;port_task_fault("battle asset missing or invalid");return -1;
}
static int load(const char *name,void *out,size_t capacity,size_t *size,int compressed){return load_folder("battle",name,out,capacity,size,compressed);}
static int load_at(uint32_t address,void *out,size_t cap,int compressed) {size_t size=0;return load(name_at(address),out,cap,&size,compressed);}
static u16 actor_read16(void *context,u32 p){(void)context;return rd16(p);}
static u32 actor_read32(void *context,u32 p){(void)context;return rd32(p);}
static u32 actor_frame(void *context,u32 p){(void)context;if(port_battle_empty_cell(p))return p;return valid(p,2)?p:0;}
static unsigned actor_cue_count[2][6],actor_shake_requested[2];
static void actor_cue(void *context,unsigned side,unsigned kind){
 unsigned event=kind==0x20?1:kind==0x21?2:kind==0x22?3:kind==0x23?4:kind==0x24?5:0;u32 sound=0xffff;(void)context;
 if(side>1){port_task_fault("battle sprite cue side invalid");return;}
 ++actor_cue_count[side][event];
 if(kind==2){void Battle_StartSideShake(u32);++actor_shake_requested[side];Battle_StartSideShake(side);return;}
 if(kind==0x20){if(side==Ov002_gBattleScene->attackerSide)port_unit_audio_stop();sound=battle_sound(side,Ov002_gBattleScene->sides[side].usesSecondary?2:1);}
 else if(kind==0x21)sound=battle_sound(side,PortBattle_FlashKind(side^1)==2?4:3);
 else if(kind==0x22)sound=0xc0002;
 else if(kind==0x24)sound=battle_sound(side,5);
 if(kind==0x23 || (kind==0x24 && sound==0xffff))sound=BATTLE_SIDE_UNIT_TYPE(side)==UNIT_OOZIUM?0x1c0002:Battle_IsSideAir(side)?0x2000d:Battle_IsSideSea(side)?0x2000e:0x2000c;
 if(sound!=0xffff)port_unit_audio_effect(sound);
}
static void actor_set(Actor *a,uint32_t table,unsigned index){
 memset(a,0,sizeof(*a));if(!table)return;
 a->unk_2c=rd32(table);a->unk_30=a->script=rd32(table+4*(index+1));
 a->unk_4e=a->unk_50=256;a->unk_5b=0xff;a->unk_5d=1;a->read16=actor_read16;a->read32=actor_read32;a->resolve_frame=actor_frame;a->cue=actor_cue;
 if(!valid(a->script,2) || !valid(a->unk_2c,4))return;
}
/* The native cell-first order must preserve the old body draw during replacement.
 * Advance the replacement script once normally; never prime it with an extra tick. */
static void actor_replace_body(Actor *a,u32 table,unsigned index){
 u32 previous=a->frame;actor_set(a,table,index);a->frame=previous;
}
/* Creation-time placement, then original cell callbacks own movement/bobbing. */
static void actor_attach(Actor *a,const PortBattleCell *c){
 a->unk_3c=c->posX;a->unk_3e=c->posY;a->unk_40=c->posZ;
 a->unk_4a=c->angle;a->unk_4e=a->unk_50=c->scale;
 a->unk_57=c->hasPos2;a->unk_42=c->pos2X;a->unk_44=c->pos2Y;a->unk_46=c->pos2Z;
}
static void effect_actor(void *context,Actor *a,u32 table,unsigned index){(void)context;actor_set(a,table,index);}
static Actor *effect_impact(void *context,unsigned s,unsigned cell,u32 table){
 (void)context;(void)cell;if(!table)return NULL;
 Side *side=&sides[s];if(side->impact_count>=16){failed=1;port_task_fault("battle impact task pool exhausted");return NULL;}
 Actor *a=&side->impact[side->impact_count++];actor_set(a,table,0);return a;
}
static Actor *effect_spawn(void *context,unsigned s,unsigned slot,u32 table,unsigned index){(void)context;Side *side=&sides[s];Actor *a=NULL;for(unsigned k=0;k<3;++k)if(side->image[k].table==table)a=&side->actors[0][k];if(side->aux.table==table)a=&side->aux_actors[slot%5];if(a)actor_set(a,table,index);return a;}
static void actor_step(Actor *a,unsigned side){a->unk_5a=side;port_battle_actor_tick(a);}
/* Retain native high-level cue fallback only where the original sprite script
 * has no matching sound event. This avoids playing both for the same shot. */
static unsigned script_events(u32 table,unsigned index,unsigned side){
 unsigned events=0,own,other;u32 script;if(!table)return 0;script=rd32(table+4*(index+1));
 own=((side==Ov002_gBattleScene->attackerSide?Ov002_gBattleScene->sides[side].hpBefore:Ov002_gBattleScene->sides[side].hpAfter)+9)/10;own=(own+1)/2;
 other=((side==Ov002_gBattleScene->attackerSide?Ov002_gBattleScene->sides[side^1].hpAfter:Ov002_gBattleScene->sides[side^1].hpBefore)+9)/10;other=(other+1)/2;
 for(unsigned i=0;i<4096;++i){unsigned word=rd16(script+i*2),command=word>>8,arg=word&255;
  if(command==0xff || command==0xfe || command==0xfd)return events;
  if(command!=0xfc)continue;
  if(arg==0x20 || (arg>=0x25 && arg<=0x29 && own==0x2a-arg))events|=1;
  if(arg==0x21 || (arg>=0x2a && arg<=0x2e && other==0x2f-arg))events|=2;
  if(arg==0x23 || arg==0x24 || (arg==0x2f && BATTLE_SIDE_UNIT_TYPE(side)!=UNIT_OOZIUM))events|=4;
 }
 port_task_fault("battle sound cue script lacks terminator");failed=1;return events;
}

void port_cutscene_reset(void) {
 port_combat_finish_visibility();
 port_camera_battle_cancel();phase=transition_frame=0;reveal_done=0;
 port_unit_audio_stop();
 port_battle_effects_reset();port_battle_fighter_reset();
 unsigned s,i;
 for(s=0;s<2;++s){for(i=0;i<3;++i)free(sides[s].image[i].bytes);free(sides[s].hit.bytes);free(sides[s].destruction.bytes);free(sides[s].smoke.bytes);free(sides[s].projectile.bytes);free(sides[s].aux.bytes);free(sides[s].start.bytes);free(sides[s].trail.bytes);}
 memset(actor_cue_count,0,sizeof(actor_cue_count));memset(actor_shake_requested,0,sizeof(actor_shake_requested));
 reaction_reset();
 memset(sides,0,sizeof(sides));active=failed=0;clock_frame=0;projectile_pixels=0;incoming_pixels=0;rail_pixels=0;
}
void port_cutscene_map_transitions(int value){map_transitions=!!value;}
unsigned port_cutscene_phase(void){return active?phase:0;}
int port_cutscene_enabled(void){return enabled;}
void port_cutscene_enable(int value){enabled=value!=0;if(!enabled)port_cutscene_reset();}
int port_cutscene_active(void){return active;}
unsigned port_cutscene_frame(void){return clock_frame;}
static int resource_load(Resource *r,uint32_t record,unsigned style,int is_weapon,int air_matchup) {
 const char *name;
 if(!record)return 0;
 name=name_at(record+style*4);if(!*name)return 0;
 r->bytes=malloc(65536);if(!r->bytes){failed=1;port_task_fault("battle texture allocation failed");return -1;}
 if(load(name,r->bytes,65536,&r->size,1))return -1;
 r->table=rd32(record+20+style*4);
 if(is_weapon){r->death=rd8(record+43);unsigned a=rd8(record+41),b=rd8(record+42);r->idle=rd8(record+40)&15;r->move=rd8(record+40)>>4;r->react=a&15;r->attack=air_matchup==1?b&15:air_matchup==2?b>>4:a>>4;}
 return 0;
}
static unsigned shown(unsigned hp){return (hp+9)/10;}
static uint32_t colour(const u8 *pal,unsigned index) {
 unsigned v=pal[index*2]|(pal[index*2+1]<<8),r=v&31,g=(v>>5)&31,b=(v>>10)&31;
 return 0xff000000|((r*255/31)<<16)|((g*255/31)<<8)|(b*255/31);
}
static int load_background(unsigned s) {
 Side *side=&sides[s];BattleSide *b=&Ov002_gBattleScene->sides[s];
 uint32_t base=PORT_BATTLE_DATA_BASE;unsigned terrain=b->terrain;
 /* Filename symbols form contiguous runs in ov002 data; offsets are verified
  * by the generator's source slice. Selection follows the original
  * Battle_LoadSideBackgrounds/Palettes and Battle_LoadSideTerrainLayers;
  * land theme and weather are independent. */
 unsigned ground=0x3b0,sky=0x78,pal=0x2a0;
 unsigned theme=Ov002_gBattleScene->tileset,sky_pal;
 switch(terrain){
 case TERRAIN_RIVER:ground=0x2c0;pal=0xc0;break;
 case TERRAIN_MOUNTAIN:ground=0x2d0;pal=0xe0;sky=0x48;break;
 case TERRAIN_WOOD:ground=0x2e0;pal=0x100;sky=0x28;break;
 case TERRAIN_ROAD:ground=0x2f0;pal=0x120;break;
 case TERRAIN_SEA:case TERRAIN_REEF:ground=0x2b0;pal=0xa0;break;
 case TERRAIN_BRIDGE:ground=0x300;pal=0x140;break;
 case TERRAIN_SHOAL:ground=0x310;pal=0x160;break;
 case TERRAIN_AIRPORT:ground=0x320;pal=0x180;sky=0x68;break;
 case TERRAIN_PORT:ground=0x330;pal=0x1a0;sky=0x68;break;
 case TERRAIN_BASE:case TERRAIN_LAB:ground=0x340;pal=0x1c0;sky=0x68;break;
 case TERRAIN_CITY:case TERRAIN_SILO:case TERRAIN_SILO_USED:case TERRAIN_COM_TOWER:ground=0x350;pal=0x1e0;sky=0x68;break;
 case TERRAIN_HQ:{unsigned style=b->tileOwner?MAP_STATE->players[b->tileOwner].armyStyle:1;if(style<1 || style>5)style=1;ground=0x380+(style-1)*8;pal=0x260+(style-1)*8;sky=0x68;break;}
 default:break;
 }
 if(Battle_IsSideSea((int)s)){ground=0x2b0;pal=0xa0;}
 if(Battle_IsSideAir((int)s))sky=8;
 /* Themes 2/3 share alternate geometry; every theme has its own ground
  * palette pair. HQ palette runs are five army styles wide. */
 if(theme==2 || theme==3)ground-=terrain==TERRAIN_HQ && !Battle_IsSideSea((int)s)?40:8;
 if(terrain==TERRAIN_HQ && !Battle_IsSideSea((int)s)){
  if(theme==1)pal-=40;else if(theme==2)pal-=120;else if(theme==3)pal-=80;
 }else {if(theme==1)pal-=8;else if(theme==2)pal-=24;else if(theme==3)pal-=16;}
 sky_pal=sky+12;
 if(sky==8 || sky==0x78){if(theme==1)sky_pal-=4;}
 else {
  if(theme==2 || theme==3){sky-=16;sky_pal-=theme==2?20:16;}
  else if(theme==1)sky_pal-=4;
 }
 if(load_at(base+ground,side->ground_map,sizeof(side->ground_map),1) || load_at(base+ground+4,side->ground_tiles,sizeof(side->ground_tiles),1) || load_at(base+pal,side->ground_palette,32,0) || load_at(base+pal+4,side->ground_palette+32,32,0))return -1;
 if(load_at(base+sky,side->sky_tiles,sizeof(side->sky_tiles),1) || load_at(base+sky+4,side->sky_map,sizeof(side->sky_map),1) || load_at(base+sky_pal,side->sky_palette,sizeof(side->sky_palette),0))return -1;
 return 0;
}
static u8 hud_resource[4096],hud_tiles[16384],hud_palette[512];
static u16 hud_map[1024];static u32 hud_pixels[256*192],map_snapshot[256*192];
static int map_ready;
void port_cutscene_capture_map(const u32 *pixels){memcpy(map_snapshot,pixels,sizeof(map_snapshot));map_ready=1;}
static unsigned hud_half(const u8 *p){return p[0]|p[1]<<8;}
#include "battle_reaction.inc.c"
static int hud_load(void){
 size_t size=0;unsigned side;
 memset(hud_tiles,0,sizeof(hud_tiles));memset(hud_palette,0,sizeof(hud_palette));
 if(load("res_battle",hud_resource,sizeof(hud_resource),&size,0) || size<0xc50)return -1;
 if(load("res_battle",hud_tiles,sizeof(hud_tiles),&size,1))return -1;
 for(side=0;side<2;++side){
  BattleSide *info=&Ov002_gBattleScene->sides[side];
  memcpy(hud_palette+(8+side)*32,hud_resource+0xab4+(info->army-1)*32,32);

 }
 return reaction_load();
}
static void hud_block(unsigned x,unsigned y,const u8 *block,unsigned add){
 unsigned width=block[0]+1,height=block[1]+1,row,col,entry=2;
 for(row=height;row-- >0;)for(col=0;col<width;++col,entry+=2)
  if(x+col<32 && y+row<32)hud_map[(y+row)*32+x+col]=(u16)(hud_half(block+entry)+add);
}
static void hud_rect(unsigned x,unsigned y,unsigned width,unsigned tile,unsigned palette){
 unsigned i;for(i=0;i<width && x+i<32;++i)if(y<32)hud_map[y*32+x+i]=(u16)(tile+i+(palette<<12));
}
static int hud_draw(u32 *pixels){
 unsigned side,i;
 for(i=0;i<1024;++i)hud_map[i]=511;
 for(side=0;side<2;++side){
  static const unsigned offsets[]={0,32,68,104},full[]={8,9,9,8},ends[]={34,26,17,8},splits[]={26,17,8,0};
  unsigned palette=8+side,hp=shown(sides[side].hp),fill=(sides[side].hp+2)/3+1,row;
  unsigned base_row=Battle_IsSideAir(side)?18:0,def_row=base_row?17:6;
  if(hp>10)hp=10;
  hud_block(side?23:5,base_row,hud_resource+0x828+side*50,palette<<12);
  hud_block(side?17:9,base_row+1,hud_resource+0x88c+hp*50,palette<<12);
  for(row=0;row<4;++row){
   unsigned tile=(side?0xa8:0x20)+offsets[row];
   if(fill<ends[row])tile+=(fill<=splits[row]?full[row]-1:ends[row]-fill)*4;
   hud_rect(side?23:5,base_row+row+1,4,tile,palette);
  }
  hud_block(side?27:0,base_row,hud_resource+0xb54+side*62,((reaction_started?364:304)+side*30)|((10+side)<<12));
  hud_rect(side?28:0,def_row,4,25,palette);
  for(i=0;i<Ov002_gBattleScene->sides[side].terrainDefense/10 && i<10;++i)
   hud_rect(side?27-i:4+i,def_row,1,29,palette);
 }
 if(port_text_bg(hud_tiles,sizeof(hud_tiles),(const u8 *)hud_map,sizeof(hud_map),hud_palette,sizeof(hud_palette),4,32,32,0,0,hud_pixels))return -1;
 for(i=0;i<256*192;++i)if(hud_pixels[i])pixels[i]=hud_pixels[i];
 return 0;
}
int port_cutscene_begin(MapUnit *a,MapUnit *b,Combatant *ca,Combatant *cb) {
 unsigned s,i,k;
 if(!enabled || (MAP_STATE->visualMode==VISUAL_D && MAP_STATE->players[MAP_STATE->currentPlayer].controller!=PLAYER_CONTROLLER_HUMAN))return 0;
 if(active){port_task_fault("battle cutscene already active");return -1;}
 port_cutscene_reset();
 {int MainLoop_GetFrameCount(void);port_battle_cell_epoch((unsigned)MainLoop_GetFrameCount());}
 /* AttackTask_StartScene orders the left-hand unit first. Swap the
  * unit and combatant together; attackerSide comes from actingUnit. */
 BOOL BattleScene_IsUnitOnRight(MapUnit*,MapUnit*);
 if(BattleScene_IsUnitOnRight(a,b)){MapUnit *u=a;a=b;b=u;Combatant *c=ca;ca=cb;cb=c;}
 BattleScene_FillFromCombat(a,b,ca,cb);Battle_PickSideVariants();
 pre_units[0]=*a;pre_units[1]=*b;world_units[0]=a;world_units[1]=b;
 for(s=0;s<2;++s){
  Side *side=&sides[s];BattleSide *info=&Ov002_gBattleScene->sides[s];unsigned style=info->armyStyle-1,weapon=info->usesSecondary;
  uint32_t p=PORT_data_ov002_0236b170+BATTLE_SIDE_UNIT_TYPE(s)*80,weapon_p=rd32(p+weapon*4);
  int matchup=Battle_IsSideAir((int)s)?(Battle_IsSideAir((int)(s^1))?0:2):(Battle_IsSideAir((int)(s^1))?1:0);
  if(style>=5 || info->army<1 || info->army>5){failed=1;port_task_fault("invalid battle army style");return -1;}
  side->record=p;side->layout=rd32(p+24);side->fighter=(int)rd8(p+72);side->scale=side->fighter?rs16(side->layout+12):256;
  side->figures=side->fighter?1:5;side->hp=info->hpBefore;
  for(i=0;i<5;++i){PortBattleCell *c=&side->cells[i];uint32_t pos=side->layout+(side->fighter?0:i*6);
   c->side=c->flash.side=s;c->cell=c->flash.cell=i;c->flash.palette=s?2:0;c->context=side;c->event=cell_event;
   c->posX=rs16(pos)+(side_moves(s)?50:0);c->pos2X=side_moves(s)?50:0;c->posY=rs16(pos+2);c->posZ=rs16(pos+4);c->scale=side->scale;c->phase=i*16;
   for(k=0;k<3;++k)c->sprites[k]=&side->actors[i][k];
   c->sprites[3]=&side->trails[i];
  }
  if(side->fighter){BattleFighterLayout *l=&side->camera_layout.fighter;l->pos=(BattleCellPos){rs16(side->layout),rs16(side->layout+2),rs16(side->layout+4)};l->scale=side->scale;l->shift=(BattleCellPos){rs16(side->layout+6),rs16(side->layout+8),rs16(side->layout+10)};for(i=0;i<6;++i)l->steps[i]=(BattlePoint){rs16(side->layout+14+i*4),rs16(side->layout+16+i*4)};for(i=0;i<5;++i)l->offsets[i]=(BattlePoint){rs16(side->layout+38+i*4),rs16(side->layout+40+i*4)};}
  else {BattleCellLayout *l=&side->camera_layout.cell;for(i=0;i<5;++i)l->cells[i]=(BattleCellPos){rs16(side->layout+i*6),rs16(side->layout+i*6+2),rs16(side->layout+i*6+4)};for(i=0;i<2;++i)l->weaponOffsets[i]=(BattlePoint){rs16(side->layout+30+i*4),rs16(side->layout+32+i*4)};l->base=(BattlePoint){rs16(side->layout+38),rs16(side->layout+40)};for(i=0;i<5;++i)l->unitOffsets[i]=(BattlePoint){rs16(side->layout+42+i*4),rs16(side->layout+44+i*4)};for(i=0;i<10;++i)l->weaponStyleOffsets[i/5][i%5]=(BattlePoint){rs16(side->layout+62+i*4),rs16(side->layout+64+i*4)};}

  if(resource_load(&side->image[0],weapon_p,style,1,matchup) || resource_load(&side->image[1],rd32(p+8+weapon*4),style,1,matchup) || resource_load(&side->image[2],rd32(p+16),style,1,matchup))return -1;
  if(load_at(rd32(rd32(p+20)+(info->army-1)*4),side->palette,sizeof(side->palette),0) || load_background(s))return -1;
  {u32 aux=rd32(p+28+weapon*4);if(aux){Resource *r=&side->aux;r->bytes=malloc(65536);if(!r->bytes || load(name_at(aux),r->bytes,65536,&r->size,1))return -1;r->table=rd32(aux+4);unsigned word=rd8(aux+8);r->attack=matchup==1?word>>4:matchup==2?rd8(aux+9):word&15;}}
  /* Original side graphics 7/8: movement overlay and one start sprite. */
  {u32 record=rd32(p+36+7*4);Resource *r=&side->trail;
   if(record && *name_at(record)){r->bytes=malloc(65536);if(!r->bytes || load(name_at(record),r->bytes,65536,&r->size,1))return -1;r->table=rd32(record+4);}
   record=rd32(p+36+8*4);r=&side->start;
   if(record && !(BATTLE_SIDE_UNIT_TYPE(s)==UNIT_ARTILLERY && s!=Ov002_gBattleScene->attackerSide)){
    if(resource_load(r,record,style,0,0))return -1;
    if(r->table){r->table=rd32(record+20);actor_set(&side->starter,r->table,0);side->starter.unk_3c=rs16(record+24);side->starter.unk_3e=rs16(record+26);side->starter.unk_40=rs16(record+28);}
   }
  }
  if(load_at(PORT_BATTLE_DATA_BASE+0x3c0,side->effect_palette,sizeof(side->effect_palette),0))return -1;
  for(i=0;i<32;++i){unsigned c=port_battle_flash_colour(side->palette[i*2]|side->palette[i*2+1]<<8);side->flash_palette[i*2]=c;side->flash_palette[i*2+1]=c>>8;}
  for(i=0;i<side->figures;++i)for(k=0;k<3;++k){actor_set(&side->actors[i][k],side->image[k].table,side_moves(s)?side->image[k].move:side->image[k].idle);actor_attach(&side->actors[i][k],&side->cells[i]);}
 }
 for(s=0;s<2;++s){
  static const uint32_t profiles[]={PORT_gBattleDrainProfile0,PORT_gBattleDrainProfile1,PORT_gBattleDrainProfile2,PORT_gBattleDrainProfile3,PORT_gBattleDrainProfile4};
  Side *side=&sides[s];unsigned weapon=Ov002_gBattleScene->sides[s].usesSecondary;
  unsigned kind=rd8(side->record+73+weapon),type=BATTLE_SIDE_UNIT_TYPE(s);
  side->profile=profiles[(type==UNIT_SUB || type==32)?4:kind==3?2:kind==2?1:rd32(side->record+36+weapon*4)?3:0];
 }
 {
  u8 profiles[2][20],combined[2],effects[2][9];
  for(s=0;s<2;++s){combined[s]=sides[s].fighter;for(i=0;i<20;++i)profiles[s][i]=rd8(sides[s].profile+i);for(i=0;i<9;++i)effects[s][i]=rd32(sides[s].record+36+i*4)!=0;}
  port_battle_timeline_begin(profiles,combined,effects);
  /* Battle_MakeFighters creates a second position for cells holding two HP. */
  for(s=0;s<2;++s)if(!sides[s].fighter)for(i=0;i<5;++i){
   PortBattleCell *c=&sides[s].cells[i];
   if(port_battle_timeline.battle.unk_310[s][i].fillBefore==2){
    unsigned n=(port_battle_timeline.battle.unk_298[s]>>(i*3))&7;
    if(n>=5){port_task_fault("battle duplicate position index");return -1;}
    c->hasPos2=1;c->pos2Index=n;
    c->pos2X=rs16(sides[s].layout+n*6)+128+(side_moves(s)?50:0);
    c->pos2Y=rs16(sides[s].layout+n*6+2);c->pos2Z=rs16(sides[s].layout+n*6+4);
   }
   for(k=0;k<3;++k)actor_attach(&sides[s].actors[i][k],c);
  }
  /* The initial map wipe remains a native transition; original list time
   * starts after it, without inserting an extra approach/counter delay. */
  end_frame=0; /* Original completion event supplies the result hold. */
  for(s=0;s<2;++s){sides[s].attack_at=UINT_MAX;sides[s].hit_at=UINT_MAX;
   for(i=0;i<5;++i){unsigned launch=port_battle_timeline.launch[s][i],arrival=port_battle_timeline.arrival[s^1][i];if(launch<UINT_MAX && sides[s].attack_at>12+launch)sides[s].attack_at=12+launch;if(arrival<UINT_MAX && sides[s].hit_at>12+arrival)sides[s].hit_at=12+arrival;}
  }
 }
 for(s=0;s<2;++s){
  Side *side=&sides[s],*other=&sides[s^1];Resource *hit=&side->hit;
  unsigned weapon=Ov002_gBattleScene->sides[s^1].usesSecondary;
  uint32_t effect=rd32(other->record+36+(2+weapon)*4);
  if(effect){
   hit->bytes=malloc(65536);if(!hit->bytes){failed=1;port_task_fault("battle impact allocation failed");return -1;}
   if(load(name_at(effect),hit->bytes,65536,&hit->size,1) || load_at(PORT_BATTLE_DATA_BASE+0x3c0,side->effect_palette,sizeof(side->effect_palette),0))return -1;
   hit->table=rd32(effect+4);
  }
 }
 /* Same own-effect / incoming-weapon fallback as Battle_LoadSideGraphics. */
 for(s=0;s<2;++s){
  Side *side=&sides[s],*other=&sides[s^1];unsigned weapon=Ov002_gBattleScene->sides[s^1].usesSecondary;
  uint32_t own=rd32(side->record+36+6*4),effect=own,common=rd32(PORT_data_ov002_02369830);
  Resource *r=&side->destruction;
  if(!own || own==common){uint32_t incoming=rd32(other->record+36+(4+weapon)*4);if(incoming)effect=incoming;}
  if(effect){
   r->bytes=malloc(65536);if(!r->bytes){port_task_fault("battle effect allocation failed");return -1;}
   if(load(name_at(effect),r->bytes,65536,&r->size,1))return -1;
   r->table=rd32(effect+4);
  }
  /* The special cell types use the shared effect table at step 5. */
  if(BATTLE_SIDE_UNIT_TYPE(s)==UNIT_MEGATANK || BATTLE_SIDE_UNIT_TYPE(s)==UNIT_PIPERUNNER || BATTLE_SIDE_UNIT_TYPE(s)==UNIT_OOZIUM){
   r=&side->smoke;r->bytes=malloc(65536);if(!r->bytes){port_task_fault("battle smoke allocation failed");return -1;}
   if(load(name_at(PORT_data_ov002_0236049c),r->bytes,65536,&r->size,1))return -1;
   r->table=PORT_data_ov002_02360b90;
  }
 }

 for(s=0;s<2;++s){
  Side *side=&sides[s];unsigned weapon=Ov002_gBattleScene->sides[s].usesSecondary;
  side->projectile_params=rd32(side->record+36+weapon*4);
  if(side->projectile_params && resource_load(&side->projectile,side->projectile_params,0,0,0))return -1;
  for(i=0;i<3;++i)side->script_fire|=script_events(side->image[i].table,side->image[i].attack,s)&1;
  side->script_fire|=script_events(side->projectile.table,0,s)&1;
  side->script_hit=script_events(side->hit.table,0,s)&2;
  for(i=0;i<3;++i)side->script_death|=script_events(side->image[i].table,side->image[i].death,s)&4;
  side->script_death|=script_events(side->smoke.table?side->smoke.table:side->destruction.table,side->smoke.table?0:1,s)&4;
 }
 {
  PortBattleEffects *e=&port_battle_effects;e->init_actor=effect_actor;e->impact=effect_impact;e->spawn_actor=effect_spawn;
  for(s=0;s<2;++s){Side *side=&sides[s];u32 p=side->projectile_params;
   e->battle.hitLists[s]=port_battle_timeline.battle.hitLists[s];e->battle.spriteTables[s]=(const u32 *)(uintptr_t)side->image[0].table;e->battle.spriteTables2[s]=(const u32 *)(uintptr_t)side->image[1].table;e->battle.unk_40[s]=(const u32 *)(uintptr_t)side->aux.table;e->matchup[s][0]=side->image[0].attack;e->matchup[s][1]=side->image[1].attack;e->matchup[s][2]=side->aux.attack;
   e->sides[s].unk_48=side->fighter;e->sides[s].layout=&side->camera_layout;e->battle.unk_27c[s]=&e->sides[s];
   for(i=0;i<5;++i)e->battle.unk_310[s][i].unk_00=&side->cells[side->fighter?0:i];
   e->battle.unk_48[s]=(const u32 *)(uintptr_t)side->projectile.table;e->battle.hitSpriteTables[s]=(const u32 *)(uintptr_t)side->hit.table;
   if(p){PortBattleEffectParams *v=&e->params[s];v->offset=(BattlePoint){rs16(p+24),rs16(p+26)};v->delay=rd16(p+28);v->velocity=(BattlePoint){rs16(p+30),rs16(p+32)};v->acceleration=(BattlePoint){rs16(p+34),rs16(p+36)};v->unk_26=(BattlePoint){rs16(p+38),rs16(p+40)};v->direction=(BattlePoint){rs16(p+42),rs16(p+44)};v->unk_2e=(BattlePoint){rs16(p+46),rs16(p+48)};e->sides[s].effects[Ov002_gBattleScene->sides[s].usesSecondary]=v;}
  }
  for(s=0;s<2;++s)if(sides[s].fighter && !port_battle_fighter_managed(s))sides[s].script_fire=(script_events(sides[s].projectile.table,0,s)|script_events(sides[s].aux.table,sides[s].aux.attack,s))&1;
  port_battle_timeline.defer_step=port_battle_effects_defer;
 }
 if(BATTLE_SIDE_UNIT_TYPE(0)==UNIT_PIPERUNNER || BATTLE_SIDE_UNIT_TYPE(1)==UNIT_PIPERUNNER || BATTLE_SIDE_UNIT_TYPE(0)==30 || BATTLE_SIDE_UNIT_TYPE(1)==30){if(load_at(PORT_BATTLE_DATA_BASE+0x3bc,rail_image,sizeof(rail_image),1) || load_at(PORT_BATTLE_DATA_BASE+0x3c4,rail_palette,sizeof(rail_palette),0))return -1;}
 port_battle_camera_reset();
 if(hud_load()){failed=1;port_task_fault("battle HUD assets invalid");return -1;}
 active=!failed;
 if(active && map_transitions && map_ready){phase=1;port_camera_battle_enter(b->x,b->y);port_battle_transition_fade(0);}
 else {phase=2;reveal_done=1;port_unit_audio_battle_move(a);}
 return failed?-1:0;
}
static int projectile_drawing;
/* GX cells carry an explicit z offset. Resolve it across a figure's body,
 * turret and crew layers, retaining the first submitted pixel on equal depth. */
static double battle_depth[256*192];
typedef struct BattleRaster {unsigned side,flash,ground;int u0,v0,u1,v1;const Resource *resource;const u8 *palette;u32 *pixels;} BattleRaster;
static void battle_quad(void *context,const PortCameraVertex in[4],unsigned sw,unsigned sh,unsigned tex,unsigned palette,int fx,int fy){
 BattleRaster *r=context;PortCameraClipVertex p[PORT_CAMERA_CLIP_VERTICES];unsigned count=port_camera_clip_quad(in,p),tw=8u<<sw,th=8u<<sh,offset=tex*32;
 if(!r->ground && (sw>3 || sh>3 || palette>1 || offset>r->resource->size || tw*th/2>r->resource->size-offset)){port_task_fault("battle projected texture out of range");failed=1;return;}
 if(count<3)return;
 double l=1e9,t=1e9,right=-1e9,bottom=-1e9;
 for(unsigned i=0;i<count;++i){p[i].p.x=r->side*128+p[i].p.x/2;if(p[i].p.x<l)l=p[i].p.x;if(p[i].p.x>right)right=p[i].p.x;if(p[i].p.y<t)t=p[i].p.y;if(p[i].p.y>bottom)bottom=p[i].p.y;}
 int x0=l<r->side*128?(int)r->side*128:(int)l,y0=t<0?0:(int)t,x1=right>(r->side+1)*128?(int)(r->side+1)*128:(int)right+1,y1=bottom>192?192:(int)bottom+1;
 for(int y=y0;y<y1;++y)for(int x=x0;x<x1;++x)for(unsigned j=1;j+1<count;++j){
  const PortCameraClipVertex *a=&p[0],*b=&p[j],*c=&p[j+1];double sx=x+0.5,sy=y+0.5;
  double d=(b->p.y-c->p.y)*(a->p.x-c->p.x)+(c->p.x-b->p.x)*(a->p.y-c->p.y);if(d==0)continue;
  double la=((b->p.y-c->p.y)*(sx-c->p.x)+(c->p.x-b->p.x)*(sy-c->p.y))/d,lb=((c->p.y-a->p.y)*(sx-c->p.x)+(a->p.x-c->p.x)*(sy-c->p.y))/d,lc=1-la-lb;
  if(la<0 || lb<0 || lc<0)continue;
  double inv=la/a->p.w+lb/b->p.w+lc/c->p.w,depth=1/inv;
  double u=1-(la*a->v/a->p.w+lb*b->v/b->p.w+lc*c->v/c->p.w)/inv,v=1-(la*a->u/a->p.w+lb*b->u/b->p.w+lc*c->u/c->p.w)/inv;
  if(u<0 || u>=1 || v<0 || v>=1)break;
  unsigned tx=u*tw,ty=v*th,index,at=y*256+x;
  if(r->ground){int ix=(int)(r->u0+(r->u1-r->u0)*u),iy=(int)(r->v0+(r->v1-r->v0)*v);tx=(unsigned)ix&127;ty=(unsigned)iy&(r->ground==1?63:127);const u8 *image=r->ground==1?sides[r->side].ground_map:r->ground==3?rail_image:sides[r->side].ground_tiles;unsigned stride=r->ground==3?64:128;if(r->ground==3){tx&=63;ty&=63;}index=(image[(ty*stride+tx)/2]>>((tx&1)*4))&15;palette=r->ground==2?1:0;}
  else {if(fx)tx=tw-1-tx;if(fy)ty=th-1-ty;index=(r->resource->bytes[offset+(ty*tw+tx)/2]>>((tx&1)*4))&15;}
  if(index && depth<battle_depth[at]){r->pixels[at]=colour(r->flash?sides[r->side].flash_palette:r->palette,palette*16+index);battle_depth[at]=depth;if(projectile_drawing)++projectile_pixels;if(r->ground==3)++rail_pixels;}break;
 }
}
static void draw_actor(unsigned s,const Resource *r,const Actor *a,int x,int y,int scale,int flash,const u8 *palette,u32 *pixels){
 (void)x;(void)y;(void)scale;
 if(!r->bytes)return;
 BattleRaster raster={.side=s,.flash=flash,.resource=r,.palette=palette,.pixels=pixels};
 port_battle_camera_begin(s,&sides[s].camera_layout,sides[s].fighter,battle_quad,&raster);
 for(unsigned draw=0;draw<a->draws && draw<2;++draw){
  const PortBattleDraw *d=&a->draw_calls[draw];u32 p=d->frame;u16 cells[193];int args[12];
  if(!p || port_battle_empty_cell(p))continue;
  unsigned count=rd16(p);if(count>64){port_task_fault("battle projected cell count");failed=1;return;}
  for(unsigned i=0;i<1+count*3;++i)cells[i]=rd16(p+i*2);
  memcpy(args,d->args,sizeof(args));
  /* Textures/palettes are already selected host buffers, not DS VRAM addresses. */
  args[8]=args[9]=0;
  port_battle_camera_cells(cells,args);
 }
}
void Battle_DrawSideGround(int);
static void ground_quad(void *context,const PortCameraVertex q[4],unsigned kind,int u0,int v0,int u1,int v1){BattleRaster *r=context;const u8 *saved=r->palette;if(kind==3)r->palette=rail_palette;r->ground=kind;r->u0=u0;r->v0=v0;r->u1=u1;r->v1=v1;battle_quad(r,q,0,0,0,0,0,0);r->palette=saved;}
static void background(unsigned s,u32 *pixels){
 Side *side=&sides[s];unsigned x,y;
 for(y=0;y<192;++y)for(x=0;x<128;++x){
  unsigned source_x=((s?127-x:x)+PortBattleCamera_State(s)->battle.bgScroll[0]+port_battle_camera_global.battle.unk_40c[s])&255,source_y=(y+port_battle_camera_bg_y(s))&255,entry_at=((source_y/8)*32+source_x/8)*2;
  unsigned e=side->sky_map[entry_at]|(side->sky_map[entry_at+1]<<8),tx=source_x&7,ty=source_y&7,tile=e&1023,index;
  if(e&1024)tx=7-tx;
  if(e&2048)ty=7-ty;
  if(tile*32+ty*4+tx/2>=sizeof(side->sky_tiles))continue;
  index=(side->sky_tiles[tile*32+ty*4+tx/2]>>((tx&1)*4))&15;
  if((e>>12)>3){failed=1;port_task_fault("battle background palette out of range");return;}
  pixels[y*256+s*128+x]=colour(side->sky_palette,(e>>12)*16+index);
 }
 BattleRaster r={.side=s,.palette=side->ground_palette,.pixels=pixels};port_battle_camera_begin(s,&side->camera_layout,side->fighter,NULL,NULL);port_battle_camera_ground_sink(ground_quad,&r);Battle_DrawSideGround(s);port_battle_camera_ground_sink(NULL,NULL);
}
static void projectile_draw(unsigned s,unsigned i,u32 *pixels){
 PortBattleEffects *e=&port_battle_effects;Actor *a=e->battle.motions[s][i].unk_00;
 projectile_drawing=1;
 if(a){actor_step(a,s);draw_actor(s,&sides[s].projectile,a,a->unk_3c,a->unk_3e,a->unk_4e,0,sides[s].effect_palette,pixels);}
 a=e->battle.cellSprites[s][i].task;
 if(a){unsigned before=projectile_pixels;actor_step(a,s);draw_actor(s,&sides[s^1].projectile,a,a->unk_3c,a->unk_3e,a->unk_4e,0,sides[s].effect_palette,pixels);incoming_pixels+=projectile_pixels-before;}
 projectile_drawing=0;
}
static void cell_event(void *context,PortBattleCell *cell,unsigned event){
 Side *side=context;unsigned s=cell->flash.side,i=cell->flash.cell;BattleSide *info=&Ov002_gBattleScene->sides[s];
 switch(event){
 case 1:cell->moving=1;cell->velX=-256;cell->velY=cell->accelX=cell->accelY=0;goto remake;
 case 2:cell->moving=0;goto remake;
 case 0:case 3:
 remake:
  if(event==3 && port_battle_fighter_managed(s)){port_battle_fighter_start(s);break;}
  if(event==3 && side->fighter){if(!side->script_fire)port_unit_audio_effect(battle_sound(s,info->usesSecondary?2:1));break;}
  if(event==3 && !side->script_fire)port_unit_audio_effect(battle_sound(s,info->usesSecondary?2:1));
  /* These initial actors already exist. Recreating them clears every draw
   * frame together and causes the entry blink. Keep the initial body scripts. */
  if(!((event==0 || event==1) && clock_frame==12+port_battle_timeline.moveStart))
  for(unsigned k=0;k<3;++k){actor_replace_body(&side->actors[i][k],side->image[k].table,event==1?side->image[k].move:event==2?side->image[k].react:event==3?side->image[k].attack:side->image[k].idle);actor_attach(&side->actors[i][k],cell);}
  if(event==3 && side->aux.table){Actor *a=&side->aux_actors[i];actor_set(a,side->aux.table,side->aux.attack);actor_attach(a,cell);a->unk_3c=cell->posX;a->unk_3e=cell->posY;a->unk_40=cell->posZ;a->unk_48=BattleCellTask_GetOffsetX(cell);a->unk_4a=cell->angle+BattleCellTask_GetOffsetY(cell);a->unk_4c=(u16)-1;a->unk_4e=a->unk_50=side->scale;cell->shadow=a;cell->hasShadow=1;}
  if(event==1 || event==2){Actor *a=&side->trails[i];actor_set(a,side->trail.table,event==1?0:1);actor_attach(a,cell);}
  break;
 case 4:
  if(!side->script_hit)port_unit_audio_effect(battle_sound(s,info->hpAfter?3:4));
  if(!(port_battle_effects.arrived[s]&(1u<<i)) && side->hit.table){Actor *a=effect_impact(NULL,s,i,side->hit.table);if(!a)break;actor_attach(a,cell);a->unk_3c=cell->posX;a->unk_3e=cell->posY;a->unk_40=cell->posZ;a->unk_4c=(u16)-1;a->unk_59=1;
   int number=-1;BattleHitList *list=&port_battle_timeline.battle.stepLists[s];for(unsigned j=0;j<list->count;++j)if(list->key[j]+12u==clock_frame && (side->fighter || list->flags[j].cell==i))number=list->flags[j].unk_6?-1:list->flags[j].unk_3;
   int BattleCellTask_GetCellOffsetX(PortBattleCell *,int);int BattleCellTask_GetCellOffsetY(PortBattleCell *,int);a->unk_48=BattleCellTask_GetCellOffsetX(cell,number);a->unk_4a=cell->angle+BattleCellTask_GetCellOffsetY(cell,number);
  }break;
 case 5:
  side->dead_mask|=1u<<i;
  if(!side->script_death){u32 sound=battle_sound(s,5);if(sound==0xffff)sound=Battle_IsSideAir((int)s)?0x2000d:Battle_IsSideSea((int)s)?0x2000e:0x2000c;port_unit_audio_effect(sound);}
  for(unsigned k=0;k<3;++k){actor_replace_body(&side->actors[i][k],side->image[k].table,side->image[k].death);actor_attach(&side->actors[i][k],cell);}
  actor_set(&side->smokes[i],side->smoke.table?side->smoke.table:side->destruction.table,side->smoke.table?0:1);actor_attach(&side->smokes[i],cell);
  side->smokes[i].unk_3c=cell->posX;side->smokes[i].unk_3e=cell->posY;side->smokes[i].unk_40=cell->posZ;side->smokes[i].unk_4e=side->smokes[i].unk_50=(side->scale*384)>>8;
  {int BattleCellTask_GetCellOffsetX(PortBattleCell *,int);int BattleCellTask_GetCellOffsetY(PortBattleCell *,int);side->smokes[i].unk_48=BattleCellTask_GetCellOffsetX(cell,-1);side->smokes[i].unk_4a=cell->angle+BattleCellTask_GetCellOffsetY(cell,-1);side->smokes[i].unk_4c=(u16)-1;}
  break;
 case 13:
  if(side->actors[i][0].unk_5b==4){actor_replace_body(&side->actors[i][0],side->image[0].table,side->image[0].idle);actor_attach(&side->actors[i][0],cell);}
  side->actors[i][0].unk_5b=0xff;break;
 default:break; /* Per-frame movement/bob/shadow callbacks already update actors. */
 }
}
static int cutscene_step(u32 *pixels) {
 unsigned s,i,k;
 if(!active)return 0;
 port_unit_audio_tick();
 port_battle_cell_frame(clock_frame);
 port_battle_camera_tick();
 for(unsigned p=0;p<256*192;++p)battle_depth[p]=1e30;
 port_battle_fighter_tick();
 if(clock_frame>=12){
  port_battle_timeline_tick(clock_frame-12);
  for(s=0;s<2;++s){BattleHitList *list=&port_battle_timeline.battle.hitLists[s];for(i=0;i<list->count;++i)if(list->key[i]==clock_frame-12 && !port_battle_fighter_managed(s)){if(sides[s].fighter)port_battle_fighter_pose(s,list->flags[i].cell);port_battle_effects_start(s,list->flags[i].cell);}}
  port_battle_effects_tick();PortBattleTimeline_UpdateHp();
 }
 for(i=0;i<256*192;++i)pixels[i]=0xff182030;
 for(s=0;s<2;++s){
  Side *side=&sides[s];unsigned figures=side->figures;
  background(s,pixels);actor_step(&side->starter,s);draw_actor(s,&side->start,&side->starter,0,0,256,0,side->palette,pixels);
  unsigned attack=clock_frame>=12?port_battle_timeline.attack[s]:0;
  unsigned hit=clock_frame>=12?port_battle_timeline.hit[s]:0;
  unsigned destroyed=clock_frame>=12?port_battle_timeline.destroy[s]:0;
  unsigned stop=12+port_battle_timeline.moveStop;
  if(clock_frame==stop && s==Ov002_gBattleScene->attackerSide)port_unit_audio_stop();
  for(i=0;i<figures;++i){
   PortBattleCell *c=&side->cells[i];
   if(!side->fighter && !port_battle_timeline.battle.unk_310[s][i].fillBefore)continue;
   if(clock_frame==12+port_battle_timeline.moveStart)port_battle_cell_push(c,side_moves(s)?1:0);
   if(clock_frame==stop && side_moves(s))port_battle_cell_push(c,2);
   if((attack&(1u<<i)) && !(side->dead_mask&(1u<<i)))port_battle_cell_push(c,3);
   if((hit&(1u<<i)) && !(side->dead_mask&(1u<<i)))port_battle_cell_push(c,4);
   if((destroyed&(1u<<i)) && !(side->dead_mask&(1u<<i)))port_battle_cell_push(c,5);
   port_battle_cell_tick(c);
  }
  if(clock_frame>=12){BattleHitList *list=&port_battle_timeline.battle.unk_2ec[s];for(unsigned n=0;n<list->count;++n)if(list->key[n]==clock_frame-12){
   /* BattleCells_RunImpactList shakes on both lethal and nonlethal entries. */
   if(side->destruction.table){void Battle_StartSideShake(u32);Battle_StartSideShake(s);}
   if(list->flags[n].unk_6)continue;
   unsigned cell=side->fighter?0:list->flags[n].cell,slot=list->flags[n].unk_3;if(slot>=5){port_task_fault("battle impact slot out of range");return -1;}Actor *a=&side->blasts[slot];PortBattleCell *c=&side->cells[cell];actor_set(a,side->destruction.table,0);actor_attach(a,c);a->unk_3c=c->posX;a->unk_3e=c->posY;a->unk_40=c->posZ;a->unk_4e=a->unk_50=(side->scale*384)>>8;
   int BattleCellTask_GetCellOffsetX(PortBattleCell *,int);int BattleCellTask_GetCellOffsetY(PortBattleCell *,int);a->unk_48=BattleCellTask_GetCellOffsetX(c,list->flags[n].unk_3);a->unk_4a=c->angle+BattleCellTask_GetCellOffsetY(c,list->flags[n].unk_3);a->unk_4c=(u16)-1;
  }}
  side->hp=port_battle_timeline.battle.hpStart[s];
  for(i=0;i<figures;++i){
   if(!side->fighter && !port_battle_timeline.battle.unk_310[s][i].fillBefore)continue;
   PortBattleCell *cell=&side->cells[i];
   for(k=0;k<3;++k){Actor *a=&side->actors[i][k];actor_step(a,s);draw_actor(s,&side->image[k],a,cell->posX,cell->posY,side->scale,(port_cutscene_flash_mask(s)&(1u<<i))!=0,side->palette,pixels);}

  }
  for(i=0;i<5;++i){
   Actor *blast=&side->blasts[i],*smoke=&side->smokes[i];
   actor_step(blast,s);actor_step(smoke,s);
   draw_actor(s,&side->destruction,blast,blast->unk_3c,blast->unk_3e,blast->unk_4e?blast->unk_4e:side->scale,0,side->effect_palette,pixels);
   draw_actor(s,side->smoke.table?&side->smoke:&side->destruction,smoke,smoke->unk_3c,smoke->unk_3e,smoke->unk_4e?smoke->unk_4e:side->scale,0,side->effect_palette,pixels);
   Actor *trail=&side->trails[i];actor_step(trail,s);draw_actor(s,&side->trail,trail,0,0,256,0,side->effect_palette,pixels);
   Actor *aux=&side->aux_actors[i];actor_step(aux,s);draw_actor(s,&side->aux,aux,aux->unk_3c,aux->unk_3e,aux->unk_4e?aux->unk_4e:side->scale,0,side->effect_palette,pixels);
  }

  for(i=0;i<side->impact_count;++i){Actor *impact=&side->impact[i];actor_step(impact,s);draw_actor(s,&side->hit,impact,impact->unk_3c,impact->unk_3e,side->scale,0,side->effect_palette,pixels);}
 }
 for(s=0;s<2;++s)for(i=0;i<5;++i)projectile_draw(s,i,pixels);
 reaction_finish_if_ready();
 if(hud_draw(pixels)){failed=1;port_task_fault("battle HUD render failed");return -1;}
 for(i=0;i<192;++i)pixels[i*256+127]=pixels[i*256+128]=0xff101018;
 reaction_step(pixels);
 if(!map_transitions && map_ready && clock_frame<12){
  unsigned x,y,half=clock_frame*128/12;
  for(y=0;y<192;++y)for(x=0;x<256;++x)if(x<128-half || x>=128+half)pixels[y*256+x]=map_snapshot[y*256+x];
 }
 ++clock_frame;
 if(map_transitions && map_ready){memcpy(last_scene,pixels,sizeof(last_scene));if(!reveal_done){port_battle_transition_apply(pixels);reveal_done=port_battle_transition_step();}}
 if(reaction_started && clock_frame>=end_frame){port_unit_audio_stop();if(map_transitions && map_ready){phase=4;port_battle_transition_fade(2);}else {active=0;phase=0;port_combat_finish_visibility();}}
 return failed?-1:1;
}
void port_cutscene_input(unsigned pressed){
 if(active && phase==2 && clock_frame>12 && (pressed&(PAD_BUTTON_A|PAD_BUTTON_B|PAD_BUTTON_START))){
  port_unit_audio_stop();if(map_transitions && map_ready){phase=4;port_battle_transition_fade(2);}else {active=0;phase=0;port_combat_finish_visibility();}
 }
}
static int draw_transition_map(u32 *pixels,int entering){
 MapUnit saved[2];unsigned slots[2]={0,0},at[2]={0,0};int overlay=entering;
 for(unsigned i=0;i<2;++i)if((uintptr_t)world_units[i]<(uintptr_t)MAP_STATE->units || (uintptr_t)world_units[i]>=(uintptr_t)(MAP_STATE->units+MAP_UNIT_COUNT))overlay=0;
 if(overlay)for(unsigned i=0;i<2;++i){saved[i]=*world_units[i];at[i]=MAP_STATE->mapTiles->rowStart[pre_units[i].y]+pre_units[i].x;slots[i]=MAP_STATE->mapTiles->unk_508[at[i]];*world_units[i]=pre_units[i];MAP_STATE->mapTiles->unk_508[at[i]]=(unsigned)(world_units[i]-MAP_STATE->units);}
 int result=port_map_camera_draw_current(pixels);
 if(overlay)for(unsigned i=0;i<2;++i){*world_units[i]=saved[i];MAP_STATE->mapTiles->unk_508[at[i]]=slots[i];}
 return result;
}
/* Original field-camera curves surround the battle's own frame clock. */
int port_cutscene_draw(u32 *pixels){
 if(!active)return 0;
 if(phase==1 || phase==3){
  unsigned entering=phase==1;int done=port_camera_battle_step();
  if(draw_transition_map(pixels,entering)){port_camera_battle_cancel();active=0;phase=0;port_combat_finish_visibility();port_task_fault("battle map transition render failed");return -1;}
  port_battle_transition_apply(pixels);port_battle_transition_step();++transition_frame;
  if(done){if(entering){phase=2;transition_frame=0;port_battle_transition_fade(1);port_unit_audio_battle_move(&pre_units[0]);}else {active=0;phase=0;port_combat_finish_visibility();}}
  return 1;
 }
 if(phase==4){
  memcpy(pixels,last_scene,sizeof(last_scene));port_battle_transition_apply(pixels);
  if(port_battle_transition_step()){phase=3;transition_frame=0;port_camera_battle_exit();port_battle_transition_fade(3);}
  return 1;
 }
 return cutscene_step(pixels);
}

unsigned port_cutscene_effects_active(void){
 unsigned s,i,count=0;
 for(s=0;s<2;++s)for(i=0;i<5;++i){
  count+=sides[s].blasts[i].draw_frame!=0 && !port_battle_empty_cell(sides[s].blasts[i].draw_frame);
  count+=sides[s].smokes[i].draw_frame!=0 && !port_battle_empty_cell(sides[s].smokes[i].draw_frame);
 }
 return count;
}

unsigned port_cutscene_flash_mask(unsigned side){
 unsigned mask=0;if(side>1 || !active)return 0;
 for(unsigned cell=0;cell<sides[side].figures;++cell)if(!(sides[side].dead_mask&(1u<<cell)) && sides[side].cells[cell].flash.palette==(side?6:4))mask|=1u<<cell;
 return mask;
}
unsigned port_cutscene_reply_ticks(void){
 unsigned first=Ov002_gBattleScene->attackerSide;return sides[first^1].attack_at-sides[first].attack_at;
}

unsigned port_cutscene_projectile_pixels(void){return projectile_pixels;}

unsigned port_cutscene_incoming_pixels(void){return incoming_pixels;}

unsigned port_cutscene_script_cues(unsigned side,unsigned event){return side<2 && event<6?actor_cue_count[side][event]:0;}
unsigned port_cutscene_script_shakes(unsigned side){return side<2?actor_shake_requested[side]:0;}

unsigned port_cutscene_destroyed(unsigned s){return s<2?sides[s].dead_mask:0;}

unsigned port_cutscene_rail_pixels(void){return rail_pixels;}
