#include "retail_ai/service.h"
#include "native_audio.h"
#include "game/battle_scene.h"
static unsigned supply_start_se,supply_finish_se;
static void supply_audio_sink(uint32_t id,int kind){if(kind==2 && id==0x10005)++supply_start_se;if(kind==0 && id==0x10004)++supply_finish_se;}
static int check_supply_checks(void){
 void port_feedback_marker_frame(u32*,unsigned,int,int,unsigned);
 void port_feedback_cursor(u32*,unsigned);
 port_campaign_reset();port_day_banner_enable(0);port_task_init(&runtime);port_event_prepare();CHECK(!port_task_start(&runtime,prepare));CHECK(!port_map_view_init());
 MAP_STATE->cursorX=6;MAP_STATE->cursorY=6;port_map_camera_follow(1);CHECK(!port_map_camera_draw_current(pixels));
 memset(pixels,0,sizeof(pixels));port_feedback_marker_frame(pixels,0,180,156,13);unsigned ink=0;for(unsigned i=0;i<256*192;++i)ink+=pixels[i]!=0;CHECK(ink>120);dump("build/native/check-right-helper.ppm");
 CHECK(PortRetailAi_ServiceViewInit());PortRetailAi_DailyEnable(1);port_audio_set_sink(supply_audio_sink);supply_start_se=supply_finish_se=0;
 memset(MAP_STATE->units,0,MAP_UNIT_COUNT*sizeof(MapUnit));MapUnit *a=Unit_Create(6,6,UNIT_TANK);CHECK(a);a->flags=0;a->fuel=10;a->ammo=0;Map_RebuildUnitTiles();port_match_set_property(6,6,TERRAIN_CITY,1);
 unsigned funds=MAP_STATE->players[1].funds,seed=gRngState;MAP_STATE->mapTiles->unk_2338[MAP_STATE->mapTiles->rowStart[6]+6]=0;port_turn_repair();Map_RebuildUnitTiles();CHECK(a->fuel==Ov000_gUnitStats[a->type].fuel && a->ammo==Ov000_gUnitStats[a->type].ammo && PortRetailAi_DailyPending());CHECK(!port_turn_end());
 unsigned frames=0,shown=0;
 while(PortRetailAi_DailyPending()){
  CHECK(PortRetailAi_DailyTick()>=0);port_battle_input_ai(0);CHECK(!port_task_frame(&runtime));CHECK(!port_map_camera_draw_current(pixels));
  if(PortRetailAi_ServicePopupPending() && ++shown==8){CHECK(PortRetailAi_ServiceViewDraw(pixels)>=0);dump("build/native/property-supply.ppm");}else CHECK(PortRetailAi_ServiceViewDraw(pixels)>=0);
  CHECK(++frames<500);
 }
 CHECK(shown>0 && supply_start_se==1 && supply_finish_se==1 && MAP_STATE->players[1].funds==funds && seed==gRngState);
 port_turn_repair();CHECK(!PortRetailAi_DailyPending());PortRetailAi_DailyQueue(6,6,10,0);CHECK(!PortRetailAi_DailyPending());
 PortRetailAi_DailyEnable(0);PortRetailAi_ServiceReset();port_audio_set_sink(NULL);
 /* Actual scene fill must carry units, HP and combatants to the physical
  * side chosen by the original position/HQ rule, not merely mirror art. */
 MapUnit *b=&MAP_STATE->units[65];*b=(MapUnit){.type=UNIT_RECON,.x=7,.y=6,.hp=80};a->hp=100;MAP_STATE->actingUnit=a;MAP_STATE->actingUnitIndex=1;
 port_cutscene_enable(1);port_cutscene_map_transitions(0);
 static const unsigned cases[][5]={{6,7,1,4,0},{7,6,1,4,1},{6,6,7,1,1},{6,6,0x81,4,0},{6,6,4,4,0},{7,6,1,4,1}};
 for(unsigned i=0;i<sizeof(cases)/sizeof(cases[0]);++i){a->x=cases[i][0];b->x=cases[i][1];a->y=6;b->y=a->x==b->x?7:6;MAP_STATE->players[1].hqX=cases[i][2];MAP_STATE->players[2].hqX=cases[i][3];
  Combatant ca={.hp=91,.terrain=TERRAIN_PLAIN,.weapon=COMBAT_WEAPON_PRIMARY},cb={.hp=42,.terrain=TERRAIN_PLAIN,.weapon=COMBAT_WEAPON_NONE};
  CHECK(!port_cutscene_begin(a,b,&ca,&cb));unsigned right=cases[i][4];CHECK(Ov002_gBattleScene->attackerSide==right);CHECK(BATTLE_SIDE_UNIT_TYPE(right)==UNIT_TANK && BATTLE_SIDE_UNIT_TYPE(right^1)==UNIT_RECON);CHECK(Ov002_gBattleScene->sides[right].hpBefore==100 && Ov002_gBattleScene->sides[right].hpAfter==91 && Ov002_gBattleScene->sides[right^1].hpAfter==42);
  if(i==5){unsigned tick=0;while(port_cutscene_active()){CHECK(port_cutscene_draw(pixels)>=0);if(++tick==100)dump("build/native/attack-from-right.ppm");CHECK(tick<3000);}}
  port_cutscene_reset();
 }
 port_cutscene_enable(0);CHECK(!runtime.failed);puts("PASS: original CHECK helper art, property SUPPLY sprite/countdown/sounds without double charge, full-stock/hidden suppression, and position/HQ battle-side bindings including a complete right-side attack");return 0;
}
