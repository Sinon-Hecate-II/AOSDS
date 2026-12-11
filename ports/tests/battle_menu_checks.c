#define _POSIX_C_SOURCE 200809L
#include "task_runtime.h"
#include "native_memory.h"
#include "event_state.h"
#include "battle_state.h"
#include "battle_actions.h"
#include "battle_menu.h"
#include "battle_save.h"
#include "turn_state.h"
#include "day_banner.h"
#include "match_state.h"
#include "move_route.h"
#include "co_state.h"
#include "power_state.h"
#include "cutscene.h"
#include "frontend.h"
#include "combat_mode_setup.h"
#include "native_map_data.h"
#include "campaign_battle.h"
#include "map_view.h"
#include "map_animation.h"
#include "weather_view.h"
#include "game/weather.h"
#include "camera_state.h"
#include "host_input.h"
#include "game/menu_button.h"
#include "game/co_data.h"
#include "game/terrain.h"
#include "game/unit_stats.h"
#include "game/rng.h"
#include "game/battle_save.h"
#include "co_portrait_slide.h"
#include "production.h"
#ifdef AWDS_RETAIL_AI_INTEGRATION
#include "retail_ai/retail_ai_host.h"
#endif
#include "game/build_menu.h"
#include "game/map_header.h"
#include "game/map_data.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#ifndef _WIN32
int setenv(const char *,const char *,int);
#endif
extern BattleSaveSkillSet data_022a72c8[ARMY_SLOT_COUNT][PLAYER_CO_COUNT];
extern u8 gGameFlagsLow[4];
extern u8 gGameFlagsHigh[8];
static PortTaskRuntime runtime;
static u32 pixels[256*192];
MapUnit *Unit_Create(int,int,int);
void Map_RebuildUnitTiles(void);
static void prepare(void){port_battle_prepare(1);port_battle_no_co_init();MAP_STATE->players[2].controller=PLAYER_CONTROLLER_HUMAN;port_turn_start_battle();}
static void load(void){if(!port_battle_save_load())port_task_fault(port_battle_save_message());}
#define CHECK(x) do{if(!(x)){fprintf(stderr,"Battle menu line %d: %s (%s)\n",__LINE__,#x,runtime.failed_callback?runtime.failed_callback:port_battle_save_message());return 1;}}while(0)
static void tap(unsigned key){port_battle_input(0);port_battle_input(key);port_battle_input(0);}
static unsigned rows(void){unsigned n=0;while(n<MENU_BUTTON_COUNT && gMenuButtons[n].active)++n;return n;}
static void choose(unsigned row){MenuButton_Select((int)row);tap(PAD_BUTTON_A);}
static void dump(const char *path){FILE *f=fopen(path,"wb");unsigned i;if(!f)return;fprintf(f,"P6\n256 192\n255\n");for(i=0;i<256*192;++i){u8 rgb[]={pixels[i]>>16,pixels[i]>>8,pixels[i]};fwrite(rgb,1,3,f);}fclose(f);}
static void front_tap(unsigned key){while(port_front_opening())port_front_draw(pixels);unsigned guard=0;while(port_front_screen()==PORT_FRONT_CAMPAIGN && port_front_campaign_phase()==4 && port_front_campaign_transition() && ++guard<1500){port_front_draw(pixels);port_front_draw_top(pixels);}port_front_input(0);port_front_input((u16)key);port_front_input(0);guard=0;while(port_front_screen()==PORT_FRONT_CAMPAIGN && port_front_campaign_phase()==9 && ++guard<1500){port_front_draw(pixels);port_front_draw_top(pixels);port_front_input(0);}}
static unsigned starting_map;
static void starting_prepare(void){void Map_LoadPredeployedUnits(void);port_battle_prepare(starting_map);port_battle_no_co_init();Map_LoadPredeployedUnits();}
static int starting_checks(void){
 static const unsigned maps[]={1,0x10,0x11,0x12,0x2d},counts[]={0,20,21,0,18};unsigned k,i,count;
 for(k=0;k<5;++k){starting_map=maps[k];port_task_init(&runtime);port_event_prepare();CHECK(!port_task_start(&runtime,starting_prepare));count=0;for(i=1;i<MAP_UNIT_COUNT;++i)if(MAP_STATE->units[i].type)++count;CHECK(count==counts[k] && !runtime.failed);}
 return 0;
}
static int production_checks(void){
 static const unsigned buildings[]={TERRAIN_BASE,TERRAIN_AIRPORT,TERRAIN_PORT};unsigned k,i,old=MAP_TILE_AT(6,6);s32 funds=MAP_STATE->players[1].funds;unsigned seed=gRngState;MapUnit units[MAP_UNIT_COUNT];
 memcpy(units,MAP_STATE->units,sizeof(units));
 for(k=0;k<3;++k){MAP_STATE->players[1].funds=1000000;port_match_set_property(6,6,buildings[k],1);Map_RebuildUnitTiles();MAP_STATE->cursorX=6;MAP_STATE->cursorY=6;tap(PAD_BUTTON_A);CHECK(port_menu_active() && rows()==(unsigned)gBuildMenuCount);CHECK(gBuildMenuCount>0);CHECK(!port_map_camera_draw_current(pixels));port_menu_draw(pixels);
  {char name[80];snprintf(name,sizeof(name),"build/native/production-%u-lower.ppm",k);dump(name);CHECK(port_menu_draw_upper(pixels));snprintf(name,sizeof(name),"build/native/production-%u-upper.ppm",k);dump(name);}
  CHECK(gMenuButtons[0].x==(gBuildMenuCount>7?8:64) && gMenuButtons[0].y==56 && gMenuButtons[0].height==16);
  if(gBuildMenuCount>7){tap(PAD_KEY_RIGHT);CHECK(gMenuCursor->selectedId==7);tap(PAD_KEY_LEFT);CHECK(gMenuCursor->selectedId==0);tap(PAD_KEY_UP);CHECK(gMenuCursor->selectedId==6);tap(PAD_KEY_DOWN);CHECK(gMenuCursor->selectedId==0);}
  for(i=0;i<(unsigned)gBuildMenuCount;++i){MenuButton_Select(i);CHECK(port_menu_draw_upper(pixels));}
  tap(PAD_BUTTON_B);CHECK(!port_menu_active() && !memcmp(units,MAP_STATE->units,sizeof(units)) && seed==gRngState);
  MAP_STATE->players[1].funds=0;tap(PAD_BUTTON_A);CHECK(port_menu_active() && gBuildMenuEntries[0].state==BUILD_ENTRY_TOO_EXPENSIVE);choose(0);CHECK(port_menu_active() && MAP_STATE->players[1].funds==0 && !memcmp(units,MAP_STATE->units,sizeof(units)));CHECK(!port_map_camera_draw_current(pixels));port_menu_draw(pixels);if(k==0)dump("build/native/production-unaffordable.ppm");tap(PAD_BUTTON_B);
  MAP_STATE->players[1].funds=1000000;tap(PAD_BUTTON_A);CHECK(port_menu_active());{int Unit_GetValuePerHp(int,int);unsigned type=gBuildMenuEntries[0].unitType;int cost=Unit_GetValuePerHp(1,type)*10;choose(0);CHECK(!port_menu_active() && MAP_STATE->players[1].funds==1000000-cost && MAP_STATE->mapTiles->unitAt[MAP_TILE_INDEX(6,6)]);CHECK(MAP_STATE->units[MAP_STATE->mapTiles->unitAt[MAP_TILE_INDEX(6,6)]].type==type && (MAP_STATE->units[MAP_STATE->mapTiles->unitAt[MAP_TILE_INDEX(6,6)]].flags&MAP_UNIT_WAITED));}
  {void Unit_Remove(int,int);unsigned slot=MAP_STATE->mapTiles->unitAt[MAP_TILE_INDEX(6,6)];Unit_Remove(slot,1);}memcpy(MAP_STATE->units,units,sizeof(units));Map_RebuildUnitTiles();
 }
 MAP_TILE_AT(6,6)=old;MAP_STATE->players[1].funds=funds;Map_RebuildUnitTiles();CHECK(!runtime.failed);return 0;
}
#include "top_screen.h"
#include "game/visual_mode.h"
#include "versus_options_checks.inc.c"
#include "player_capture_checks.inc.c"
#include "boot_logos_checks.inc.c"
#include "boot_picture_checks.inc.c"
#include "boot_quad_checks.inc.c"
#include "boot_original_checks.inc.c"
#include "boot_sequence_checks.inc.c"
#include "intro_timing_checks.inc.c"
#include "menu_opening_checks.inc.c"
#include "campaign_battle_checks.inc.c"
#include "campaign_effects_checks.inc.c"
#include "retail_save_checks.inc.c"
#include "day_dialogue_checks.inc.c"
#include "selection_dialogue_checks.inc.c"
#include "corner_panel_checks.inc.c"
#include "check_supply_checks.inc.c"
#include "two_maps_checks.inc.c"
#include "two_front_turns_checks.inc.c"
#include "ds_selector_checks.inc.c"
#include "cross_front_checks.inc.c"
#include "front_ai_checks.inc.c"
#include "linked_campaign_checks.inc.c"
/* Capture the same saved slot that was opened in melonDS. AWDS_RETAIL_SAVE
 * points to the emulator save and AWDS_DESIGN_DIR to an empty draft folder. */
static int design_wait_transition(void);
static int design_wait_ui(void);
static int design_capture(const char *column, const char *row, const char *phase)
{
 unsigned x = (unsigned)strtoul(column, NULL, 10);
 unsigned y = (unsigned)strtoul(row, NULL, 10);
 unsigned scroll = (unsigned)strtoul(phase, NULL, 10);
 CHECK(scroll < 256);
 const DesignMapRecord *map;
 void MainMenu_StartPageFlip(int, int);

 CHECK(getenv("AWDS_RETAIL_SAVE"));
 CHECK(getenv("AWDS_DESIGN_DIR"));
 CHECK(port_retail_progress_load(0));
 map = port_retail_design_map(0);
 CHECK(map && x < map->width && y < map->height);
 port_front_intro_enable(0);
 port_front_dual(1);
 CHECK(!port_front_init());
 front_tap(PAD_BUTTON_A);
 for (unsigned frame = 0; frame < 120; ++frame) CHECK(!port_front_draw(pixels));
 if (port_front_screen() == PORT_FRONT_TITLE) front_tap(PAD_BUTTON_A);
 CHECK(port_front_screen() == PORT_FRONT_MODES);
 for (unsigned frame = 0; frame < 120; ++frame) CHECK(!port_front_draw(pixels));
 MainMenu_StartPageFlip(8, 1);
 for (unsigned frame = 0; frame < 24; ++frame) CHECK(!port_front_draw(pixels));
 CHECK(port_front_page() == 8);
 MenuButton_Select(1);
 front_tap(PAD_BUTTON_A);
 CHECK(port_front_screen() == PORT_FRONT_DESIGN);
 for(unsigned i=0;i<45;++i)CHECK(!port_front_draw(pixels));
 if(port_front_design_intro_active())front_tap(PAD_BUTTON_B);
 for(unsigned i=0;i<16;++i)CHECK(!port_front_draw(pixels));
 CHECK(!design_wait_ui());
 CHECK(!port_front_click(16,16));CHECK(!design_wait_transition());
 front_tap(PAD_BUTTON_A);front_tap(PAD_BUTTON_A);CHECK(!design_wait_transition());
 CHECK(port_front_design_panel()==DESIGN_PANEL_LOAD);
 front_tap(PAD_BUTTON_A);CHECK(!design_wait_transition());
 /* The fresh editor retains Infantry and Plain when the saved map is loaded. */
 for (unsigned i = 0; i < x; ++i) front_tap(PAD_KEY_RIGHT);
 for (unsigned i = 0; i < y; ++i) front_tap(PAD_KEY_DOWN);
 Unk_02080440_1c4 saved_header=*MAP_STATE->unk_1c4;
 MapUnit saved_units[MAP_UNIT_COUNT];
 memcpy(saved_units,MAP_STATE->units,sizeof(saved_units));
 unsigned saved_rng=gRngState;
 for (unsigned tick = 0; tick < (scroll ? scroll * 2 : 1); ++tick)
  CHECK(!port_front_draw(pixels));
 CHECK(!memcmp(&saved_header,MAP_STATE->unk_1c4,sizeof(saved_header)));
 CHECK(!memcmp(saved_units,MAP_STATE->units,sizeof(saved_units)));
 CHECK(saved_rng==gRngState);
 dump("build/native/design-room-matched-lower.ppm");
 CHECK(!port_front_draw_top(pixels));
 dump("build/native/design-room-matched-upper.ppm");
 port_front_close();
 return 0;
}

static int design_wait_transition(void){
 for(unsigned i=0;i<160 && port_front_design_transition_active();++i)CHECK(!port_front_draw(pixels));
 CHECK(!port_front_design_transition_active());return 0;
}
static int design_wait_ui(void){for(unsigned i=0;i<64;++i)CHECK(!port_front_draw(pixels));return 0;}

/* Run twice with isolated directories: once with local slots and once with
 * AWDS_SAVE_FORMAT=retail and a disposable AWDS_RETAIL_SAVE. */
/* Verify saved slots, both selector layouts, player filtering and deployment. */
static int custom_versus_checks(void)
{
 const char *dir=getenv("AWDS_DESIGN_DIR"); CHECK(dir && *dir);
 DesignMapRecord saved[2]={{.width=16,.height=12,.playerCount=2,.armyColours={0,1,2}},
                           {.width=16,.height=12,.playerCount=3,.armyColours={0,1,2,3}}};
 /* Read original terrain codes instead of guessing HQ tile numbers. */
 for(unsigned m=0;m<2;++m){
  snprintf(saved[m].name,sizeof saved[m].name,"DESIGN TEST %u",m+1);
  for(unsigned i=0;i<16*12;++i)saved[m].tileCodes[i]=1;
  for(unsigned p=1;p<=saved[m].playerCount;++p){
   unsigned code=0;
   while(code<MAP_TILE_CODE_COUNT && MAP_STATE->tileCodeTerrain[code]!=(TERRAIN_HQ|(p<<5)))++code;
   CHECK(code<MAP_TILE_CODE_COUNT);saved[m].tileCodes[(p-1)*16]=code;
   saved[m].units[(p-1)*16+1]=((p-1)<<6)|UNIT_INFANTRY;
  }
  saved[m].propertyCount=saved[m].playerCount;saved[m].unk_4ca=2;
  CHECK(port_retail_design_record_valid(&saved[m]));
  if(port_retail_save_enabled()) { CHECK(port_retail_save_prepare());CHECK(port_retail_design_save(m,&saved[m])); }
  else {char path[1024];snprintf(path,sizeof path,"%s/awds-design-new-%u.map",dir,m+1);
   FILE *f=fopen(path,"wb");CHECK(f);CHECK(fwrite(&saved[m],1,sizeof saved[m],f)==sizeof saved[m]);CHECK(!fclose(f));}
 }
 port_custom_maps_refresh();
 CHECK(port_battle_map_players(MAP_CUSTOM_FIRST)==2 && port_battle_map_players(MAP_CUSTOM_FIRST+1)==3);
 CHECK(port_battle_versus_ds_map(MAP_CUSTOM_FIRST) && !port_battle_versus_ds_map(MAP_CUSTOM_FIRST+1));
 CHECK(!port_battle_map_supported(MAP_CUSTOM_FIRST+2));
 for(unsigned dual=0;dual<2;++dual){
  port_front_setup_enable(1);port_front_dual(dual);port_front_intro_enable(0);
  CHECK(!port_front_init());CHECK(port_front_map_count()==189);
  front_tap(PAD_BUTTON_A);for(unsigned i=0;i<20;++i)CHECK(!port_front_draw(pixels));
  front_tap(PAD_KEY_DOWN);front_tap(PAD_KEY_DOWN);front_tap(PAD_BUTTON_A);for(unsigned i=0;i<20;++i)CHECK(!port_front_draw(pixels));
  front_tap(PAD_BUTTON_A);front_tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_MAPS);
  front_tap(PAD_BUTTON_L);CHECK(port_front_map_id()==MAP_CUSTOM_FIRST && port_front_map_players()==2);
  CHECK(!port_front_draw(pixels));dump(dual?"build/native/custom-versus-dual-lower.ppm":"build/native/custom-versus-single.ppm");
  CHECK(!port_front_draw_top(pixels));if(dual)dump("build/native/custom-versus-dual-upper.ppm");
  front_tap(PAD_KEY_DOWN);CHECK(port_front_map_id()==MAP_CUSTOM_FIRST+1 && port_front_map_players()==3);
  front_tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_CO_SETUP);
  front_tap(PAD_BUTTON_START);CHECK(port_front_screen()==PORT_FRONT_RULES);
  CHECK(!options_load_map(MAP_CUSTOM_FIRST+1));port_front_apply_setup();
  CHECK(!runtime.failed && !port_battle_is_design() && MAP_STATE->unk_1c4->mapId==MAP_CUSTOM_FIRST+1);
  CHECK(MAP_STATE->unk_1c4->mapWidth==16 && MAP_STATE->unk_1c4->playerCount==3);
  CHECK(!memcmp(MAP_TILES->mapCells,saved[1].tileCodes,16*12*2));
  for(unsigned p=1;p<=3;++p){unsigned slot=MAP_TILES->unitAt[(p-1)*16+1];CHECK(slot && MAP_STATE->units[slot].type==UNIT_INFANTRY && (slot>>6)+1==p);}
  CHECK(!port_map_camera_draw_current(pixels));dump("build/native/custom-versus-battle.ppm");
  if(!port_retail_save_enabled()) {
   CHECK(port_battle_save_write());
   char path[1024];snprintf(path,sizeof path,"%s/awds-design-new-2.map",dir);
   CHECK(!remove(path));port_custom_maps_refresh();CHECK(!port_battle_map_supported(MAP_CUSTOM_FIRST+1));
   CHECK(port_battle_save_map()==MAP_CUSTOM_FIRST+1);CHECK(!port_task_start(&runtime,load));
   CHECK(MAP_STATE->unk_1c4->mapId==MAP_CUSTOM_FIRST+1);
   CHECK(!memcmp(MAP_TILES->mapCells,saved[1].tileCodes,16*12*2));
   FILE *f=fopen(path,"wb");CHECK(f);CHECK(fwrite(&saved[1],1,sizeof saved[1],f)==sizeof saved[1]);CHECK(!fclose(f));
   port_custom_maps_refresh();
  }else{
   CHECK(port_battle_save_write());
   DesignMapRecord changed=saved[1];changed.width=12;changed.height=8;
   memset(changed.units,0,sizeof changed.units);memset(changed.tileCodes,0,sizeof changed.tileCodes);
   CHECK(port_retail_design_save(1,&changed));port_custom_maps_refresh();
   CHECK(port_battle_save_map()==MAP_CUSTOM_FIRST+1);CHECK(!port_task_start(&runtime,load));
   CHECK(MAP_STATE->unk_1c4->mapWidth==16 && MAP_STATE->unk_1c4->mapHeight==12);
   CHECK(!memcmp(MAP_TILES->mapCells,saved[1].tileCodes,16*12*2));
   CHECK(port_retail_design_save(1,&saved[1]));port_custom_maps_refresh();
  }
  front_tap(PAD_BUTTON_B);front_tap(PAD_BUTTON_B);front_tap(PAD_BUTTON_B);CHECK(port_front_screen()==PORT_FRONT_START_VERSUS);
  front_tap(PAD_KEY_DOWN);front_tap(PAD_BUTTON_A);CHECK(port_front_two_maps());front_tap(PAD_BUTTON_L);
  CHECK(port_front_map_id()==MAP_CUSTOM_FIRST);front_tap(PAD_KEY_DOWN);CHECK(port_front_map_id()==MAP_CUSTOM_FIRST);
  front_tap(PAD_BUTTON_A);CHECK(port_front_first_map()==MAP_CUSTOM_FIRST);front_tap(PAD_BUTTON_A);
  CHECK(port_front_screen()==PORT_FRONT_CO_SETUP);front_tap(PAD_BUTTON_START);CHECK(port_front_screen()==PORT_FRONT_RULES);
  CHECK(port_front_prepare_two_maps());
  data_027c0284=0;CHECK(MAP_STATE->unk_1c4->mapId==MAP_CUSTOM_FIRST && MAP_STATE->unk_1c4->playerCount==2);
  CHECK(!memcmp(MAP_TILES->mapCells,saved[0].tileCodes,16*12*2));CHECK(MAP_TILES->unitAt[1]);
  data_027c0284=1;CHECK(MAP_STATE->unk_1c4->mapId==1);data_027c0284=0;
  if(port_retail_save_enabled()){
   int port_two_front_begin(void);CHECK(port_two_front_begin());
   CHECK(port_battle_save_write());CHECK(port_battle_save_map()==MAP_CUSTOM_FIRST);
   CHECK(!port_task_start(&runtime,load));CHECK(MAP_STATE->unk_1c4->mapId==MAP_CUSTOM_FIRST);
   CHECK(!memcmp(MAP_TILES->mapCells,saved[0].tileCodes,16*12*2));
   data_027c0284=1;CHECK(MAP_STATE->unk_1c4->mapId==1);data_027c0284=0;
  }
  CHECK(!runtime.failed);port_front_close();
 }
 puts("PASS: saved Design Room maps in both layouts, three-player battle and two-player DS filter/launch");return 0;
}

static int design_entry_checks(void)
{
 const char *directory=getenv("AWDS_DESIGN_DIR");char path[1024];
 CHECK(directory && *directory);
 CHECK(snprintf(path,sizeof path,"%s/awds-design-new-1.map",directory)<(int)sizeof path);
 DesignMapRecord saved={.width=16,.height=12,.playerCount=2,.armyColours={0,1,2},.unk_4ca=1};
 memcpy(saved.name,"ENTRY TEST",10);
 for(unsigned i=0;i<16*12;++i)saved.tileCodes[i]=1;
 saved.units[1]=UNIT_INFANTRY;saved.units[8*16+1]=(1<<6)|UNIT_MECH;
 CHECK(port_retail_design_record_valid(&saved));
 if(port_retail_save_enabled()){
  CHECK(getenv("AWDS_RETAIL_SAVE") && port_retail_save_prepare());
  CHECK(port_retail_design_save(0,&saved));
 }else{
  FILE *f=fopen(path,"wb");CHECK(f);CHECK(fwrite(&saved,1,sizeof saved,f)==sizeof saved);CHECK(!fclose(f));
 }
 void MainMenu_StartPageFlip(int,int);
 port_front_intro_enable(0);port_front_dual(1);CHECK(!port_front_init());
 front_tap(PAD_BUTTON_A);for(unsigned i=0;i<120;++i)CHECK(!port_front_draw(pixels));
 if(port_front_screen()==PORT_FRONT_TITLE)front_tap(PAD_BUTTON_A);
 CHECK(port_front_screen()==PORT_FRONT_MODES);
 for(unsigned i=0;i<120;++i)CHECK(!port_front_draw(pixels));
 MainMenu_StartPageFlip(8,1);for(unsigned i=0;i<24;++i)CHECK(!port_front_draw(pixels));
 CHECK(port_front_page()==8);MenuButton_Select(1);front_tap(PAD_BUTTON_A);
 CHECK(port_front_screen()==PORT_FRONT_DESIGN);
 const DesignMapRecord *draft=port_front_design_draft();
 CHECK(draft && draft->width==30 && draft->height==20 && !draft->name[0]);
 for(unsigned i=0;i<600;++i)CHECK(!draft->units[i]);
 DesignMapRecord first=*draft;
 CHECK(!design_wait_ui());if(port_front_design_intro_active())front_tap(PAD_BUTTON_B);
 CHECK(!design_wait_transition());CHECK(!design_wait_ui());
 CHECK(!port_front_draw(pixels));dump("build/native/design-v278-entry-lower.ppm");
 CHECK(!port_front_draw_top(pixels));dump("build/native/design-v278-entry-upper.ppm");
 /* Leave and reopen the same page, which must create a different draft. */
 CHECK(!port_front_click(16,16));CHECK(!design_wait_transition());
 front_tap(PAD_KEY_UP);CHECK(port_front_design_selection()==3);front_tap(PAD_BUTTON_A);
 CHECK(!design_wait_transition());front_tap(PAD_KEY_LEFT);front_tap(PAD_BUTTON_A);
 CHECK(port_front_screen()==PORT_FRONT_MODES);MenuButton_Select(1);front_tap(PAD_BUTTON_A);
 CHECK(port_front_screen()==PORT_FRONT_DESIGN);draft=port_front_design_draft();
 CHECK(draft && draft->width==30 && draft->height==20 && memcmp(first.tileCodes,draft->tileCodes,sizeof first.tileCodes));
 CHECK(!design_wait_ui());if(port_front_design_intro_active())front_tap(PAD_BUTTON_B);
 CHECK(!design_wait_transition());CHECK(!design_wait_ui());
 /* File -> Load is the sole normal editor entry point to the saved map. */
 CHECK(!port_front_click(16,16));CHECK(!design_wait_transition());
 front_tap(PAD_BUTTON_A);front_tap(PAD_BUTTON_A);CHECK(!design_wait_transition());
 CHECK(port_front_design_panel()==DESIGN_PANEL_LOAD);front_tap(PAD_BUTTON_A);
 CHECK(!design_wait_transition());draft=port_front_design_draft();
 CHECK(draft && draft->width==16 && draft->height==12 && !memcmp(draft->units,saved.units,sizeof saved.units));
 CHECK(!design_wait_ui());
 unsigned visible[2]={0};
 for(unsigned age=0;age<64;++age){
  CHECK(!port_front_draw(pixels));CHECK(!port_front_draw_top(pixels));
  for(unsigned unit=0;unit<2;++unit){
   unsigned row=unit?8:0;int different=0;
   for(unsigned y=48+row*4;y<52+row*4;++y)
    for(unsigned x=10;x<14;++x)different|=pixels[y*256+x]!=pixels[y*256+x+4];
   visible[unit]+=different;
   if(!unit){
    if(different && visible[0]==1)dump("build/native/design-v278-dots-on.ppm");
    if(!different && age+1-visible[0]==1)dump("build/native/design-v278-dots-off.ppm");
   }
  }
 }
 CHECK(visible[0]==42 && visible[1]==43);
 CHECK(!port_front_draw(pixels));dump("build/native/design-v278-loaded-lower.ppm");
 if(port_retail_save_enabled())CHECK(!memcmp(port_retail_design_map(0),&saved,sizeof saved));
 else {DesignMapRecord unchanged;FILE *f=fopen(path,"rb");CHECK(f);CHECK(fread(&unchanged,1,sizeof unchanged,f)==sizeof unchanged);fclose(f);CHECK(!memcmp(&saved,&unchanged,sizeof saved));}
 port_front_close();puts("PASS: random entry/re-entry, explicit load, unchanged save, 42/43 visible dot frames per cycle");return 0;
}

