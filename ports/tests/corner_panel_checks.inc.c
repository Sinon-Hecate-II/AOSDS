#include "corner_panel.h"
static int corner_panel_checks(void){
 port_campaign_reset();port_day_banner_enable(0);port_task_init(&runtime);port_event_prepare();CHECK(!port_task_start(&runtime,prepare));CHECK(!port_map_view_init());
 memset(MAP_STATE->units,0,MAP_UNIT_COUNT*sizeof(MapUnit));MapUnit *unit=Unit_Create(6,6,UNIT_INFANTRY);CHECK(unit);unit->flags=0;unit->captureProgress=10;Map_RebuildUnitTiles();port_match_set_property(6,6,TERRAIN_CITY,0);
 MAP_STATE->cursorX=6;MAP_STATE->cursorY=6;port_corner_panel_reset();port_map_animation_tick(12);unsigned seed=gRngState;
 for(unsigned frame=0;frame<32;++frame){for(unsigned i=0;i<256*192;++i)pixels[i]=0xff80c0f0;CHECK(!port_corner_panel_draw(pixels));}
 CHECK(MAP_STATE->infoPanelX==164 && MAP_STATE->infoTileX==6 && MAP_STATE->infoTileY==6);CHECK(pixels[185*256+254]==0xff5884a5 && pixels[130*256+250]==0xff80c0f0 && pixels[188*256+250]==0xff80c0f0);dump("build/native/corner-capture-right.ppm");
 MapUnit *attacker=Unit_Create(9,6,UNIT_TANK),*target=Unit_Create(10,6,UNIT_INFANTRY);CHECK(attacker && target);attacker->flags=target->flags=0;MAP_STATE->units[(unsigned)(target-MAP_STATE->units)+64]=*target;memset(target,0,sizeof(*target));Map_RebuildUnitTiles();CHECK(port_battle_select(9,6));MAP_STATE->cursorX=10;MAP_STATE->cursorY=6;
 PortCombatForecast forecast;CHECK(port_battle_forecast(&forecast));
 for(unsigned frame=0;frame<32;++frame){for(unsigned i=0;i<256*192;++i)pixels[i]=0xff80c0f0;CHECK(!port_corner_panel_draw(pixels));}
 CHECK(MAP_STATE->infoPanelX==3 && MAP_STATE->infoTileX==10);dump("build/native/corner-forecast-left.ppm");
 /* Digits are original 8x16 art, with an original 32-pixel header/arrow,
  * anchored at panelY-20-pulse, rather than the custom enlarged badge. */
 unsigned ink=0;for(unsigned y=100;y<130;++y)for(unsigned x=30;x<63;++x)ink+=pixels[y*256+x]!=0xff80c0f0;CHECK(ink>100);
 /* Fog masks presentation only, preserving the collision/AI unit map. */
 unsigned at=MAP_STATE->mapTiles->rowStart[6]+10,slot=MAP_STATE->mapTiles->unitAt[at];u8 visible=MAP_STATE->mapTiles->unk_2338[at];MAP_STATE->mapTiles->unk_2338[at]=0;
 for(unsigned i=0;i<256*192;++i)pixels[i]=0xff80c0f0;CHECK(!port_corner_panel_draw(pixels));CHECK(MAP_STATE->mapTiles->unitAt[at]==slot && pixels[185*256+50]==0xff80c0f0);MAP_STATE->mapTiles->unk_2338[at]=visible;
 CHECK(seed==gRngState);port_battle_cancel();
 /* Every original unit picture and all five army palettes fit the private
  * OBJ transport. This catches bad source-art offsets, not gameplay rules. */
 for(unsigned army=1;army<=5;++army){MAP_STATE->players[1].armyColour=army;MAP_STATE->players[1].armyStyle=army;
  for(unsigned type=1;type<UNIT_TYPE_COUNT;++type){unit=&MAP_STATE->units[1];unit->type=type;unit->cargo[0]=unit->cargo[1]=0;unit->flags=0;unit->captureProgress=0;MAP_STATE->cursorX=6;MAP_STATE->cursorY=6;port_corner_panel_reset();CHECK(!port_corner_panel_draw(pixels));}}
 port_corner_panel_reset();CHECK(!runtime.failed);
 puts("PASS: original corner panel callbacks, right/left slide and 56-pixel window, capture count, original damage art/digit sizing, and gameplay RNG preservation");return 0;
}
