#include "combat_arena.h"
#include "video.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do {if(!(x)){fprintf(stderr,"FAIL %d: %s\n",__LINE__,#x);return 1;}}while(0)
static int hud(void){
 const unsigned limits[]={700,1000,1200,1500},counts[]={4,5,6,8};
 for(unsigned l=0;l<4;++l){unsigned limit=limits[l],cells=counts[l];CHECK(cm_arena_gauge_cells(limit)==cells);
  for(unsigned charge=0;charge<=limit;++charge)for(unsigned i=0;i<cells;++i){int n=(int)((cells*4-1)*charge/limit)-(int)i*4;unsigned expected=n<0?0:n>3?3:n;CHECK(cm_arena_gauge_fill(limit,charge,i)==expected);}}
 CHECK(!cm_arena_gauge_cells(0)&&!cm_arena_gauge_fill(0,0,0)&&!cm_arena_gauge_fill(700,700,4));
 CHECK(cm_arena_gauge_bob(0,0)==1&&cm_arena_gauge_bob(3,0)==2&&cm_arena_gauge_bob(7,0)==0&&cm_arena_gauge_bob(0,1)==0&&cm_arena_gauge_bob(34,0)==2);
 CmArena a={0};a.roster_count=13;CHECK(cm_arena_select(&a,PORT_CM_RIGHT)&&a.selected==10);CHECK(cm_arena_select(&a,PORT_CM_LEFT)&&a.selected==0);
 CHECK(cm_arena_select(&a,PORT_CM_UP)&&a.selected==12);CHECK(cm_arena_select(&a,PORT_CM_DOWN)&&a.selected==0);
 a.selected=3;CHECK(cm_arena_select(&a,PORT_CM_RIGHT)&&a.selected==12);a.used[2]=1;a.used[1]=1;CHECK(cm_arena_select(&a,PORT_CM_LEFT)&&a.selected==0);
 a.used[0]=1;a.selected=12;CHECK(cm_arena_select(&a,PORT_CM_LEFT)&&a.selected==3);
 a.roster_count=2;a.selected=1;CHECK(!cm_arena_select(&a,PORT_CM_RIGHT)&&a.selected==1);a.phase=CM_ARENA_PLAY;CHECK(!cm_arena_select(&a,PORT_CM_UP));
 puts("PASS: retail gauge cell count and all charge levels, bounce, two-column cursor search/wrap, used slots");return 0;
}
static int model(void){
 PortCombatMap m={.width=8,.height=6};uint8_t t[1024]={0};t[1]=1;t[2]=40;t[3]=72;t[4]=3;t[0x1c7]=38;t[0x1cc]=70;t[5]=6;for(unsigned i=0;i<48;++i)m.cells[i]=1;m.cells[9]=2;m.cells[14]=3;m.cells[10]=4;m.cells[17]=5;
 CmArenaRules r={.initial=1,.count=1,.minutes=1};r.spawns[0]=(CmArenaSpawn){1,6,4,4,0,0};
 for(unsigned k=1;k<=5;++k){r.speed[k][1]=8;r.speed[k][8]=8;r.speed[k][6]=8;r.stats[k][0]=4;r.stats[k][2]=2;r.stats[k][3]=12;r.stats[k][4]=4;r.stats[k][5]=3;r.stats[k][6]=100;r.stats[k][8]=50;}
 PortCombatSetup s;port_cm_reset(&s);CHECK(port_cm_buy(&s,2)&&port_cm_buy(&s,0));CmArena a;CHECK(cm_arena_init(&a,&m,t,&r,&s));CHECK(a.spawn_next==1&&a.units[1].hp==100&&a.phase==CM_ARENA_PLACE);CHECK(cm_arena_place(&a)&&a.units[0].kind==4);int x=a.units[0].x;for(unsigned i=0;i<60;++i)cm_arena_step(&a,CM_ARENA_RIGHT);CHECK(a.units[0].x>=x&&a.units[0].x+48<2*128);CHECK(a.frames==60);
 /* Avoid relying on AI scheduling: manually set a clear test lane. */
 a.units[0].x=64;a.units[0].y=4*128+64;a.units[0].facing=4;a.units[1].x=2*128+64;a.units[1].y=a.units[0].y;a.units[1].awake=0;a.units[1].wake=0;
 cm_arena_step(&a,CM_ARENA_FIRE_PRESS);int shots=0;for(unsigned i=0;i<CM_ARENA_SHOTS;++i)shots+=a.shots[i].life>0;CHECK(shots);
 for(unsigned i=0;i<6;++i)cm_arena_step(&a,0);CHECK(a.units[1].hp<100);
 /* Claim neutral city, repair on owned city, select the next reserve. */
 a.units[0].x=128+64;a.units[0].y=2*128+64;a.units[0].claim_lock=0;a.units[1].hp=100;a.units[1].x=6*128+64;a.units[1].y=4*128+64;a.units[1].awake=0;a.units[1].wake=0;memset(a.shots,0,sizeof(a.shots));
 for(unsigned i=0;i<35;++i)cm_arena_step(&a,0);CHECK(a.map.cells[17]==0x1c7);
 a.units[0].hp=60;for(unsigned i=0;i<42;++i)cm_arena_step(&a,0);CHECK(a.units[0].hp>=62);
 a.units[0].hp=0;cm_arena_step(&a,0);CHECK(a.phase==CM_ARENA_PLACE&&a.selected==1);CHECK(cm_arena_place(&a)&&a.units[0].kind==1&&a.used[1]);a.units[0].hp=0;cm_arena_step(&a,0);CHECK(a.phase==CM_ARENA_LOSE);
 CHECK(cm_arena_init(&a,&m,t,&r,&s)&&cm_arena_place(&a));a.units[0].x=6*128+64;a.units[0].y=128+64;a.units[0].claim_lock=0;for(unsigned i=0;i<35;++i)cm_arena_step(&a,0);CHECK(a.phase==CM_ARENA_WIN&&a.map.cells[14]==0x1c7);
 CHECK(cm_arena_init(&a,&m,t,&r,&s)&&cm_arena_place(&a));a.frames=3599;cm_arena_step(&a,0);CHECK(a.phase==CM_ARENA_LOSE);
 /* Reinforcements must respect preset limit and keep the killed cell
  * marked dead after its unit slot is reused. */
 r.count=2;r.initial=1;r.spawns[1]=(CmArenaSpawn){3,5,3,4,0,0};
 CHECK(cm_arena_init(&a,&m,t,&r,&s)&&cm_arena_place(&a));
 CHECK(a.spawn_next==1&&a.enemy_status[0]==1&&a.enemy_status[1]==0);
 a.units[0].x=64;a.units[0].y=4*128+64;a.units[0].facing=4;
 a.units[1].x=128+64;a.units[1].y=a.units[0].y;a.units[1].hp=1;a.units[1].wake=0;a.drop_count=3;a.rng=1;
 cm_arena_step(&a,CM_ARENA_FIRE_PRESS);for(unsigned i=0;i<6;++i)cm_arena_step(&a,0);
 CHECK(a.enemy_dead==1&&a.spawn_next==2&&a.enemy_status[0]==2&&a.enemy_status[1]==1&&a.units[1].spawn_index==1);
 CHECK((a.drop_count==0&&a.items[0].timer>0)||(a.drop_count==4&&!a.items[0].timer));
 /* Preferred horizontal route, vertical fallback, both blocked. */
 CmArena path={0};path.map.width=8;path.map.height=6;path.terrain[1]=1;path.terrain[2]=7;for(unsigned i=0;i<48;++i)path.map.cells[i]=1;
 CmArenaUnit from={.x=192,.y=192,.kind=4},to={.x=704,.y=448,.kind=1};
 CHECK(cm_arena_path_direction(&path,&from,&to)==4);
 path.map.cells[1*8+2]=2;CHECK(cm_arena_path_direction(&path,&from,&to)==2);
 path.map.cells[2*8+1]=2;CHECK(cm_arena_path_direction(&path,&from,&to)==0);
 to.y=from.y;CHECK(cm_arena_path_direction(&path,&from,&to)==4);
 /* Separate timed row powers, charge clamp, no accrual while active. */
 r.enemy_co=3;r.count=1;r.initial=1;for(unsigned k=1;k<=7;++k){r.power_limit[k]=700;r.power_duration[k]=k==7?0:10;}
 for(unsigned k=1;k<=6;++k){s.co_slot=k-1;CHECK(cm_arena_init(&a,&m,t,&r,&s)&&cm_arena_place(&a));CHECK(!cm_arena_activate_power(&a,1));cm_arena_add_charge(&a,1,699);CHECK(!cm_arena_power_ready(&a,1));cm_arena_add_charge(&a,1,999);CHECK(a.power[0].charge==700&&cm_arena_power_ready(&a,1));a.units[0].hp=50;CHECK(cm_arena_activate_power(&a,1)&&a.power[0].timer==10);CHECK(!cm_arena_activate_power(&a,1));CHECK(a.units[0].hp==(k==1?100:50));cm_arena_add_charge(&a,1,100);CHECK(a.power[0].charge==700);for(unsigned j=0;j<10;++j)cm_arena_step(&a,0);CHECK(!a.power[0].timer&&!a.power[0].charge);}
 s.co_slot=5;CHECK(cm_arena_init(&a,&m,t,&r,&s)&&cm_arena_place(&a));a.units[0].x=64;a.units[0].y=4*128+64;cm_arena_add_charge(&a,1,700);cm_arena_step(&a,CM_ARENA_POWER|CM_ARENA_RIGHT);CHECK(a.units[0].x==76);
 s.co_slot=0;CHECK(cm_arena_init(&a,&m,t,&r,&s)&&cm_arena_place(&a));a.units[0].x=64;a.units[0].y=4*128+64;a.units[0].hp=25;cm_arena_add_charge(&a,1,700);cm_arena_step(&a,CM_ARENA_POWER);CHECK(a.units[0].hp==100);a.shots[0]=(CmArenaShot){.x=64,.y=4*128+64,.vx=1,.life=2,.kind=4,.team=2};cm_arena_step(&a,0);CHECK(a.units[0].hp==100&&!a.shots[0].life);
 cm_arena_add_charge(&a,2,700);cm_arena_step(&a,0);CHECK(a.power[1].timer==10);
 s.co_slot=6;CHECK(cm_arena_init(&a,&m,t,&r,&s)&&cm_arena_place(&a));cm_arena_add_charge(&a,1,700);CHECK(cm_arena_activate_power(&a,1)&&!a.power[0].charge&&a.power[0].scatter_count==32);CHECK(!cm_arena_activate_power(&a,1));
 /* Damage/charge checks use a stationary target with the shot already in contact. */
 r.stats[1][17]=15;r.stats[1][18]=20;
 for(unsigned co=1;co<=6;++co){s.co_slot=co-1;CHECK(cm_arena_init(&a,&m,t,&r,&s)&&cm_arena_place(&a));a.units[1].awake=0;a.units[1].wake=0;cm_arena_add_charge(&a,1,700);CHECK(cm_arena_activate_power(&a,1));a.shots[0]=(CmArenaShot){.x=a.units[1].x,.y=a.units[1].y,.vx=1,.life=2,.kind=4,.team=1};cm_arena_step(&a,0);unsigned damage=100-a.units[1].hp;CHECK(damage>0&&a.power[1].charge==10);if(co==2)CHECK(damage>=66&&damage<=85);if(co==4)CHECK(damage<=100);}
 s.co_slot=4;CHECK(cm_arena_init(&a,&m,t,&r,&s)&&cm_arena_place(&a));a.units[0].x=64;a.units[0].y=4*128+64;r.stats[4][11]=50;a.rules.stats[4][11]=50;cm_arena_add_charge(&a,1,700);CHECK(cm_arena_activate_power(&a,1));a.shots[0]=(CmArenaShot){.x=64,.y=4*128+64,.vx=1,.life=2,.kind=4,.team=2};cm_arena_step(&a,0);CHECK(a.units[0].hp>=60&&a.units[0].hp<=73);
 s.co_slot=2;CHECK(cm_arena_init(&a,&m,t,&r,&s)&&cm_arena_place(&a));a.units[0].x=192;a.units[0].y=2*128+64;a.units[0].last_tile=17;a.units[0].claim=29;cm_arena_add_charge(&a,1,700);CHECK(cm_arena_activate_power(&a,1));cm_arena_step(&a,0);CHECK(a.units[0].claim==31);cm_arena_step(&a,0);cm_arena_step(&a,0);CHECK(a.map.cells[17]==0x1c7);
 /* Retail pickups: only the solo player may collect; timers are 16-bit. */
 s.co_slot=0;CHECK(cm_arena_init(&a,&m,t,&r,&s)&&cm_arena_place(&a));a.units[0].x=64;a.units[0].y=4*128+64;a.units[0].hp=60;a.units[1].awake=0;a.units[1].wake=0;
 a.items[0]=(CmArenaItem){64,4*128+64,600,1};cm_arena_step(&a,0);CHECK(a.units[0].hp==80&&!a.items[0].timer&&a.pickup_count==1);
 a.items[0]=(CmArenaItem){64,4*128+64,600,2};cm_arena_step(&a,0);CHECK(a.units[0].safe==360);cm_arena_step(&a,0);CHECK(a.units[0].safe==359);
 a.items[0]=(CmArenaItem){64,4*128+64,600,3};cm_arena_step(&a,0);CHECK(a.power[0].charge==100);
 a.units[1].x=2*128+64;a.units[1].y=a.units[0].y;a.units[1].hp=20;a.items[0]=(CmArenaItem){64,4*128+64,600,4};cm_arena_step(&a,0);CHECK(a.units[1].hp==1&&a.units[1].safe==15);
 a.items[0]=(CmArenaItem){64,4*128+64,600,5};cm_arena_step(&a,0);CHECK(a.power[1].slow==419);
 a.units[1].awake=1;a.units[1].facing=4;a.units[1].ai_timer=1;a.units[1].claim=0;int ex=a.units[1].x;cm_arena_step(&a,0);CHECK(a.units[1].x==ex+4);
 a.items[0]=(CmArenaItem){a.units[1].x,a.units[1].y,2,1};cm_arena_step(&a,0);CHECK(a.items[0].timer==1);cm_arena_step(&a,0);CHECK(!a.items[0].timer);
 for(unsigned i=0;i<4;++i)a.items[i].timer=600;CHECK(!cm_arena_spawn_item(&a,0,0));memset(a.items,0,sizeof(a.items));int spawned=0;for(unsigned i=0;i<100&&!spawned;++i)spawned=cm_arena_spawn_item(&a,64,64);CHECK(spawned&&a.items[0].timer==600&&a.items[0].kind>=1&&a.items[0].kind<=5);
 s.co_slot=6;CHECK(cm_arena_init(&a,&m,t,&r,&s)&&cm_arena_place(&a));a.units[1].awake=0;a.units[1].wake=0;cm_arena_add_charge(&a,1,700);CHECK(cm_arena_activate_power(&a,1));for(unsigned i=0;i<5;++i)cm_arena_step(&a,0);CHECK(a.power[0].scatter_count==31&&a.strikes[0].timer==16);for(unsigned i=0;i<170;++i)cm_arena_step(&a,0);CHECK(!a.power[0].scatter_count&&a.units[1].hp>0);for(unsigned i=0;i<CM_ARENA_STRIKES;++i)CHECK(!a.strikes[i].timer);
 a.units[1].hp=20;a.units[1].safe=0;a.strikes[0]=(CmArenaStrike){a.units[1].x,a.units[1].y,1,1};cm_arena_step(&a,0);CHECK(a.units[1].hp==1&&a.units[1].safe==15);
 puts("PASS: five pickup effects, expiry, solo pickup ownership, slot limit, slowdown and Hawke scatter lifecycle");
 puts("PASS: six row power lifecycles, Andy heal/immunity, Adder speed, enemy activation and Hawke activation");
 puts("PASS: arena placement, collision, movement, projectile damage, capture, healing, reserve, defeat, HQ victory and timeout");return 0;
}
static int local(const char *data,const char *files){
 uint8_t pack[CM_ARENA_PACK_SIZE],terrain[1024],compressed[4096],raw[2+2*PORT_CM_MAP_CAPACITY];char path[1024];size_t n,used;snprintf(path,sizeof(path),"%s/combat_arena.bin",data);FILE *f=fopen(path,"rb");CHECK(f);CHECK(fread(pack,1,sizeof(pack),f)==sizeof(pack)&&fgetc(f)==EOF);fclose(f);CmArenaRules r;CHECK(!cm_arena_rules_decode(&r,pack,sizeof(pack)-1,0));CHECK(!cm_arena_rules_decode(&r,pack,sizeof(pack),6));
 snprintf(path,sizeof(path),"%s/combat/res_combat_pnl",files);f=fopen(path,"rb");CHECK(f);n=fread(compressed,1,sizeof(compressed),f);fclose(f);CHECK(!port_lz77(compressed,n,terrain,sizeof(terrain),&n,&used)&&n==1024);
 for(unsigned i=0;i<6;++i){CHECK(cm_arena_rules_decode(&r,pack,sizeof(pack),i));CHECK(r.power_limit[1]==700&&r.power_duration[1]==180&&r.power_limit[6]==1200&&r.power_duration[6]==360&&r.power_limit[7]==1500&&!r.power_duration[7]);snprintf(path,sizeof(path),"%s/combat/%03x",files,i);f=fopen(path,"rb");CHECK(f);n=fread(compressed,1,sizeof(compressed),f);fclose(f);CHECK(!port_lz77(compressed,n,raw,sizeof(raw),&n,&used));PortCombatMap m;CHECK(port_cm_map_decode(&m,raw,n));for(unsigned j=0;j<r.count;++j)CHECK(r.spawns[j].x<m.width&&r.spawns[j].y<m.height);if(i==0){PortCombatSetup s;port_cm_reset(&s);CHECK(port_cm_buy(&s,0));CmArena a;CHECK(r.count==8&&r.minutes==0&&r.speed[1][1]==5);CHECK(cm_arena_init(&a,&m,terrain,&r,&s)&&a.spawn_next==8&&a.hqx==1&&a.hqy==1);CHECK(cm_arena_place(&a)&&a.units[0].x==192&&a.units[0].y==192);for(unsigned n=0;n<600;++n)cm_arena_step(&a,CM_ARENA_RIGHT|CM_ARENA_FIRE);CHECK(a.frames>0);}printf("PASS: local Combat preset %u (%u spawns, %u minutes)\n",i,r.count,r.minutes);}
 return 0;
}
int main(int argc,char **argv){if(hud()||model())return 1;return argc==3?local(argv[1],argv[2]):0;}