/* Replay with ROM-derived data and a new scratch folder, never live saves. */
static int design_transition_checks(void)
{
 const char *directory=getenv("AWDS_DESIGN_DIR");char path[1024],fixture[1024];
 CHECK(directory && *directory);
 CHECK(snprintf(path,sizeof path,"%s/awds-design-new-1.map",directory)<(int)sizeof path);
 CHECK(snprintf(fixture,sizeof fixture,"%s/awds-design-new-2.map",directory)<(int)sizeof fixture);
 FILE *f=fopen(path,"rb");CHECK(!f);f=fopen(fixture,"rb");CHECK(!f);
 CHECK(!design_wait_ui());
 CHECK(!port_front_click(144,16));CHECK(port_front_design_transition_active());
 front_tap(PAD_BUTTON_A);CHECK(!design_wait_transition());CHECK(port_front_design_panel()==DESIGN_PANEL_UNITS);
 CHECK(port_front_design_selection()==1); /* retail starts with Infantry, not Erase */
 front_tap(PAD_BUTTON_R);CHECK(port_front_design_transition_active());
 front_tap(PAD_BUTTON_B);CHECK(!design_wait_transition());CHECK(port_front_design_panel()==DESIGN_PANEL_UNITS);
 CHECK(!port_front_click(16,35));CHECK(!design_wait_transition());CHECK(port_front_design_panel()==DESIGN_PANEL_NONE);
 CHECK(!design_wait_ui());CHECK(!port_front_click(16,16));CHECK(!design_wait_transition());CHECK(port_front_design_panel()==DESIGN_PANEL_MENU);
 front_tap(PAD_KEY_DOWN);front_tap(PAD_BUTTON_A);CHECK(port_front_design_panel()==DESIGN_PANEL_HELP);
 front_tap(PAD_BUTTON_A);front_tap(PAD_BUTTON_A);CHECK(port_front_design_panel()==DESIGN_PANEL_HELP);
 front_tap(PAD_BUTTON_B);CHECK(port_front_design_panel()==DESIGN_PANEL_NONE);
 CHECK(!design_wait_ui());CHECK(!port_front_click(16,16));CHECK(!design_wait_transition());front_tap(PAD_BUTTON_A);
 CHECK(port_front_design_panel()==DESIGN_PANEL_FILE);
 front_tap(PAD_KEY_DOWN);front_tap(PAD_KEY_DOWN);front_tap(PAD_BUTTON_A);
 CHECK(port_front_design_panel()==DESIGN_PANEL_NAME);CHECK(port_front_design_transition_active());
 CHECK(!design_wait_transition());CHECK(!design_wait_ui());front_tap(PAD_BUTTON_A);
 CHECK(!port_front_click(14,48));front_tap(PAD_BUTTON_START);
 CHECK(port_front_design_panel()==DESIGN_PANEL_CONFIRM);CHECK(port_front_design_selection()==0);
 front_tap(PAD_BUTTON_A);CHECK(port_front_design_panel()==DESIGN_PANEL_CONFIRM);CHECK(!design_wait_transition());
 front_tap(PAD_KEY_RIGHT);CHECK(port_front_design_selection()==1);front_tap(PAD_BUTTON_A);CHECK(port_front_design_panel()==DESIGN_PANEL_NAME);
 CHECK(!port_front_click(30,48));front_tap(PAD_BUTTON_START);CHECK(!design_wait_transition());
 front_tap(PAD_KEY_LEFT);front_tap(PAD_BUTTON_A);CHECK(port_front_design_transition_active());
 CHECK(!design_wait_transition());CHECK(port_front_design_panel()==DESIGN_PANEL_NONE);
 f=fopen(path,"rb");CHECK(!f); /* Name Entry changes the draft, not the save. */
 CHECK(!design_wait_ui());CHECK(!port_front_click(16,16));CHECK(!design_wait_transition());
 front_tap(PAD_BUTTON_A);CHECK(port_front_design_panel()==DESIGN_PANEL_FILE);
 front_tap(PAD_KEY_DOWN);front_tap(PAD_BUTTON_A);CHECK(!design_wait_transition());CHECK(port_front_design_panel()==DESIGN_PANEL_SAVE);
 front_tap(PAD_BUTTON_A);CHECK(port_front_design_panel()==DESIGN_PANEL_CONFIRM);CHECK(!design_wait_transition());
 front_tap(PAD_KEY_LEFT);front_tap(PAD_BUTTON_A);CHECK(port_front_design_transition_active());f=fopen(path,"rb");CHECK(!f);
 CHECK(!design_wait_transition());CHECK(port_front_design_panel()==DESIGN_PANEL_NONE);
 DesignMapRecord saved;f=fopen(path,"rb");CHECK(f);CHECK(fread(&saved,1,sizeof saved,f)==sizeof saved);fclose(f);
 CHECK(!memcmp(saved.name,"AB",2));CHECK(port_retail_design_record_valid(&saved));
 /* Overwrite is a No-default prompt and its touch buttons are one
  * 32-pixel choice apart. Declining must not modify the saved bytes. */
 CHECK(!design_wait_ui());CHECK(!port_front_click(16,16));CHECK(!design_wait_transition());
 front_tap(PAD_BUTTON_A);front_tap(PAD_KEY_DOWN);front_tap(PAD_BUTTON_A);CHECK(!design_wait_transition());
 front_tap(PAD_BUTTON_A);CHECK(!design_wait_transition());CHECK(port_front_design_selection()==1);
 CHECK(!port_front_click(100,175));CHECK(port_front_design_panel()==DESIGN_PANEL_SAVE);
 DesignMapRecord declined;f=fopen(path,"rb");CHECK(f);CHECK(fread(&declined,1,sizeof declined,f)==sizeof declined);fclose(f);
 CHECK(!memcmp(&declined,&saved,sizeof saved));
 front_tap(PAD_BUTTON_B);front_tap(PAD_BUTTON_B);front_tap(PAD_BUTTON_B);CHECK(port_front_design_panel()==DESIGN_PANEL_NONE);
 /* A clean draft loads directly rather than asking to discard edits. */
 CHECK(!design_wait_ui());CHECK(!port_front_click(16,16));CHECK(!design_wait_transition());
 front_tap(PAD_BUTTON_A);front_tap(PAD_BUTTON_A);CHECK(!design_wait_transition());
 front_tap(PAD_BUTTON_A);CHECK(port_front_design_panel()==DESIGN_PANEL_NONE);CHECK(port_front_design_transition_active());
 CHECK(!design_wait_transition());
 puts("PASS: palette, help, file handoff, name fade, cancelled confirmation and timed save");fflush(stdout);
 CHECK(!design_wait_ui());CHECK(!port_front_click(16,16));CHECK(!design_wait_transition());
 front_tap(PAD_KEY_DOWN);front_tap(PAD_KEY_DOWN);front_tap(PAD_BUTTON_A);CHECK(port_front_design_panel()==DESIGN_PANEL_FILL);
 front_tap(PAD_KEY_DOWN);front_tap(PAD_BUTTON_A);CHECK(!design_wait_transition());front_tap(PAD_KEY_LEFT);front_tap(PAD_BUTTON_A);
 CHECK(port_front_design_transition_active());front_tap(PAD_BUTTON_B);CHECK(!design_wait_transition());
 DesignMapRecord unchanged;f=fopen(path,"rb");CHECK(f);CHECK(fread(&unchanged,1,sizeof unchanged,f)==sizeof unchanged);fclose(f);CHECK(!memcmp(&saved,&unchanged,sizeof saved));
 DesignMapRecord map={.width=16,.height=12,.playerCount=2,.armyColours={0,1,2},.unk_4ca=1};
 memcpy(map.name,"TEST",4);for(unsigned i=0;i<16*12;++i)map.tileCodes[i]=3;
 map.units[0]=UNIT_INFANTRY;map.units[1]=(1<<6)|UNIT_MECH;
 CHECK(port_retail_design_record_valid(&map));f=fopen(fixture,"wb");CHECK(f);CHECK(fwrite(&map,1,sizeof map,f)==sizeof map);fclose(f);
 CHECK(!design_wait_ui());CHECK(!port_front_click(16,16));CHECK(!design_wait_transition());
 front_tap(PAD_BUTTON_A);front_tap(PAD_BUTTON_A);CHECK(!design_wait_transition());CHECK(port_front_design_panel()==DESIGN_PANEL_LOAD);
 front_tap(PAD_KEY_DOWN);front_tap(PAD_BUTTON_A);CHECK(!design_wait_transition());front_tap(PAD_KEY_LEFT);front_tap(PAD_BUTTON_A);
 CHECK(port_front_design_transition_active());CHECK(!design_wait_transition());CHECK(port_front_design_panel()==DESIGN_PANEL_NONE);
 CHECK(port_front_input(PAD_BUTTON_SELECT)==PORT_FRONT_LAUNCH_DESIGN);CHECK(!port_front_prepare_design_battle());CHECK(port_battle_is_design());
 CHECK(MAP_STATE->units[1].type==UNIT_INFANTRY && MAP_STATE->units[65].type==UNIT_MECH);
 u16 cells[16*12];memcpy(cells,MAP_STATE->mapTiles->mapCells,sizeof cells);
 port_turn_start_battle();CHECK(port_match_start() && port_turn_end());CHECK(port_match_yield());
 MAP_STATE->mapTiles->mapCells[0]=0;port_match_reset();port_front_return_to_design();
 CHECK(!port_front_input(PAD_BUTTON_B));CHECK(port_front_screen()==PORT_FRONT_DESIGN);CHECK(!port_front_input(0));
 CHECK(!port_front_draw(pixels));CHECK(!port_front_draw_top(pixels));
 CHECK(port_front_input(PAD_BUTTON_SELECT)==PORT_FRONT_LAUNCH_DESIGN);CHECK(!port_front_prepare_design_battle());
 CHECK(!memcmp(cells,MAP_STATE->mapTiles->mapCells,sizeof cells));CHECK(MAP_STATE->units[1].type==UNIT_INFANTRY && MAP_STATE->units[65].type==UNIT_MECH);
 CHECK(!runtime.failed);puts("PASS: timed fill, load, test battle, return and identical replay");return 0;
}

static int design_menu_snapshot(const char *name)
{
 char path[160];CHECK(!design_wait_ui());
 CHECK(!port_front_draw(pixels));snprintf(path,sizeof path,"build/native/design-parity-%s-lower.ppm",name);dump(path);
 CHECK(!port_front_draw_top(pixels));snprintf(path,sizeof path,"build/native/design-parity-%s-upper.ppm",name);dump(path);
 return 0;
}
static int design_menu_parity_checks(void)
{
 CHECK(!design_wait_ui());front_tap(PAD_BUTTON_B);CHECK(port_front_screen()==PORT_FRONT_DESIGN);
 CHECK(!port_front_click(16,16));CHECK(!design_wait_transition());CHECK(!design_menu_snapshot("menu"));
 /* The retail Help and Exit glyphs extend one pixel into the right
  * frame inset. The old label clip discarded their last column. */
 CHECK(!port_front_draw(pixels));
 CHECK(pixels[48*256+56]==0xffc5bdb4 && pixels[52*256+56]==0xffc5bdb4);
 CHECK(pixels[49*256+56]==0xff000000 && pixels[50*256+56]==0xff000000 && pixels[51*256+56]==0xff000000);
 CHECK(pixels[80*256+56]==0xff000000 && pixels[84*256+56]==0xff000000);
 /* Off-menu taps must not dismiss the current popup. */
 CHECK(!port_front_click(200,90));CHECK(port_front_design_panel()==DESIGN_PANEL_MENU);
 front_tap(PAD_BUTTON_A);CHECK(port_front_design_panel()==DESIGN_PANEL_FILE);CHECK(!design_menu_snapshot("file"));
 front_tap(PAD_BUTTON_A);CHECK(port_front_design_panel()==DESIGN_PANEL_FILE);CHECK(!design_menu_snapshot("no-data"));
 front_tap(PAD_KEY_DOWN);CHECK(port_front_design_selection()==0);front_tap(PAD_BUTTON_A);
 front_tap(PAD_KEY_DOWN);CHECK(port_front_design_selection()==1);front_tap(PAD_BUTTON_A);CHECK(!design_wait_transition());
 CHECK(port_front_design_panel()==DESIGN_PANEL_SAVE);CHECK(!design_menu_snapshot("save"));
 front_tap(PAD_BUTTON_B);CHECK(port_front_design_panel()==DESIGN_PANEL_FILE && port_front_design_selection()==0);
 front_tap(PAD_KEY_DOWN);front_tap(PAD_KEY_DOWN);front_tap(PAD_BUTTON_A);CHECK(!design_wait_transition());
 CHECK(port_front_design_panel()==DESIGN_PANEL_NAME);CHECK(!design_menu_snapshot("name-prompt"));
 front_tap(PAD_BUTTON_B);CHECK(!design_menu_snapshot("name-prompt-b"));
 front_tap(PAD_BUTTON_A);CHECK(!design_menu_snapshot("name-keyboard"));
 CHECK(!port_front_click(42,128));CHECK(!design_wait_transition());CHECK(port_front_design_panel()==DESIGN_PANEL_CONFIRM);
 front_tap(PAD_BUTTON_A);CHECK(!design_wait_transition());CHECK(port_front_design_panel()==DESIGN_PANEL_NONE);
 CHECK(!design_wait_ui());CHECK(!port_front_click(16,16));CHECK(!design_wait_transition());CHECK(port_front_design_panel()==DESIGN_PANEL_MENU);
 front_tap(PAD_KEY_DOWN);front_tap(PAD_BUTTON_A);CHECK(port_front_design_panel()==DESIGN_PANEL_HELP);CHECK(!design_menu_snapshot("help1"));
 CHECK(!port_front_click(240,144));CHECK(!design_menu_snapshot("help2"));
 CHECK(!port_front_click(240,176));CHECK(port_front_design_panel()==DESIGN_PANEL_NONE);
 CHECK(!design_wait_ui());CHECK(!port_front_click(16,16));CHECK(!design_wait_transition());
 front_tap(PAD_KEY_DOWN);front_tap(PAD_KEY_DOWN);front_tap(PAD_BUTTON_A);CHECK(port_front_design_panel()==DESIGN_PANEL_FILL);CHECK(!design_menu_snapshot("fill"));
 front_tap(PAD_BUTTON_A);CHECK(!design_wait_transition());CHECK(port_front_design_panel()==DESIGN_PANEL_CONFIRM);CHECK(!design_menu_snapshot("fill-confirm"));
 front_tap(PAD_BUTTON_A);CHECK(port_front_design_panel()==DESIGN_PANEL_FILL);
 puts("PASS: retail B copy, outside tap, empty Load dialogue, Save, Help Next/Back and Fill confirmation");return 0;
}

static int design_toolbar_checks(void)
{
 u32 previous[32*256];
 CHECK(!design_wait_ui());
 for(unsigned button=1;button<8;++button){
  memcpy(previous,pixels,sizeof(previous));
  CHECK(!port_front_click((int)button*32+16,16));
  CHECK(!port_front_draw(pixels));
  CHECK(memcmp(previous,pixels,sizeof(previous)));
  if(button==4 || button==7){
   CHECK(!design_wait_ui());
   CHECK(!port_front_click(16,35));
   CHECK(!design_wait_ui());
  }
 }
 CHECK(!port_front_click(16,16));
 CHECK(!design_wait_ui());dump("build/native/design-room-toolbar-menu.ppm");
 front_tap(PAD_BUTTON_B);
 CHECK(port_front_screen()==PORT_FRONT_DESIGN);
 return 0;
}

/* Focused retail toolbar replay: capture the same eight states as the
 * melonDS touch replay, including the actual four-row Menu and palette pages. */
static int design_toolbar_ui_checks(void)
{
 CHECK(!design_wait_ui());
 for(unsigned button=1;button<8;++button){
  CHECK(!port_front_click(button*32+16,16));CHECK(!design_wait_ui());
  char path[128];snprintf(path,sizeof path,"build/native/design-toolbar-ui-%u.ppm",button);dump(path);
  if(button==4 || button==7){
   CHECK(port_front_design_panel()==(button==4?DESIGN_PANEL_UNITS:DESIGN_PANEL_TERRAIN));
   CHECK(!port_front_click(button==4?242:240,button==4?118:110));CHECK(!design_wait_transition());
   front_tap(PAD_BUTTON_X);CHECK(!design_wait_transition());
   front_tap(PAD_BUTTON_B);CHECK(!design_wait_ui());CHECK(port_front_design_panel()==DESIGN_PANEL_NONE);
  }else{
   u32 selected[32*256];memcpy(selected,pixels,sizeof selected);
   CHECK(!port_front_click(button*32+16,16));CHECK(!port_front_draw(pixels));
   CHECK(memcmp(selected,pixels,sizeof selected)); /* repeated press clears highlight */
  }
 }
 CHECK(!port_front_click(16,16));CHECK(!design_wait_ui());CHECK(port_front_design_panel()==DESIGN_PANEL_MENU);
 dump("build/native/design-toolbar-ui-0.ppm");
 front_tap(PAD_KEY_UP);CHECK(port_front_design_selection()==3);
 front_tap(PAD_KEY_DOWN);CHECK(port_front_design_selection()==0);
 CHECK(!port_front_click(128,8));CHECK(port_front_design_panel()==DESIGN_PANEL_NONE);
 puts("PASS: eight toolbar controls, repeated selection, palette colour navigation, four-row menu and touch Cancel");return 0;
}

static int design_drag_check(void)
{
 const char *directory=getenv("AWDS_DESIGN_DIR");
 if(!directory || !*directory)return 0;
 /* The retail palette starts Plain, Road, Woods. */
 CHECK(!design_wait_ui());
 CHECK(!port_front_click(240,16));
 CHECK(!design_wait_ui());
 CHECK(!port_front_click(80,30));
 CHECK(!design_wait_ui());

 int start=-1,end=-1,screen_y=-1,row=-1;
 for(int y=50;y<145 && screen_y<0;++y){
  int x1=-1,x2=-1,tile_row=-1;
  for(int x=32;x<224;++x){
   int tx,ty;
   if(!port_camera_screen_tile(x,y,30,20,&tx,&ty))continue;
   if(tx==5){x1=x;tile_row=ty;}
   if(tx==9 && ty==tile_row)x2=x;
  }
  if(x1>=0 && x2>=0){start=x1;end=x2;screen_y=y;row=tile_row;}
 }
 CHECK(screen_y>=0);
 CHECK(!port_front_pointer(&(PortPointerEvent){PORT_POINTER_PRESS,start,screen_y}));
 CHECK(!port_front_pointer(&(PortPointerEvent){PORT_POINTER_DRAG,end,screen_y}));
 CHECK(!port_front_pointer(&(PortPointerEvent){PORT_POINTER_RELEASE,end,screen_y}));
 front_tap(PAD_BUTTON_X);
 char path[1024];
 CHECK(snprintf(path,sizeof(path),"%s/awds-design-new-1.map",directory)<(int)sizeof(path));
 FILE *file=fopen(path,"rb");
 CHECK(file);
 DesignMapRecord draft;
 size_t size=fread(&draft,1,sizeof(draft),file);
 fclose(file);
 CHECK(size==sizeof(draft) && draft.width==30 && draft.height==20);
 for(int x=5;x<=9;++x)CHECK(draft.tileCodes[row*30+x]==134 || draft.tileCodes[row*30+x]==135);
 /* Restore the default brush, waiting for both original transitions. */
 CHECK(!port_front_click(240,16));CHECK(!design_wait_transition());
 CHECK(!port_front_click(16,35));CHECK(!design_wait_transition());
 return 0;
}

static int versus_pointer_check(void)
{
 port_front_intro_enable(0);
 port_front_setup_enable(1);
 port_front_dual(1);
 CHECK(!port_front_init());
 front_tap(PAD_BUTTON_A);
 for(unsigned frame=0;frame<20;++frame)CHECK(!port_front_draw(pixels));
 front_tap(PAD_KEY_DOWN);
 front_tap(PAD_KEY_DOWN);
 front_tap(PAD_BUTTON_A);
 for(unsigned frame=0;frame<20;++frame)CHECK(!port_front_draw(pixels));
 front_tap(PAD_BUTTON_A);
 front_tap(PAD_BUTTON_A);
 CHECK(port_front_screen()==PORT_FRONT_MAPS);
 CHECK(!port_front_pointer(&(PortPointerEvent){PORT_POINTER_PRESS,10,45}));
 CHECK(!port_front_pointer(&(PortPointerEvent){PORT_POINTER_DRAG,80,45}));
 CHECK(!port_front_pointer(&(PortPointerEvent){PORT_POINTER_RELEASE,80,45}));
 CHECK(port_front_screen()==PORT_FRONT_MAPS && port_front_map_id()==10);
 CHECK(!port_front_pointer(&(PortPointerEvent){PORT_POINTER_PRESS,80,45}));
 CHECK(!port_front_pointer(&(PortPointerEvent){PORT_POINTER_RELEASE,80,45}));
 CHECK(port_front_screen()==PORT_FRONT_CO_SETUP);
 port_front_close();
 puts("PASS: Versus list drag highlights a map, and a separate tap confirms it");
 return 0;
}

static int attack_target_checks(void)
{
 static u32 background[256*192];
 PortCombatForecast forecast;
 CHECK(!port_map_view_init());
 CHECK(Unit_Create(5,5,UNIT_ROCKETS));
 MAP_STATE->currentPlayer=2;
 CHECK(Unit_Create(5,2,UNIT_INFANTRY));
 CHECK(Unit_Create(8,5,UNIT_RECON));
 CHECK(Unit_Create(5,8,UNIT_FIGHTER));
 CHECK(Unit_Create(5,6,UNIT_INFANTRY));
 MAP_STATE->currentPlayer=1;
 Map_RebuildUnitTiles();
 MAP_STATE->cursorX=5;
 MAP_STATE->cursorY=5;
 tap(PAD_BUTTON_A);
 CHECK(port_battle_selection_active());
 tap(PAD_BUTTON_A);
 CHECK(port_menu_active() && port_battle_destination_can_fire());
 choose(0);
 CHECK(port_battle_targeting_active() && !port_menu_active());
 CHECK(MAP_STATE->cursorX==5 && MAP_STATE->cursorY==2);
 CHECK(port_battle_forecast(&forecast) && forecast.defender==65);
 CHECK(!port_map_camera_draw_current(background));
 memcpy(pixels,background,sizeof(background));
 port_battle_draw_field_hud(pixels,1);
 CHECK(memcmp(pixels,background,sizeof(background)));
 tap(PAD_KEY_RIGHT);
 CHECK(MAP_STATE->cursorX==8 && MAP_STATE->cursorY==5);
 CHECK(port_battle_forecast(&forecast) && forecast.defender==66);
 tap(PAD_KEY_DOWN);
 CHECK(MAP_STATE->cursorX==5 && MAP_STATE->cursorY==2);
 tap(PAD_KEY_UP);
 CHECK(MAP_STATE->cursorX==8 && MAP_STATE->cursorY==5);
 tap(PAD_KEY_LEFT);
 CHECK(MAP_STATE->cursorX==5 && MAP_STATE->cursorY==2);
 tap(PAD_BUTTON_B);
 CHECK(!port_battle_targeting_active() && port_battle_selection_active());
 puts("PASS: Fire HUD, legal-target cycling, wraparound and cancel");
 return 0;
}

static int selected_unit_hud_checks(void)
{
 static u32 field[256*192],selected_top[256*192];

 CHECK(!port_map_view_init());
 MapUnit *unit=Unit_Create(5,5,UNIT_RECON);
 CHECK(unit);
 unit->hp=67;
 unit->fuel=72;
 MAP_STATE->day=3;
 MAP_TILE_AT(5,5)=TERRAIN_ROAD;
 Map_RebuildUnitTiles();
 MAP_STATE->cursorX=5;
 MAP_STATE->cursorY=5;
 CHECK(!port_map_camera_draw_current(field));
 port_battle_draw_top(pixels);
 dump("build/native/upper-recon-retail-layout.ppm");
 /* The retail day glyph uses a 16x32 sprite. Check the digit region
  * independently of the position of individual strokes. */
 unsigned day_ink=0;
 for(unsigned y=0;y<32;++y)
  for(unsigned x=238;x<254;++x)if((pixels[y*256+x]&0xffffff)<0x202020)++day_ink;
 CHECK(day_ink>45);
 for(unsigned line=0;line<3;++line){
  unsigned dark=0;
  for(unsigned y=136+line*16;y<152+line*16;++y)
   for(unsigned x=8;x<88;++x)if((pixels[y*256+x]&0xffffff)<0x303030)++dark;
  CHECK(dark>15);
 }

 memcpy(pixels,field,sizeof(field));
 port_battle_draw_field_hud(pixels,1);
 CHECK(memcmp(pixels,field,sizeof(field)));
 tap(PAD_BUTTON_A);
 CHECK(port_battle_selected_unit_slot()==1);
 memcpy(pixels,field,sizeof(field));
 port_battle_draw_field_hud(pixels,1);
 CHECK(!memcmp(pixels,field,sizeof(field)));
 port_battle_draw_field_hud(pixels,0);
 CHECK(memcmp(pixels,field,sizeof(field)));

 port_battle_draw_top(selected_top);

 MAP_STATE->cursorX=6;
 port_battle_draw_top(pixels);
 CHECK(!memcmp(pixels,selected_top,sizeof(selected_top)));
 unit->hp=42;
 port_battle_draw_top(pixels);
 CHECK(memcmp(pixels,selected_top,sizeof(selected_top)));
 tap(PAD_BUTTON_B);
 CHECK(!port_battle_selected_unit_slot());
 port_battle_draw_top(pixels);
 CHECK(memcmp(pixels,selected_top,sizeof(selected_top)));
 memcpy(pixels,field,sizeof(field));
 port_battle_draw_field_hud(pixels,1);
 CHECK(memcmp(pixels,field,sizeof(field)));
 puts("PASS: selected unit owns upper intel, dual lower HUD hides and restores");
 return 0;
}

static int battle_pointer_checks(void)
{
 CHECK(!port_map_view_init());
 MAP_STATE->cursorX=5;
 MAP_STATE->cursorY=5;
 CHECK(Unit_Create(5,5,UNIT_INFANTRY));
 Map_RebuildUnitTiles();
 CHECK(!port_map_camera_draw_current(pixels));
 int x,y,next_x,next_y;
 port_map_camera_point(5*16+8,5*16+8,&x,&y);
 port_map_camera_point(6*16+8,5*16+8,&next_x,&next_y);
 port_battle_pointer(&(PortPointerEvent){PORT_POINTER_PRESS,x,y});
 port_battle_pointer(&(PortPointerEvent){PORT_POINTER_RELEASE,x,y});
 CHECK(port_battle_selection_active());
 port_battle_pointer(&(PortPointerEvent){PORT_POINTER_PRESS,x,y});
 port_battle_pointer(&(PortPointerEvent){PORT_POINTER_DRAG,next_x,next_y});
 port_battle_pointer(&(PortPointerEvent){PORT_POINTER_RELEASE,next_x,next_y});
 CHECK(MAP_STATE->cursorX==6 && MAP_STATE->cursorY==5);
 CHECK(port_battle_selection_active() && !port_menu_active() && !port_battle_motion_active());
 port_battle_pointer(&(PortPointerEvent){PORT_POINTER_PRESS,next_x,next_y});
 port_battle_pointer(&(PortPointerEvent){PORT_POINTER_RELEASE,next_x,next_y});
 for(unsigned tick=0;tick<20 && port_battle_motion_active();++tick)port_battle_input(0);
 CHECK(port_menu_active());
 port_menu_draw(pixels);
 MenuButton *button=gMenuCursor->selected;
 CHECK(button && button->width>0 && button->height>0);
 x=button->x+1;
 y=button->y+1;
 port_battle_pointer(&(PortPointerEvent){PORT_POINTER_PRESS,x,y});
 port_battle_pointer(&(PortPointerEvent){PORT_POINTER_RELEASE,x,y});
 CHECK(!port_menu_active());
 puts("PASS: battle pointer selects a unit, drags without committing, and confirms a popup");
 return 0;
}

