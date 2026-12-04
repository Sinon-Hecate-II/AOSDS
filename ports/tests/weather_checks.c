#include "task_runtime.h"
#include "event_state.h"
#include "battle_state.h"
#include "battle_actions.h"
#include "combat_state.h"
#include "native_memory.h"
#include "map_animation.h"
#include "map_view.h"
#include "weather_view.h"
#include "weather_state.h"
#include "turn_state.h"
#include "power_state.h"
#include "game/weather.h"
#include "cutscene.h"
#include "co_state.h"
#include "battle_menu.h"
#include "host_input.h"
#include "game/menu_button.h"
#include "game/keypad.h"
#include "game/unit_stats.h"
#include "game/co_data.h"
#include "game/terrain.h"
#include "game/rng.h"
#include <stdio.h>
#include <string.h>
static PortTaskRuntime runtime;
static u32 pixels[256*192],first[256*192],hd[768*576];
static void prepare(void){port_battle_prepare(1);}
MapUnit *Unit_Create(int,int,int);
void Map_RebuildUnitTiles(void);
u32 Rng_Next(void);
const void *Text_Get(u32);
#define CHECK(x) do{if(!(x)){fprintf(stderr,"Weather check line %d: %s\n",__LINE__,runtime.failed_callback?runtime.failed_callback:#x);return 1;}}while(0)
static void tap(unsigned keys){port_battle_input(0);port_battle_input(keys);}
static void dump(unsigned weather){char path[100];FILE *f;unsigned i;snprintf(path,sizeof(path),"build/native/map-weather-%u.ppm",weather);f=fopen(path,"wb");if(!f)return;fprintf(f,"P6\n256 192\n255\n");for(i=0;i<256*192;++i){u8 rgb[]={pixels[i]>>16,pixels[i]>>8,pixels[i]};fwrite(rgb,1,3,f);}fclose(f);}
int main(void){
 unsigned w,n,frame,seed,co=0,page=0,longest=0;MapUnit *a,*b,saved_a,saved_b;
 port_task_init(&runtime);port_event_prepare();CHECK(!port_task_start(&runtime,prepare));port_battle_no_co_init();
 CHECK(!port_map_animation_init());CHECK(!port_map_camera_init());
 MAP_STATE->currentPlayer=1;a=Unit_Create(6,5,UNIT_TANK);MAP_STATE->currentPlayer=2;b=Unit_Create(7,5,UNIT_TANK);CHECK(a && b);MAP_STATE->currentPlayer=1;MAP_STATE->currentUnitBase=0;
 CHECK(port_co_select(1,CO_JAKE));CHECK(port_co_select(2,CO_OLAF));
 port_turn_start_battle();
 /* Fixed settings must not roll or change at turn boundaries. */
 for(w=0;w<4;++w){port_weather_configure(w);seed=gRngState;
  for(n=0;n<4;++n){CHECK(port_turn_end());CHECK(MAP_STATE->unk_1c4->weather==w && gRngState==seed);}
 }
 /* A prepared CPU handoff can carry a stale queued value. Reject Sand
  * before it reaches the field renderer in a fixed Clear Versus match. */
 CHECK(MAP_STATE->gameMode==GAME_MODE_VERSUS);
 port_weather_configure(WEATHER_CLEAR);
 MAP_STATE->unk_1c4->nextWeather=WEATHER_SAND;
 CHECK(port_turn_end_ai());
 CHECK(MAP_STATE->unk_1c4->weather==WEATHER_CLEAR);
 CHECK(MAP_STATE->unk_1c4->nextWeather==WEATHER_CLEAR);
 CHECK(!port_map_camera_draw(0,pixels));
 CHECK(port_weather_pixels()==0 && port_map_cloud_pixels()>0);

 /* A resumed fixed Clear battle can still have a valid temporary CO
  * weather. Dropping a stale Sand value preserves that current weather. */
 port_weather_power(WEATHER_POWER_SNOW);
 MAP_STATE->unk_1c4->nextWeather=WEATHER_SAND;
 port_weather_restore_versus();
 CHECK(MAP_STATE->unk_1c4->weather==WEATHER_SNOW);
 CHECK(MAP_STATE->unk_1c4->nextWeather==WEATHER_SNOW);
 MAP_STATE->unk_1c4->weather=MAP_STATE->unk_1c4->nextWeather=WEATHER_SAND;
 port_weather_restore_versus();
 CHECK(MAP_STATE->unk_1c4->weather==WEATHER_CLEAR);
 CHECK(MAP_STATE->unk_1c4->nextWeather==WEATHER_CLEAR);
 /* Natural weather rolls once while Clear; a changed weather lasts one
  * completed action phase per army, then returns to the configured default. */
 port_weather_configure(4);CHECK(MAP_STATE->unk_1c4->randomWeather==1);
 {Unk_02080440_5c *weather=data_027c027c->unk_5c[data_027c0284];unsigned active=0;
  for(n=1;n<ARMY_SLOT_COUNT;++n)if(MAP_STATE->players[n].controller)++active;
  CHECK(weather->snowChance==6-active && weather->rainChance==6-active && weather->sandChance==6-active);
  for(w=WEATHER_SNOW;w<=WEATHER_SAND;++w){unsigned next_seed;
   port_weather_configure(4);weather->snowChance=w==WEATHER_SNOW?100:0;weather->rainChance=w==WEATHER_RAIN?100:0;weather->sandChance=w==WEATHER_SAND?100:0;
   seed=gRngState;next_seed=Rng_Next();gRngState=seed;
   CHECK(port_turn_end());CHECK(MAP_STATE->unk_1c4->weather==w && gRngState==next_seed);
   CHECK(weather->weatherDays[1]==1 && weather->weatherDays[2]==1);
   CHECK(port_turn_end());CHECK(MAP_STATE->unk_1c4->weather==w && gRngState==next_seed);
   CHECK(port_turn_end());CHECK(MAP_STATE->unk_1c4->weather==WEATHER_CLEAR && gRngState==next_seed);
  }
  /* CO snow interrupts random Rain and returns to the map default, rather
   * than incorrectly restoring the temporary weather that preceded it. */
  port_weather_configure(4);weather->snowChance=0;weather->rainChance=100;weather->sandChance=0;
  CHECK(port_turn_end() && MAP_STATE->unk_1c4->weather==WEATHER_RAIN);
  port_weather_power(WEATHER_POWER_SNOW);CHECK(weather->weatherDays[1]==2 && weather->weatherDays[2]==2);
  for(n=0;n<3;++n){CHECK(port_turn_end());CHECK(MAP_STATE->unk_1c4->weather==WEATHER_SNOW);}
  CHECK(port_turn_end());CHECK(MAP_STATE->unk_1c4->weather==WEATHER_CLEAR);
  port_weather_configure(WEATHER_RAIN);port_weather_power(WEATHER_POWER_SNOW);
  for(n=0;n<4;++n)CHECK(port_turn_end());
  CHECK(MAP_STATE->unk_1c4->weather==WEATHER_RAIN && !MAP_STATE->unk_1c4->randomWeather);
  /* Tag first-half handoff is not a normal turn/weather tick. */
  port_weather_configure(4);seed=gRngState;MAP_STATE->players[MAP_STATE->currentPlayer].tagPowerHalf=TAG_POWER_FRONT;
  CHECK(!port_turn_end() && gRngState==seed && MAP_STATE->unk_1c4->weather==WEATHER_CLEAR);
  MAP_STATE->players[MAP_STATE->currentPlayer].tagPowerHalf=0;
 }
 port_weather_configure(WEATHER_CLEAR);MAP_STATE->currentPlayer=1;MAP_STATE->currentUnitBase=0;Map_RebuildUnitTiles();
 saved_a=*a;saved_b=*b;seed=gRngState;port_cutscene_enable(1);
 for(w=0;w<4;++w){
  MAP_STATE->unk_1c4->weather=w;Map_RebuildUnitTiles();port_map_animation_tick(90);CHECK(!port_map_camera_draw(0,pixels));CHECK(w?port_weather_pixels()>0:!port_weather_pixels());memcpy(first,pixels,sizeof(first));
  CHECK(!port_map_camera_draw(0,pixels) && !memcmp(first,pixels,sizeof(first)));CHECK(!memcmp(a,&saved_a,sizeof(*a)) && !memcmp(b,&saved_b,sizeof(*b)) && gRngState==seed);
  CHECK(!port_map_camera_draw_hd(0,hd));
  memset(pixels,0,sizeof(pixels));memset(hd,0,sizeof(hd));port_weather_draw(pixels,1,0,0);port_weather_draw(hd,2,0,0);for(n=0;n<256*192;++n)CHECK(pixels[n]==hd[(n/256)*2*512+(n%256)*2]);
  port_map_animation_tick(98);CHECK(!port_map_camera_draw(0,pixels));CHECK(memcmp(first,pixels,sizeof(first)));dump(w);
  /* Actual simulated attack must begin a cutscene in every supported weather. */
  CHECK(port_combat_attack((unsigned)(a-MAP_STATE->units),(unsigned)(b-MAP_STATE->units)));CHECK(port_cutscene_active());
  for(frame=0;port_cutscene_active() && frame<1000;++frame)CHECK(port_cutscene_draw(pixels)==1 && !runtime.failed);
  CHECK(frame>40 && frame<1000);*a=saved_a;*b=saved_b;MAP_STATE->players[1].unitCount=MAP_STATE->players[2].unitCount=1;port_battle_cancel();Map_RebuildUnitTiles();seed=gRngState;
 }
 for(w=0;w<4;++w){static const unsigned types[]={UNIT_ROCKETS,UNIT_FIGHTER,UNIT_BOMBER,UNIT_SUB};MAP_STATE->unk_1c4->weather=w;
  for(n=0;n<4;++n){Combatant ca={0},cb={0};a->type=types[n];a->flags=n==3?MAP_UNIT_DIVED:0;b->type=UNIT_TANK;b->flags=0;a->hp=b->hp=100;ca.hp=100;cb.hp=60;ca.weapon=COMBAT_WEAPON_PRIMARY;cb.weapon=COMBAT_WEAPON_NONE;ca.terrain=n==3?TERRAIN_SEA:TERRAIN_PLAIN;cb.terrain=TERRAIN_PLAIN;
   CHECK(!port_cutscene_begin(a,b,&ca,&cb) && port_cutscene_active());for(frame=0;port_cutscene_active() && frame<1000;++frame)CHECK(port_cutscene_draw(pixels)==1 && !runtime.failed);
   CHECK(frame<1000 && port_cutscene_projectile_pixels()>0 && port_cutscene_incoming_pixels()>0);
  }
 }
 /* Land themes are independent of weather. Regress the former nonzero-theme
  * fatal error, load/render every ground family and complete real attacks. */
 {unsigned theme,t,style;unsigned saved_theme=MAP_STATE->unk_1c4->tileset;
  static const unsigned terrains[]={TERRAIN_PLAIN,TERRAIN_RIVER,TERRAIN_MOUNTAIN,TERRAIN_WOOD,TERRAIN_ROAD,TERRAIN_SEA,TERRAIN_REEF,TERRAIN_BRIDGE,TERRAIN_SHOAL,TERRAIN_AIRPORT,TERRAIN_PORT,TERRAIN_BASE,TERRAIN_LAB,TERRAIN_CITY,TERRAIN_SILO,TERRAIN_SILO_USED,TERRAIN_COM_TOWER,TERRAIN_HQ};
  for(theme=0;theme<4;++theme){MAP_STATE->unk_1c4->tileset=theme;MAP_STATE->unk_1c4->weather=WEATHER_CLEAR;
   for(t=0;t<sizeof(terrains)/sizeof(*terrains);++t)for(style=1;style<=(terrains[t]==TERRAIN_HQ?5u:1u);++style){
    Combatant ca={0},cb={0};*a=saved_a;*b=saved_b;MAP_STATE->actingUnit=a;
    MAP_STATE->players[1].armyStyle=style;
    /* Give HQ a real owner so every original army-specific pair is read. */
    u8 *tile=&MAP_STATE->mapTiles->tiles[a->x+MAP_STATE->mapTiles->rowStart[a->y]];
    u8 saved_tile=*tile;*tile=(*tile & 31) | (1 << 5);
    ca.hp=100;cb.hp=60;ca.weapon=COMBAT_WEAPON_PRIMARY;cb.weapon=COMBAT_WEAPON_NONE;
    ca.terrain=cb.terrain=terrains[t];
    CHECK(!port_cutscene_begin(a,b,&ca,&cb));CHECK(port_cutscene_draw(pixels)==1 && !runtime.failed);
    port_cutscene_reset();*tile=saved_tile;
   }
   MAP_STATE->players[1].armyStyle=1;
   for(n=0;n<3;++n){static const unsigned types[]={UNIT_FIGHTER,UNIT_B_COPTER,UNIT_SUB};
    Combatant ca={0},cb={0};*a=saved_a;*b=saved_b;a->type=types[n];a->flags=n==2?MAP_UNIT_DIVED:0;
    ca.hp=100;cb.hp=60;ca.weapon=COMBAT_WEAPON_PRIMARY;cb.weapon=COMBAT_WEAPON_NONE;
    ca.terrain=cb.terrain=TERRAIN_PLAIN;
    CHECK(!port_cutscene_begin(a,b,&ca,&cb));CHECK(port_cutscene_draw(pixels)==1 && !runtime.failed);port_cutscene_reset();
   }
   for(w=0;w<4;++w){*a=saved_a;*b=saved_b;MAP_STATE->unk_1c4->weather=w;Map_RebuildUnitTiles();
    CHECK(port_combat_attack((unsigned)(a-MAP_STATE->units),(unsigned)(b-MAP_STATE->units)) && port_cutscene_active());
    for(frame=0;port_cutscene_active() && frame<1000;++frame)CHECK(port_cutscene_draw(pixels)==1 && !runtime.failed);
    CHECK(frame>40 && frame<1000);MAP_STATE->players[1].unitCount=MAP_STATE->players[2].unitCount=1;port_battle_cancel();
   }
  }
  MAP_STATE->unk_1c4->tileset=saved_theme;
 }
 /* Longer CO pages can now be read to the bottom instead of silently clipped. */
 *a=saved_a;*b=saved_b;port_cutscene_reset();port_battle_cancel();port_input_init();seed=gRngState;
 for(w=1;w<CO_COUNT;++w)for(n=0;n<4;++n){unsigned length=(unsigned)strlen(Text_Get(gCoTable[w].profiles[n].id));if(length>longest){longest=length;co=w;page=n;}}
 CHECK(co && port_co_select(1,co));port_menu_open_battle();tap(PAD_BUTTON_A);for(n=0;n<page;++n)tap(PAD_KEY_RIGHT);port_menu_draw(pixels);memcpy(first,pixels,sizeof(first));
 for(n=0;n<8;++n){tap(PAD_KEY_DOWN);port_menu_draw(pixels);}CHECK(memcmp(first,pixels,sizeof(first)));
 for(n=0;n<8;++n){tap(PAD_KEY_UP);port_menu_draw(pixels);}CHECK(!memcmp(first,pixels,sizeof(first)) && gRngState==seed && MAP_STATE->players[1].front.id==co);
 tap(PAD_BUTTON_B);tap(PAD_BUTTON_B);CHECK(!port_menu_active());
 CHECK(!runtime.failed);puts("PASS: original random/fixed weather, outgoing-player durations, power weather/default restoration and Tag exclusion; original weather particles, repeat/HD/RNG stability, combat cutscenes and projectile playback in all four weathers, all four land themes across terrain/HQ/air/naval families and full weather attacks, complete scrollable CO profiles");
 port_cutscene_reset();port_task_destroy_all(&runtime);port_memory_reset();return 0;
}
