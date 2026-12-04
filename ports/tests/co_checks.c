#include "task_runtime.h"
#include "event_state.h"
#include "battle_state.h"
#include "battle_actions.h"
#include "co_state.h"
#include "power_state.h"
#include "unit_audio.h"
#include "native_audio.h"
#include "battle_menu.h"
#include "host_input.h"
#include "game/keypad.h"
#include "native_memory.h"
#include "game/co_data.h"
#include "game/unit_stats.h"
#include "game/terrain.h"
#include "game/play_records.h"
#include "game/menu_button.h"
#include "game/skills.h"
#include "game/rng.h"
#include "turn_state.h"
#include "production.h"
#include "top_screen.h"
#include <string.h>
#include <stdio.h>
static PortTaskRuntime runtime;
static void prepare(void){port_battle_prepare(1);}
int Player_GetCoFirepower(int,int,int,int);
int Player_GetCoDefense(int,int,int,int);
int Player_GetGoodLuck(int);
int Player_GetBadLuck(int);
int Unit_GetValuePerHp(int,int);
int GetCoMoveBonus(int,int,int,int);
int GetUnitMaxRange(int,int);
void Combat_SimulateBattle(s16,s16,s16 *);
void Rng_SetState(u32);
MapUnit *Unit_Create(int,int,int);
#define CHECK(x) do{if(!(x)){fprintf(stderr,"CO check line %d: %s\n",__LINE__,runtime.failed_callback?runtime.failed_callback:"assertion");return 1;}}while(0)
static void dump_transition(const char *path,const u32 *bottom,const u32 *top){
 FILE *f=fopen(path,"wb");if(!f)return;fprintf(f,"P6\n256 %u\n255\n",top?384u:192u);
 for(unsigned screen=0;screen<(top?2u:1u);++screen){const u32 *p=top?(screen?bottom:top):bottom;for(unsigned i=0;i<256*192;++i){unsigned char rgb[]={p[i]>>16,p[i]>>8,p[i]};fwrite(rgb,1,3,f);}}fclose(f);
}
int main(void){
 CHECK(port_power_tag_pixel(0xff204060,0,0,0xff804020,8,8)==0xff504040);
 CHECK(port_power_tag_pixel(0xff204060,0xff00ff00,0,0xff804020,8,8)==0xff804020);
 CHECK(port_power_tag_pixel(0xff204060,0,0xffff0000,0xff804020,8,8)==0xff804020);
 CHECK(port_power_tag_pixel(0xff204060,0xff00ff00,0xffff0000,0,8,8)==0xffff0000);
 CHECK(port_power_tag_pixel(0xff204060,0xff804020,0,0,8,8)==0xff504040);
 unsigned co,type;MapUnit *a,*b;int normal,max,kanbei; s16 position[]={2,2};
 port_task_init(&runtime);port_event_prepare();CHECK(!port_task_start(&runtime,prepare));port_battle_no_co_init();
 /* The HUD follows the visible cursor and retains its side below row five. */
 {
  static u32 hud[256*192];
  CHECK(port_co_select(1,CO_ANDY));
  MAP_STATE->cursorX=9;
  MAP_STATE->cursorY=0;
  MAP_STATE->unk_1c4->scrollX=64;
  for(unsigned frame=0;frame<32;++frame)port_power_draw_hud(hud);
  CHECK(MAP_STATE->sidePanelX==192 && MAP_STATE->sidePanelRight);
  memset(hud,0,sizeof(hud));
  port_power_draw_hud(hud);
  unsigned visible=0;
  for(unsigned y=0;y<40;++y)for(unsigned x=0;x<256;++x){
   if(x<128)CHECK(!hud[y*256+x]);
   else visible+=hud[y*256+x]!=0;
  }
  CHECK(visible>0);
  MAP_STATE->cursorX=14;
  MAP_STATE->cursorY=5;
  port_power_draw_hud(hud);
  CHECK(MAP_STATE->sidePanelX==192);
  MAP_STATE->cursorY=0;
  for(unsigned frame=0;frame<32;++frame)port_power_draw_hud(hud);
  CHECK(MAP_STATE->sidePanelX==0 && !MAP_STATE->sidePanelRight);
  MAP_STATE->unk_1c4->scrollX=0;
 }
 for(co=1;co<CO_COUNT;++co){
  CHECK(port_co_select(1,co));CHECK(MAP_STATE->players[1].armyStyle==gCoTable[co].armyStyle+1);
  CHECK(Player_GetGoodLuck(1)>=0 && Player_GetBadLuck(1)>=0);
  for(type=1;type<UNIT_TYPE_COUNT;++type){
   CHECK(Player_GetCoFirepower(1,0,0,type)>-100);
   CHECK(Player_GetCoDefense(1,0,0,type)>-100);
   CHECK(Unit_GetValuePerHp(1,type)>=0);
   CHECK(GetCoMoveBonus(1,0,0,type)>-10);
   CHECK(GetUnitMaxRange(1,type)>=0);
  }
  CHECK(!runtime.failed);
 }
 CHECK(port_co_select(1,CO_NELL));CHECK(Player_GetGoodLuck(1)==20);
 CHECK(port_co_select(1,CO_MAX));CHECK(Player_GetCoFirepower(1,0,0,UNIT_TANK)==20);
 CHECK(port_co_select(1,CO_ANDY));CHECK(Unit_GetValuePerHp(1,UNIT_TANK)*10==7000);
 CHECK(port_co_select(1,CO_COLIN));CHECK(Unit_GetValuePerHp(1,UNIT_TANK)*10==5600);
 CHECK(port_co_select(1,CO_ANDY));CHECK(port_co_select(2,CO_ANDY));
 MAP_STATE->currentPlayer=1;a=Unit_Create(2,2,UNIT_TANK);MAP_STATE->currentPlayer=2;b=Unit_Create(3,2,UNIT_TANK);
 CHECK(a && b);MAP_STATE->currentPlayer=1;MAP_STATE->actingUnit=a;
 Rng_SetState(12345);Combat_SimulateBattle((s16)(a-MAP_STATE->units),(s16)(b-MAP_STATE->units),position);normal=MAP_STATE->combatants[1].hp;
 CHECK(port_co_select(1,CO_MAX));Rng_SetState(12345);Combat_SimulateBattle((s16)(a-MAP_STATE->units),(s16)(b-MAP_STATE->units),position);max=MAP_STATE->combatants[1].hp;
 CHECK(max<normal);
 CHECK(port_co_select(1,CO_ANDY));CHECK(port_co_select(2,CO_KANBEI));Rng_SetState(12345);Combat_SimulateBattle((s16)(a-MAP_STATE->units),(s16)(b-MAP_STATE->units),position);kanbei=MAP_STATE->combatants[1].hp;
 CHECK(kanbei>normal);CHECK(!runtime.failed);
 CHECK(port_co_select(1,CO_NONE));CHECK(port_co_select(2,CO_NONE));CHECK(!MAP_STATE->coEffectsOn);
 {
  u32 *GetCoPowerSkills(int,int);unsigned front,back,i;
  for(front=1;front<CO_COUNT;++front)for(back=1;back<CO_COUNT;++back)if(front!=back){
   CHECK(port_co_set_pair(1,front,back));
   for(i=0;i<SKILL_SET_WORDS;++i){CHECK(MAP_STATE->players[1].skills[0][i]==GetCoPowerSkills(front,0)[i]);CHECK(MAP_STATE->players[1].skills[1][i]==GetCoPowerSkills(back,0)[i]);}
   CHECK(!runtime.failed);
  }
 }
 {
  Player saved;unsigned swaps,style,colour,seed;MapUnit before;PlayerCo front,back;
  CHECK(port_co_set_pair(1,CO_MAX,CO_COLIN));CHECK(port_co_select(2,CO_ANDY));
  saved=MAP_STATE->players[1];CHECK(!port_co_set_pair(1,CO_MAX,CO_MAX));CHECK(!memcmp(&saved,&MAP_STATE->players[1],sizeof(saved)));
  CHECK(!port_co_set_pair(1,CO_NONE,CO_ANDY));CHECK(!port_co_set_pair(1,CO_MAX,CO_COUNT));
  port_turn_start_battle();CHECK(MAP_STATE->currentPlayer==1);CHECK(port_co_can_swap());
  CHECK(port_battle_select(a->x,a->y));CHECK(!port_co_can_swap() && !port_co_swap());port_battle_cancel();CHECK(port_co_can_swap());
  CHECK(Unit_GetValuePerHp(1,UNIT_TANK)*10==7000);
  CHECK(Player_GetCoFirepower(1,0,0,UNIT_TANK)==20);
  MAP_STATE->players[1].front.charge=123;MAP_STATE->players[1].front.powerUses=2;
  MAP_STATE->players[1].back.charge=456;MAP_STATE->players[1].back.powerUses=3;
  front=MAP_STATE->players[1].front;back=MAP_STATE->players[1].back;
  style=MAP_STATE->players[1].armyStyle;colour=MAP_STATE->players[1].armyColour;swaps=gPlayRecords.coSwaps;seed=gRngState;
  a->flags|=MAP_UNIT_WAITED;a->fuel=42;a->hp=73;before=*a;
  port_input_init();port_battle_input(PAD_BUTTON_START);MenuButton_Select(4);port_battle_input(0);port_battle_input(PAD_BUTTON_A);
  CHECK(port_menu_active() && gMenuCursor->selectedId==0 && gMenuButtons[1].active);
  port_battle_input(0);port_battle_input(PAD_BUTTON_B);CHECK(port_menu_active() && MAP_STATE->currentPlayer==1);
  MenuButton_Select(4);port_battle_input(0);port_battle_input(PAD_BUTTON_A);MenuButton_Select(1);port_battle_input(0);port_battle_input(PAD_BUTTON_A);
  CHECK(!port_menu_active() && MAP_STATE->currentPlayer==2 && MAP_STATE->day==1);
  CHECK(!memcmp(&MAP_STATE->players[1].front,&back,sizeof(back)) && !memcmp(&MAP_STATE->players[1].back,&front,sizeof(front)));
  CHECK(MAP_STATE->players[1].armyStyle==style && MAP_STATE->players[1].armyColour==colour);
  CHECK(!memcmp(a,&before,sizeof(before)) && gRngState==seed && gPlayRecords.coSwaps==swaps+1);
  CHECK(Unit_GetValuePerHp(1,UNIT_TANK)*10==5600);CHECK(Player_GetCoFirepower(1,0,0,UNIT_TANK)==-10);
  CHECK(port_turn_end() && MAP_STATE->currentPlayer==1 && MAP_STATE->day==2);CHECK(!(a->flags&MAP_UNIT_WAITED));
  CHECK(port_co_swap() && MAP_STATE->currentPlayer==2);CHECK(MAP_STATE->players[1].front.id==CO_MAX);
  CHECK(port_turn_end());CHECK(port_co_select(1,CO_NONE));CHECK(!port_co_can_swap() && !port_co_swap());
 }
 {
  int CoPowerCost(int,int),SuperPowerCost(int,int),PowerStarCharge(int,int);unsigned seed=gRngState;PlayerCo before;
  port_menu_close();port_battle_cancel();CHECK(port_co_set_pair(1,CO_ANDY,CO_MAX));MAP_STATE->currentPlayer=1;MAP_STATE->currentUnitBase=0;
  a->type=UNIT_TANK;a->hp=30;a->fuel=50;a->ammo=5;a->flags=0;
  CHECK(!port_power_can_activate(1));before=MAP_STATE->players[1].front;CHECK(!port_power_activate(1));CHECK(!memcmp(&before,&MAP_STATE->players[1].front,sizeof(before)));
  {Combatant ca={.hp=10},cb={.hp=10};unsigned expected;
   b->hp=50;b->type=UNIT_TANK;expected=2*Ov000_gUnitStats[a->type].chargePerHp+(4*Ov000_gUnitStats[b->type].chargePerHp)/2;
   port_power_charge_battle(a,b,&ca,&cb);CHECK(MAP_STATE->players[1].front.charge==expected && MAP_STATE->players[1].back.charge==expected/2);
  }
  MAP_STATE->players[1].front.charge=CoPowerCost(1,0);CHECK(port_power_can_activate(1));CHECK(port_power_activate(1));CHECK(a->hp==50 && MAP_STATE->players[1].front.powerState==1);CHECK(MAP_STATE->players[1].firepowerBonus==10 && MAP_STATE->players[1].defenseBonus==10);CHECK(!port_power_activate(1));CHECK(PowerStarCharge(1,0)==60);
  CHECK(port_turn_end() && MAP_STATE->currentPlayer==2);CHECK(MAP_STATE->players[1].front.powerState==1);CHECK(port_turn_end() && MAP_STATE->currentPlayer==1);CHECK(!MAP_STATE->players[1].front.powerState && !MAP_STATE->players[1].firepowerBonus);
  CHECK(port_co_select(1,CO_OLAF));MAP_STATE->players[1].front.charge=SuperPowerCost(1,0);b->hp=15;b->fuel=50;CHECK(port_power_activate(2));CHECK(b->hp==1 && b->fuel==50 && MAP_STATE->unk_1c4->weather==WEATHER_SNOW);
  for(unsigned t=0;t<4;++t){CHECK(port_turn_end());}CHECK(MAP_STATE->unk_1c4->weather==WEATHER_CLEAR);
  CHECK(port_co_select(1,CO_JESS));a->fuel=1;a->ammo=0;MAP_STATE->players[1].front.charge=CoPowerCost(1,0);CHECK(port_power_activate(1));CHECK(a->fuel==Ov000_gUnitStats[a->type].fuel && a->ammo==Ov000_gUnitStats[a->type].ammo);
  CHECK(port_co_select(1,CO_RACHEL));CHECK(port_power_supported(CO_RACHEL,2));MAP_STATE->players[1].front.charge=SuperPowerCost(1,0);CHECK(port_power_activate(2));
  CHECK(gRngState==seed && !runtime.failed);
  {static u32 pixels[256*192];FILE *f;unsigned i;
   CHECK(port_co_set_pair(1,CO_JAKE,CO_RACHEL));MAP_STATE->players[1].front.charge=100;MAP_STATE->players[1].back.charge=200;
   for(i=0;i<256*192;++i)pixels[i]=0xffcfe9d0;
   for(unsigned p=1;p<=2;++p)port_power_draw_banner(pixels,p,0,(p-1)*50);
   f=fopen("build/native/power-banners.ppm","wb");CHECK(f);fprintf(f,"P6\n256 192\n255\n");for(i=0;i<256*192;++i){unsigned char rgb[]={pixels[i]>>16,pixels[i]>>8,pixels[i]};fwrite(rgb,1,3,f);}fclose(f);CHECK(!runtime.failed);
  }
  for(unsigned c=1;c<CO_COUNT;++c)for(unsigned power=1;power<=2;++power)if(port_power_supported(c,power)){
   CHECK(port_co_select(1,c));MAP_STATE->players[1].front.charge=SuperPowerCost(1,0);if(!port_power_activate(power)){fprintf(stderr,"Failed CO %u power %u\n",c,power);return 1;}CHECK(!runtime.failed);port_power_start_turn();
  }

 }
 {
  int SuperPowerCost(int,int);void Map_RebuildUnitTiles(void);unsigned at,seed,day,funds,record;MapUnit *own,*enemy,*plain;static u32 image[256*192];
  CHECK(!port_battle_prepare(1));port_battle_no_co_init();port_turn_start_battle();memset(MAP_STATE->units,0,MAP_UNIT_COUNT*sizeof(MapUnit));
  MAP_STATE->players[1].controller=MAP_STATE->players[2].controller=PLAYER_CONTROLLER_HUMAN;MAP_STATE->players[1].team=1;MAP_STATE->players[2].team=2;
  own=Unit_Create(2,2,UNIT_TANK);MAP_STATE->currentPlayer=2;MAP_STATE->currentUnitBase=64;enemy=Unit_Create(10,8,UNIT_TANK);plain=Unit_Create(13,10,UNIT_TANK);MAP_STATE->currentPlayer=1;MAP_STATE->currentUnitBase=0;
  CHECK(own&&enemy&&plain);at=MAP_STATE->mapTiles->rowStart[8]+10;MAP_STATE->mapTiles->tiles[at]=MAP_TILE(TERRAIN_CITY,2);MAP_STATE->mapTiles->tiles[MAP_STATE->mapTiles->rowStart[10]+13]=TERRAIN_PLAIN;Map_RebuildUnitTiles();
  CHECK(port_co_select(2,CO_MAX));CHECK(port_co_select(1,CO_RACHEL));MAP_STATE->players[1].front.charge=SuperPowerCost(1,0);seed=gRngState;CHECK(port_power_activate(2));CHECK(enemy->hp<100 && enemy->hp>=1 && own->hp==100 && gRngState==seed);
  enemy->hp=plain->hp=100;CHECK(port_co_select(1,CO_KINDLE));MAP_STATE->players[1].front.charge=SuperPowerCost(1,0);CHECK(port_power_activate(1));CHECK(enemy->hp==70 && plain->hp==100);
  CHECK(port_co_set_pair(2,CO_MAX,CO_ANDY));MAP_STATE->players[2].front.charge=SuperPowerCost(2,0);MAP_STATE->players[2].back.charge=SuperPowerCost(2,1);funds=MAP_STATE->players[2].front.charge;record=MAP_STATE->players[2].back.charge;
  CHECK(port_co_select(1,CO_SASHA));MAP_STATE->players[1].funds=10000;MAP_STATE->players[1].front.charge=SuperPowerCost(1,0);CHECK(port_power_activate(1));CHECK(MAP_STATE->players[2].front.charge==funds-funds/5 && MAP_STATE->players[2].back.charge==record-record/5);
  CHECK(port_co_select(1,CO_VON_BOLT));enemy->hp=plain->hp=100;MAP_STATE->players[1].front.charge=SuperPowerCost(1,0);CHECK(port_power_activate(2));CHECK((enemy->flags|plain->flags)&MAP_UNIT_PARALYSED);
  CHECK(port_turn_end() && MAP_STATE->currentPlayer==2);CHECK((enemy->flags|plain->flags)&MAP_UNIT_WAITED);CHECK(!port_battle_select(enemy->x,enemy->y) || !(enemy->flags&MAP_UNIT_PARALYSED));port_battle_cancel();
  CHECK(port_turn_end());CHECK(!(enemy->flags&MAP_UNIT_PARALYSED) && !(plain->flags&MAP_UNIT_PARALYSED));
  at=MAP_STATE->mapTiles->rowStart[4]+4;MAP_STATE->mapTiles->tiles[at]=MAP_TILE(TERRAIN_CITY,1);Map_RebuildUnitTiles();
  CHECK(port_co_select(1,CO_SENSEI));MAP_STATE->players[1].front.charge=SuperPowerCost(1,0);CHECK(port_power_activate(1));{unsigned slot=MAP_STATE->mapTiles->unk_508[at];CHECK(slot && MAP_STATE->units[slot].type==UNIT_INFANTRY && MAP_STATE->units[slot].hp==90 && !(MAP_STATE->units[slot].flags&MAP_UNIT_WAITED));MAP_STATE->units[slot].type=0;}Map_RebuildUnitTiles();
  CHECK(port_co_select(1,CO_HACHI));CHECK(!port_production_open(4,4));MAP_STATE->players[1].front.charge=SuperPowerCost(1,0);CHECK(port_power_activate(2));CHECK(port_production_open(4,4));MAP_STATE->players[1].funds=10000;CHECK(port_production_buy(0));CHECK(MAP_STATE->players[1].funds==9500 && MAP_STATE->mapTiles->unk_508[at]);
  CHECK(port_co_set_pair(1,CO_JAKE,CO_RACHEL));MAP_STATE->players[1].front.charge=SuperPowerCost(1,0);CHECK(!port_power_can_tag());
  MAP_STATE->players[1].back.charge=SuperPowerCost(1,1);CHECK(port_power_can_tag());day=MAP_STATE->day;funds=MAP_STATE->players[1].funds;record=gPlayRecords.tagPowersActivated;CHECK(port_power_activate(3));CHECK(!port_menu_active());CHECK(MAP_STATE->players[1].tagPowerHalf==TAG_POWER_FRONT && gPlayRecords.tagPowersActivated==record+1);CHECK(!port_turn_end());
  own->flags|=MAP_UNIT_WAITED;own->fuel=42;CHECK(port_co_can_swap() && port_co_swap());CHECK(MAP_STATE->currentPlayer==1 && MAP_STATE->day==day && (unsigned)MAP_STATE->players[1].funds==funds && own->fuel==42 && !(own->flags&MAP_UNIT_WAITED));CHECK(MAP_STATE->players[1].front.id==CO_RACHEL && MAP_STATE->players[1].front.powerState==POWER_SUPER && MAP_STATE->players[1].tagPowerHalf==TAG_POWER_BACK);CHECK(!port_co_swap());CHECK(port_turn_end() && MAP_STATE->currentPlayer==2);CHECK(port_turn_end() && !MAP_STATE->players[1].tagPowerHalf && !MAP_STATE->players[1].front.powerState);
  port_power_present_enable(1);
  for(unsigned co=1;co<CO_COUNT;++co){MapUnit saved=*own;port_power_present_reset();CHECK(port_co_select(1,co));MAP_STATE->players[1].front.powerState=POWER_SUPER;port_power_present_start();CHECK(port_power_present_active());CHECK(port_power_present_draw(image)==1);CHECK(!memcmp(own,&saved,sizeof(saved)) && !runtime.failed);}
  {static u32 upper[256*192];static const unsigned pairs[][2]={{CO_JAKE,0},{CO_VON_BOLT,0},{CO_JAKE,CO_RACHEL},{CO_JAKE,CO_VON_BOLT},{CO_VON_BOLT,CO_JUGGER},{CO_GRIT,CO_KINDLE}};
   for(unsigned mode=0;mode<6;++mode){unsigned frame=0;Player saved;MapUnit saved_unit=*own;unsigned rng=gRngState;port_power_present_reset();CHECK(port_co_set_pair(1,pairs[mode][0],pairs[mode][1]));MAP_STATE->players[1].front.powerState=POWER_SUPER;MAP_STATE->players[1].tagPowerHalf=mode>=2?TAG_POWER_FRONT:0;saved=MAP_STATE->players[1];port_power_present_start();CHECK(port_power_present_active());
    while(port_power_present_active() && frame<1200){int has_upper;CHECK(port_power_present_draw(image)==1);has_upper=port_power_present_draw_upper(upper);CHECK(has_upper==(mode>=2));if(frame==24 || frame==60 || frame==180 || frame==300 || frame==440){char path[96];snprintf(path,sizeof(path),"build/native/power-transition-%u-%03u.ppm",mode,frame);dump_transition(path,image,has_upper?upper:NULL);}++frame;}
    CHECK(frame>300 && frame<1200 && !memcmp(own,&saved_unit,sizeof(saved_unit)) && !memcmp(&saved,&MAP_STATE->players[1],sizeof(saved)) && gRngState==rng && !runtime.failed);
   }
  }
  { /* Both portrait pieces must survive single-screen composition too. */
   static u32 upper[256*192];
   for(unsigned co=1;co<CO_COUNT;++co){
    port_power_present_reset();port_power_present_dual(0);CHECK(port_co_set_pair(1,co,co==CO_RACHEL?CO_JAKE:CO_RACHEL));
    MAP_STATE->players[1].front.powerState=POWER_SUPER;MAP_STATE->players[1].tagPowerHalf=TAG_POWER_FRONT;
    Player saved=MAP_STATE->players[1];unsigned rng=gRngState;port_power_present_start();CHECK(port_power_tag_continuity_check());
    for(unsigned frame=0;frame<=300;++frame){CHECK(port_power_present_draw(image)==1);CHECK(!port_power_present_draw_upper(upper));}
    CHECK(!memcmp(&saved,&MAP_STATE->players[1],sizeof(saved)) && gRngState==rng && !runtime.failed);
    if(co==CO_JAKE || co==CO_GRIT || co==CO_KINDLE){char path[96];snprintf(path,sizeof(path),"build/native/tag-single-co-%u.ppm",co);dump_transition(path,image,NULL);}
   }
   port_power_present_reset();port_power_present_dual(1);
  }
  port_power_present_reset();CHECK(port_co_set_pair(1,CO_JAKE,CO_RACHEL));MAP_STATE->players[1].front.powerState=POWER_SUPER;MAP_STATE->players[1].tagPowerHalf=TAG_POWER_FRONT;port_power_present_start();CHECK(port_power_present_active());for(unsigned i=0;i<20;++i)CHECK(port_power_present_draw(image)==1);port_power_present_input(0);port_power_present_input(PAD_BUTTON_B);CHECK(!port_power_present_active());
  port_power_present_enable(0);
  CHECK(port_co_set_pair(1,CO_JAKE,CO_MAX));CHECK(port_co_set_pair(2,CO_OLAF,CO_COLIN));MAP_STATE->players[1].funds=10000;MAP_STATE->players[2].funds=0;MAP_STATE->players[1].front.charge=100;MAP_STATE->players[1].back.charge=150;MAP_STATE->unk_1c4->fog=0;MAP_STATE->unk_1c4->weather=WEATHER_CLEAR;
  {unsigned found=0;for(unsigned y=0;y<(unsigned)MAP_STATE->unk_1c4->mapHeight && !found;++y)for(unsigned x=0;x<(unsigned)MAP_STATE->unk_1c4->mapWidth;++x)if(MAP_STATE->mapTiles->tiles[MAP_STATE->mapTiles->rowStart[y]+x]==MAP_TILE(TERRAIN_HQ,1)){MAP_STATE->cursorX=x;MAP_STATE->cursorY=y;found=1;break;}CHECK(found);Map_RebuildUnitTiles();Player saved_players[ARMY_SLOT_COUNT];memcpy(saved_players,MAP_STATE->players,sizeof(saved_players));port_battle_draw_top(image);CHECK(!memcmp(saved_players,MAP_STATE->players,sizeof(saved_players)));dump_transition("build/native/top-tile-hud.ppm",image,NULL);}
  CHECK(port_unit_audio_map_sound(UNIT_MEGATANK,0,0,0)==103 && port_unit_audio_map_sound(UNIT_TANK,0,0,0)==100);
  CHECK(port_unit_audio_map_sound(UNIT_SUB,0,0,0)==115 && port_unit_audio_map_sound(UNIT_SUB,MAP_UNIT_DIVED,0,0)==118);
  CHECK(port_unit_audio_map_sound(UNIT_INFANTRY,0,TERRAIN_PLAIN,1)==90 && port_unit_audio_map_sound(UNIT_MECH,0,TERRAIN_ROAD,0)==93);

 }
 printf("PASS: strike powers, meter drain, city damage/deployment, Sensei drops, Tag handoff/expiry, 27 full-portrait cut-ins, original map sound variants; all CO/Super callbacks; charge, readiness, power costs, Andy repair, Jess supply, Olaf snow/damage and expiry; 27 CO stat/skill tables; Nell luck, Max firepower, Colin prices, Kanbei defense; original combat integration; all distinct tag pairs, preserved CO records, confirmed Change and end-turn behavior\n");
 port_task_destroy_all(&runtime);port_memory_reset();return 0;
}