static int retail_result_checks(void)
{
 static u32 lower[256*192];
 CHECK(!port_front_init());
 port_task_destroy_all(&runtime);port_memory_reset();port_task_init(&runtime);port_event_prepare();
 starting_map=0x2d;CHECK(!port_task_start(&runtime,starting_prepare));port_input_init();
 CHECK(!port_map_view_init());
 MAP_STATE->gameMode=GAME_MODE_VERSUS;MAP_STATE->day=1;
 MAP_STATE->players[1].controller=MAP_STATE->players[2].controller=PLAYER_CONTROLLER_HUMAN;
 CHECK(port_co_set_pair(1,CO_JAKE,CO_RACHEL));
 CHECK(port_co_set_pair(2,CO_SASHA,CO_COLIN));
 CHECK(port_match_start());
 port_match_result_enable(1);
 MAP_STATE->currentPlayer=2;
 CHECK(port_match_yield() && port_match_finished() && port_match_winner()==1);
 CHECK(port_front_result_music()==20);
 CHECK(!port_match_input(0));
 port_match_draw(lower);port_match_draw_upper(pixels);
 /* Victory quotes, not the white entry frame of WIN/LOSE. */
 CHECK(lower[0]!=0xffffffff || pixels[0]!=0xffffffff);
 CHECK(!port_match_input(PAD_BUTTON_A));CHECK(!port_match_input(0));
 for(unsigned frame=1;frame<180;++frame){port_match_draw(lower);port_match_draw_upper(pixels);CHECK(!runtime.failed);}
 dump("build/native/retail-victory-upper.ppm");memcpy(pixels,lower,sizeof(pixels));dump("build/native/retail-victory-lower.ppm");
 CHECK(!port_match_input(PAD_BUTTON_A));CHECK(!port_match_input(0));
 port_match_draw(lower);port_match_draw_upper(pixels);
 CHECK(lower[0]==0xffffffff && pixels[0]==0xffffffff);
 CHECK(!port_match_input(PAD_BUTTON_A));CHECK(!port_match_input(0));
 for(unsigned frame=1;frame<140;++frame){port_match_draw(lower);port_match_draw_upper(pixels);CHECK(!runtime.failed);}
 dump("build/native/retail-winlose-upper.ppm");memcpy(pixels,lower,sizeof(pixels));dump("build/native/retail-winlose-lower.ppm");
 CHECK(!port_match_input(PAD_BUTTON_A));CHECK(!port_match_input(0));
 for(unsigned frame=0;frame<140;++frame){port_match_draw(lower);port_match_draw_upper(pixels);CHECK(!runtime.failed);}
 dump("build/native/retail-results-stats-upper.ppm");memcpy(pixels,lower,sizeof(pixels));dump("build/native/retail-results-stats-lower.ppm");
 static u32 first_player_stats[256*192];memcpy(first_player_stats,lower,sizeof(lower));
 CHECK(!port_match_input(PAD_KEY_RIGHT));CHECK(!port_match_input(PAD_KEY_DOWN));port_match_draw(lower);
 CHECK(memcmp(lower,first_player_stats,sizeof(lower)));CHECK(port_match_input(PAD_BUTTON_A));
 /* A CPU victory over the last human skips the quote screen, as retail does. */
 MAP_STATE->players[1].controller=PLAYER_CONTROLLER_AI;MAP_STATE->players[2].controller=PLAYER_CONTROLLER_HUMAN;
 port_front_result_reset();CHECK(!port_front_result_start(1));
 CHECK(port_front_result_draw(lower,0)==1 && port_front_result_draw(pixels,1)==1);
 CHECK(lower[0]==0xffffffff && pixels[0]==0xffffffff);
 CHECK(!port_front_result_input(0));
 for(unsigned frame=1;frame<140;++frame)CHECK(port_front_result_draw(lower,0)==1);
 CHECK(!port_front_result_input(PAD_BUTTON_A));CHECK(!port_front_result_input(0));
 for(unsigned frame=0;frame<140;++frame)CHECK(port_front_result_draw(lower,0)==1);
 CHECK(port_front_result_input(PAD_BUTTON_A));
 MAP_STATE->players[1].controller=PLAYER_CONTROLLER_HUMAN;

 /* Campaign results pass through the same original victory presentation
  * before the existing score and experience page. */
 MAP_STATE->gameMode=GAME_MODE_CAMPAIGN;
 unsigned result_map=MAP_STATE->unk_1c4->mapId;
 MAP_STATE->unk_1c4->mapId=MAP_CAMPAIGN_FIRST+8;
 CHECK(port_front_result_music()==21);
 MAP_STATE->unk_1c4->mapId=result_map;
 port_front_result_reset();
 CHECK(!port_front_result_start(1));
 for (unsigned frame=0;frame<120;++frame) CHECK(port_front_result_draw(pixels,0)==1);
 CHECK(!port_front_result_input(0));
 CHECK(!port_front_result_input(PAD_BUTTON_A));
 CHECK(!port_front_result_input(0));
 for (unsigned frame=0;frame<140;++frame) CHECK(port_front_result_draw(pixels,0)==1);
 CHECK(!port_front_result_input(PAD_BUTTON_A) && !port_front_result_scorecard());
 CHECK(!port_front_result_input(0));
 for (unsigned frame=0;frame<25;++frame) CHECK(port_front_result_draw(pixels,0)==1);
 CHECK(!port_front_result_input(PAD_BUTTON_A) && port_front_result_scorecard());
 CHECK(!port_front_result_score_ready());
 CHECK(!port_front_result_input(0));
 for (unsigned frame=0;frame<35;++frame) CHECK(!port_front_result_input(0));
 memset(pixels,0,sizeof(pixels));
 port_front_result_draw_score(pixels);
 dump("build/native/campaign-tally-active.ppm");
 CHECK(!port_front_result_input(PAD_BUTTON_A) && port_front_result_score_ready());
 CHECK(!port_front_result_input(PAD_BUTTON_A));
 CHECK(!port_front_result_input(0));
 CHECK(port_front_result_input(PAD_BUTTON_A));
 memset(pixels,0,sizeof(pixels));
 port_front_result_draw_score(pixels);
 dump("build/native/campaign-tally-final.ppm");
 port_match_result_enable(0);
 port_front_close();
 puts("PASS: original Versus and Campaign win/lose, victory pair portraits/quotes, and result navigation");
 return 0;
}

static int power_highlight_timing_checks(void)
{
 int CoPowerCost(int,int);
 CHECK(!port_front_init());
 CHECK(!port_map_view_init());
 CHECK(port_co_select(1,CO_JAKE));
 for (unsigned x=2;x<12;++x) CHECK(Unit_Create(x,5,UNIT_INFANTRY));
 Map_RebuildUnitTiles();
 MAP_STATE->visualMode=VISUAL_A;
 port_power_present_enable(1);
 MAP_STATE->players[1].front.charge=CoPowerCost(1,0);
 CHECK(port_power_activate(POWER_CO));
 unsigned frame;
 for (frame=0;port_power_present_active() && frame<160;++frame) {
  port_map_animation_tick(frame);
  port_power_present_input(frame==16?PAD_BUTTON_B:0);
  if (port_power_present_active()) CHECK(port_power_present_draw(pixels)==1);
  if (frame==36) dump("build/native/power-overlapping-highlights.ppm");
 }
 CHECK(frame>50 && frame<100 && !runtime.failed);
 port_power_present_enable(0);
 port_front_close();
 puts("PASS: ten power highlights overlap at the original five-frame cadence");
 return 0;
}

static int active_power_glow_checks(void)
{
 static u32 normal[256*192];
 CHECK(!port_map_view_init());
 CHECK(port_co_select(1,CO_JAKE));
 CHECK(Unit_Create(5,5,UNIT_TANK));
 Map_RebuildUnitTiles();
 port_map_animation_tick(28);
 CHECK(!port_map_camera_draw_current(normal));
 MAP_STATE->players[1].front.powerState=POWER_CO;
 CHECK(!port_map_camera_draw_current(pixels));
 CHECK(memcmp(normal,pixels,sizeof(pixels)));
 dump("build/native/unit-active-power-glow.ppm");
 MAP_STATE->players[1].front.powerState=0;
 CHECK(!port_map_camera_draw_current(pixels));
 CHECK(!memcmp(normal,pixels,sizeof(pixels)));
 puts("PASS: original active-power glow appears and clears with power state");
 return 0;
}

static int repeated_tag_checks(void)
{
 int SuperPowerCost(int,int);
 CHECK(!port_front_init());
 CHECK(!port_map_view_init());
 CHECK(port_co_set_pair(1,CO_JAKE,CO_RACHEL));
 CHECK(port_co_set_pair(2,CO_SASHA,CO_COLIN));
 MapUnit *own=Unit_Create(5,5,UNIT_TANK);
 MAP_STATE->currentPlayer=2;
 MapUnit *enemy=Unit_Create(6,5,UNIT_TANK);
 MAP_STATE->currentPlayer=1;
 CHECK(own && enemy);
 Map_RebuildUnitTiles();
#ifdef AWDS_RETAIL_AI_INTEGRATION
 int PortRetailAi_DiveViewInit(void);
 int PortRetailAi_ServiceViewInit(void);
 CHECK(PortRetailAi_DiveViewInit() && PortRetailAi_ServiceViewInit());
#endif
 MAP_STATE->cursorX=own->x;
 MAP_STATE->cursorY=own->y;
 port_battle_draw_top(pixels);
 port_menu_open_battle();
 choose(1);
 choose(0);
 port_menu_draw(pixels);
 port_menu_close();
 port_match_set_property(2,2,TERRAIN_BASE,1);
 Map_RebuildUnitTiles();
 CHECK(port_production_open(2,2));
 port_menu_open_factory();
 port_menu_draw(pixels);
 CHECK(port_menu_draw_upper(pixels));
 port_menu_close();
 MAP_STATE->visualMode=VISUAL_A;
 port_power_present_enable(1);
 for (unsigned cycle=0;cycle<12;++cycle) {
  MAP_STATE->currentPlayer=cycle%2+1;
  MAP_STATE->currentUnitBase=(MAP_STATE->currentPlayer-1)*64;
  Player *player=&MAP_STATE->players[MAP_STATE->currentPlayer];
  void Player_EndPower(int);
  Player_EndPower(MAP_STATE->currentPlayer);
  player->tagPowerHalf=0;
  player->front.charge=SuperPowerCost(MAP_STATE->currentPlayer,0);
  player->back.charge=SuperPowerCost(MAP_STATE->currentPlayer,1);
  own->hp=enemy->hp=100;
  CHECK(port_power_activate(3));
  for (unsigned half=0;half<2;++half) {
   unsigned frame;
   for (frame=0;port_power_present_active() && frame<2000;++frame) {
    port_power_present_input(frame>32 && !(frame&1)?PAD_BUTTON_A:0);
    if (port_power_present_active()) CHECK(port_power_present_draw(pixels)>=0);
   }
   CHECK(frame<2000 && !runtime.failed);
   if (!half) CHECK(port_co_swap());
  }
 }
 void Player_EndPower(int);
 Player_EndPower(MAP_STATE->currentPlayer);
 MAP_STATE->players[MAP_STATE->currentPlayer].tagPowerHalf=0;
 CHECK(port_co_swap());
 for (unsigned frame=0;port_power_present_active() && frame<500;++frame) {
  port_power_present_input(frame>32 && !(frame&1)?PAD_BUTTON_A:0);
  if (port_power_present_active()) CHECK(port_power_present_draw(pixels)>=0);
 }
 CHECK(!port_power_present_active() && !runtime.failed);
 port_power_present_enable(0);
 port_front_close();
 puts("PASS: 12 repeated Dual Strikes with Jake/Rachel and Sasha/Colin");
 return 0;
}

static int co_field_presentation_checks(void)
{
 int SuperPowerCost(int,int);
 CHECK(!port_front_init());
 CHECK(!port_map_view_init());
 MAP_STATE->visualMode=VISUAL_A;
 port_power_present_enable(1);
 CHECK(port_co_set_pair(1,CO_JAKE,CO_RACHEL));
 CHECK(port_co_swap());
 CHECK(port_power_swap_active() && MAP_STATE->currentPlayer==1);
 for (unsigned frame=0;port_power_swap_active() && frame<400;++frame) {
  port_power_present_input(frame>=120 && frame<128 && !(frame&1)?PAD_BUTTON_A:0);
  CHECK(port_power_present_draw(pixels)>=0);
  if (frame==100) dump("build/native/co-swap-quote.ppm");
  if (frame==174) dump("build/native/co-swap-cut-in.ppm");
 }
 CHECK(!port_power_present_active() && MAP_STATE->players[1].front.id==CO_RACHEL);
 CHECK(MAP_STATE->currentPlayer==2);
 for (unsigned frame=0;frame<200 && port_day_banner_active();++frame)
  port_day_banner_input(frame&1?PAD_BUTTON_A:0);
 CHECK(port_turn_end() && MAP_STATE->currentPlayer==1);
 for (unsigned frame=0;frame<200 && port_day_banner_active();++frame)
  port_day_banner_input(frame&1?PAD_BUTTON_A:0);

 const unsigned powers[]={CO_OLAF,CO_RACHEL,CO_VON_BOLT};
 MapUnit *own=Unit_Create(4,5,UNIT_INFANTRY);
 MAP_STATE->currentPlayer=2;
 MapUnit *enemy=Unit_Create(5,5,UNIT_TANK);
 MAP_STATE->currentPlayer=1;
 CHECK(own && enemy);
 Map_RebuildUnitTiles();
 for (unsigned i=0;i<ARRAY_COUNT(powers);++i) {
  CHECK(port_co_select(1,powers[i]));
  enemy->hp=100;
  MAP_STATE->players[1].front.charge=SuperPowerCost(1,0);
  CHECK(port_power_activate(POWER_SUPER));
  CHECK(enemy->hp<100);
  const unsigned hp=enemy->hp;
  unsigned frame;
  for (frame=0;port_power_present_active() && frame<1500;++frame) {
   port_power_present_input(0);
   CHECK(port_power_present_draw(pixels)==1);
   if (frame==30 || (i==2 && frame==390)) {
    char path[80];
    snprintf(path,sizeof(path),"build/native/co-power-%u-%u.ppm",powers[i],frame);
    dump(path);
   }
  }
  CHECK(frame<1500 && enemy->hp==hp && !runtime.failed);
 }
 CHECK(port_co_set_pair(1,CO_JAKE,CO_RACHEL));
 enemy->hp=100;
 MAP_STATE->players[2].tagPowerHalf=0;
 MAP_STATE->players[1].front.charge=SuperPowerCost(1,0);
 MAP_STATE->players[1].back.charge=SuperPowerCost(1,1);
 CHECK(port_power_activate(3));
 for (unsigned frame=0;port_power_present_active() && frame<1500;++frame) {
  port_power_present_input(frame==30?PAD_BUTTON_B:0);
  if (port_power_present_active()) CHECK(port_power_present_draw(pixels)==1);
 }
 CHECK(!port_power_present_active() && enemy->hp==100);
 CHECK(port_co_swap() && port_power_swap_active());
 CHECK(MAP_STATE->players[1].front.id==CO_RACHEL && enemy->hp==100);
 for (unsigned frame=0;port_power_present_active() && frame<1500;++frame) {
  port_power_present_input(frame>120 && !(frame&1)?PAD_BUTTON_A:0);
  if (port_power_present_active()) CHECK(port_power_present_draw(pixels)==1);
 }
 CHECK(!port_power_present_active() && enemy->hp<100);
 CHECK(MAP_STATE->currentPlayer==1 && MAP_STATE->players[1].tagPowerHalf==TAG_POWER_BACK);

 port_power_present_enable(0);
 port_front_close();
 puts("PASS: retail swap quote and cut-in, turn handoff, and battlefield power effects without duplicate damage");
 return 0;
}

#ifdef AWDS_RETAIL_AI_INTEGRATION
static int cpu_field_cursor_checks(void)
{
 CHECK(!port_map_view_init());
 MapUnit *unit=Unit_Create(5,5,UNIT_TANK);
 CHECK(unit);
 Map_RebuildUnitTiles();
 MAP_STATE->players[1].controller=PLAYER_CONTROLLER_AI;
 MAP_STATE->cursorX=8;
 MAP_STATE->cursorY=8;
 port_map_camera_follow(1);
 port_camera_prepare(-1);

 UnitAction action={0};
 action.action=AI_ACTION_WAIT;
 action.unitIndex=unit-MAP_STATE->units;
 action.fromX=action.x=unit->x;
 action.fromY=action.y=unit->y;
 action.fuelLeft=unit->fuel;
 action.rngState=gRngState;
 unsigned next;
 CHECK(PortRetailAi_PlayAction(&action,&next)==PORT_RETAIL_AI_WAIT);
 int x,y,targeting=0;
 CHECK(PortRetailAi_CursorPosition(&x,&y,&targeting)==1);
 CHECK(x==unit->x*16+8 && y==unit->y*16+8 && !targeting);

 memset(pixels,0,sizeof(pixels));
 port_feedback_cursor(pixels,16);
 unsigned ink=0;
 for (unsigned i=0;i<256*192;++i) if (pixels[i]) ++ink;
 CHECK(ink>0);
 MAP_STATE->mapTiles->unk_2338[MAP_TILE_INDEX(unit->x,unit->y)]=0;
 memset(pixels,0,sizeof(pixels));
 port_feedback_cursor(pixels,16);
 for (unsigned i=0;i<256*192;++i) CHECK(!pixels[i]);
 PortRetailAi_ResetPlayback();
 puts("PASS: CPU cursor follows visible actors and stays off fogged tiles");
 return 0;
}
#endif

static int production_cursor_checks(void)
{
 static u32 normal[256*192];
 void port_feedback_cursor(u32 *,unsigned);
 CHECK(!port_map_view_init());
 MAP_STATE->cursorX=5;
 MAP_STATE->cursorY=5;
 port_map_camera_follow(1);
 port_camera_prepare(-1);
 unsigned original=MAP_TILE_AT(5,5);
 MAP_TILE_AT(5,5)=TERRAIN_PLAIN;
 memset(normal,0,sizeof(normal));
 port_feedback_cursor(normal,16);
 const unsigned terrain[]={TERRAIN_BASE,TERRAIN_PORT,TERRAIN_AIRPORT};
 for (unsigned i=0;i<ARRAY_COUNT(terrain);++i) {
  MAP_TILE_AT(5,5)=terrain[i]|(1<<5);
  memset(pixels,0,sizeof(pixels));
  port_feedback_cursor(pixels,16);
  CHECK(memcmp(normal,pixels,sizeof(normal))!=0);
  if (!i) dump("build/native/production-wrench.ppm");

  MAP_TILE_AT(5,5)=terrain[i]|(2<<5);
  memset(pixels,0,sizeof(pixels));
  port_feedback_cursor(pixels,16);
  CHECK(memcmp(normal,pixels,sizeof(normal))==0);
 }
 MAP_TILE_AT(5,5)=original;
 puts("PASS: owned production tiles use the wrench cursor");
 return 0;
}

static unsigned pause_region_colours(unsigned x,unsigned y,unsigned width,unsigned height)
{
 u32 colours[32];
 unsigned count=0;
 for(unsigned py=y;py<y+height;++py)for(unsigned px=x;px<x+width;++px){
  u32 colour=pixels[py*256+px];
  unsigned i=0;
  while(i<count && colours[i]!=colour)++i;
  if(i==count){
   colours[count++]=colour;
   if(count==ARRAY_COUNT(colours))return count;
  }
 }
 return count;
}

static int intel_menu_checks(void)
{
 CHECK(!port_map_view_init());
 memset(pixels,0,sizeof(pixels));
 port_battle_draw_field_hud(pixels,1);
 unsigned hud_pixels=0;
 for (unsigned i=0;i<256*192;++i) if (pixels[i]) ++hud_pixels;
 CHECK(hud_pixels>0);
 memset(pixels,0,sizeof(pixels));
 port_menu_open_battle();
 port_battle_draw_field_hud(pixels,1);
 for (unsigned i=0;i<256*192;++i) CHECK(!pixels[i]);
 choose(1);
 CHECK(rows()==3);
 CHECK(!port_map_camera_draw_current(pixels));
 port_menu_draw(pixels);
 dump("build/native/intel-versus.ppm");
 CHECK(gMenuButtons[0].x==96 && gMenuButtons[0].y==24);
 CHECK(port_menu_pointer_row(97,25)==0);
 port_menu_choose_row(0,1);
 CHECK(rows()==1);
 CHECK(port_menu_pointer_row(240,176)==0 && port_menu_pointer_row(30,168)==-1);
 CHECK(!port_map_camera_draw_current(pixels));
 const u32 outside=pixels[12*256+20];
 port_menu_draw(pixels);
 CHECK(pixels[12*256+20]==outside);
 dump("build/native/intel-status.ppm");
 port_menu_choose_row(port_menu_pointer_row(240,176),1);
 CHECK(rows()==3 && gMenuCursor->selectedId==0);
 choose(2);
 CHECK(rows()==1);
 port_menu_draw(pixels);
 dump("build/native/intel-rules-lower.ppm");
 CHECK(port_menu_draw_upper(pixels));
 dump("build/native/intel-rules-upper.ppm");
 const unsigned funds=MAP_STATE->fundsPerProperty;
 tap(PAD_KEY_RIGHT);
 CHECK(MAP_STATE->fundsPerProperty==funds);
 tap(PAD_BUTTON_B);
 CHECK(rows()==3 && gMenuCursor->selectedId==2);
 port_menu_choose_row(port_menu_pointer_row(120,5),1);
 CHECK(rows()>=5);

 port_menu_close();
 MAP_STATE->gameMode=GAME_MODE_CAMPAIGN;
 port_menu_open_battle();
 choose(1);
 CHECK(rows()==2);
 choose(1); /* Unit stays disabled without any units. */
 CHECK(rows()==2 && gMenuCursor->selectedId==1);
 CHECK(Unit_Create(6,5,UNIT_INFANTRY));
 Map_RebuildUnitTiles();
 port_menu_close();
 port_menu_open_battle();
 choose(1);
 choose(1);
 CHECK(rows()==1);
 CHECK(!port_map_camera_draw_current(pixels));
 port_menu_draw(pixels);
 dump("build/native/intel-unit-roster.ppm");
 CHECK(port_menu_pointer_row(70,65)==0 && port_menu_pointer_row(240,176)>=32);
 tap(PAD_KEY_RIGHT);
 choose(0);
 CHECK(!port_menu_active() && MAP_STATE->cursorX==6 && MAP_STATE->cursorY==5);
 MAP_STATE->gameMode=GAME_MODE_VERSUS;
 port_menu_open_battle();
 CHECK(!port_map_camera_draw_current(pixels));
 port_menu_draw(pixels);
 CHECK(pause_region_colours(160,152,96,16)>=3);
 dump("build/native/pause-root.ppm");
 choose(3);
 CHECK(rows()==2 && gMenuCursor->selectedId==0);
 CHECK(!port_map_camera_draw_current(pixels));
 port_menu_draw(pixels);
 CHECK(pause_region_colours(0,144,48,48)>8);
 dump("build/native/pause-save-confirm.ppm");
 tap(PAD_BUTTON_B);
 CHECK(gMenuCursor->selectedId==3);
 choose(2);
 CHECK(!port_map_camera_draw_current(pixels));
 port_menu_draw(pixels);
 CHECK(pause_region_colours(160,152,96,16)>=3);
 dump("build/native/pause-options.ppm");
 choose(1);
 CHECK(rows()==2);
 CHECK(!port_map_camera_draw_current(pixels));
 port_menu_draw(pixels);
 CHECK(pause_region_colours(0,144,48,48)>8);
 dump("build/native/pause-yield-confirm.ppm");
 tap(PAD_BUTTON_B);
 choose(4);
 CHECK(rows()==2);
 CHECK(!port_map_camera_draw_current(pixels));
 port_menu_draw(pixels);
 CHECK(pause_region_colours(0,144,48,48)>8);
 dump("build/native/pause-exit-confirm.ppm");
 tap(PAD_BUTTON_B);
 CHECK(rows()==5 && gMenuCursor->selectedId==4);
 tap(PAD_BUTTON_B);
 CHECK(gMenuCursor->selectedId==2);
 port_menu_close();
 puts("PASS: retail pause panels, read-only Rules, roster hitboxes and parent selections");
 return 0;
}

#ifdef AWDS_RETAIL_AI_INTEGRATION
static int field_destruction_checks(int show_battle,int naval)
{
 int port_combat_attack(unsigned attacker,unsigned defender);
 CHECK(!port_map_view_init());
 port_cutscene_enable(show_battle);
 port_cutscene_map_transitions(0);
 MAP_STATE->visualMode = show_battle ? VISUAL_A : VISUAL_NONE;
 if(naval)MAP_TILE_AT(5,5)=MAP_TILE_AT(6,5)=TERRAIN_SEA;
 MapUnit *attacker = Unit_Create(5,5,naval?UNIT_SUB:UNIT_MEGATANK);
 MAP_STATE->currentPlayer = 2;
 MapUnit *defender = Unit_Create(6,5,naval?UNIT_LANDER:UNIT_INFANTRY);
 MAP_STATE->currentPlayer = 1;
 CHECK(attacker && defender);
 defender->hp = 1;
 Map_RebuildUnitTiles();
 CHECK(port_match_start());
 CHECK(port_combat_attack(attacker-MAP_STATE->units,defender-MAP_STATE->units));
 CHECK(!defender->type && port_cutscene_active()==show_battle && PortRetailAi_CaptureViewPending());
 for (unsigned frame=0; port_cutscene_active(); ++frame) {
  CHECK(frame < 1200 && port_cutscene_draw(pixels)>=0);
  CHECK(!port_match_finished());
 }
 CHECK(PortRetailAi_CaptureViewPending());
 CHECK(!port_match_finished());

 unsigned frames = 0, rendered = 0;
 while (PortRetailAi_CaptureViewPending()) {
  port_map_camera_follow(0);
  port_camera_prepare(-1);
  for (unsigned i = 0; i < 256*192; ++i) pixels[i] = 0xff123456;
  CHECK(PortRetailAi_CaptureViewDraw(pixels) >= 0);
  /* Ignore screen-wide flash and the black edges exposed by shake. */
  u32 background=pixels[24*256+24];
  for(unsigned y=25;y<168 && !rendered;++y)for(unsigned x=25;x<232;++x)
   if(pixels[y*256+x]!=background){
    rendered=1;
    dump(naval?"build/native/field-sinking.ppm":"build/native/field-destruction.ppm");
    break;
   }
  CHECK(++frames < 360);
 }
 CHECK(rendered && port_match_finished() && port_match_winner() == 1);
 printf("PASS: lethal combat with cutscenes %s draws the original map destruction before resolving the match\n", show_battle ? "on" : "off");
 return 0;
}
#endif

static int capture_no_visual_checks(void)
{
 const unsigned terrain[]={TERRAIN_CITY,TERRAIN_HQ};
 for(unsigned mode=0;mode<2;++mode)for(unsigned i=0;i<ARRAY_COUNT(terrain);++i){
  CHECK(!options_load_map(1));
  CHECK(port_match_start());
  if(mode)MAP_STATE->gameMode=GAME_MODE_CAMPAIGN;
  MAP_STATE->visualMode=VISUAL_NONE;
  MapUnit *unit=Unit_Create(6,5,UNIT_INFANTRY);
  CHECK(unit);
  unit->hp=100;
  port_match_set_property(6,5,terrain[i],2);
  MAP_STATE->currentPlayer=2;
  MAP_STATE->currentUnitBase=64;
  CHECK(Unit_Create(7,5,UNIT_INFANTRY));
  MAP_STATE->currentPlayer=1;
  MAP_STATE->currentUnitBase=0;
  Map_RebuildUnitTiles();
  CHECK(port_battle_select(6,5) && port_battle_support_action(8));
  CHECK(unit->captureProgress==10 && !PortRetailAi_CaptureViewPending());
  unit->flags&=~MAP_UNIT_WAITED;
  CHECK(port_battle_select(6,5) && port_battle_support_action(8));
  CHECK(!unit->captureProgress && !PortRetailAi_CaptureViewPending());
  CHECK(MAP_TILE_OWNER(MAP_TILE_AT(6,5))==1);
 }
#ifdef AWDS_RETAIL_AI_INTEGRATION
 void PortRetailAi_CaptureCommit(void);
 CHECK(!options_load_map(1));
 MAP_STATE->visualMode=VISUAL_NONE;
 MapUnit *unit=Unit_Create(6,5,UNIT_INFANTRY);
 CHECK(unit);
 unit->hp=100;
 port_match_set_property(6,5,TERRAIN_LAB,2);
 MAP_STATE->actingUnit=unit;
 MAP_STATE->actingUnitIndex=1;
 MAP_STATE->actingUnitDestX=6;
 MAP_STATE->actingUnitDestY=5;
 PortRetailAi_CaptureCommit();
 CHECK(unit->captureProgress==10 && !PortRetailAi_CaptureViewPending());
 PortRetailAi_CaptureCommit();
 CHECK(MAP_TILE_OWNER(MAP_TILE_AT(6,5))==1 && !PortRetailAi_CaptureViewPending());
#endif
 puts("PASS: No Visual capture progress and ownership update without animation");
 return 0;
}

/* Replay History from a scratch profile, with counters varied independently
 * of the user's actual save. Capture both native framebuffers for comparison. */
