/* Exercise the normal player action, not only the retail-AI packet path. */
#include "retail_ai/capture_view.h"
#include "retail_ai/tile_effects.h"
#include "camera_state.h"
static int player_capture_checks(void){
 static const unsigned properties[]={TERRAIN_CITY,TERRAIN_BASE,TERRAIN_AIRPORT,TERRAIN_PORT};
 for(unsigned style=1;style<=5;++style)for(unsigned property=0;property<4;++property){
  CHECK(!options_load_map(1));port_match_reset();MAP_STATE->players[1].armyStyle=style;MAP_STATE->visualMode=VISUAL_A;
  MAP_STATE->currentPlayer=1;MAP_STATE->currentUnitBase=0;
  MapUnit *unit=Unit_Create(6,5,UNIT_INFANTRY);CHECK(unit);unit->hp=100;
  port_match_set_property(6,5,properties[property],0);Map_RebuildUnitTiles();
  CHECK(!port_map_view_init() && !port_map_camera_init());
  for(unsigned action=0;action<2;++action){unsigned frame=0,seed=gRngState;u32 first_hash=0;int changed=0,max_points=-1;
   unit->flags&=~MAP_UNIT_WAITED;CHECK(port_battle_select(6,5));CHECK(port_battle_support_action(8));
   CHECK(PortRetailAi_CaptureViewPending() && !port_turn_end());
   CHECK(unit->captureProgress==(action?0:10));
   while(PortRetailAi_CaptureViewPending() && frame<400){u32 hash=2166136261u;
    CHECK(!port_map_camera_draw_current(pixels));CHECK(!PortRetailAi_CaptureViewDraw(pixels));
    int points=PortRetailAi_CaptureViewPoints();if(points>max_points)max_points=points;
    for(unsigned i=0;i<256*192;++i)hash=(hash^pixels[i])*16777619u;
    if(!frame)first_hash=hash;else changed|=hash!=first_hash;
    if(style==1 && !property && (frame==30 || frame==76 || frame==120)){char path[96];snprintf(path,sizeof(path),"build/native/player-capture-%u-%u.ppm",action,frame);dump(path);}
    ++frame;
   }
   CHECK(max_points==(action?20:10));
   CHECK(frame>100 && frame<400 && changed && !runtime.failed && gRngState==seed);
   CHECK(MAP_TILE_OWNER(MAP_STATE->mapTiles->tiles[MAP_TILE_INDEX(6,5)])==(action?1:0));
  }
 }
 CHECK(!options_load_map(1));CHECK(PortRetailAi_CaptureViewInit());
 CHECK(!port_map_view_init() && !port_map_camera_init());
 for(unsigned effect=0;effect<36;++effect){unsigned frame=0,changed=0,seed=gRngState;size_t baseline=port_task_active(&runtime);
  PortTile_Start(6,5,effect,NULL);
  while(PortRetailAi_CaptureViewPending() && frame<1000){static u32 before[256*192];port_camera_follow(0);CHECK(!port_map_camera_draw_current(pixels));memcpy(before,pixels,sizeof(before));CHECK(!PortRetailAi_CaptureViewDraw(pixels));changed+=memcmp(before,pixels,sizeof(before))!=0;
   if(frame==20){char path[96];snprintf(path,sizeof(path),"build/native/tile-effect-%u.ppm",effect);dump(path);}++frame;
  }
  CHECK(!runtime.failed && frame>1 && frame<1000 && changed && gRngState==seed && port_task_active(&runtime)==baseline);
  printf("PASS: tile effect %u completes in %u frames\n",effect,frame);fflush(stdout);
 }
 for(unsigned army=1;army<=5;++army){
  CHECK(!options_load_map(1));CHECK(PortRetailAi_CaptureViewInit());MAP_STATE->currentPlayer=1;MAP_STATE->currentUnitBase=0;
  MapUnit *ooze=Unit_Create(6,5,UNIT_OOZIUM);CHECK(ooze);MAP_STATE->currentPlayer=2;MAP_STATE->currentUnitBase=64;
  MapUnit *victim=Unit_Create(7,5,UNIT_INFANTRY);CHECK(victim);MAP_STATE->players[2].armyColour=army;
  MAP_STATE->currentPlayer=1;MAP_STATE->currentUnitBase=0;MAP_STATE->actingUnit=ooze;MAP_STATE->actingUnitIndex=ooze-MAP_STATE->units;
  Map_RebuildUnitTiles();unsigned frame=0,seed=gRngState;CHECK(PortTile_OoziumStart(victim-MAP_STATE->units));CHECK(victim->type);
  while(PortRetailAi_CaptureViewPending() && frame<1000){port_camera_follow(0);memset(pixels,0,sizeof(pixels));CHECK(!PortRetailAi_CaptureViewDraw(pixels));++frame;}
  CHECK(!runtime.failed && frame>1 && frame<1000 && !victim->type && ooze->type==UNIT_OOZIUM && !MAP_STATE->menuDepth && seed==gRngState);
 }
 puts("PASS: original Oozium destruction tasks, five army-colour effects, delayed removal and queue cleanup");
 return 0;
}