static int history_snapshot(const char *name){
 char path[128];CHECK(!port_front_draw(pixels));snprintf(path,sizeof(path),"build/native/history-%s-lower.ppm",name);dump(path);
 CHECK(!port_front_draw_top(pixels));snprintf(path,sizeof(path),"build/native/history-%s-upper.ppm",name);dump(path);return 0;
}
/* Compare the actual imported profile, not synthetic counters. */
static int history_retail_checks(void){
 CHECK(getenv("AWDS_RETAIL_SAVE"));CHECK(port_retail_progress_load(0));
 PlayRecords original=gPlayRecords;
 port_front_dual(1);port_front_intro_enable(0);CHECK(!port_front_init());
 front_tap(PAD_BUTTON_A);for(unsigned i=0;i<150;++i)CHECK(!port_front_draw(pixels));
 front_tap(PAD_KEY_RIGHT);for(unsigned i=0;i<32;++i)CHECK(!port_front_draw(pixels));
 CHECK(port_front_page()==6);front_tap(PAD_KEY_DOWN);front_tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_HISTORY);
 const char *names[]={"retail-all","retail-units","retail-foes","retail-items"};
 for(unsigned i=0;i<4;++i){CHECK(port_front_history_tab()==i);CHECK(!history_snapshot(names[i]));if(i<3)front_tap(PAD_BUTTON_R);}
 front_tap(PAD_BUTTON_B);CHECK(port_front_page()==6);CHECK(!memcmp(&original,&gPlayRecords,sizeof(original)));CHECK(!runtime.failed);
 port_front_close();puts("PASS: retail profile History tabs and unchanged play records");return 0;
}
static int war_snapshot(const char *name){
 char path[128];CHECK(!port_front_draw(pixels));snprintf(path,sizeof(path),"build/native/war-%s-lower.ppm",name);dump(path);
 CHECK(!port_front_draw_top(pixels));snprintf(path,sizeof(path),"build/native/war-%s-upper.ppm",name);dump(path);return 0;
}
static int war_room_checks(int retail){
 if(retail){CHECK(getenv("AWDS_RETAIL_SAVE"));CHECK(port_retail_progress_load(0));}
 else {memset(&gGameFlagsMid,0,sizeof(gGameFlagsMid));memset(&gPlayRecords,0,sizeof(gPlayRecords));}
 port_front_dual(1);port_front_intro_enable(0);CHECK(!port_front_init());
 front_tap(PAD_BUTTON_A);for(unsigned i=0;i<150;++i)CHECK(!port_front_draw(pixels));
 CHECK(port_front_page()==0);front_tap(PAD_KEY_DOWN);CHECK(port_front_selection()==1);front_tap(PAD_BUTTON_A);for(unsigned i=0;i<32;++i)CHECK(!port_front_draw(pixels));
 CHECK(port_front_page()==2);front_tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_WAR_ROOM);CHECK(port_front_war_map()==139);
 CHECK(!war_snapshot(retail?"retail-first":"first"));front_tap(PAD_KEY_DOWN);CHECK(port_front_war_position()==1);CHECK(!war_snapshot(retail?"retail-next":"next"));
 front_tap(PAD_KEY_UP);CHECK(port_front_war_map()==139);front_tap(PAD_BUTTON_R);CHECK(port_front_war_list()==1);CHECK(!war_snapshot(retail?"retail-r":"r"));
 front_tap(PAD_KEY_LEFT);CHECK(port_front_war_table()==3);CHECK(!war_snapshot(retail?"retail-rules":"rules"));front_tap(PAD_KEY_RIGHT);
 front_tap(PAD_BUTTON_R);CHECK(port_front_war_list()==2);front_tap(PAD_BUTTON_R);CHECK(port_front_war_list()==3);front_tap(PAD_BUTTON_R);CHECK(port_front_war_list()==0);
 front_tap(PAD_KEY_RIGHT);CHECK(port_front_war_table()==1);CHECK(!port_front_click(40,48));CHECK(port_front_war_table()==0);
 front_tap(PAD_BUTTON_X);CHECK(port_front_war_position()==7);front_tap(PAD_BUTTON_Y);CHECK(port_front_war_position()==0);
 CHECK(!port_front_click(150,90));CHECK(port_front_war_position()==1);CHECK(!port_front_click(150,74));CHECK(port_front_war_position()==0);
 /* Single-screen selector keeps the current map and rules while records toggle. */
 port_front_dual(0);CHECK(!port_front_screen_swap_allowed());
 CHECK(!port_front_war_records_visible());CHECK(!port_front_draw(pixels));
 dump("build/native/war-single-map-lower.ppm");
 /* Each compact retail D-pad changes the rules table, not category. */
 CHECK(!port_front_click(248,54));CHECK(port_front_war_table()==1 && port_front_war_list()==0);
 CHECK(!port_front_click(104,54));CHECK(port_front_war_table()==0 && port_front_war_list()==0);
 CHECK(!port_front_click(88,54));CHECK(port_front_war_list()==1 && port_front_war_table()==0);
 CHECK(!port_front_click(8,54));CHECK(port_front_war_list()==0);
 for(unsigned table=0;table<4;++table){
  CHECK(port_front_war_table()==table);CHECK(!port_front_draw(pixels));
  char path[128];snprintf(path,sizeof(path),"build/native/war-single-table-%u.ppm",table);dump(path);
  front_tap(PAD_KEY_RIGHT);
 }
 CHECK(port_front_war_table()==0);
 front_tap(PAD_BUTTON_R);CHECK(port_front_war_records_visible());
 CHECK(port_front_war_map()==139 && port_front_war_table()==0 && port_front_war_list()==0);
 CHECK(!port_front_draw(pixels));
 dump("build/native/war-single-records-lower.ppm");
 front_tap(PAD_KEY_DOWN);CHECK(port_front_war_position()==1 && port_front_war_records_visible());
 CHECK(!port_front_draw(pixels));
 front_tap(PAD_KEY_UP);CHECK(port_front_war_map()==139);
 front_tap(PAD_KEY_RIGHT);CHECK(port_front_war_table()==1 && port_front_war_records_visible());
 front_tap(PAD_KEY_LEFT);CHECK(port_front_war_table()==0);
 CHECK(!port_front_click(48,184));CHECK(!port_front_war_records_visible());
 front_tap(PAD_BUTTON_L);CHECK(port_front_war_list()==1);
 CHECK(!port_front_click(8,54));CHECK(port_front_war_list()==0);
 front_tap(PAD_BUTTON_X);CHECK(port_front_war_position()==5);
 front_tap(PAD_BUTTON_Y);CHECK(port_front_war_position()==0);
 CHECK(!port_front_click(18,106));CHECK(port_front_war_position()==1);
 CHECK(!port_front_click(18,90));CHECK(port_front_war_position()==0);
 port_front_dual(1);CHECK(port_front_screen_swap_allowed());

 port_front_input(0);CHECK(port_front_input(PAD_BUTTON_A)==PORT_FRONT_LAUNCH_WAR_ROOM);port_front_input(0);CHECK(port_front_screen()==PORT_FRONT_WAR_ROOM);
#ifdef AWDS_RETAIL_AI_INTEGRATION
 if(!retail){
  /* The linked catalogue must permit the same unlocked map in either layout. */
  front_tap(PAD_BUTTON_R);front_tap(PAD_BUTTON_R);front_tap(PAD_BUTTON_R);
  CHECK(port_front_war_list()==3);
  unsigned map=port_front_war_map();CHECK(port_war_second_map(map));
  gGameFlagsMid.value[10+map/8]|=1u<<(map%8);
  for(int dual=0;dual<=1;++dual){
   port_front_dual(dual);port_front_input(0);
   CHECK(port_front_input(PAD_BUTTON_A)==PORT_FRONT_LAUNCH_WAR_ROOM);
   port_front_input(0);CHECK(port_front_war_map()==map);
  }
 }
#endif
 front_tap(PAD_BUTTON_B);CHECK(port_front_page()==2);CHECK(port_front_screen()==PORT_FRONT_MODES);CHECK(!runtime.failed);
 port_front_close();puts("PASS: War Room entry, map lists, page and ruleset switching, touch, map launch request and return");return 0;
}
static unsigned war_test_rules,war_test_map=139;
static void war_prepare_test(void){if(port_war_prepare(war_test_map,war_test_rules))port_task_fault("War Room prepare");}
static int war_deploy_checks(void){
 CHECK(getenv("AWDS_RETAIL_SAVE"));CHECK(port_retail_progress_load(0));
 port_front_dual(1);port_front_intro_enable(0);CHECK(!port_front_init());
 port_task_destroy_all(&runtime);port_memory_reset();port_task_init(&runtime);port_event_prepare();
 CHECK(!port_task_start(&runtime,war_prepare_test));CHECK(!runtime.failed);
 CHECK(MAP_STATE->gameMode==GAME_MODE_WAR_ROOM && port_war_setup_active() && MAP_STATE->day==0);
 CHECK(MAP_STATE->players[1].controller==PLAYER_CONTROLLER_HUMAN && MAP_STATE->players[2].controller==PLAYER_CONTROLLER_AI);
 CHECK(MAP_STATE->players[1].front.id==CO_JAKE);
 CHECK(!port_map_view_init());port_map_camera_follow(1);port_input_init();
 CHECK(!port_map_camera_draw_current(pixels));port_battle_draw_field_hud(pixels,1);dump("build/native/war-v27-setup-lower.ppm");
 port_battle_draw_top(pixels);dump("build/native/war-v27-setup-upper.ppm");
 tap(PAD_BUTTON_A);CHECK(port_menu_active());CHECK(rows()==6);
 CHECK(!port_map_camera_draw_current(pixels));port_battle_draw_field_hud(pixels,1);port_menu_draw(pixels);dump("build/native/war-v27-popup-lower.ppm");
 choose(0);CHECK(port_front_war_picker_active());CHECK(!port_front_war_picker_draw(pixels,0));dump("build/native/war-v27-picker-lower.ppm");CHECK(!port_front_war_picker_draw(pixels,1));dump("build/native/war-v27-picker-upper.ppm");
 port_front_war_picker_input(0);CHECK(port_front_war_picker_input(PAD_BUTTON_A)==1);port_front_war_picker_input(0);
 CHECK(MAP_STATE->players[1].front.id==CO_JAKE && !port_front_war_picker_active());
 port_menu_open_battle();choose(rows()-1);CHECK(port_menu_active());choose(1);
 CHECK(!port_war_setup_active() && MAP_STATE->day==1 && MAP_STATE->currentPlayer==1);
 CHECK(!port_map_camera_draw_current(pixels));port_battle_draw_field_hud(pixels,1);dump("build/native/war-v27-turn1-lower.ppm");port_battle_draw_top(pixels);dump("build/native/war-v27-turn1-upper.ppm");
 CHECK(!runtime.failed);
 /* Synthetic result isolates record/coin writes from playing out a full match. */
 if(getenv("AWDS_WAR_TEST_WRITE")){
  CHECK(Unit_Create(MAP_STATE->cursorX,MAP_STATE->cursorY,UNIT_INFANTRY));Map_RebuildUnitTiles();
  MAP_STATE->players[1].unitsBuilt[UNIT_INFANTRY]=10;MAP_STATE->players[1].mostTurnKills=1;
  MAP_STATE->players[2].unitsBuilt[UNIT_INFANTRY]=10;
  port_cutscene_enable(0);MAP_STATE->players[2].unk_33=1;port_match_check();CHECK(port_match_finished()&&port_match_winner()==1);
  CHECK(port_war_record_result(1));CHECK(gPlayRecords.warRoomRecords[0][0][0].score==300&&gPlayRecords.warRoomRecords[0][0][0].days==1);
  CHECK(port_retail_progress_load(0));CHECK(gPlayRecords.warRoomRecords[0][0][0].score==300&&gPlayRecords.warRoomRecords[0][0][0].days==1);
 }
 for(war_test_rules=1;war_test_rules<4;++war_test_rules){
  port_task_destroy_all(&runtime);port_memory_reset();port_task_init(&runtime);port_event_prepare();
  CHECK(!port_task_start(&runtime,war_prepare_test));CHECK(port_war_setup_active()&&MAP_STATE->unk_59==war_test_rules);
  CHECK(MAP_STATE->partnerBoostHuman==(war_test_rules&1));
  CHECK(port_war_choose_cos(CO_JAKE,war_test_rules>=2?CO_RACHEL:0));
  CHECK((MAP_STATE->players[1].back.id!=0)==(war_test_rules>=2));
  CHECK(port_war_deploy());CHECK(MAP_STATE->day==1 && !port_war_setup_active() && !runtime.failed);
 }
 port_front_close();puts("PASS: War Room setup, enemy roster, CO selection, confirmation, day one, four rulesets and setup menu");return 0;
}
#ifdef AWDS_RETAIL_AI_INTEGRATION
#include "war_room_cpu_checks.inc.c"
#include "survival_battle_checks.inc.c"
#endif
/* Exercise War Room's own suspend in both formats, not the Versus slot. */
static int war_suspend_checks(void){
 int retail=port_retail_save_enabled();
 if(retail)CHECK(port_retail_progress_load(0));
 port_front_dual(1);port_front_intro_enable(0);CHECK(!port_front_init());
 port_task_destroy_all(&runtime);port_memory_reset();port_task_init(&runtime);port_event_prepare();
 CHECK(!port_task_start(&runtime,prepare));CHECK(port_battle_save_write());
 unsigned versus_map=port_battle_save_map_for(PORT_SUSPEND_VERSUS);CHECK(versus_map==1);
 BattleSaveRecord old_versus,new_versus;
 if(retail)CHECK(port_retail_battle_read(&old_versus,PORT_SUSPEND_VERSUS));
 port_task_destroy_all(&runtime);port_memory_reset();port_task_init(&runtime);port_event_prepare();
 war_test_map=139;war_test_rules=0;CHECK(!port_task_start(&runtime,war_prepare_test));
 CHECK(!port_map_view_init());port_map_camera_follow(1);port_input_init();
 port_menu_open_battle();CHECK(rows()==6);
 CHECK(!port_map_camera_draw_current(pixels));port_battle_draw_field_hud(pixels,1);port_menu_draw(pixels);dump("build/native/war-suspend-setup-menu-lower.ppm");port_battle_draw_top(pixels);port_menu_draw_upper(pixels);dump("build/native/war-suspend-setup-menu-upper.ppm");
 choose(4);CHECK(port_menu_active());
 CHECK(!port_map_camera_draw_current(pixels));port_menu_draw(pixels);dump("build/native/war-suspend-setup-prompt-lower.ppm");port_battle_draw_top(pixels);port_menu_draw_upper(pixels);dump("build/native/war-suspend-setup-prompt-upper.ppm");
 tap(PAD_KEY_LEFT);CHECK(gMenuCursor->selectedId==1);tap(PAD_BUTTON_A);CHECK(port_battle_save_map_for(PORT_SUSPEND_WAR_ROOM)==139);port_menu_close();
 port_battle_save_select(PORT_SUSPEND_WAR_ROOM);CHECK(port_battle_save_load());
 CHECK(port_war_setup_active() && MAP_STATE->day==0 && !port_match_enabled());
 CHECK(port_war_choose_cos(CO_JAKE,0));CHECK(port_war_deploy());
 CHECK(!port_map_view_init());port_map_camera_follow(1);port_input_init();
 unsigned day=MAP_STATE->day;int funds=MAP_STATE->players[1].funds;
 CHECK(!port_map_camera_draw_current(pixels));port_battle_draw_field_hud(pixels,1);dump("build/native/war-suspend-before-lower.ppm");
 port_battle_draw_top(pixels);dump("build/native/war-suspend-before-upper.ppm");
 port_menu_open_battle();CHECK(rows()==5);choose(3);CHECK(port_menu_active());
 CHECK(!port_map_camera_draw_current(pixels));port_menu_draw(pixels);dump("build/native/war-suspend-prompt-lower.ppm");port_battle_draw_top(pixels);port_menu_draw_upper(pixels);dump("build/native/war-suspend-prompt-upper.ppm");
 tap(PAD_KEY_LEFT);CHECK(gMenuCursor->selectedId==1);tap(PAD_BUTTON_A);CHECK(port_battle_save_map_for(PORT_SUSPEND_WAR_ROOM)==139);
 CHECK(!port_map_camera_draw_current(pixels));port_menu_draw(pixels);dump("build/native/war-suspend-done-lower.ppm");port_battle_draw_top(pixels);port_menu_draw_upper(pixels);dump("build/native/war-suspend-done-upper.ppm");
 CHECK(port_battle_save_map_for(PORT_SUSPEND_VERSUS)==versus_map);
 if(retail){CHECK(port_retail_battle_read(&new_versus,PORT_SUSPEND_VERSUS));CHECK(!memcmp(&old_versus,&new_versus,sizeof(old_versus)));}
 port_front_resume();front_tap(PAD_KEY_DOWN);front_tap(PAD_BUTTON_A);for(unsigned i=0;i<32;++i)CHECK(!port_front_draw(pixels));
 CHECK(port_front_page()==2);front_tap(PAD_KEY_DOWN);CHECK(port_front_selection()==1);
 port_front_input(0);CHECK(port_front_input(PAD_BUTTON_A)==PORT_FRONT_LAUNCH_CONTINUE);port_front_input(0);
 CHECK(port_battle_save_map()==139);
 port_task_destroy_all(&runtime);port_memory_reset();port_task_init(&runtime);port_event_prepare();
 CHECK(!port_task_start(&runtime,load));CHECK(!runtime.failed);
 CHECK(MAP_STATE->gameMode==GAME_MODE_WAR_ROOM && MAP_STATE->day==day && MAP_STATE->currentPlayer==1 && MAP_STATE->unk_59==0);
 CHECK(MAP_STATE->players[1].front.id==CO_JAKE && MAP_STATE->players[1].funds==funds && MAP_STATE->players[2].controller==PLAYER_CONTROLLER_AI);
 CHECK(!port_map_view_init());port_map_camera_follow(1);CHECK(!port_map_camera_draw_current(pixels));port_battle_draw_field_hud(pixels,1);dump("build/native/war-suspend-resumed-lower.ppm");port_battle_draw_top(pixels);dump("build/native/war-suspend-resumed-upper.ppm");
 port_front_war_return();CHECK(port_front_screen()==PORT_FRONT_WAR_ROOM);CHECK(!port_front_draw(pixels));
 port_cutscene_enable(0);CHECK(port_match_yield() && port_match_finished() && port_match_winner()==2);CHECK(port_war_record_result(2));
 CHECK(!port_battle_save_map_for(PORT_SUSPEND_WAR_ROOM));CHECK(port_battle_save_map_for(PORT_SUSPEND_VERSUS)==versus_map);
 if(retail){CHECK(port_retail_battle_read(&new_versus,PORT_SUSPEND_VERSUS));CHECK(!memcmp(&old_versus,&new_versus,sizeof(old_versus)));}
 port_front_close();puts("PASS: War Room isolated suspend, Continue, fresh runtime restore, result cleanup and Versus preservation");return 0;
}
static int war_retail_resume_checks(int setup){
 CHECK(port_retail_save_enabled() && port_retail_progress_load(0));
 CHECK(port_battle_save_map_for(PORT_SUSPEND_WAR_ROOM)==139);
 port_front_dual(1);port_front_intro_enable(0);CHECK(!port_front_init());
 port_task_destroy_all(&runtime);port_memory_reset();port_task_init(&runtime);port_event_prepare();
 port_battle_save_select(PORT_SUSPEND_WAR_ROOM);CHECK(!port_task_start(&runtime,load));
 CHECK(MAP_STATE->gameMode==GAME_MODE_WAR_ROOM && MAP_STATE->currentPlayer==1 && MAP_STATE->day==(setup?0:1));
 if(setup){CHECK(port_war_setup_active() && !port_match_enabled());CHECK(port_war_choose_cos(CO_JAKE,0));CHECK(port_war_deploy());}
 CHECK(MAP_STATE->players[1].front.id==CO_JAKE && MAP_STATE->players[1].funds==7000);
 CHECK(!port_map_view_init());port_map_camera_follow(1);CHECK(!port_map_camera_draw_current(pixels));port_battle_draw_field_hud(pixels,1);dump("build/native/war-retail-resumed-lower.ppm");port_battle_draw_top(pixels);dump("build/native/war-retail-resumed-upper.ppm");
 port_front_close();puts("PASS: native resumed actual melonDS War Room cartridge record");return 0;
}
static int history_checks(void){
 PlayRecords original=gPlayRecords;
 memset(&gPlayRecords,0,sizeof(gPlayRecords));gPlayRecords.playFrames=49*60;
 port_front_dual(1);port_front_intro_enable(0);CHECK(!port_front_init());
 front_tap(PAD_BUTTON_A);for(unsigned i=0;i<150;++i)CHECK(!port_front_draw(pixels));
 CHECK(port_front_page()==0);front_tap(PAD_KEY_RIGHT);for(unsigned i=0;i<32;++i)CHECK(!port_front_draw(pixels));
 CHECK(port_front_page()==6);front_tap(PAD_KEY_DOWN);CHECK(port_front_selection()==1);
 CHECK(!history_snapshot("before-menu"));front_tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_HISTORY);
 CHECK(port_front_history_tab()==0&&port_front_history_page()==0&&port_front_history_cell()==0);CHECK(!history_snapshot("all"));
 front_tap(PAD_BUTTON_R);CHECK(port_front_history_tab()==1);CHECK(!history_snapshot("units"));
 front_tap(PAD_KEY_DOWN);CHECK(port_front_history_cell()==4);CHECK(!history_snapshot("units-down"));
 front_tap(PAD_KEY_LEFT);CHECK(port_front_history_cell()==7);front_tap(PAD_KEY_RIGHT);CHECK(port_front_history_cell()==4);
 front_tap(PAD_BUTTON_Y);CHECK(port_front_history_page()==2);front_tap(PAD_BUTTON_X);CHECK(port_front_history_page()==0);
 CHECK(!port_front_click(145,16));CHECK(port_front_history_tab()==2);CHECK(!port_front_click(210,16));CHECK(port_front_history_tab()==3);
 CHECK(!port_front_click(24,16));CHECK(port_front_history_tab()==0);CHECK(!port_front_click(240,144));CHECK(port_front_history_page()==1);
 CHECK(!port_front_click(240,112));CHECK(port_front_history_page()==0);CHECK(!port_front_click(185,40));CHECK(port_front_history_cell()==1);
 gPlayRecords.playFrames=2160000;gPlayRecords.rank5Battles=50;gPlayRecords.unitsBought[1]=700;gPlayRecords.unitsDestroyed[1]=300;
 CHECK(!history_snapshot("earned"));front_tap(PAD_BUTTON_R);CHECK(!history_snapshot("populated-units"));
 front_tap(PAD_BUTTON_B);CHECK(port_front_screen()==PORT_FRONT_MODES&&port_front_page()==6&&port_front_selection()==1);
 front_tap(PAD_BUTTON_A);CHECK(port_front_history_tab()==0&&port_front_history_page()==0&&port_front_history_cell()==0);
 CHECK(!port_front_click(240,176));CHECK(port_front_screen()==PORT_FRONT_MODES);CHECK(!runtime.failed);
 gPlayRecords=original;port_front_close();puts("PASS: History entry, all tabs, per-tab paging, row and medal selection, touchscreen, populated records and return");return 0;
}
static int shop_snapshot(const char *name){
 char path[128];CHECK(!port_front_draw(pixels));snprintf(path,sizeof(path),"build/native/shop-%s-lower.ppm",name);dump(path);
 CHECK(!port_front_draw_top(pixels));snprintf(path,sizeof(path),"build/native/shop-%s-upper.ppm",name);dump(path);return 0;
}
static int shop_checks(int full){
 CHECK(getenv("AWDS_RETAIL_SAVE"));CHECK(port_retail_progress_load(0));
 PlayRecords before=gPlayRecords;SaveGameFlagsMid flags=gGameFlagsMid;
 port_front_dual(1);port_front_intro_enable(0);CHECK(!port_front_init());
 front_tap(PAD_BUTTON_A);for(unsigned i=0;i<150;++i)CHECK(!port_front_draw(pixels));
 front_tap(PAD_KEY_RIGHT);for(unsigned i=0;i<32;++i)CHECK(!port_front_draw(pixels));CHECK(port_front_page()==6);
 front_tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_SHOP);CHECK(!shop_snapshot(full?"full":"fresh"));
 unsigned count=port_front_shop_count(),price=port_front_shop_price();printf("Shop stock: %u, first price: %u, points: %u\n",count,price,gPlayRecords.points);
 front_tap(PAD_BUTTON_A);CHECK(!port_front_shop_prompt());
 if(full){CHECK(!count);front_tap(PAD_BUTTON_B);CHECK(port_front_page()==6);CHECK(!memcmp(&before,&gPlayRecords,sizeof(before)));CHECK(!memcmp(&flags,&gGameFlagsMid,sizeof(flags)));}
 else {
 CHECK(count>6&&price==150&&gPlayRecords.points==0);CHECK(!shop_snapshot("list"));
 front_tap(PAD_BUTTON_R);CHECK(port_front_shop_page()==1);front_tap(PAD_BUTTON_L);CHECK(!port_front_shop_page());
 front_tap(PAD_BUTTON_A);CHECK(port_front_shop_prompt()==2);CHECK(!shop_snapshot("confirm"));front_tap(PAD_BUTTON_A);CHECK(port_front_shop_prompt()==3);CHECK(gPlayRecords.points==0&&port_front_shop_count()==count);front_tap(PAD_BUTTON_A);
 gPlayRecords.points=1000;front_tap(PAD_BUTTON_A);front_tap(PAD_KEY_RIGHT);front_tap(PAD_BUTTON_A);CHECK(gPlayRecords.points==1000&&port_front_shop_count()==count);
 front_tap(PAD_BUTTON_A);front_tap(PAD_BUTTON_A);CHECK(gPlayRecords.points==850&&port_front_shop_count()==count-1);CHECK(!shop_snapshot("bought"));front_tap(PAD_BUTTON_A);front_tap(PAD_BUTTON_B);
 CHECK(port_retail_progress_load(0));CHECK(gPlayRecords.points==850);CHECK(gGameFlagsMid.value[48]&(1u<<2));
 front_tap(PAD_BUTTON_A);CHECK(port_front_shop_count()==count-1);front_tap(PAD_BUTTON_A);CHECK(!port_front_click(240,144));CHECK(port_front_screen()==PORT_FRONT_MODES);
 }
 CHECK(!runtime.failed);port_front_close();puts("PASS: Battle Maps stock, paging, confirmation, funds and persistence");return 0;
}
static int extra_snapshot(const char *room,const char *name){
 char path[128];CHECK(!port_front_draw(pixels));snprintf(path,sizeof(path),"build/native/%s-%s-lower.ppm",room,name);dump(path);
 CHECK(!port_front_draw_top(pixels));snprintf(path,sizeof(path),"build/native/%s-%s-upper.ppm",room,name);dump(path);return 0;
}
static int extra_room_enter(void){CHECK(getenv("AWDS_RETAIL_SAVE"));CHECK(port_retail_progress_load(0));port_front_dual(1);port_front_intro_enable(0);CHECK(!port_front_init());front_tap(PAD_BUTTON_A);for(unsigned i=0;i<150;++i)CHECK(!port_front_draw(pixels));front_tap(PAD_KEY_RIGHT);for(unsigned i=0;i<32;++i)CHECK(!port_front_draw(pixels));CHECK(port_front_page()==6);return 0;}
/* Read-only native Combat setup, using launcher-prepared retail assets. */
static int combat_mode_front_checks(void){
 memset(&gGameFlagsMid,0,sizeof(gGameFlagsMid));GameFlag_Set(41,0);
 PlayRecords before=gPlayRecords;SaveGameFlagsMid flags=gGameFlagsMid;
 port_front_dual(1);port_front_intro_enable(0);CHECK(!port_front_init());
 front_tap(PAD_BUTTON_A);for(unsigned i=0;i<150;++i)CHECK(!port_front_draw(pixels));
 CHECK(port_front_page()==0);CHECK(!port_front_click(128,144));for(unsigned i=0;i<32;++i)CHECK(!port_front_draw(pixels));CHECK(port_front_page()==5);CHECK(!gMenuButtons[1].active);
 front_tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_COMBAT);CHECK(!extra_snapshot("combat","co"));front_tap(PAD_KEY_RIGHT);CHECK(!extra_snapshot("combat","co-max"));front_tap(PAD_BUTTON_A);CHECK(!extra_snapshot("combat","shop"));front_tap(PAD_BUTTON_START);CHECK(!extra_snapshot("combat","empty"));front_tap(PAD_BUTTON_A);front_tap(PAD_KEY_DOWN);front_tap(PAD_BUTTON_A);CHECK(!extra_snapshot("combat","purchased"));front_tap(PAD_BUTTON_START);CHECK(!extra_snapshot("combat","preview"));front_tap(PAD_BUTTON_B);front_tap(PAD_BUTTON_B);front_tap(PAD_BUTTON_B);front_tap(PAD_BUTTON_B);front_tap(PAD_BUTTON_B);CHECK(port_front_page()==5&&port_front_screen()==PORT_FRONT_MODES);
 front_tap(PAD_KEY_DOWN);front_tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_COMBAT);CHECK(!extra_snapshot("combat","manual"));front_tap(PAD_BUTTON_B);CHECK(port_front_screen()==PORT_FRONT_MODES&&port_front_page()==5);
 CHECK(!memcmp(&before,&gPlayRecords,sizeof(before))&&!memcmp(&flags,&gGameFlagsMid,sizeof(flags))&&!runtime.failed);
 GameFlag_Set(41,1);front_tap(PAD_KEY_UP);front_tap(PAD_BUTTON_A);for(unsigned i=0;i<32;++i)CHECK(!port_front_draw(pixels));CHECK(port_front_page()==12);CHECK(!extra_snapshot("combat","difficulty"));front_tap(PAD_KEY_DOWN);front_tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_COMBAT);CHECK(!extra_snapshot("combat","difficulty-co"));front_tap(PAD_BUTTON_B);CHECK(port_front_page()==12&&port_front_screen()==PORT_FRONT_MODES);front_tap(PAD_BUTTON_B);for(unsigned i=0;i<32;++i)CHECK(!port_front_draw(pixels));CHECK(port_front_page()==5);
 CHECK(!runtime.failed);port_front_close();puts("PASS: native Combat menu, CO selection, purchasing, deployment, manual, difficulty, return and read-only records");return 0;
}
/* Actual same-save retail comparison states. This test must use a disposable
 * AWDS_RETAIL_SAVE copy, with the original Combat difficulty and COs unlocked. */
static int combat_mode_retail_checks(void){
 CHECK(getenv("AWDS_RETAIL_SAVE"));CHECK(port_retail_progress_load(0));
 CHECK(GameFlag_IsSet(41));for(unsigned i=50;i<=53;++i)CHECK(GameFlag_IsSet(i));
 PlayRecords before=gPlayRecords;SaveGameFlagsMid flags=gGameFlagsMid;
 port_front_dual(1);port_front_intro_enable(0);CHECK(!port_front_init());
 front_tap(PAD_BUTTON_A);for(unsigned i=0;i<150;++i)CHECK(!port_front_draw(pixels));
 CHECK(!port_front_click(128,144));for(unsigned i=0;i<32;++i)CHECK(!port_front_draw(pixels));CHECK(port_front_page()==5);
 front_tap(PAD_BUTTON_A);for(unsigned i=0;i<32;++i)CHECK(!port_front_draw(pixels));CHECK(port_front_page()==12);CHECK(!extra_snapshot("combat-retail","difficulty"));
 front_tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_COMBAT);CHECK(!extra_snapshot("combat-retail","co"));
 CHECK(!port_front_click(240,144));CHECK(!extra_snapshot("combat-retail","shop"));
 CHECK(!port_front_click(40,32));CHECK(!extra_snapshot("combat-retail","bought"));
 CHECK(!port_front_click(232,97));CHECK(!extra_snapshot("combat-retail","refund"));
 CHECK(!port_front_click(40,32));CHECK(!port_front_click(240,144));CHECK(!extra_snapshot("combat-retail","deployment"));
 CHECK(!port_front_click(240,176));CHECK(!extra_snapshot("combat-retail","live-start"));
 for(unsigned i=0;i<120;++i)port_front_input(0);CHECK(!extra_snapshot("combat-retail","live-idle"));
 for(unsigned i=0;i<32;++i)port_front_input(PAD_KEY_RIGHT|PAD_BUTTON_A);port_front_input(0);CHECK(!extra_snapshot("combat-retail","live-move"));
 front_tap(PAD_BUTTON_B);CHECK(!extra_snapshot("combat-retail","return-shop"));
 /* Exercise real frontend navigation over a two-column roster. The initial
  * one-Mech captures above remain the same-save retail comparison states. */
 for(unsigned i=1;i<13;++i)CHECK(!port_front_click(40,32));
 CHECK(!port_front_click(240,144));CHECK(!extra_snapshot("combat-retail","cursor-left"));
 front_tap(PAD_KEY_RIGHT);CHECK(!extra_snapshot("combat-retail","cursor-right"));
 front_tap(PAD_KEY_DOWN);CHECK(!extra_snapshot("combat-retail","cursor-down"));
 front_tap(PAD_KEY_LEFT);CHECK(!extra_snapshot("combat-retail","cursor-return"));
 front_tap(PAD_BUTTON_B);
 CHECK(!memcmp(&before,&gPlayRecords,sizeof(before))&&!memcmp(&flags,&gGameFlagsMid,sizeof(flags))&&!runtime.failed);
 port_front_close();puts("PASS: same-save Combat Normal, Andy, one Mech, touch refund, deployment, live movement/fire and return");return 0;
}
/* Uses a disposable retail save; fixture is exported for emulator verification. */
/* Run only on a disposable retail save. Credits completion may change flag 57,
 * but must not modify any other decoded record. */
/* Replay the actual Ending profile through the same Continue menu as retail. */
static int campaign_ending_resume_checks(int recap,int hard){
 const char *path=getenv("AWDS_RETAIL_SAVE");char why[192];
 CHECK(port_retail_save_enabled()&&path);
 PortRetailSave *before=calloc(1,sizeof(*before)),*after=calloc(1,sizeof(*after));
 CHECK(before&&after&&port_retail_save_read(path,before,why,sizeof(why)));
 unsigned slot=0;while(slot<SAVE_PROFILE_COUNT && (!port_retail_campaign_profile_ending(slot) || port_campaign_profile_state(slot)!=(hard?PORT_CAMPAIGN_PROFILE_HARD:PORT_CAMPAIGN_PROFILE_NORMAL)))++slot;
 CHECK(slot<SAVE_PROFILE_COUNT&&port_retail_progress_load(slot));
 port_campaign_progress_open(slot);port_front_intro_enable(0);port_front_dual(1);
 CHECK(!port_front_init());port_front_resume();
 void MainMenu_StartPageFlip(int,int);MainMenu_StartPageFlip(1,1);
 for(unsigned i=0;i<24;++i)CHECK(!port_front_draw(pixels));
 CHECK(port_front_page()==1&&gMenuButtons[1].active);
 MenuButton_Select(1);front_tap(PAD_BUTTON_A);
 for(unsigned i=0;i<24;++i)CHECK(!port_front_draw(pixels));
 CHECK(port_front_screen()==PORT_FRONT_CAMPAIGN_SLOTS);
 CHECK(!port_front_draw_top(pixels));dump("build/native/campaign-ending-slot-top.ppm");
 front_tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_CAMPAIGN&&port_front_music()==56);
 CHECK(port_front_campaign_hard()==hard && port_campaign_active_profile()==slot);
 for(unsigned i=0;i<161;++i)CHECK(!port_front_draw_top(pixels)&&!port_front_draw(pixels));
 CHECK(!port_front_draw_top(pixels));dump("build/native/campaign-ending-resume-top.ppm");
 CHECK(!port_front_draw(pixels));dump("build/native/campaign-ending-resume-bottom.ppm");
 if(recap){
  unsigned seen=0,last=0;
  for(unsigned i=0;i<12000 && port_front_music()!=42;++i){
   CHECK(!port_front_draw_top(pixels)&&!port_front_draw(pixels));
   unsigned text=port_front_campaign_text_id();
   if(text && text!=last){CHECK(text==0x26000089u+seen);last=text;++seen;}
   if(text && !(i%8) && port_front_campaign_text_visible()>0){
    char name[128];snprintf(name,sizeof(name),"build/native/ending-%02x-top.ppm",text&255);CHECK(!port_front_draw_top(pixels));dump(name);
    snprintf(name,sizeof(name),"build/native/ending-%02x-bottom.ppm",text&255);CHECK(!port_front_draw(pixels));dump(name);
   }
   if(!(i%8))front_tap(PAD_BUTTON_A);
  }
  CHECK(seen==61);puts("PASS: all 61 retail ending dialogue entries in sequence");
  CHECK(port_front_music()==42);
  unsigned count=0;while(count<28 && data_02290118.records[count].days)++count;
  CHECK(count>=3);
  fprintf(stderr,"Recap contains %u saved mission records\n",count);
  /* Replay all recorded missions, capturing the first three and last. */
  for(unsigned i=0;i<count*386;++i){
   CHECK(port_front_music()==42);CHECK(!port_front_draw_top(pixels));
   if(i%386==180 && (i/386<3 || i/386==count-1)){char file[128];snprintf(file,sizeof(file),"build/native/recap-%u-top.ppm",i/386+1);dump(file);}
   CHECK(!port_front_draw(pixels));
   if(i%386==180 && (i/386<3 || i/386==count-1)){char file[128];snprintf(file,sizeof(file),"build/native/recap-%u-bottom.ppm",i/386+1);dump(file);}
  }
  for(unsigned i=0;i<80 && port_front_music()==42;++i)CHECK(!port_front_draw_top(pixels)&&!port_front_draw(pixels));
  CHECK(port_front_music()!=42 && !runtime.failed);puts("PASS: all retail mission recap pages and transition to credits");
 }
 CHECK(port_retail_save_read(path,after,why,sizeof(why))&&!memcmp(before,after,sizeof(*before)));
 if(recap==2){
  CHECK(GameFlag_IsSet(57));
  for(unsigned i=0;i<160;++i)CHECK(!port_front_draw_top(pixels)&&!port_front_draw(pixels));
  front_tap(PAD_BUTTON_START);
  for(unsigned i=0;i<650;++i)CHECK(!port_front_draw_top(pixels)&&!port_front_draw(pixels));
  CHECK(port_front_screen()==PORT_FRONT_CAMPAIGN && port_front_campaign_phase()==19);
  CHECK(!port_front_draw_top(pixels));dump("build/native/total-rank-top.ppm");
  CHECK(!port_front_draw(pixels));dump("build/native/total-rank-bottom.ppm");
  front_tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_MODES&&port_front_page()==0&&!runtime.failed);
  CHECK(port_retail_save_read(path,after,why,sizeof(why)));
  CHECK(before->progress.playRecords.unk_388==after->progress.playRecords.unk_388);
  CHECK(before->progress.playRecords.unk_38c==after->progress.playRecords.unk_38c);
  CHECK(!memcmp(before->progress.playRecords.campaignBestAverage,after->progress.playRecords.campaignBestAverage,sizeof(gPlayRecords.campaignBestAverage)));
  CHECK(!memcmp(before->progress.profileBlocks,after->progress.profileBlocks,sizeof(before->progress.profileBlocks)));
  CHECK(!memcmp(before->battles,after->battles,sizeof(before->battles)));
  puts("PASS: retail Ending through total rank, confirmation and menu; counters and profile records unchanged");
 }
 free(before);free(after);port_front_close();puts("PASS: real retail Ending slot resumes Campaign Clear and preserves save");return 0;
}
static int campaign_credits_save_checks(void){
 const char *path=getenv("AWDS_RETAIL_SAVE");char why[192];
 CHECK(port_retail_save_enabled()&&path&&port_retail_progress_load(0));
 PortRetailSave *before=calloc(1,sizeof(*before)),*after=calloc(1,sizeof(*after));
 CHECK(before&&after&&port_retail_save_read(path,before,why,sizeof(why)));
 GameFlag_Set(57,0);CHECK(port_campaign_progress_credits_seen()&&GameFlag_IsSet(57));
 CHECK(port_retail_save_read(path,after,why,sizeof(why)));
 before->progress.gameFlagsMid.value[(57-32)/8]|=1u<<((57-32)%8);
 CHECK(!memcmp(before,after,sizeof(*before)));
 GameFlag_Set(57,0);CHECK(port_retail_progress_load(0)&&GameFlag_IsSet(57));
 free(before);free(after);puts("PASS: credits flag 57 persisted; all unrelated decoded retail records unchanged");return 0;
}
static int combat_checkpoint_checks(void){
 CHECK(port_retail_save_enabled()&&getenv("AWDS_RETAIL_SAVE")&&port_retail_progress_load(0));
 PortRetailSave *before=calloc(1,sizeof(*before)),*after=calloc(1,sizeof(*after));CHECK(before&&after);char why[192];const char *path=getenv("AWDS_RETAIL_SAVE");
 CHECK(port_retail_save_read(path,before,why,sizeof(why)));PortCombatSetup setup;port_cm_reset(&setup);CHECK(port_cm_buy(&setup,0)&&port_cm_buy(&setup,1)&&port_cm_buy(&setup,2));
 u8 raw[24],out[24];CHECK(port_cm_checkpoint_encode(raw,&setup,1,0,1));CHECK(raw[0]==0xc1&&raw[1]==0x43&&raw[2]==0x44&&raw[20]==3&&raw[21]==1&&raw[22]==1);
 CHECK(port_combat_checkpoint_commit(raw,-1)&&port_combat_checkpoint_read(out)&&!memcmp(raw,out,24));CHECK(port_retail_save_read(path,after,why,sizeof(why)));
 CHECK(!memcmp(&before->progress,&after->progress,offsetof(SaveProgressBlocks,unk_15a4)));CHECK(!memcmp((u8*)&before->progress+0x15bc,(u8*)&after->progress+0x15bc,sizeof(SaveProgressBlocks)-0x15bc));
 CHECK(before->battle_mask==after->battle_mask&&before->design_mask==after->design_mask&&before->suspend_map_mask==after->suspend_map_mask);
 CHECK(!memcmp(before->battles,after->battles,sizeof(before->battles))&&!memcmp(before->design_maps,after->design_maps,sizeof(before->design_maps))&&!memcmp(before->suspend_maps,after->suspend_maps,sizeof(before->suspend_maps)));
 free(before);free(after);puts("PASS: exact 24-byte retail checkpoint roundtrip and unrelated records unchanged");
 port_front_dual(1);port_front_intro_enable(0);CHECK(!port_front_init());front_tap(PAD_BUTTON_A);for(unsigned i=0;i<150;++i)CHECK(!port_front_draw(pixels));CHECK(!port_front_click(128,144));for(unsigned i=0;i<32;++i)CHECK(!port_front_draw(pixels));CHECK(port_front_page()==5&&gMenuButtons[1].active);CHECK(!extra_snapshot("combat-save","continue"));MenuButton_Select(1);front_tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_COMBAT);CHECK(!extra_snapshot("combat-save","stage2"));front_tap(PAD_BUTTON_B);CHECK(port_front_page()==5&&gMenuButtons[1].active);CHECK(port_combat_checkpoint_read(out)&&!memcmp(raw,out,24));port_front_close();puts("PASS: native Continue to stage 2, roster state, abort retains checkpoint");return 0;
}
static int survival_checks(void){
 CHECK(getenv("AWDS_RETAIL_SAVE"));CHECK(port_retail_progress_load(0));
 PlayRecords before=gPlayRecords;SaveGameFlagsMid flags=gGameFlagsMid;
 port_front_dual(1);port_front_intro_enable(0);CHECK(!port_front_init());
 front_tap(PAD_BUTTON_A);for(unsigned i=0;i<150;++i)CHECK(!port_front_draw(pixels));
 /* Choose Survival (right column, second row) from the original main menu. */
 CHECK(!port_front_click(128,120));for(unsigned i=0;i<32;++i)CHECK(!port_front_draw(pixels));CHECK(port_front_page()==4);
 front_tap(PAD_BUTTON_A);for(unsigned i=0;i<32;++i)CHECK(!port_front_draw(pixels));CHECK(port_front_page()==9);
 CHECK(!extra_snapshot("survival","types"));
 static const unsigned modes[]={1,2,0},first[]={191,189,188};
 for(unsigned k=0;k<3;++k){
  if(k)front_tap(PAD_KEY_DOWN);
  front_tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_SURVIVAL&&port_front_survival_mode()==modes[k]);
  char name[48];snprintf(name,sizeof(name),"mode-%u-courses",modes[k]);CHECK(!extra_snapshot("survival",name));
  front_tap(PAD_BUTTON_R);CHECK(port_front_survival_records()&&port_front_survival_map()==first[k]);
  snprintf(name,sizeof(name),"mode-%u-records",modes[k]);CHECK(!extra_snapshot("survival",name));
  unsigned seen[11];for(unsigned i=0;i<11;++i){seen[i]=port_front_survival_map();CHECK(seen[i]>=188&&seen[i]<=220);VersusMap preview;u8 data[PORT_MAP_MAX_CELLS];CHECK(port_survival_preview(seen[i],&preview,data,sizeof(data)));CHECK(preview.id==seen[i] && preview.width && preview.height && preview.players>=2);for(unsigned j=0;j<i;++j)CHECK(seen[i]!=seen[j]);CHECK(!port_front_draw(pixels));front_tap(PAD_KEY_RIGHT);}
  CHECK(port_front_survival_map()==seen[10]);front_tap(PAD_KEY_LEFT);CHECK(port_front_survival_map()==seen[9]);front_tap(PAD_BUTTON_B);CHECK(!port_front_survival_records());
  static const unsigned unlock[]={47,49,48};if(GameFlag_IsSet(unlock[modes[k]])){front_tap(PAD_KEY_DOWN);CHECK(port_front_survival_mode()==modes[k]+3);front_tap(PAD_BUTTON_R);CHECK(port_front_survival_records());snprintf(name,sizeof(name),"mode-%u-champion",modes[k]);CHECK(!extra_snapshot("survival",name));front_tap(PAD_BUTTON_B);}
  else {front_tap(PAD_KEY_DOWN);CHECK(port_front_survival_mode()==modes[k]);}
  front_tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_SURVIVAL);front_tap(PAD_BUTTON_B);front_tap(PAD_BUTTON_B);CHECK(port_front_page()==9&&port_front_screen()==PORT_FRONT_MODES);
 }
 front_tap(PAD_BUTTON_B);for(unsigned i=0;i<32;++i)CHECK(!port_front_draw(pixels));CHECK(port_front_page()==4);
 CHECK(!memcmp(&before,&gPlayRecords,sizeof(before))&&!memcmp(&flags,&gGameFlagsMid,sizeof(flags))&&!runtime.failed);
 port_front_close();puts("PASS: Survival type, basic/champion courses, all 33 map records, read-only navigation and return");return 0;
}
/* Use the supplied, read-only inter-map retail checkpoint. The frontend
 * must never consume it by entering or exiting a map without saving. */
static int survival_continue_menu_checks(void){
 CHECK(getenv("AWDS_RETAIL_SAVE")&&port_retail_progress_load(0));
 CHECK(port_survival_can_resume()==1);
 PlayRecords before=gPlayRecords;SaveGameFlagsMid flags=gGameFlagsMid;
 port_front_dual(1);port_front_intro_enable(0);CHECK(!port_front_init());
 front_tap(PAD_BUTTON_A);for(unsigned i=0;i<150;++i)CHECK(!port_front_draw(pixels));
 static const unsigned keys[]={PAD_BUTTON_A,PAD_BUTTON_B,PAD_BUTTON_START,0};
 for(unsigned k=0;k<ARRAY_COUNT(keys);++k){
  CHECK(!port_front_click(128,120));for(unsigned i=0;i<32;++i)CHECK(!port_front_draw(pixels));CHECK(port_front_page()==4&&gMenuButtons[1].active);
  MenuButton_Select(1);CHECK(!extra_snapshot("survival-flow","continue"));front_tap(PAD_BUTTON_A);
  CHECK(port_survival_active()&&port_front_screen()==PORT_FRONT_SURVIVAL);CHECK(!extra_snapshot("survival-flow","next"));
  int launch=keys[k]?port_front_input(keys[k]):port_front_click(240,176);port_front_input(0);
  CHECK(launch==PORT_FRONT_LAUNCH_SURVIVAL&&port_survival_active());
  /* Same return handler as battle_main's confirmed Exit Map. */
  port_survival_abandon();port_match_reset();port_front_survival_exit();CHECK(!extra_snapshot("survival-flow","exit"));
  CHECK(port_front_screen()==PORT_FRONT_MODES&&port_front_page()==0&&port_front_selection()==3);
  CHECK(!port_survival_active()&&port_survival_can_resume()==1);
  CHECK(!memcmp(&before,&gPlayRecords,sizeof(before))&&!memcmp(&flags,&gGameFlagsMid,sizeof(flags)));
 }
 port_front_close();puts("PASS: Survival Continue, A/B/Start/touch Next Mission, Battle Menu exit, saved checkpoint retained");return 0;
}
static int sound_wait(unsigned frames){for(unsigned i=0;i<frames;++i)CHECK(!port_front_draw(pixels));return 0;}
static int sound_room_checks(void){
 CHECK(!extra_room_enter());PlayRecords before=gPlayRecords;SaveGameFlagsMid flags=gGameFlagsMid;u8 high[8];memcpy(high,gGameFlagsHigh,8);
 CHECK(GameFlag_IsSet(38));MenuButton_Select(3);GameFlag_Set(38,0);front_tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_MODES);GameFlag_Set(38,1);
 front_tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_SOUND_ROOM);CHECK(port_front_music()==UINT32_MAX);CHECK(!extra_snapshot("sound","entry"));
 front_tap(PAD_BUTTON_A);CHECK(port_front_music()==UINT32_MAX);CHECK(!sound_wait(35));CHECK(port_front_music()==5);front_tap(PAD_BUTTON_A);CHECK(!sound_wait(35));CHECK(port_front_music()==5);
 front_tap(PAD_KEY_DOWN);CHECK(port_front_sound_selection()==1&&port_front_music()==5);CHECK(!sound_wait(21));CHECK(!extra_snapshot("sound","next"));front_tap(PAD_BUTTON_R);CHECK(port_front_sound_selection()==9);CHECK(!sound_wait(21));CHECK(!extra_snapshot("sound","page2"));front_tap(PAD_BUTTON_X);CHECK(port_front_music()==5);CHECK(!sound_wait(35));CHECK(port_front_music()==UINT32_MAX);
 front_tap(PAD_BUTTON_L);front_tap(PAD_KEY_UP);CHECK(port_front_sound_selection()==0);
 static const unsigned tracks[]={5,24,15,12,0,2,1,18,14,10,37,16,17,30,40,3,4,13,34,19,11,8,9,36,39,27,38,61,62,63,64,65,41,66,7,51,6,43,25,22,26,23,53,33,52,58,59,60,44,45,20,21,42,49,29,28,31,32,46,47,54,48,50,35,56,57,0x70000000};
 /* Independent catalogue fixture, read from retail ov005 0x0236b10c. */
 static const u8 portraits[]={20,21,1,16,2,3,5,4,6,17,22,9,10,18,23,7,8,19,24,26,13,27,15,12,14,25,11,128,129,131,130,132,133,133,133,133,133,133,133,132,133,132,133,133,133,133,132,132,133,133,133,133,133,133,133,132,133,132,133,132,133,8,133,11,133,22,133};
 static const u32 masks[]={0x0031002eu,0x00420050u,0x00840600u,0x01080180u,0x0e00f800u,0x01ff07feu};
 for(unsigned i=0;i<67;++i){unsigned row=i%8;if(i&&row==0){front_tap(PAD_KEY_DOWN);front_tap(PAD_BUTTON_R);}else if(i)front_tap(PAD_KEY_DOWN);CHECK(port_front_sound_selection()==i);front_tap(PAD_BUTTON_A);CHECK(!sound_wait(35));CHECK(port_front_music()==tracks[i]);unsigned co=port_front_sound_co();CHECK(co>0&&co<CO_COUNT);CHECK(portraits[i]<128?co==portraits[i]:(masks[portraits[i]-128]&(1u<<co))!=0);CHECK(!sound_wait(25));CHECK(port_front_sound_co()==co);char name[16];snprintf(name,sizeof(name),"track%02u",i+1);CHECK(!extra_snapshot("sound",name));}

 CHECK(!port_front_click(150,20));CHECK(!sound_wait(35));CHECK(port_front_music()==UINT32_MAX);CHECK(!extra_snapshot("sound","page9"));
 front_tap(PAD_BUTTON_R);CHECK(port_front_sound_selection()==2);CHECK(!port_front_click(80,56));CHECK(!sound_wait(35));CHECK(port_front_sound_selection()==0&&port_front_music()==5);
 CHECK(!port_front_click(240,176));CHECK(!sound_wait(35));CHECK(port_front_screen()==PORT_FRONT_MODES&&port_front_page()==6);CHECK(!memcmp(&before,&gPlayRecords,sizeof(before)));CHECK(!memcmp(&flags,&gGameFlagsMid,sizeof(flags)));CHECK(!memcmp(high,gGameFlagsHigh,8));CHECK(!runtime.failed);port_front_close();puts("PASS: Sound Room purchase guard, 67 track requests and portrait assignments, idle portrait stability, music transition delay, controls, paging, touch and read-only return");return 0;
}
static int gallery_wait(void){for(unsigned i=0;i<35;++i){CHECK(!port_front_draw(pixels));CHECK(!port_front_draw_top(pixels));}return 0;}
static int gallery_checks(void){
 CHECK(!extra_room_enter());CHECK(GameFlag_IsSet(37));PlayRecords before=gPlayRecords;SaveGameFlagsMid flags=gGameFlagsMid;u8 high[8];memcpy(high,gGameFlagsHigh,8);
 MenuButton_Select(4);front_tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_GALLERY);CHECK(port_front_gallery_page()==1);CHECK(!extra_snapshot("gallery","01"));
 for(unsigned i=2;i<=41;++i){front_tap(PAD_KEY_RIGHT);CHECK(!gallery_wait());CHECK(port_front_gallery_page()==i);if(i<=3||i>=29){char name[8];snprintf(name,sizeof(name),"%02u",i);CHECK(!extra_snapshot("gallery",name));}if(i>=39)CHECK(port_front_gallery_locked()==!GameFlag_IsSet(i==39?61:i==40?62:34));}
 front_tap(PAD_KEY_RIGHT);CHECK(!gallery_wait());CHECK(port_front_gallery_page()==1);
 front_tap(PAD_BUTTON_R);CHECK(port_front_gallery_info());for(unsigned i=0;i<80;++i)port_front_input(PAD_KEY_RIGHT);CHECK(port_front_gallery_scroll()==64);CHECK(!extra_snapshot("gallery","pan"));for(unsigned i=0;i<80;++i)port_front_input(PAD_KEY_LEFT);CHECK(port_front_gallery_scroll()==0);port_front_input(0);front_tap(PAD_BUTTON_B);CHECK(!port_front_gallery_info());
 CHECK(!port_front_click(240,100));CHECK(!gallery_wait());CHECK(port_front_gallery_page()==2);CHECK(!port_front_click(16,100));CHECK(!gallery_wait());CHECK(port_front_gallery_page()==1);
 front_tap(PAD_KEY_RIGHT);CHECK(!gallery_wait());front_tap(PAD_KEY_RIGHT);CHECK(!gallery_wait());CHECK(port_front_gallery_page()==3);
 CHECK(!port_front_click(240,144));CHECK(port_front_gallery_info());CHECK(!extra_snapshot("gallery","info03"));PortPointerEvent touch={PORT_POINTER_PRESS,247,96};CHECK(!port_front_pointer(&touch));for(unsigned i=0;i<80;++i)port_front_input(0);CHECK(port_front_gallery_scroll()==64);touch.phase=PORT_POINTER_RELEASE;CHECK(!port_front_pointer(&touch));touch.phase=PORT_POINTER_PRESS;touch.x=8;CHECK(!port_front_pointer(&touch));for(unsigned i=0;i<80;++i)port_front_input(0);CHECK(port_front_gallery_scroll()==0);touch.phase=PORT_POINTER_CANCEL;CHECK(!port_front_pointer(&touch));front_tap(PAD_BUTTON_B);
 front_tap(PAD_BUTTON_B);CHECK(port_front_screen()==PORT_FRONT_MODES&&port_front_page()==6);CHECK(!memcmp(&before,&gPlayRecords,sizeof(before)));CHECK(!memcmp(&flags,&gGameFlagsMid,sizeof(flags)));CHECK(!memcmp(high,gGameFlagsHigh,8));
 /* Locked and unlocked rank art with copied in-memory retail flags only. */
 GameFlag_Set(61,0);GameFlag_Set(62,0);GameFlag_Set(34,0);MenuButton_Select(4);front_tap(PAD_BUTTON_A);for(unsigned i=0;i<3;++i){front_tap(PAD_KEY_LEFT);CHECK(!gallery_wait());CHECK(port_front_gallery_locked());front_tap(PAD_BUTTON_R);CHECK(!port_front_gallery_info());}front_tap(PAD_BUTTON_B);
 GameFlag_Set(61,1);GameFlag_Set(62,1);GameFlag_Set(34,1);MenuButton_Select(4);front_tap(PAD_BUTTON_A);for(unsigned i=0;i<3;++i){front_tap(PAD_KEY_LEFT);CHECK(!gallery_wait());CHECK(!port_front_gallery_locked());}front_tap(PAD_BUTTON_B);gGameFlagsMid=flags;memcpy(gGameFlagsHigh,high,8);
 GameFlag_Set(37,0);port_front_close();CHECK(!port_front_init());front_tap(PAD_BUTTON_A);for(unsigned i=0;i<150;++i)CHECK(!port_front_draw(pixels));front_tap(PAD_KEY_RIGHT);for(unsigned i=0;i<32;++i)CHECK(!port_front_draw(pixels));CHECK(port_front_page()==6&&!gMenuButtons[4].active);gGameFlagsMid=flags;memcpy(gGameFlagsHigh,high,8);port_front_close();CHECK(!runtime.failed);puts("PASS: Gallery pages, pan bounds, retail unlocks and read-only progress");return 0;
}
static int dc_wait(void){for(unsigned i=0;i<24;++i){CHECK(!port_front_draw(pixels));CHECK(!port_front_draw_top(pixels));}return 0;}
static int design_co_checks(void){
 CHECK(port_retail_save_enabled()&&getenv("AWDS_RETAIL_SAVE"));const char *path=getenv("AWDS_RETAIL_SAVE");char why[192];
 PortRetailSave *before=calloc(1,sizeof(*before)),*after=calloc(1,sizeof(*after));CHECK(before&&after&&port_retail_save_read(path,before,why,sizeof(why)));
 CHECK(!extra_room_enter());front_tap(PAD_KEY_UP);CHECK(port_front_selection()==5);front_tap(PAD_BUTTON_A);for(unsigned i=0;i<32;++i)CHECK(!port_front_draw(pixels));CHECK(port_front_page()==8);front_tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_DESIGN_CO);CHECK(port_front_design_co_id()==CO_JAKE);CHECK(!extra_snapshot("design-co","grid"));
 unsigned jake=CO_JAKE,rachel=CO_RACHEL,old=gPlayRecords.coRecords[jake].paletteVariant;
 /* Match actual retail capture: Jake, original palette, next palette. */
 front_tap(PAD_BUTTON_A);CHECK(port_front_design_co_palette());CHECK(!extra_snapshot("design-co","palettes"));
 front_tap(PAD_KEY_RIGHT);CHECK(port_front_design_co_variant()==(old+1)%8);CHECK(gPlayRecords.coRecords[jake].paletteVariant==old);front_tap(PAD_BUTTON_A);CHECK(gPlayRecords.coRecords[jake].paletteVariant==(old+1)%8);CHECK(!extra_snapshot("design-co","changed"));
 CHECK(port_retail_save_read(path,after,why,sizeof(why))&&!memcmp(before,after,sizeof(*before)));
 front_tap(PAD_BUTTON_B);front_tap(PAD_KEY_RIGHT);CHECK(port_front_design_co_id()==rachel);CHECK(!dc_wait());front_tap(PAD_BUTTON_A);CHECK(port_front_design_co_palette());CHECK(!extra_snapshot("design-co","rachel"));
 unsigned rank=port_campaign_skill_rank(rachel),picture=gPlayRecords.coRecords[rachel].pictureVariant;CHECK(rank>=10);front_tap(PAD_KEY_DOWN);CHECK(port_front_design_co_variant()==8);front_tap(PAD_BUTTON_A);CHECK(gPlayRecords.coRecords[rachel].pictureVariant!=picture);CHECK(!extra_snapshot("design-co","alternate"));
 front_tap(PAD_KEY_UP);CHECK(port_front_design_co_variant()==gPlayRecords.coRecords[rachel].paletteVariant);CHECK(!extra_snapshot("design-co","alternate-confirmed"));
 front_tap(PAD_BUTTON_B);front_tap(PAD_BUTTON_B);CHECK(port_front_design_co_save_prompt());CHECK(!extra_snapshot("design-co","save"));CHECK(port_retail_save_read(path,after,why,sizeof(why))&&!memcmp(before,after,sizeof(*before)));
 front_tap(PAD_KEY_LEFT);front_tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_MODES&&port_front_page()==8);
 before->progress.playRecords.coRecords[jake].paletteVariant=(old+1)%8;before->progress.playRecords.coRecords[rachel].pictureVariant=picture^1;
 CHECK(port_retail_save_read(path,after,why,sizeof(why))&&!memcmp(before,after,sizeof(*before)));CHECK(port_retail_progress_load(0));CHECK(gPlayRecords.coRecords[jake].paletteVariant==(old+1)%8&&gPlayRecords.coRecords[rachel].pictureVariant==(picture^1));
 /* Retail No leaves session appearance active but does not write the file. */
 MenuButton_Select(0);front_tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_DESIGN_CO);front_tap(PAD_BUTTON_A);front_tap(PAD_KEY_RIGHT);front_tap(PAD_BUTTON_A);front_tap(PAD_BUTTON_B);front_tap(PAD_BUTTON_B);CHECK(port_front_design_co_save_prompt());front_tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_MODES&&gPlayRecords.coRecords[jake].paletteVariant==(old+2)%8);CHECK(port_retail_save_read(path,after,why,sizeof(why))&&!memcmp(before,after,sizeof(*before)));CHECK(port_retail_progress_load(0));CHECK(gPlayRecords.coRecords[jake].paletteVariant==(old+1)%8);
 /* Grid fallback: locked Rachel, missing cell in row 1; vertical and horizontal wrap. */
 SaveGameFlagsMid flags=gGameFlagsMid;gGameFlagsMid.value[48+rachel/8]&=~(1u<<(rachel%8));MenuButton_Select(0);front_tap(PAD_BUTTON_A);CHECK(port_front_design_co_id()==jake);front_tap(PAD_KEY_RIGHT);CHECK(port_front_design_co_id()==CO_MAX);front_tap(PAD_KEY_RIGHT);CHECK(port_front_design_co_id()==CO_NELL);front_tap(PAD_KEY_DOWN);CHECK(port_front_design_co_id()==CO_SAMI);front_tap(PAD_KEY_RIGHT);CHECK(port_front_design_co_id()==CO_SASHA);front_tap(PAD_KEY_LEFT);CHECK(port_front_design_co_id()==CO_SAMI);front_tap(PAD_BUTTON_B);gGameFlagsMid=flags;
 /* Rank gate, wrapping, touch confirm and clean return without save. */
 unsigned exp=gPlayRecords.coRecords[jake].experience;gPlayRecords.coRecords[jake].experience=0;MenuButton_Select(0);front_tap(PAD_BUTTON_A);CHECK(!port_front_click(28,16));CHECK(port_front_design_co_palette());front_tap(PAD_KEY_DOWN);CHECK(port_front_design_co_variant()<8);front_tap(PAD_KEY_LEFT);CHECK(port_front_design_co_variant()==old);front_tap(PAD_BUTTON_B);front_tap(PAD_BUTTON_B);gPlayRecords.coRecords[jake].experience=exp;
 CHECK(port_front_screen()==PORT_FRONT_MODES&&port_front_page()==8&&!runtime.failed);port_front_close();free(before);free(after);puts("PASS: CO editor same-save graphics, locked grid fallback, rank gate, deferred retail overwrite, two-CO targeted write and cancel");return 0;
}
static int design_co_import_checks(void){
 CHECK(getenv("AWDS_RETAIL_SAVE")&&port_retail_progress_load(0));
 printf("Retail Jake palette=%u picture=%u; Rachel palette=%u picture=%u\n",gPlayRecords.coRecords[CO_JAKE].paletteVariant,gPlayRecords.coRecords[CO_JAKE].pictureVariant,gPlayRecords.coRecords[CO_RACHEL].paletteVariant,gPlayRecords.coRecords[CO_RACHEL].pictureVariant);
 CHECK(gPlayRecords.coRecords[CO_JAKE].paletteVariant==1);CHECK(!extra_room_enter());front_tap(PAD_KEY_UP);front_tap(PAD_BUTTON_A);for(unsigned i=0;i<32;++i)CHECK(!port_front_draw(pixels));front_tap(PAD_BUTTON_A);CHECK(port_front_design_co_id()==CO_JAKE);front_tap(PAD_BUTTON_A);CHECK(port_front_design_co_variant()==1);CHECK(!extra_snapshot("design-co","retail-import"));port_front_close();puts("PASS: actual retail-saved Jake colour imported into Color Edit");return 0;
}
/* HQ artwork is selected by the CO's army style, not the player's palette.
 * Compare both map paths with the same map, owner colour and camera. */
static int hq_style_checks(void){
 static const unsigned cos[]={CO_JAKE,CO_OLAF,CO_EAGLE,CO_KANBEI,CO_HAWKE};
 static u32 original[256*192], flat[256*192], previous[5][256*192];
 unsigned owner=1, hqx=MAP_STATE->players[owner].hqX&127, hqy=MAP_STATE->players[owner].hqY&127;
 unsigned color=MAP_STATE->players[owner].armyColour, x=0,y=0;
 CHECK(hqx<MAP_STATE->unk_1c4->mapWidth && hqy<MAP_STATE->unk_1c4->mapHeight);
 CHECK(MAP_TILE_TERRAIN(MAP_TILE_AT(hqx,hqy))==TERRAIN_HQ);
 if(hqx>=16)x=hqx-8;if(hqy>=12)y=hqy-6;
 MAP_STATE->cursorX=hqx;MAP_STATE->cursorY=hqy;
 CHECK(!port_map_view_init());port_map_camera_follow(1);
 for(unsigned i=0;i<5;++i){
  char path[128];
  CHECK(port_co_select(owner,cos[i]));CHECK(MAP_STATE->players[owner].armyStyle==i+1);
  CHECK(MAP_STATE->players[owner].armyColour==color);
  CHECK(!port_map_view_draw(x,y,pixels));
  snprintf(path,sizeof(path),"build/native/hq-style-%u-flat.ppm",i+1);dump(path);
  if(!i)memcpy(flat,pixels,sizeof(flat));
  unsigned changed=0;
  for(unsigned py=0;py<192;++py)for(unsigned px=0;px<256;++px){
   if(pixels[py*256+px]==flat[py*256+px])continue;
   ++changed;
   CHECK(px/16+x==hqx && (py/16+y==hqy || py/16+y+1==hqy));
  }
  if(i)CHECK(changed>0);
  memcpy(previous[i],pixels,sizeof(pixels));
  CHECK(!port_map_camera_draw_current(pixels));
  snprintf(path,sizeof(path),"build/native/hq-style-%u-camera.ppm",i+1);dump(path);
  if(!i)memcpy(original,pixels,sizeof(original));
  else CHECK(memcmp(original,pixels,sizeof(original)));
 }
 for(unsigned i=0;i<5;++i)for(unsigned j=0;j<i;++j)CHECK(memcmp(previous[i],previous[j],sizeof(previous[i])));
 CHECK(port_co_select(owner,CO_JAKE));CHECK(!port_map_view_draw(x,y,pixels));CHECK(!memcmp(flat,pixels,sizeof(flat)));
 CHECK(!runtime.failed);puts("PASS: HQ artwork for five CO army styles, both renderers, unchanged owner colour and surrounding 2D pixels");return 0;
}
/* Same map and CO as the retail replay in war_room_hq_style.inp. */
static int hq_war_capture(void){
 CHECK(getenv("AWDS_RETAIL_SAVE"));CHECK(port_retail_progress_load(0));
 port_front_dual(1);port_front_intro_enable(0);CHECK(!port_front_init());
 port_task_destroy_all(&runtime);port_memory_reset();port_task_init(&runtime);port_event_prepare();
 CHECK(!port_task_start(&runtime,war_prepare_test));CHECK(!runtime.failed);
 CHECK(port_war_choose_cos(CO_KINDLE,0));CHECK(MAP_STATE->players[1].armyStyle==5 && MAP_STATE->players[1].armyColour==1);
 CHECK(port_war_deploy());CHECK(!port_map_view_init());port_map_camera_follow(1);
 port_input_init();port_map_animation_tick(30);
 CHECK(!port_map_camera_draw_current(pixels));port_battle_draw_field_hud(pixels,1);dump("build/native/hq-war-kindle-lower.ppm");
 port_battle_draw_top(pixels);dump("build/native/hq-war-kindle-upper.ppm");
 CHECK(!runtime.failed);port_front_close();puts("PASS: Black Hole CO deployment with red army colour on Spann Island");return 0;
}
/* The clear-weather bird effect must not consume gameplay RNG or depend
 * on how many times a framebuffer has been drawn. Check the original
 * frame sizes, HD scaling, clipping, and weather/tileset gates. */
static int ambient_checks(void){
 static u32 low[256*192],again[256*192],high[512*384];
 unsigned seed=gRngState,visible=0,moved=0,clouds=0,chosen=0,cloud_changes=0,previous_clouds=0;
 CHECK(!port_map_view_init());
 MAP_STATE->unk_1c4->weather=WEATHER_CLEAR;MAP_STATE->unk_1c4->tileset=0;
 for(unsigned f=0;f<2048;f+=16){
  port_map_animation_tick(f);memset(low,0,sizeof(low));
  port_weather_draw_birds(low,1,0,0);
  if(port_weather_bird_pixels()){
   ++visible;chosen=f;
   memset(again,0,sizeof(again));port_weather_draw_birds(again,1,0,0);CHECK(!memcmp(low,again,sizeof(low)));
   memset(high,0,sizeof(high));port_weather_draw_birds(high,2,0,0);
   for(unsigned n=0;n<256*192;++n)CHECK(low[n]==high[(n/256)*2*512+(n%256)*2]);
   port_map_animation_tick(f+16);memset(again,0,sizeof(again));port_weather_draw_birds(again,1,0,0);moved+=memcmp(low,again,sizeof(low))!=0;
  }
 }
 CHECK(visible>0 && moved>0 && seed==gRngState);
 port_map_animation_tick(chosen);MAP_STATE->unk_1c4->weather=WEATHER_RAIN;
 memset(low,0,sizeof(low));port_weather_draw_birds(low,1,0,0);CHECK(!port_weather_bird_pixels());
 MAP_STATE->unk_1c4->weather=WEATHER_CLEAR;MAP_STATE->unk_1c4->tileset=1;port_weather_draw_birds(low,1,0,0);CHECK(!port_weather_bird_pixels());
 MAP_STATE->unk_1c4->tileset=0;port_camera_follow(1);
 for(unsigned f=0;f<256;f+=32){
  port_map_animation_tick(f);CHECK(!port_map_camera_draw_current(pixels));
  unsigned count=port_map_cloud_pixels();clouds+=count>0;cloud_changes+=f!=0 && count!=previous_clouds;previous_clouds=count;
  memcpy(again,pixels,sizeof(again));CHECK(!port_map_camera_draw_current(pixels));CHECK(count==port_map_cloud_pixels() && !memcmp(again,pixels,sizeof(again)));
 }
 CHECK(clouds>0 && cloud_changes>0);
 MAP_STATE->unk_1c4->weather=WEATHER_RAIN;CHECK(!port_map_camera_draw_current(pixels));CHECK(!port_map_cloud_pixels() && !port_weather_bird_pixels());
 MAP_STATE->unk_1c4->weather=WEATHER_CLEAR;
 CHECK(seed==gRngState && !runtime.failed);
 printf("PASS: %u visible bird samples, %u animated changes, %u cloud samples; stable RNG and HD raster\n",visible,moved,clouds);return 0;
}
/* Capture native Spann Island across the same idle sequence as the
 * retail scenario. Initial cosmetic random offsets are not synchronized. */
static int ambient_war_capture(void){
 CHECK(!hq_war_capture());
 unsigned visible=0;
 for(unsigned f=0;f<=1200;f+=30){char path[128];
  port_map_animation_tick(f);CHECK(!port_map_camera_draw_current(pixels));
  unsigned birds=port_weather_bird_pixels();visible+=birds!=0;
  port_battle_draw_field_hud(pixels,1);
  snprintf(path,sizeof(path),"build/native/ambient-%04u%s.ppm",f,birds?"-birds":"");dump(path);
 }
 CHECK(visible>0);printf("PASS: %u native idle frames with visible birds\n",visible);return 0;
}
/* Exercise the actual destination menu, drop picker and boarding path for both
 * settings. No extra flags or turn-state fields are used in the save format. */
#include "../common/gameplay_options.h"
static void transport_option(const char *value){
#ifdef _WIN32
 _putenv_s(AWDS_FREE_TRANSPORT_ENV,value?value:"");
#else
 if(value)setenv(AWDS_FREE_TRANSPORT_ENV,value,1);else unsetenv(AWDS_FREE_TRANSPORT_ENV);
#endif
}
static void transport_tap_tile(unsigned x,unsigned y){
 MAP_STATE->cursorX=x;MAP_STATE->cursorY=y;tap(PAD_BUTTON_A);
}
static int transport_rule_checks(void){
 MapUnit *carrier,*cargo,*other;unsigned carrier_slot,cargo_slot;
 CHECK(!port_map_view_init());
 MAP_STATE->players[1].controller=PLAYER_CONTROLLER_HUMAN;
 MAP_STATE->players[2].controller=PLAYER_CONTROLLER_HUMAN;
 for(unsigned y=3;y<=8;++y)for(unsigned x=3;x<=8;++x)MAP_TILE_AT(x,y)=TERRAIN_PLAIN;
 transport_option(NULL);CHECK(!port_free_transport_enabled());
 transport_option("yes");CHECK(!port_free_transport_enabled());
 for(int enabled=0;enabled<=1;++enabled){
  transport_option(enabled?"1":"0");CHECK(port_free_transport_enabled()==enabled);
  port_menu_close();port_battle_cancel();memset(MAP_STATE->units,0,MAP_UNIT_COUNT*sizeof(MapUnit));
  carrier=Unit_Create(5,5,UNIT_APC);cargo=Unit_Create(5,5,UNIT_INFANTRY);other=Unit_Create(8,8,UNIT_MECH);
  CHECK(carrier && cargo && other);carrier_slot=carrier-MAP_STATE->units;cargo_slot=cargo-MAP_STATE->units;
  carrier->flags=MAP_UNIT_CARRYING;carrier->cargo[0]=cargo_slot;cargo->flags=MAP_UNIT_CARRIED;other->flags=0;
  Map_RebuildUnitTiles();
  /* A stationary drop costs the carrier its action only in retail mode. */
  transport_tap_tile(5,5);CHECK(port_battle_selection_active());transport_tap_tile(5,5);CHECK(port_menu_active() && rows()==2);choose(0);
  {int x,y;unsigned dirs;CHECK(port_battle_unload_range(&x,&y,&dirs) && x==5 && y==5 && (dirs&PORT_DROP_LEFT));}
  transport_tap_tile(4,5);CHECK(!port_battle_selection_active() && cargo->x==4 && cargo->y==5 && !(cargo->flags&MAP_UNIT_CARRIED) && (cargo->flags&MAP_UNIT_WAITED));
  CHECK(!carrier->cargo[0] && !(carrier->flags&MAP_UNIT_CARRYING));CHECK(!!(carrier->flags&MAP_UNIT_WAITED)==!enabled);
  CHECK(!port_battle_select(4,5));
  if(enabled){CHECK(port_battle_select(5,5));CHECK(port_battle_move(6,5));CHECK(carrier->x==6 && (carrier->flags&MAP_UNIT_WAITED));}
  else CHECK(!port_battle_select(5,5));
  /* A spent carrier can still be boarded by a fresh passenger in either
   * mode; unloading it again is new only for the optional rule. */
  unsigned cx=carrier->x;cargo->x=cx;cargo->y=4;cargo->flags=0;Map_RebuildUnitTiles();
  transport_tap_tile(cx,4);transport_tap_tile(cx,5);
  for(unsigned frame=0;frame<100 && port_battle_motion_active();++frame)port_battle_input(0);
  CHECK(port_menu_active() && rows()==1);choose(0);CHECK(carrier->cargo[0]==cargo_slot && (cargo->flags&MAP_UNIT_CARRIED) && (cargo->flags&MAP_UNIT_WAITED) && (carrier->flags&MAP_UNIT_WAITED));
  if(!enabled){CHECK(!port_battle_select(cx,5));continue;}
  /* An already-used carrier gets a drop-only popup, no attack, wait,
   * supply, repair or movement, including via the direct adapters. */
  transport_tap_tile(cx,5);CHECK(port_menu_active() && rows()==1 && port_battle_drop_only());
  CHECK(!port_battle_destination_can_fire() && !port_battle_destination_fire_blocked());
  CHECK(!port_battle_move(cx+1,5) && !port_battle_confirm_wait() && !port_battle_queue_action(0) && !port_battle_support_action(3));
  choose(0);transport_tap_tile(cx+2,5);CHECK(port_battle_selection_active() && carrier->cargo[0]==cargo_slot); /* invalid: nonadjacent */
  tap(PAD_BUTTON_B);CHECK(port_menu_active() && rows()==1);choose(0);transport_tap_tile(cx,4);
  CHECK(!port_battle_selection_active() && (carrier->flags&MAP_UNIT_WAITED) && cargo->y==4 && (cargo->flags&MAP_UNIT_WAITED));
  CHECK(!port_battle_select(cx,5));
  /* A paralysed transport must not gain a new action. */
  carrier->cargo[0]=cargo_slot;cargo->flags=MAP_UNIT_CARRIED;carrier->flags=MAP_UNIT_CARRYING|MAP_UNIT_WAITED|MAP_UNIT_PARALYSED;Map_RebuildUnitTiles();
  CHECK(!port_battle_select(cx,5));
  carrier->flags=MAP_UNIT_CARRYING|MAP_UNIT_WAITED;MAP_STATE->players[1].controller=PLAYER_CONTROLLER_AI;CHECK(!port_battle_select(cx,5));MAP_STATE->players[1].controller=PLAYER_CONTROLLER_HUMAN;
  /* Move and drop as a single command: movement is spent normally. */
  carrier->flags=MAP_UNIT_CARRYING;Map_RebuildUnitTiles();transport_tap_tile(cx,5);transport_tap_tile(cx,6);
  for(unsigned frame=0;frame<100 && port_battle_motion_active();++frame)port_battle_input(0);
  CHECK(port_menu_active() && rows()>=2);choose(0);transport_tap_tile(cx,7);
  CHECK(carrier->x==cx && carrier->y==6 && (carrier->flags&MAP_UNIT_WAITED) && cargo->y==7 && (cargo->flags&MAP_UNIT_WAITED));
  CHECK(!port_battle_select(cx,6));
  (void)carrier_slot;
 }
 /* Exercise every transport class and two-slot compaction on the original
  * unit/terrain rules. A spent armed ship must offer no attack or Wait. */
 static const struct { unsigned type,cargo,terrain,count; } cases[]={
  {UNIT_APC,UNIT_INFANTRY,TERRAIN_PLAIN,1},
  {UNIT_T_COPTER,UNIT_MECH,TERRAIN_PLAIN,1},
  {UNIT_BLACK_BOAT,UNIT_INFANTRY,TERRAIN_SHOAL,2},
  {UNIT_LANDER,UNIT_TANK,TERRAIN_SHOAL,2},
  {UNIT_CRUISER,UNIT_B_COPTER,TERRAIN_SEA,2},
  {UNIT_CARRIER,UNIT_FIGHTER,TERRAIN_SEA,2}
 };
 for(unsigned k=0;k<sizeof(cases)/sizeof(cases[0]);++k){
  port_menu_close();port_battle_cancel();memset(MAP_STATE->units,0,MAP_UNIT_COUNT*sizeof(MapUnit));
  MAP_TILE_AT(5,5)=cases[k].terrain;MAP_TILE_AT(4,5)=MAP_TILE_AT(6,5)=TERRAIN_PLAIN;
  carrier=Unit_Create(5,5,cases[k].type);CHECK(carrier);
  for(unsigned n=0;n<cases[k].count;++n){cargo=Unit_Create(5,5,cases[k].cargo);CHECK(cargo);carrier->cargo[n]=cargo-MAP_STATE->units;cargo->flags=MAP_UNIT_CARRIED;}
  carrier->flags=MAP_UNIT_WAITED|MAP_UNIT_CARRYING;Map_RebuildUnitTiles();
  for(unsigned n=0;n<cases[k].count;++n){
   transport_tap_tile(5,5);CHECK(port_menu_active() && rows()==cases[k].count-n && port_battle_drop_only());
   cargo=&MAP_STATE->units[carrier->cargo[0]];
   choose(0);transport_tap_tile(n?6:4,5);CHECK(!port_battle_selection_active() && (carrier->flags&MAP_UNIT_WAITED) && (cargo->flags&MAP_UNIT_WAITED) && !(cargo->flags&MAP_UNIT_CARRIED));
  }
  CHECK(!carrier->cargo[0] && !carrier->cargo[1] && !port_battle_select(5,5));
 }
 transport_option(NULL);CHECK(!runtime.failed);puts("PASS: all six transport classes and double cargo compaction");puts("PASS: opt-in stationary drop, acted-carrier boarding/drop-only menu, invalid/cancelled drop, move+drop, no second action, paralysis and retail defaults");return 0;
}
static int transport_save_checks(void){
 /* Use the caller's disposable AWDS_SAVE or AWDS_RETAIL_SAVE path. */
 CHECK(port_co_set_pair(1,CO_JAKE,CO_ANDY));CHECK(port_co_set_pair(2,CO_OLAF,CO_GRIT));
 memset(MAP_STATE->units,0,MAP_UNIT_COUNT*sizeof(MapUnit));
 MAP_STATE->players[1].controller=MAP_STATE->players[2].controller=PLAYER_CONTROLLER_HUMAN;
 MAP_STATE->currentPlayer=1;MAP_STATE->currentUnitBase=0;
 /* Pick legal naturally occurring plain or road tiles on the stock map. */
 unsigned x=0,y=0;
 for(unsigned yy=2;yy+2<MAP_STATE->unk_1c4->mapHeight && !x;++yy)for(unsigned xx=2;xx+2<MAP_STATE->unk_1c4->mapWidth;++xx){
  unsigned t=MAP_TILE_TERRAIN(MAP_TILE_AT(xx,yy)),a=MAP_TILE_TERRAIN(MAP_TILE_AT(xx-1,yy)),b=MAP_TILE_TERRAIN(MAP_TILE_AT(xx+1,yy));
  if((t==TERRAIN_PLAIN || t==TERRAIN_ROAD) && (a==TERRAIN_PLAIN || a==TERRAIN_ROAD) && (b==TERRAIN_PLAIN || b==TERRAIN_ROAD)){x=xx;y=yy;break;}
 }
 CHECK(x && y);
 MapUnit *carrier=Unit_Create(x,y,UNIT_APC),*cargo=Unit_Create(x,y,UNIT_INFANTRY);CHECK(carrier && cargo);
 unsigned cs=carrier-MAP_STATE->units,ps=cargo-MAP_STATE->units;
 carrier->flags=MAP_UNIT_WAITED|MAP_UNIT_CARRYING;carrier->cargo[0]=ps;cargo->flags=MAP_UNIT_CARRIED|MAP_UNIT_WAITED;
 MAP_STATE->currentPlayer=2;CHECK(Unit_Create(12,12,UNIT_INFANTRY));MAP_STATE->currentPlayer=1;MAP_STATE->currentUnitBase=0;
 MAP_STATE->cursorX=x;MAP_STATE->cursorY=y;Map_RebuildUnitTiles();transport_option("1");
 CHECK(port_battle_save_write());
 /* The same bytes remain valid and enforce the retail rule if Off. */
 transport_option("0");port_battle_save_select(PORT_SUSPEND_VERSUS);port_task_init(&runtime);port_event_prepare();CHECK(!port_task_start(&runtime,load));
 CHECK(MAP_STATE->units[cs].cargo[0]==ps && (MAP_STATE->units[cs].flags&MAP_UNIT_WAITED));CHECK(!port_battle_select(x,y));
 CHECK(!port_map_view_init());port_map_camera_follow(1);CHECK(!port_map_camera_draw_current(pixels));dump("build/native/free-transport-off.ppm");
 transport_option("1");transport_tap_tile(x,y);CHECK(port_menu_active() && rows()==1 && port_battle_drop_only());
 CHECK(!port_map_camera_draw_current(pixels));port_menu_draw(pixels);dump("build/native/free-transport-on.ppm");
 choose(0);transport_tap_tile(x-1,y);CHECK(!port_battle_selection_active() && (MAP_STATE->units[cs].flags&MAP_UNIT_WAITED) && !MAP_STATE->units[cs].cargo[0] && (MAP_STATE->units[ps].flags&MAP_UNIT_WAITED));
 CHECK(!port_map_camera_draw_current(pixels));dump("build/native/free-transport-unloaded.ppm");
 /* Native and retail use their ordinary save serializer after unloading. */
 if(!getenv("AWDS_FREE_TRANSPORT_KEEP_FIXTURE")){
  CHECK(port_battle_save_write());port_task_init(&runtime);port_event_prepare();CHECK(!port_task_start(&runtime,load));
  CHECK(!MAP_STATE->units[cs].cargo[0] && (MAP_STATE->units[cs].flags&MAP_UNIT_WAITED) && (MAP_STATE->units[ps].flags&MAP_UNIT_WAITED) && MAP_STATE->units[ps].x==x-1);
 }
 transport_option(NULL);CHECK(!runtime.failed);printf("PASS: %s save Continue with option Off/On, ordinary cargo/action flags (carrier %u,%u)\n",port_retail_save_enabled()?"retail":"native",x,y);return 0;
}
#ifdef AWDS_RETAIL_AI_INTEGRATION
static int delete_unit_checks(void){
 void port_feedback_cursor(u32 *,unsigned);
 unsigned slot=0,second=0,enemy=0,before=gPlayRecords.unitsDeleted;
 unsigned frame=0,flash=0,changed=0;static u32 base[256*192];
 port_task_destroy_all(&runtime);port_memory_reset();port_task_init(&runtime);port_event_prepare();
 starting_map=0x2d;CHECK(!port_task_start(&runtime,starting_prepare));port_input_init();
 MAP_STATE->currentPlayer=1;MAP_STATE->currentUnitBase=0;MAP_STATE->players[1].controller=MAP_STATE->players[2].controller=PLAYER_CONTROLLER_HUMAN;
 CHECK(!port_map_view_init());
 for(unsigned i=1;i<64;++i)if(MAP_STATE->units[i].type){MapUnit *u=&MAP_STATE->units[i];if(!slot || (u->x>=MAP_STATE->units[slot].x && u->y<=MAP_STATE->units[slot].y))slot=i;}
 for(unsigned i=1;i<64;++i)if(i!=slot && MAP_STATE->units[i].type){second=i;break;}
 for(unsigned i=65;i<128;++i)if(MAP_STATE->units[i].type){enemy=i;break;}
 CHECK(slot && second && enemy);
 MapUnit *u=&MAP_STATE->units[slot];u->flags&=~MAP_UNIT_WAITED;Map_RebuildUnitTiles();MAP_STATE->cursorX=u->x;MAP_STATE->cursorY=u->y;port_map_camera_follow(1);
 /* On this clear-weather map the sea border has both retail RGB6 shadow
  * levels, measured against melonDS. Sample a full texture drift cycle. */
 {unsigned shades[2]={0,0},seed=gRngState,previous=0,changes=0;
  for(unsigned f=0;f<2048;f+=128){
   port_map_animation_tick(f);CHECK(!port_map_camera_draw_current(pixels));
   unsigned n=port_map_cloud_pixels();changes+=f && n!=previous;previous=n;
   for(unsigned i=0;i<20*256;++i){shades[0]+=pixels[i]==0xff5db6ef;shades[1]+=pixels[i]==0xff59b2e7;}
   if(!(f%256)){char path[100];snprintf(path,sizeof(path),"build/native/cloud-delete-map-%04u.ppm",f);dump(path);}
  }
  CHECK(shades[0] && shades[1] && changes && seed==gRngState);
  printf("PASS: retail sea shadow colours (%u, %u samples), %u changes, stable RNG\n",shades[0],shades[1],changes);
 }
 port_menu_open_battle();choose(2);CHECK(port_menu_active());choose(0);CHECK(!port_menu_active() && port_menu_delete_active());
 port_map_animation_tick(24);CHECK(!port_map_camera_draw_current(pixels));memcpy(base,pixels,sizeof(base));port_feedback_cursor(pixels,24);CHECK(memcmp(base,pixels,sizeof(base)));
 memcpy(base,pixels,sizeof(base));port_menu_draw(pixels);CHECK(!memcmp(base,pixels,sizeof(base)));dump("build/native/delete-target.ppm");
 before=gPlayRecords.unitsDeleted;CHECK(port_menu_field_input(PAD_BUTTON_A));CHECK(PortRetailAi_CaptureViewPending() && u->type && gPlayRecords.unitsDeleted==before+1);
 CHECK(port_menu_field_input(PAD_BUTTON_A) && gPlayRecords.unitsDeleted==before+1);
 CHECK(port_menu_field_input(PAD_BUTTON_B) && port_menu_delete_active());
 while(PortRetailAi_CaptureViewPending() && frame<600){
  port_camera_follow(0);port_map_animation_tick(25+frame);CHECK(!port_map_camera_draw_current(pixels));port_feedback_cursor(pixels,25+frame);memcpy(base,pixels,sizeof(base));
  CHECK(!PortRetailAi_CaptureViewDraw(pixels));changed+=memcmp(base,pixels,sizeof(base))!=0;flash+=PortTile_Brightness>0;
  if(frame<120){char path[100];snprintf(path,sizeof(path),"build/native/delete-%03u.ppm",frame);dump(path);}++frame;
 }
 CHECK(frame>1 && frame<600 && changed && flash && !u->type && port_menu_delete_active() && gPlayRecords.unitsDeleted==before+1);
 CHECK(!runtime.failed);printf("PASS: retail deletion task %u frames, %u effect frames, %u flash frames\n",frame,changed,flash);
 CHECK(!port_map_camera_draw_current(pixels));port_feedback_cursor(pixels,25+frame);dump("build/native/delete-finished.ppm");
 u=&MAP_STATE->units[second];u->flags&=~MAP_UNIT_WAITED;MAP_STATE->cursorX=u->x;MAP_STATE->cursorY=u->y;
 CHECK(port_menu_field_input(PAD_BUTTON_A) && PortRetailAi_CaptureViewPending());
 for(frame=0;PortRetailAi_CaptureViewPending() && frame<600;++frame){port_camera_follow(0);CHECK(!port_map_camera_draw_current(pixels));CHECK(!PortRetailAi_CaptureViewDraw(pixels));}
 CHECK(!u->type && port_menu_delete_active() && gPlayRecords.unitsDeleted==before+2 && !runtime.failed);
 CHECK(port_menu_field_input(PAD_BUTTON_B) && !port_menu_delete_active());
 port_menu_open_battle();choose(2);choose(0);CHECK(port_menu_delete_active());
 u=&MAP_STATE->units[enemy];MAP_STATE->cursorX=u->x;MAP_STATE->cursorY=u->y;
 CHECK(port_menu_field_input(PAD_BUTTON_A) && u->type && !port_menu_delete_active() && gPlayRecords.unitsDeleted==before+2);
 for(unsigned i=1;i<64;++i)if(MAP_STATE->units[i].type){u=&MAP_STATE->units[i];break;}
 u->flags|=MAP_UNIT_WAITED;MAP_STATE->cursorX=u->x;MAP_STATE->cursorY=u->y;port_menu_open_battle();choose(2);choose(0);
 CHECK(port_menu_field_input(PAD_BUTTON_A) && u->type && !port_menu_delete_active());
 puts("PASS: repeat deletion, cancellation, enemy and spent-unit protection, no duplicate deletion credit");return 0;
}
#endif
int main(int argc,char **argv){
 const char *path=getenv("AWDS_SAVE");char backup[1024];FILE *f;unsigned day,seed;Player player;MapUnit unit,cargo;MapUnit *u;int x,y;unsigned i;
 if(!path){path="awds-menu-check.save";
#ifdef _WIN32
 _putenv_s("AWDS_SAVE",path);
#else
 setenv("AWDS_SAVE",path,1);
#endif
 }
 CHECK(snprintf(backup,sizeof(backup),"%s.test-good",path)<(int)sizeof(backup));remove(path);remove(backup);
 CHECK(gPlayRecords.visualMode==VISUAL_A);
 int transition_design=argc==2 && !strcmp(argv[1],"--design-transitions");
 int toolbar_design=argc==2 && !strcmp(argv[1],"--design-toolbar-ui");
 int menu_parity_design=argc==2 && !strcmp(argv[1],"--design-menu-parity");
 int cold_design=transition_design || toolbar_design || menu_parity_design || (argc==2 && !strcmp(argv[1],"--design-cold"));
 if(!cold_design)CHECK(!starting_checks());
 port_task_init(&runtime);port_event_prepare();if(!cold_design)CHECK(!port_task_start(&runtime,prepare));port_input_init();
 if(argc==2 && !strcmp(argv[1],"--tag-comparison")){
  int SuperPowerCost(int,int);static u32 upper[256*192];
  CHECK(port_retail_save_enabled() && port_retail_progress_load(0));
  CHECK(port_co_set_pair(1,CO_JAKE,CO_RACHEL));CHECK(port_co_select(2,CO_OLAF));
  MAP_STATE->players[1].front.charge=SuperPowerCost(1,0);MAP_STATE->players[1].back.charge=SuperPowerCost(1,1);
  CHECK(port_power_can_tag());CHECK(port_battle_save_write());
  CHECK(!port_map_view_init());port_map_camera_follow(1);CHECK(!port_map_camera_draw_current(pixels));port_battle_draw_field_hud(pixels,1);port_power_present_capture_map(pixels);
  port_battle_draw_top(upper);port_power_present_capture_upper(upper);
  port_power_present_enable(1);port_power_present_dual(1);CHECK(port_power_activate(3));
  unsigned f=0;while(port_power_present_active() && f<1000){CHECK(port_power_present_draw(pixels)==1);CHECK(port_power_present_draw_upper(upper));if(f%5==0){char name[96];snprintf(name,sizeof(name),"build/native/tag-compare-%03u-lower.ppm",f);dump(name);memcpy(pixels,upper,sizeof(upper));snprintf(name,sizeof(name),"build/native/tag-compare-%03u-upper.ppm",f);dump(name);}++f;}
  printf("PASS: retail suspend and native tag capture, %u frames\n",f);return 0;
 }
 #ifdef AWDS_RETAIL_AI_INTEGRATION
 if(argc==2 && !strcmp(argv[1],"--delete-unit"))return delete_unit_checks();
#endif
 if(argc==2 && !strcmp(argv[1],"--free-transport"))return transport_rule_checks();
 if(argc==2 && !strcmp(argv[1],"--free-transport-save"))return transport_save_checks();
 if(argc==2 && !strcmp(argv[1],"--intro-sync")){CHECK(!intro_timing_checks());CHECK(!boot_sequence_checks());puts("PASS: intro timeline clock and music continuity");return 0;}
 if(argc==2 && !strcmp(argv[1],"--combat-mode"))return combat_mode_front_checks();
 if(argc==2 && !strcmp(argv[1],"--combat-mode-retail"))return combat_mode_retail_checks();
 if(argc==2 && !strcmp(argv[1],"--combat-checkpoint"))return combat_checkpoint_checks();
 #ifdef AWDS_RETAIL_AI_INTEGRATION
 if(argc==2 && !strcmp(argv[1],"--survival-battle"))return survival_battle_checks();
 if(argc==2 && !strcmp(argv[1],"--survival-suspend"))return survival_suspend_checks(0);
 if(argc==2 && !strcmp(argv[1],"--survival-export"))return survival_suspend_checks(1);
 if(argc==2 && !strcmp(argv[1],"--survival-finish"))return survival_finish_checks();
 if(argc==2 && !strcmp(argv[1],"--survival-all-suspends"))return survival_all_suspend_checks();
 if(argc==2 && !strcmp(argv[1],"--survival-self-play"))return survival_self_play_checks();
 if(argc==2 && !strcmp(argv[1],"--war-room-cpu"))return war_cpu_checks(0,0);
 if(argc==2 && !strcmp(argv[1],"--war-room-self-play"))return war_cpu_checks(1,0);
 if(argc==2 && !strcmp(argv[1],"--war-room-resumed-cpu"))return war_cpu_checks(0,1);
 if(argc==2 && !strcmp(argv[1],"--war-room-cpu-rules"))return war_cpu_rules_checks();
 if(argc==2 && !strcmp(argv[1],"--war-room-linked"))return war_linked_checks();
#endif
 if(argc==2 && !strcmp(argv[1],"--war-room-retail-resume"))return war_retail_resume_checks(0);
 if(argc==2 && !strcmp(argv[1],"--war-room-retail-setup-resume"))return war_retail_resume_checks(1);
 if(argc==2 && !strcmp(argv[1],"--war-room-suspend"))return war_suspend_checks();
 if(argc==2 && !strcmp(argv[1],"--ambient"))return ambient_checks();
 if(argc==2 && !strcmp(argv[1],"--ambient-war-capture"))return ambient_war_capture();
 if(argc==2 && !strcmp(argv[1],"--hq-styles"))return hq_style_checks();
 if(argc==2 && !strcmp(argv[1],"--hq-war-capture"))return hq_war_capture();
 if(argc==2 && !strcmp(argv[1],"--war-room-deploy"))return war_deploy_checks();
 if(argc==2 && !strcmp(argv[1],"--war-room"))return war_room_checks(0);
 if(argc==2 && !strcmp(argv[1],"--war-room-retail"))return war_room_checks(1);
 if(argc==2 && !strcmp(argv[1],"--survival"))return survival_checks();
 if(argc==2 && !strcmp(argv[1],"--survival-continue-menu"))return survival_continue_menu_checks();
 if(argc==2 && !strcmp(argv[1],"--gallery"))return gallery_checks();
 if(argc==2 && !strcmp(argv[1],"--sound-room"))return sound_room_checks();
 if(argc==2 && !strcmp(argv[1],"--design-co"))return design_co_checks();
 if(argc==2 && !strcmp(argv[1],"--design-co-import"))return design_co_import_checks();
 if(argc==2 && !strcmp(argv[1],"--shop-full"))return shop_checks(1);
 if(argc==2 && !strcmp(argv[1],"--shop-fresh"))return shop_checks(0);
 if(argc==2 && !strcmp(argv[1],"--history-retail"))return history_retail_checks();
 if(argc==2 && !strcmp(argv[1],"--history"))return history_checks();
 if(argc==2 && !strcmp(argv[1],"--versus-pointer"))return versus_pointer_check();
#ifdef AWDS_RETAIL_AI_INTEGRATION
 if(argc==2 && !strcmp(argv[1],"--cpu-field-cursor"))return cpu_field_cursor_checks();
#endif
 if(argc==2 && !strcmp(argv[1],"--power-highlight-timing"))return power_highlight_timing_checks();
 if(argc==2 && !strcmp(argv[1],"--active-power-glow"))return active_power_glow_checks();
 if(argc==2 && !strcmp(argv[1],"--retail-results"))return retail_result_checks();
 if(argc==2 && !strcmp(argv[1],"--repeated-tags"))return repeated_tag_checks();
 if(argc==2 && !strcmp(argv[1],"--co-field-presentation"))return co_field_presentation_checks();
 if(argc==2 && !strcmp(argv[1],"--production-cursor"))return production_cursor_checks();
 if(argc==2 && !strcmp(argv[1],"--intel-menu"))return intel_menu_checks();
 if(argc==2 && !strcmp(argv[1],"--capture-no-visual"))return capture_no_visual_checks();
 if(argc==2 && !strcmp(argv[1],"--attack-targets"))return attack_target_checks();
 if(argc==2 && !strcmp(argv[1],"--expanded-versus"))return expanded_versus_checks();
 if(argc==2 && !strcmp(argv[1],"--selected-unit-hud"))return selected_unit_hud_checks();
 if(argc==2 && !strcmp(argv[1],"--battle-pointer"))return battle_pointer_checks();
 if(argc==2 && !strcmp(argv[1],"--custom-versus"))return custom_versus_checks();
 if(argc==2 && !strcmp(argv[1],"--design-entry"))return design_entry_checks();
 if(argc==5 && !strcmp(argv[1],"--design-capture"))return design_capture(argv[2],argv[3],argv[4]);
 if(cold_design){
  CHECK(!port_diagnostic_open("build/native/design-cold.log"));
  port_event_prepare();
  argv[1]="--design-play";
 }
 if(argc==2 && !strcmp(argv[1],"--design-play")){
  void MainMenu_StartPageFlip(int,int);
  port_front_intro_enable(cold_design);
  port_front_dual(1);
  CHECK(!port_front_init());
  if(cold_design){
   for(unsigned wait=0;wait<2000 && port_front_intro_active();++wait){
    CHECK(!port_front_draw(pixels));
    CHECK(!port_front_draw_top(pixels));
    port_front_input(wait&1?PAD_BUTTON_A:0);
   }
   CHECK(!port_front_intro_active());
  }

  front_tap(PAD_BUTTON_A);
  for(unsigned frame=0;frame<120;++frame)CHECK(!port_front_draw(pixels));
  if(port_front_screen()==PORT_FRONT_TITLE)front_tap(PAD_BUTTON_A);
  CHECK(port_front_screen()==PORT_FRONT_MODES);
  for(unsigned frame=0;frame<120;++frame)CHECK(!port_front_draw(pixels));
  MainMenu_StartPageFlip(8,1);
  for(unsigned frame=0;frame<24;++frame)CHECK(!port_front_draw(pixels));
  CHECK(port_front_page()==8);
  MenuButton_Select(1);
  if(cold_design)CHECK(!port_front_click(100,95));
  else front_tap(PAD_BUTTON_A);
  CHECK(port_front_screen()==PORT_FRONT_DESIGN);
  CHECK(port_front_music()==0x34);
  CHECK(!port_front_draw(pixels));dump("build/native/design-room-entry-lower.ppm");
  CHECK(!port_front_draw_top(pixels));dump("build/native/design-room-entry-upper.ppm");
  if(transition_design){CHECK(port_front_design_transition_active());front_tap(PAD_BUTTON_B);CHECK(port_front_design_intro_active());}
  CHECK(!design_wait_transition());
  if(transition_design){
   for(unsigned page=0;page<7;++page){
    CHECK(port_front_design_intro_active());CHECK(!port_front_design_transition_active());
    front_tap(PAD_BUTTON_A);front_tap(PAD_BUTTON_A);
   }
   CHECK(port_front_design_transition_active());CHECK(!design_wait_transition());
   CHECK(!port_front_design_intro_active());
   puts("PASS: all seven original guide pages and delayed slide-out");
   return design_transition_checks();
  }
  if(port_front_design_intro_active())front_tap(PAD_BUTTON_B); /* Skip guide without editing the draft. */
  CHECK(!design_wait_transition());
  if(toolbar_design)return design_toolbar_ui_checks();
  if(menu_parity_design)return design_menu_parity_checks();
  if(cold_design){
   CHECK(!design_toolbar_checks());
   CHECK(!design_drag_check());
   /* Save the generated map before switching into the legacy slot tests. */
   front_tap(PAD_BUTTON_X);
   CHECK(!port_front_draw(pixels));dump("build/native/design-room-generated.ppm");
   for(unsigned step=0;step<19;++step)front_tap(PAD_KEY_RIGHT);
   for(unsigned step=0;step<8;++step)front_tap(PAD_KEY_DOWN);
   CHECK(!port_front_draw(pixels));dump("build/native/design-room-generated-edge.ppm");
  }
  front_tap(PAD_BUTTON_L|PAD_BUTTON_R);
  front_tap(PAD_BUTTON_L|PAD_BUTTON_R); /* Return from retail slots to the local draft. */
  CHECK(!design_wait_ui());CHECK(!port_front_click(144,16));CHECK(!design_wait_transition());
  CHECK(!port_front_click(16,174));CHECK(!design_wait_transition());
  CHECK(!design_wait_ui());CHECK(!port_front_click(240,16));CHECK(!design_wait_transition());
  CHECK(!port_front_click(16,35));CHECK(!design_wait_transition());
  front_tap(PAD_BUTTON_R);
  CHECK(!port_front_input(PAD_BUTTON_A));
  CHECK(!port_front_input(PAD_BUTTON_A|PAD_KEY_RIGHT));
  CHECK(!port_front_input(0));
  front_tap(PAD_KEY_LEFT);
  front_tap(PAD_BUTTON_START);
  front_tap(PAD_BUTTON_R);
  front_tap(PAD_BUTTON_A);
  front_tap(PAD_KEY_RIGHT);
  front_tap(PAD_BUTTON_Y);
  front_tap(PAD_BUTTON_R);
  front_tap(PAD_BUTTON_A);
  front_tap(PAD_BUTTON_START);
  for(unsigned step=0;step<3;++step)front_tap(PAD_BUTTON_R);
  front_tap(PAD_BUTTON_A);
  CHECK(!port_front_input(PAD_BUTTON_SELECT));
  port_front_input(0);
  front_tap(PAD_BUTTON_START);
  front_tap(PAD_BUTTON_A);
  CHECK(!port_front_input(PAD_BUTTON_SELECT));
  port_front_input(0);
  front_tap(PAD_BUTTON_START);
  for(unsigned step=0;step<3;++step)front_tap(PAD_BUTTON_L);
  front_tap(PAD_BUTTON_A);
  front_tap(PAD_BUTTON_START);
  front_tap(PAD_BUTTON_A);
  front_tap(PAD_BUTTON_START);
  front_tap(PAD_KEY_RIGHT);
  for(unsigned step=0;step<5;++step)front_tap(PAD_BUTTON_R);
  front_tap(PAD_BUTTON_A); /* Player 1 HQ at (2,0) */
  CHECK(!port_front_input(PAD_BUTTON_SELECT)); /* Both HQs are required. */
  port_front_input(0);
  front_tap(PAD_KEY_RIGHT);
  front_tap(PAD_BUTTON_R);
  front_tap(PAD_BUTTON_A); /* Player 2 HQ at (3,0) */
  front_tap(PAD_KEY_RIGHT);
  front_tap(PAD_BUTTON_R);
  front_tap(PAD_BUTTON_A); /* Player 1 base at (4,0) */
  front_tap(PAD_KEY_RIGHT);
  front_tap(PAD_BUTTON_L);
  front_tap(PAD_BUTTON_L);
  front_tap(PAD_BUTTON_A); /* Move player 1 HQ to (5,0). */
  CHECK(!port_front_draw(pixels));dump("build/native/design-room-map-lower.ppm");
  CHECK(!port_front_draw_top(pixels));dump("build/native/design-room-map-upper.ppm");
  CHECK(port_front_input(PAD_BUTTON_SELECT)==PORT_FRONT_LAUNCH_DESIGN);
  CHECK(!port_front_prepare_design_battle());
  CHECK(port_battle_is_design());
  CHECK(MAP_STATE->mapTiles->mapCells[0]==97);
  CHECK(MAP_TILE_TERRAIN(MAP_STATE->mapTiles->tiles[1])==TERRAIN_ROAD);
  CHECK(MAP_STATE->units[1].type==UNIT_INFANTRY && MAP_STATE->units[1].x==0);
  CHECK(MAP_STATE->units[65].type==UNIT_MECH && MAP_STATE->units[65].x==1);
  CHECK(MAP_STATE->players[1].controller==PLAYER_CONTROLLER_HUMAN);
  CHECK(MAP_STATE->players[2].controller==PLAYER_CONTROLLER_HUMAN);
  port_turn_start_battle();
  CHECK(MAP_STATE->players[1].hqX==5 && MAP_STATE->players[2].hqX==3);
  CHECK(MAP_STATE->players[1].unk_10[0]==1);
  CHECK(MAP_STATE->mapTiles->tiles[2]==TERRAIN_PLAIN);
  CHECK(MAP_STATE->mapTiles->tiles[4]==MAP_TILE(TERRAIN_BASE,1));
  CHECK(MAP_STATE->unk_608c[0].tile==MAP_TILE(TERRAIN_HQ,2));
  CHECK(MAP_STATE->unk_608c[1].tile==MAP_TILE(TERRAIN_BASE,1));
  CHECK(MAP_STATE->unk_608c[2].tile==MAP_TILE(TERRAIN_HQ,1));
  CHECK(MAP_STATE->unk_608c[3].tile==0xff);
  u16 authored_cells[16*12];memcpy(authored_cells,MAP_STATE->mapTiles->mapCells,sizeof authored_cells);
  CHECK(port_match_start() && port_turn_end());
  CHECK(MAP_STATE->currentPlayer==2 && port_match_yield());
  CHECK(port_match_finished() && port_match_winner()==1);
  /* Simulate a changed battle tile: returning and replaying must restore the draft. */
  MAP_STATE->mapTiles->mapCells[0]=0;
  port_match_reset();port_front_return_to_design();
  CHECK(port_front_screen()==PORT_FRONT_DESIGN && port_front_music()==0x34);
  CHECK(!port_front_input(PAD_BUTTON_B)); /* Result-confirm key cannot discard draft. */
  CHECK(port_front_screen()==PORT_FRONT_DESIGN);
  CHECK(!port_front_input(0));
  CHECK(!port_front_draw(pixels));CHECK(!port_front_draw_top(pixels));
  CHECK(port_front_input(PAD_BUTTON_SELECT)==PORT_FRONT_LAUNCH_DESIGN);
  CHECK(!port_front_prepare_design_battle());
  CHECK(!memcmp(authored_cells,MAP_STATE->mapTiles->mapCells,sizeof authored_cells));
  CHECK(MAP_STATE->units[1].type==UNIT_INFANTRY && MAP_STATE->units[1].x==0);
  CHECK(MAP_STATE->units[65].type==UNIT_MECH && MAP_STATE->units[65].x==1);
  port_front_design_launch_failed();CHECK(port_front_screen()==PORT_FRONT_DESIGN);
  CHECK(!port_front_input(0));CHECK(!port_front_draw(pixels));
  CHECK(port_front_input(PAD_BUTTON_SELECT)==PORT_FRONT_LAUNCH_DESIGN);
  CHECK(!port_front_prepare_design_battle());
  CHECK(!memcmp(authored_cells,MAP_STATE->mapTiles->mapCells,sizeof authored_cells));
  CHECK(!runtime.failed);
  puts("PASS: Design Room placement, test battle victory, return, failed launch recovery and identical replay");
  return 0;
 }
 if(argc==2 && !strcmp(argv[1],"--campaign-early-battles")){port_front_dual(1);port_front_intro_enable(0);CHECK(!port_front_init());port_battle_save_select(PORT_SUSPEND_CAMPAIGN);return campaign_battle_checks();}
 if(argc==4 && !strcmp(argv[1],"--campaign-opening-audit"))return campaign_opening_audit((unsigned)atoi(argv[2]),(unsigned)atoi(argv[3]));
 if(argc==2 && !strcmp(argv[1],"--campaign-power-meter"))return campaign_power_meter_checks();
 if(argc==2 && !strcmp(argv[1],"--campaign-effects")){port_front_dual(1);port_front_intro_enable(0);return campaign_effects_checks();}
#ifdef AWDS_RETAIL_AI_INTEGRATION
 if(argc==2 && !strcmp(argv[1],"--field-destruction"))return field_destruction_checks(0,0);
 if(argc==2 && !strcmp(argv[1],"--field-sinking"))return field_destruction_checks(0,1);
 if(argc==2 && !strcmp(argv[1],"--post-battle-destruction"))return field_destruction_checks(1,0);
 if(argc==2 && !strcmp(argv[1],"--mission9"))return mission9_checks();
 if(argc==2 && !strcmp(argv[1],"--campaign-after-10"))return campaign_after_ten_checks();
 if(argc==2 && !strcmp(argv[1],"--campaign-after-12"))return campaign_beyond_twelve_checks();
 if(argc==2 && !strcmp(argv[1],"--hard-campaign-flow"))return hard_campaign_flow_checks();
 if(argc==2 && !strcmp(argv[1],"--retail-special-suspend"))return retail_campaign_special_suspend_checks();
 if(argc==2 && !strcmp(argv[1],"--campaign-finale"))return campaign_finale_checks();
 if(argc==2 && !strcmp(argv[1],"--campaign-ending-resume"))return campaign_ending_resume_checks(0,0);
 if(argc==2 && !strcmp(argv[1],"--campaign-recap"))return campaign_ending_resume_checks(1,0);
 if(argc==2 && !strcmp(argv[1],"--campaign-hard-ending"))return campaign_ending_resume_checks(2,1);
 if(argc==2 && !strcmp(argv[1],"--campaign-normal-ending"))return campaign_ending_resume_checks(2,0);
 if(argc==2 && !strcmp(argv[1],"--campaign-hard-recap"))return campaign_ending_resume_checks(1,1);
 if(argc==2 && !strcmp(argv[1],"--campaign-credits-save"))return campaign_credits_save_checks();
 if(argc==2 && !strcmp(argv[1],"--campaign-after-15"))return campaign_after_omens_checks();
 if(argc==2 && !strcmp(argv[1],"--campaign-labs"))return campaign_labs_checks();
#endif
 if(argc==2 && !strcmp(argv[1],"--hard-campaign-maps"))return hard_campaign_map_checks();
 if(argc==2 && !strcmp(argv[1],"--linked-campaign"))return linked_campaign_checks();
 if(argc==2 && !strcmp(argv[1],"--front-ai"))return front_ai_checks();
 if(argc==2 && !strcmp(argv[1],"--cross-front"))return cross_front_checks();
 if(argc==2 && !strcmp(argv[1],"--ds-select"))return ds_selector_checks();
 if(argc==2 && !strcmp(argv[1],"--two-front-turns"))return two_front_turns_checks();
 if(argc==2 && !strcmp(argv[1],"--two-maps"))return two_maps_checks();
 if(argc==2 && !strcmp(argv[1],"--check-supply"))return check_supply_checks();
 if(argc==2 && !strcmp(argv[1],"--corner-panel"))return corner_panel_checks();
 if(argc==2 && !strcmp(argv[1],"--selection-dialogue"))return selection_dialogue_checks();
 if(argc==2 && !strcmp(argv[1],"--day-dialogue"))return day_dialogue_checks();
 if(argc==2 && !strcmp(argv[1],"--campaign-gallery"))return campaign_gallery_checks();
 if(argc==2 && !strcmp(argv[1],"--retail-save"))return retail_save_checks();
 if(argc==2 && !strcmp(argv[1],"--campaign-unlock"))return campaign_navigation_checks();
 if(argc==2 && !strcmp(argv[1],"--campaign-skills"))return campaign_skills_checks();
 if(argc==2 && !strcmp(argv[1],"--campaign-experience"))return campaign_experience_checks();
 if(argc==2 && !strcmp(argv[1],"--co-music"))return campaign_music_checks();
 if(argc==2 && (!strcmp(argv[1],"--campaign") || !strcmp(argv[1],"--campaign-battles")))goto campaign_front_checks;
 CHECK(!port_map_view_init());CHECK(!production_checks());
 CHECK(port_co_set_pair(1,CO_JAKE,CO_ANDY));CHECK(port_co_set_pair(2,CO_OLAF,CO_GRIT));
 memset(MAP_STATE->units,0,MAP_UNIT_COUNT*sizeof(MapUnit));
 u=Unit_Create(5,5,UNIT_TANK);CHECK(u);u->hp=31;u->flags=0;
 u=Unit_Create(4,5,UNIT_MECH);CHECK(u);u->captureProgress=7;u->flags=MAP_UNIT_CARRIED;
 u=Unit_Create(4,5,UNIT_APC);CHECK(u);u->cargo[0]=2;u->flags=MAP_UNIT_CARRYING;
 MAP_STATE->currentPlayer=2;u=Unit_Create(12,12,UNIT_INFANTRY);CHECK(u);MAP_STATE->currentPlayer=1;MAP_STATE->currentUnitBase=0;
 MAP_STATE->players[1].front.charge=37;MAP_STATE->players[1].back.charge=20;MAP_STATE->day=7;MAP_STATE->cursorX=6;MAP_STATE->cursorY=6;
 MAP_STATE->players[1].funds=12345;MAP_STATE->unk_1c4->fog=1;MAP_STATE->unk_1c4->weather=WEATHER_RAIN;MAP_STATE->unk_1c4->nextWeather=WEATHER_SNOW;
 data_027c027c->unk_5c[0]->weatherDays[1]=2;gRngState=0x12345678;data_022a72c8[1][1].words[0]=0x400;gGameFlagsLow[2]=0x81;Map_RebuildUnitTiles();
 CHECK(!port_map_view_init());CHECK(!port_map_camera_draw_current(pixels));
 /* Empty-terrain Z opens the six-entry popup; rows match retail's 16px. */
 tap(PAD_BUTTON_A);CHECK(port_menu_active() && rows()==6);port_menu_draw(pixels);dump("build/native/battle-menu-retail.ppm");
 CHECK(gMenuButtons[0].x==96 && gMenuButtons[0].y==24 && gMenuButtons[1].y-gMenuButtons[0].y==16);
 CHECK(gMenuButtons[0].width>0 && gMenuButtons[5].y+16<=192);
 /* Intel lists only this army and excludes carried cargo. Finding a unit
  * changes the cursor, never commits an action, spends fuel or rolls luck. */
 day=MAP_STATE->day;seed=gRngState;unit=MAP_STATE->units[1];choose(1);CHECK(rows()==3);choose(1);CHECK(rows()==3);choose(0);
 CHECK(!port_menu_active() && MAP_STATE->cursorX==5 && MAP_STATE->cursorY==5 && !memcmp(&unit,&MAP_STATE->units[1],sizeof(unit)) && seed==gRngState);
 {PlayerInfoSpriteTask t={0};static const int out[]={0,2,9,20,36,56,81,110,144};
 port_co_slide_init(&t,0);CHECK(t.slideX==0 && t.prevCoButton==0 && t.slideFrame==8);
 for(i=0;i<9;++i){port_co_slide_tick(&t,1);CHECK(t.slideX==out[i] && t.prevCoButton==0);}
 for(i=0;i<3;++i){port_co_slide_tick(&t,1);CHECK(t.prevCoButton==0 && t.slideX==144);}
 port_co_slide_tick(&t,1);CHECK(t.prevCoButton==1 && t.slidingIn && t.slideFrame==0);
 for(i=0;i<9;++i){port_co_slide_tick(&t,1);CHECK(t.slideX==(int)(144*(8-i)*(8-i)/64));}
 port_co_slide_tick(&t,0);port_co_slide_tick(&t,0);port_co_slide_tick(&t,0);CHECK(t.slideX>0);port_co_slide_tick(&t,1);CHECK(t.slidingIn && t.prevCoButton==1);
 for(i=0;i<9;++i){port_co_slide_tick(&t,1);}CHECK(t.slideX==0);
 port_co_slide_init(&t,0);for(i=0;i<10;++i)port_co_slide_tick(&t,1);
 CHECK(t.waitFrames==2);port_co_slide_tick(&t,2);CHECK(t.waitFrames==1 && t.prevCoButton==0);
 for(i=0;i<4;++i){port_co_slide_tick(&t,2);}CHECK(t.prevCoButton==2);
 for(i=0;i<4;++i){port_co_slide_tick(&t,2);}CHECK(t.slideX>0 && t.slideX<144);
 {int x=t.slideX;port_co_slide_tick(&t,3);CHECK(!t.slidingIn && t.slideX==x && t.prevCoButton==2);}
 for(i=0;i<25;++i){port_co_slide_tick(&t,3);}CHECK(t.prevCoButton==3 && t.slideX==0);

 }
 port_menu_open_battle();choose(0);CHECK(port_menu_active());tap(PAD_KEY_RIGHT);
 CHECK(port_menu_draw_upper(pixels));dump("build/native/co-info-slide.ppm");
 {u32 before[256*192];memcpy(before,pixels,sizeof(before));CHECK(port_menu_draw_upper(pixels));CHECK(!memcmp(before,pixels,sizeof(before)));}
 for(i=0;i<25;++i)port_battle_input(0);
 CHECK(port_menu_draw_upper(pixels));dump("build/native/co-info-upper.ppm");port_menu_draw(pixels);dump("build/native/co-info-profile.ppm");{unsigned at,dark=0;for(at=40*256;at<180*256;++at)if((pixels[at]>>16&255)<64 && (pixels[at]>>8&255)<64 && (pixels[at]&255)<64)++dark;CHECK(dark>100);}
 for(i=0;i<3;++i){tap(PAD_KEY_DOWN);port_menu_draw(pixels);CHECK(port_menu_draw_upper(pixels) && !runtime.failed);}tap(PAD_KEY_LEFT);tap(PAD_KEY_LEFT);CHECK(gRngState==seed && MAP_STATE->players[1].front.id==CO_JAKE && MAP_STATE->players[1].back.id==CO_ANDY);tap(PAD_BUTTON_B);
 MAP_STATE->visualMode=1;port_cutscene_enable(1);choose(2);CHECK(rows()==5);CHECK(!port_map_camera_draw_current(pixels));port_menu_draw(pixels);dump("build/native/options-retail.ppm");choose(2);CHECK(!MAP_STATE->musicReady);choose(2);CHECK(MAP_STATE->musicReady);
 for(i=2;i<=5;++i){choose(3);CHECK(MAP_STATE->visualMode==i%5 && port_cutscene_enabled()==(i%5!=0));}choose(3);CHECK(MAP_STATE->visualMode==1);tap(PAD_BUTTON_B);
 /* Cancel is non-mutating; save requires a second deliberate confirmation. */
 choose(3);tap(PAD_BUTTON_B);CHECK(!port_battle_save_map());choose(3);choose(1);CHECK(port_battle_save_map()==1);
 CHECK(day==MAP_STATE->day && seed==gRngState);player=MAP_STATE->players[1];unit=MAP_STATE->units[1];cargo=MAP_STATE->units[2];x=MAP_STATE->cursorX;y=MAP_STATE->cursorY;
 tap(PAD_BUTTON_B);tap(PAD_BUTTON_B);CHECK(!port_menu_active());
 /* Reject corrupt/truncated records without altering a running battle. */
 CHECK(!rename(path,backup));f=fopen(path,"wb");CHECK(f);fwrite("AWDSNB",1,6,f);fclose(f);CHECK(!port_battle_save_map() && !port_battle_save_load());CHECK(!memcmp(&player,&MAP_STATE->players[1],sizeof(player)) && gRngState==seed);remove(path);CHECK(!rename(backup,path));
 f=fopen(path,"r+b");CHECK(f);CHECK(!fseek(f,-1,SEEK_END));{int byte=fgetc(f);CHECK(byte!=EOF);CHECK(!fseek(f,-1,SEEK_END));fputc(byte^0x80,f);fclose(f);CHECK(!port_battle_save_map());f=fopen(path,"r+b");CHECK(f);CHECK(!fseek(f,-1,SEEK_END));fputc(byte,f);fclose(f);}CHECK(port_battle_save_map()==1);
 /* A suspended cargo load/capture counter and internal HP=31 are exact. */
 MAP_STATE->players[1].funds=0;MAP_STATE->units[1].hp=100;MAP_STATE->units[2].captureProgress=0;gRngState=99;data_022a72c8[1][1].words[0]=0;gGameFlagsLow[2]=0;
 CHECK(!port_task_start(&runtime,load) && !runtime.failed);CHECK(!memcmp(&player,&MAP_STATE->players[1],sizeof(player)));CHECK(!memcmp(&unit,&MAP_STATE->units[1],sizeof(unit)));CHECK(!memcmp(&cargo,&MAP_STATE->units[2],sizeof(cargo)));
 CHECK(data_022a72c8[1][1].words[0]==0x400 && gGameFlagsLow[2]==0x81);
 CHECK(!port_map_view_init() && !port_map_camera_draw_current(pixels));
 CHECK(MAP_STATE->units[3].cargo[0]==2 && MAP_STATE->cursorX==x && MAP_STATE->cursorY==y && MAP_STATE->day==day && gRngState==seed);
 CHECK(MAP_STATE->unk_1c4->weather==WEATHER_RAIN && MAP_STATE->unk_1c4->nextWeather==WEATHER_SNOW && data_027c027c->unk_5c[0]->weatherDays[1]==2);
 CHECK(MAP_STATE->mapTiles->unk_508[5*16+4]==3 && !MAP_STATE->mapTiles->unitAt[12*16+12]);
 /* Continue is enabled on the real Versus page and returns the distinct
  * launch event; it does not fall through to a new-map/setup path. */
 port_front_dual(1);CHECK(!port_front_init());front_tap(PAD_BUTTON_A);for(i=0;i<20;++i)CHECK(!port_front_draw(pixels));front_tap(PAD_KEY_DOWN);front_tap(PAD_KEY_DOWN);front_tap(PAD_BUTTON_A);for(i=0;i<20;++i)CHECK(!port_front_draw(pixels));CHECK(port_front_page()==3 && gMenuButtons[1].active);
 front_tap(PAD_KEY_DOWN);port_front_input(0);CHECK(port_front_input(PAD_BUTTON_A)==2);port_front_close();
 /* Destination playback finishes before a command menu. Cancellation
  * returns to start without spending fuel/HP or revealing fog contacts. */
 for(i=0;i<2;++i){unsigned tick;port_menu_close();port_battle_cancel();port_input_init();MAP_STATE->unk_1c4->fog=i;MAP_STATE->unk_1c4->weather=WEATHER_CLEAR;MAP_STATE->units[1].flags=0;Map_RebuildUnitTiles();unit=MAP_STATE->units[1];seed=gRngState;MAP_STATE->cursorX=5;MAP_STATE->cursorY=5;tap(PAD_BUTTON_A);MAP_STATE->cursorX=5;MAP_STATE->cursorY=4;tap(PAD_BUTTON_A);CHECK(port_battle_motion_active() && !port_menu_active());
  for(tick=0;tick<100 && port_battle_motion_active();++tick){CHECK(!port_menu_active());port_battle_input(0);}CHECK(tick<100 && port_menu_active() && port_battle_preview_active());tap(PAD_BUTTON_B);CHECK(!port_menu_active() && !memcmp(&unit,&MAP_STATE->units[1],sizeof(unit)) && MAP_STATE->cursorX==5 && MAP_STATE->cursorY==5 && gRngState==seed);port_battle_cancel();
  MAP_STATE->cursorX=5;MAP_STATE->cursorY=5;tap(PAD_BUTTON_A);MAP_STATE->cursorY=4;tap(PAD_BUTTON_A);for(tick=0;tick<100 && port_battle_motion_active();++tick)port_battle_input(0);CHECK(port_menu_active());choose(rows()-1);CHECK(!port_menu_active() && !port_battle_motion_active() && MAP_STATE->units[1].y==4 && (MAP_STATE->units[1].flags&MAP_UNIT_WAITED) && MAP_STATE->units[1].fuel<unit.fuel && MAP_STATE->units[1].hp==unit.hp);MAP_STATE->units[1]=unit;Map_RebuildUnitTiles();
 }
 {MapUnit enemy=MAP_STATE->units[65];unsigned tile=MAP_TILE_AT(5,3),tick;unit=MAP_STATE->units[1];MAP_STATE->unk_1c4->fog=1;MAP_STATE->units[65].x=5;MAP_STATE->units[65].y=3;MAP_TILE_AT(5,3)=TERRAIN_WOOD;Map_RebuildUnitTiles();CHECK(!MAP_TILES->unitAt[MAP_TILE_INDEX(5,3)]);port_battle_cancel();port_input_init();MAP_STATE->cursorX=5;MAP_STATE->cursorY=5;tap(PAD_BUTTON_A);MAP_STATE->cursorY=3;tap(PAD_BUTTON_A);CHECK(port_battle_motion_active() && !port_menu_active());for(tick=0;tick<100 && port_battle_motion_active();++tick){CHECK(!port_menu_active());port_battle_input(0);}CHECK(!port_menu_active() && !port_battle_selection_active() && MAP_STATE->units[1].x==5 && MAP_STATE->units[1].y==4 && (MAP_STATE->units[1].flags&MAP_UNIT_WAITED));MAP_STATE->units[1]=unit;MAP_STATE->units[65]=enemy;MAP_TILE_AT(5,3)=(u8)tile;Map_RebuildUnitTiles();}

 /* Unit popup has original Fire/Wait icons and no extra Cancel action. */
 port_menu_close();port_battle_cancel();port_input_init();MAP_STATE->unk_1c4->fog=0;MAP_STATE->unk_1c4->weather=WEATHER_CLEAR;
 MAP_STATE->units[65].x=6;MAP_STATE->units[65].y=5;MAP_STATE->units[1].flags=0;Map_RebuildUnitTiles();CHECK(port_battle_select(5,5));MAP_STATE->cursorX=5;MAP_STATE->cursorY=5;
 port_menu_open_destination();CHECK(rows()==2);CHECK(!port_map_camera_draw_current(pixels));port_menu_draw(pixels);dump("build/native/fire-wait-retail.ppm");CHECK(gMenuButtons[1].y-gMenuButtons[0].y==16);tap(PAD_BUTTON_B);CHECK(!port_menu_active() && !(MAP_STATE->units[1].flags&MAP_UNIT_WAITED));port_battle_cancel();
 /* Indirect no-target Fire stays visible and grey, confirms harmlessly. */
 MAP_STATE->units[1].type=UNIT_ARTILLERY;MAP_STATE->units[1].flags=0;MAP_STATE->units[65].x=15;MAP_STATE->units[65].y=14;Map_RebuildUnitTiles();CHECK(port_battle_select(5,5));MAP_STATE->cursorX=5;MAP_STATE->cursorY=5;port_menu_open_destination();CHECK(rows()==2 && port_battle_destination_fire_blocked());seed=gRngState;unit=MAP_STATE->units[1];choose(0);CHECK(port_menu_active() && !memcmp(&unit,&MAP_STATE->units[1],sizeof(unit)) && gRngState==seed);port_menu_draw(pixels);dump("build/native/fire-disabled-retail.ppm");tap(PAD_BUTTON_B);port_battle_cancel();
 /* Drop text control 10 draws original cargo/HP tiles, never an empty icon. */
 MAP_STATE->cursorX=4;MAP_STATE->cursorY=5;MAP_STATE->units[3].flags=MAP_UNIT_CARRYING;CHECK(port_battle_select(4,5));port_menu_open_destination();CHECK(rows()>=2);CHECK(!port_map_camera_draw_current(pixels));port_menu_draw(pixels);dump("build/native/drop-retail.ppm");tap(PAD_BUTTON_B);port_battle_cancel();
 /* No partner hides Change; front Tag half hides End instead. */
 CHECK(port_co_set_pair(1,CO_JAKE,0));port_menu_open_battle();CHECK(rows()==5);tap(PAD_BUTTON_B);
 CHECK(port_co_set_pair(1,CO_JAKE,CO_ANDY));MAP_STATE->players[1].tagPowerHalf=TAG_POWER_FRONT;port_menu_open_battle();CHECK(rows()==5);tap(PAD_BUTTON_B);MAP_STATE->players[1].tagPowerHalf=0;
 /* Both confirmations execute their original turn/CO state paths. */
 port_menu_open_battle();choose(4);choose(1);CHECK(!port_menu_active() && MAP_STATE->players[1].front.id==CO_ANDY && MAP_STATE->currentPlayer==2);
 port_menu_open_battle();choose(5);choose(1);CHECK(!port_menu_active() && MAP_STATE->currentPlayer==1 && MAP_STATE->day==day+1);
 /* Delete picker accepts only idle owned units; B and invalid tiles
  * never remove anything. Delete a transport removes its cargo as in source. */
 CHECK(port_battle_select(MAP_STATE->units[1].x,MAP_STATE->units[1].y));port_menu_open_battle();choose(2);choose(0);CHECK(!port_menu_active() && !port_battle_selection_active());tap(PAD_BUTTON_B);CHECK(!port_menu_active());
 MAP_STATE->units[3].flags=MAP_UNIT_CARRYING|MAP_UNIT_WAITED;MAP_STATE->cursorX=4;MAP_STATE->cursorY=5;port_menu_open_battle();choose(2);choose(0);tap(PAD_BUTTON_A);CHECK(MAP_STATE->units[3].type==UNIT_APC);
 MAP_STATE->units[3].flags=MAP_UNIT_CARRYING;Map_RebuildUnitTiles();port_menu_open_battle();choose(2);choose(0);tap(PAD_BUTTON_A);CHECK(!MAP_STATE->units[3].type && !MAP_STATE->units[2].type);
 port_menu_open_battle();choose(2);choose(1);tap(PAD_BUTTON_B);CHECK(!port_match_finished());choose(2);choose(1);choose(1);CHECK(port_match_finished() && port_match_winner()==2 && MAP_STATE->players[1].defeatCode==8);
 CHECK(!runtime.failed);remove(path);remove(backup);
 port_front_dual(1);CHECK(!port_front_init());front_tap(PAD_BUTTON_A);for(i=0;i<20;++i)CHECK(!port_front_draw(pixels));front_tap(PAD_KEY_DOWN);front_tap(PAD_KEY_DOWN);front_tap(PAD_BUTTON_A);for(i=0;i<20;++i)CHECK(!port_front_draw(pixels));CHECK(port_front_page()==3 && !gMenuButtons[1].active);front_tap(PAD_KEY_DOWN);CHECK(port_front_selection()==0);front_tap(PAD_BUTTON_B);CHECK(!runtime.failed);port_front_close();
 campaign_front_checks:
 /* Campaign starts its own prologue, world map and first briefing only. */
 port_front_dual(1);port_front_intro_enable(0);CHECK(!port_front_init());front_tap(PAD_BUTTON_A);for(i=0;i<100;++i)CHECK(!port_front_draw(pixels));front_tap(PAD_BUTTON_A);for(i=0;i<20;++i)CHECK(!port_front_draw(pixels));CHECK(port_front_page()==1);front_tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_CAMPAIGN);
 for(unsigned k=0;k<3;++k){CHECK(port_front_campaign_phase()==k && port_front_campaign_text_id()==0x21000000+k);for(i=0;i<(k==0?500u:20u);++i)CHECK(!port_front_draw(pixels));CHECK(!port_front_draw_top(pixels));char shot[80];snprintf(shot,sizeof(shot),"build/native/campaign-prologue-%u.ppm",k);dump(shot);unsigned guard=0;while(port_front_campaign_phase()==k && ++guard<100)front_tap(PAD_BUTTON_A);CHECK(guard<100);}
 CHECK(port_front_campaign_phase()==4);for(i=0;i<20;++i)CHECK(!port_front_draw(pixels));dump("build/native/campaign-move-out.ppm");
 for(i=0;i<168;++i)CHECK(!port_front_draw(pixels));dump("build/native/campaign-world.ppm");CHECK(!port_front_draw_top(pixels));dump("build/native/campaign-overview.ppm");
 {u32 held[256*192];memcpy(held,pixels,sizeof(held));CHECK(!port_front_draw_top(pixels));CHECK(!memcmp(held,pixels,sizeof(held)));}
 front_tap(PAD_BUTTON_A);
 for(unsigned k=0;k<19;++k){CHECK(port_front_campaign_phase()==5 && port_front_campaign_text_id()==0x3e000000+k);CHECK(!port_front_draw(pixels));if(k==0){front_tap(PAD_BUTTON_A);CHECK(!port_front_draw(pixels));dump("build/native/campaign-briefing.ppm");}if(k==6){front_tap(PAD_BUTTON_A);front_tap(PAD_BUTTON_A);front_tap(PAD_BUTTON_A);CHECK(!port_front_draw(pixels));dump("build/native/campaign-sis-dialogue.ppm");}unsigned guard=0;while(port_front_campaign_phase()==5 && port_front_campaign_text_id()==0x3e000000+k && ++guard<100)front_tap(PAD_BUTTON_A);CHECK(guard<100);}
 CHECK(port_front_campaign_phase()==6 && port_front_campaign_text_id()==0xc0000292);
 for(unsigned mission=0;mission<10;++mission){
  if(mission){
   {int before_x,before_y,at_x,at_y;PortCampaignEffectsInfo fx;port_front_campaign_view(&before_x,&before_y);port_front_campaign_return(1);CHECK(port_front_campaign_mission()==mission);port_front_campaign_view(&at_x,&at_y);CHECK(at_x==before_x && at_y==before_y);
    unsigned guard=0;do{CHECK(!port_front_draw(pixels));port_front_campaign_effects(&fx);CHECK(++guard<600);if(mission==1 && fx.return_stage==4 && fx.return_age==56)dump("build/native/campaign-clear-bursts.ppm");}while(fx.return_stage!=6);
    CHECK(fx.burst_count==3 && !fx.pending && (fx.done_mask&(1u<<(mission-1))));
    for(unsigned t=1;t<=60;++t){CHECK(!port_front_draw(pixels));if(t==30)dump("build/native/campaign-scroll-mid.ppm");}port_front_campaign_view(&at_x,&at_y);if(mission==1)CHECK(at_x==16 && at_y==48);port_front_campaign_effects(&fx);CHECK(fx.arrival_count==1);CHECK(!port_front_draw_top(pixels));}
   front_tap(PAD_BUTTON_A);
   static const unsigned counts[]={19,8,22,10,10,30,6,4,5,10};unsigned count=counts[mission],bank=0x3e000000-mission*0x1000000;
   for(unsigned line=0;line<count;++line){
    CHECK(port_front_campaign_phase()==5 && port_front_campaign_text_id()==bank+line);
    CHECK(!port_front_draw(pixels));CHECK(!port_front_draw_top(pixels));front_tap(PAD_BUTTON_A);CHECK(!port_front_draw(pixels));
    if(!line){char shot[80];snprintf(shot,sizeof(shot),"build/native/campaign-mission-%u-briefing.ppm",mission+1);dump(shot);}
    unsigned guard=0;while(port_front_campaign_phase()==5 && port_front_campaign_text_id()==bank+line && ++guard<100)front_tap(PAD_BUTTON_A);CHECK(guard<100);
   }
  }
  CHECK(port_front_campaign_phase()==6 && port_front_campaign_text_id()==0xc0000292+mission);
  front_tap(PAD_BUTTON_A);CHECK(!port_front_draw(pixels));
  {char shot[80];snprintf(shot,sizeof(shot),"build/native/campaign-mission-%u-objective.ppm",mission+1);dump(shot);}
  unsigned guard=0;while(port_front_campaign_phase()==6 && ++guard<100)front_tap(PAD_BUTTON_A);CHECK(guard<100 && port_front_campaign_phase()==(mission==4 || mission>=7?7:4));
  if(mission==4 || mission>=7){
   CHECK(port_front_campaign_co()==CO_JAKE);CHECK(!port_front_draw_top(pixels));CHECK(!port_front_draw(pixels));dump("build/native/campaign-co-choice.ppm");
   front_tap(PAD_BUTTON_A);front_tap(PAD_KEY_RIGHT);CHECK(port_front_campaign_co()==CO_RACHEL);front_tap(PAD_KEY_RIGHT);CHECK(port_front_campaign_co()==CO_MAX);
   front_tap(PAD_BUTTON_B);CHECK(port_front_campaign_co()==CO_JAKE);
   front_tap(PAD_BUTTON_A);front_tap(PAD_KEY_RIGHT);front_tap(PAD_BUTTON_A);CHECK(port_front_campaign_co()==CO_RACHEL);
   front_tap(PAD_BUTTON_START);if(mission==8){CHECK(port_front_campaign_phase()==8);CHECK(!port_front_draw(pixels));dump("build/native/campaign-two-front-blocked.ppm");front_tap(PAD_BUTTON_B);}CHECK(port_front_campaign_phase()==4);
  }
 }
 front_tap(PAD_BUTTON_R);CHECK(port_front_campaign_mission()==0);front_tap(PAD_BUTTON_L);CHECK(port_front_campaign_mission()==9);
 front_tap(PAD_BUTTON_A);CHECK(port_front_campaign_phase()==5);front_tap(PAD_BUTTON_B);CHECK(port_front_campaign_phase()==4);
 front_tap(PAD_BUTTON_B);if(port_front_screen()==PORT_FRONT_CAMPAIGN)front_tap(PAD_BUTTON_B);CHECK(port_front_screen()==PORT_FRONT_MODES && port_front_page()==1);port_front_close();
 CHECK(!campaign_effects_checks());
 CHECK(!campaign_battle_checks());
 CHECK(!day_dialogue_checks());
 CHECK(!selection_dialogue_checks());
 CHECK(!corner_panel_checks());
 CHECK(!check_supply_checks());
 /* Mission entry runs the source corner-window hide: progress 0..352,
  * top-left and bottom-right black first, no top-render time advancement. */
 CHECK(!port_front_init());CHECK(port_front_campaign_preview(1));front_tap(PAD_BUTTON_A);unsigned wipe_guard=0;
 while(port_front_campaign_phase()==5 || port_front_campaign_phase()==6){port_front_input(0);port_front_input(PAD_BUTTON_A);port_front_input(0);CHECK(++wipe_guard<100);}
 CHECK(port_front_campaign_phase()==9);
 for(unsigned t=0;t<531;++t){CHECK(!port_front_draw(pixels));if(t==15 || t==79 || t==147 || t==239){char shot[96];snprintf(shot,sizeof(shot),"build/native/campaign-title-call-%u.ppm",t+1);dump(shot);CHECK(!port_front_draw_top(pixels));snprintf(shot,sizeof(shot),"build/native/campaign-title-call-top-%u.ppm",t+1);dump(shot);}}
 CHECK(port_front_campaign_entry_age()==531 && !port_front_campaign_wipe());
 CHECK(!port_front_draw(pixels));CHECK(!port_front_draw(pixels));CHECK(port_front_campaign_wipe()==60);CHECK(!port_front_draw_top(pixels));
 CHECK(pixels[0]==0xff000000 && pixels[191*256+255]==0xff000000 && pixels[95*256+128]!=0xff000000);dump("build/native/campaign-entry-wipe-mid.ppm");
 {u32 repeat[256*192];unsigned age=port_front_campaign_entry_age();memcpy(repeat,pixels,sizeof(repeat));CHECK(!port_front_draw_top(pixels));CHECK(port_front_campaign_entry_age()==age && !memcmp(repeat,pixels,sizeof(repeat)));}
 for(unsigned t=2;t<12;++t)CHECK(!port_front_draw(pixels));CHECK(!port_front_draw_top(pixels));for(unsigned t=0;t<256*192;++t)CHECK(pixels[t]==0xff000000);
 CHECK(port_front_input(0)==3 && port_front_campaign_phase()==4);puts("PASS: original 120-frame ring rotation/fade, title background, 84-frame sub-letter grow, 64-frame number/name reveal, 352-frame hold and 12-frame fast corner wipe; render-pure top screen and campaign handoff");

 if(argc==2 && (!strcmp(argv[1],"--campaign") || !strcmp(argv[1],"--campaign-battles"))){puts("PASS: campaign prologue, first ten mission stories, all 124 briefing commands, ten objectives and restricted CO picker, soldier portrait, locked mission navigation, cancel and campaign launch handoff");return 0;}
 CHECK(!boot_logos_checks());CHECK(!boot_picture_checks());CHECK(!boot_quad_checks());CHECK(!boot_original_checks());CHECK(!boot_sequence_checks());CHECK(!intro_timing_checks());CHECK(!opening_checks());CHECK(!expanded_versus_checks());CHECK(!player_capture_checks());remove(path);
 puts("PASS: 187 maps, 3/4-player setup/turns/Continue/results, all land styles and match options; original production navigation, dual panels, purchase/rejection/cancel and source starting rosters; source portrait slide timing/reversal/retargeting and render purity; movement-before-menu, cancel/commit/trap, dual CO viewer, source Options/Delete/Yield/Visual modes, suspend/Continue and menu-state preservation.");return 0;
}
