#include "cross_front.h"
#include "retail_ai/retail_ai_host.h"
#include "game/play_records.h"
#include <setjmp.h>
extern jmp_buf data_0229ea0c;
static int cross_fixture(void){
 void Map_CountPlayerProperties(void);void CurrentPlayer_SyncState(void);
 port_campaign_reset();port_day_banner_enable(0);PortRetailAi_DailyEnable(0);
 port_task_init(&runtime);port_event_prepare();CHECK(!port_battle_prepare_two_maps(1,2));
 for(unsigned f=0;f<2;++f){data_027c0284=f;MAP_STATE->currentPlayer=1;MAP_STATE->day=1;CurrentPlayer_SyncState();
  for(unsigned y=0;y<MAP_STATE->unk_1c4->mapHeight;++y)for(unsigned x=0;x<MAP_STATE->unk_1c4->mapWidth;++x){unsigned at=MAP_STATE->mapTiles->rowStart[y]+x;MAP_STATE->mapTiles->tiles[at]=TERRAIN_PLAIN;MAP_STATE->mapTiles->mapCells[at]=0;}
  port_match_set_property(5,5,TERRAIN_HQ,1);port_match_set_property(6,5,TERRAIN_BASE,1);port_match_set_property(8,8,TERRAIN_HQ,2);Map_CountPlayerProperties();Map_RebuildUnitTiles();
 }
 data_027c0284=0;CHECK(!port_map_view_init_pair());return 0;
}
static int cross_front_checks(void){
 CHECK(!cross_fixture());Unk_02080440 *ctx=data_027c027c;Unk_02080440_48 *a=ctx->unk_48[0],*b=ctx->unk_48[1];
 MapUnit *carrier=Unit_Create(5,5,UNIT_T_COPTER),*cargo=Unit_Create(5,5,UNIT_INFANTRY);CHECK(carrier && cargo);
 carrier->hp=31;carrier->fuel=23;carrier->flags=MAP_UNIT_WAITED|MAP_UNIT_CARRYING;carrier->cargo[0]=2;carrier->aiTargetX=9;carrier->serviceWanted=1;carrier->claimedLandmass=1;
 cargo->flags=MAP_UNIT_CARRIED|MAP_UNIT_WAITED;cargo->hp=57;Map_RebuildUnitTiles();
 data_027c0284=1;CHECK(Unit_Create(5,5,UNIT_INFANTRY));Map_RebuildUnitTiles();data_027c0284=0;
 unsigned seed=gRngState,record=gPlayRecords.unitsSentToOtherMap;
 CHECK(port_cross_front_can_transfer(1,5,5) && port_cross_front_transfer(1));
 CHECK(!a->units[1].type && !a->units[2].type && a->players[1].unitCount==0 && b->players[1].unitCount==3);
 MapUnit *copy=&b->units[2],*child=&b->units[copy->cargo[0]];
 CHECK(copy->type==UNIT_T_COPTER && copy->hp==31 && copy->fuel==23 && copy->x==5 && copy->y==4 && !(copy->flags&MAP_UNIT_WAITED));
 CHECK(copy->cargo[0]==3 && child->type==UNIT_INFANTRY && child->hp==57 && (child->flags&MAP_UNIT_CARRIED) && (child->flags&MAP_UNIT_WAITED));
 CHECK(copy->aiTargetX==MAP_UNIT_NO_TARGET && !copy->serviceWanted && !copy->claimedLandmass && gRngState==seed);
 CHECK(gPlayRecords.unitsSentToOtherMap==(record<999999?record+1:record) && data_027c0284==0 && data_027c027c==ctx);
 /* Player popup shares the source transfer and its original Send label. */
 CHECK(!cross_fixture());carrier=Unit_Create(5,5,UNIT_T_COPTER);Map_RebuildUnitTiles();CHECK(port_battle_select(5,5));CHECK(port_battle_support_available(11));
 port_menu_open_destination();CHECK(rows()==2);CHECK(!port_map_camera_draw_current(pixels));port_menu_draw(pixels);dump("build/native/cross-front-send-menu.ppm");choose(1);
 CHECK(!port_menu_active() && !a->units[1].type && b->units[1].type==UNIT_T_COPTER);
 /* Moving to Send charges fuel and resets capture once before the copy. */
 CHECK(!cross_fixture());carrier=Unit_Create(5,5,UNIT_T_COPTER);carrier->fuel=30;carrier->captureProgress=7;Map_RebuildUnitTiles();CHECK(port_battle_select(5,5));
 MAP_STATE->cursorX=6;MAP_STATE->cursorY=5;tap(PAD_BUTTON_A);
 for(unsigned i=0;port_battle_motion_active() && i<200;++i)port_battle_input_ai(0);
 CHECK(port_menu_active() && rows()==2);choose(1);CHECK(!a->units[1].type && b->units[1].fuel==29 && !b->units[1].captureProgress);
 /* A different owner keeps its own 64-slot block on both maps. */
 CHECK(!cross_fixture());void CurrentPlayer_SyncState(void);MAP_STATE->currentPlayer=2;CurrentPlayer_SyncState();
 CHECK(Unit_Create(8,8,UNIT_T_COPTER));Map_RebuildUnitTiles();CHECK(port_cross_front_transfer(65));
 CHECK(!a->units[65].type && b->units[65].type==UNIT_T_COPTER && b->players[2].unitCount==1 && !b->players[1].unitCount);
 /* Legal nested cargo: lander -> APC -> infantry. */
 CHECK(!cross_fixture());port_match_set_property(5,5,TERRAIN_PORT,1);
 carrier=Unit_Create(5,5,UNIT_LANDER);cargo=Unit_Create(5,5,UNIT_APC);MapUnit *inf=Unit_Create(5,5,UNIT_INFANTRY);
 carrier->cargo[0]=2;carrier->flags=MAP_UNIT_CARRYING;cargo->cargo[0]=3;cargo->flags=MAP_UNIT_CARRIED|MAP_UNIT_CARRYING;inf->flags=MAP_UNIT_CARRIED;
 data_027c0284=1;port_match_set_property(5,4,TERRAIN_PORT,1);Map_RebuildUnitTiles();data_027c0284=0;Map_RebuildUnitTiles();
 CHECK(port_cross_front_transfer(1) && !a->units[1].type && !a->units[2].type && !a->units[3].type);
 CHECK(b->units[1].cargo[0]==2 && b->units[2].cargo[0]==3 && b->units[3].type==UNIT_INFANTRY && b->players[1].unitCount==3);
 CHECK(!cross_fixture());carrier=Unit_Create(5,5,UNIT_T_COPTER);cargo=Unit_Create(5,5,UNIT_INFANTRY);carrier->cargo[0]=2;carrier->flags=MAP_UNIT_CARRYING;cargo->flags=MAP_UNIT_CARRIED;Map_RebuildUnitTiles();
 b->unk_1c4->unk_30=1;CHECK(!port_cross_front_transfer(1));b->unk_1c4->unk_30=0;
 carrier->cargo[1]=2;CHECK(!port_cross_front_transfer(1));carrier->cargo[1]=0;
 data_027c0284=1;for(unsigned i=0;i<49;++i)CHECK(Unit_Create(1,1,UNIT_INFANTRY));data_027c0284=0;
 MapUnit before[MAP_UNIT_COUNT];memcpy(before,b->units,sizeof(before));unsigned count=b->players[1].unitCount;
 CHECK(!port_cross_front_transfer(1) && carrier->type && cargo->type && b->players[1].unitCount==count && !memcmp(before,b->units,sizeof(before)));
 data_027c0284=1;CHECK(!port_cross_front_transfer(1));data_027c0284=0;
 /* Missing HQ, impassable destination and plane-mode restrictions. */
 CHECK(!cross_fixture());carrier=Unit_Create(5,5,UNIT_TANK);Map_RebuildUnitTiles();b->players[1].hqX|=128;
 CHECK(!port_cross_front_transfer(1));b->players[1].hqX=5;
 for(unsigned y=0;y<b->unk_1c4->mapHeight;++y)for(unsigned x=0;x<b->unk_1c4->mapWidth;++x)b->mapTiles->tiles[b->mapTiles->rowStart[y]+x]=TERRAIN_SEA;
 CHECK(!port_cross_front_transfer(1) && carrier->type==UNIT_TANK);
 CHECK(!cross_fixture());CHECK(Unit_Create(6,6,UNIT_FIGHTER));a->unk_86=b->unk_86=1;Map_RebuildUnitTiles();
 CHECK(port_cross_front_transfer(1) && b->units[1].x==6 && b->units[1].y==6);
 CHECK(!cross_fixture());CHECK(Unit_Create(6,6,UNIT_T_COPTER));a->unk_86=b->unk_86=1;Map_RebuildUnitTiles();CHECK(!port_cross_front_transfer(1));
 /* Actual source planner emits action 26 and its recorded path. */
 CHECK(!cross_fixture());carrier=Unit_Create(5,5,UNIT_T_COPTER);carrier->fuel=30;carrier->captureProgress=7;MAP_STATE->players[1].controller=PLAYER_CONTROLLER_AI;Map_RebuildUnitTiles();
 MAP_STATE->actingUnit=carrier;MAP_STATE->actingUnitIndex=1;MAP_STATE->actingUnitStartX=5;MAP_STATE->actingUnitStartY=5;
 CHECK(PortRetailAi_PrepareMap());gAiTurnState->factoryDomainsOwn=1;
 void AiUnit_MoveToOtherMap(void);
 if(setjmp(data_0229ea0c)==0)AiUnit_MoveToOtherMap();
 CHECK(gUnitAction.pending && gUnitAction.action==26 && gUnitAction.unitIndex==1);
 UnitAction packet=gUnitAction;CHECK(packet.x==6 && packet.y==5);unsigned planned_rng=packet.rngState;
 CHECK(PortRetailAi_ActionSupported(26));unsigned next=0,ticks=0,moving=0;int result=PORT_RETAIL_AI_WAIT;record=gPlayRecords.unitsSentToOtherMap;
 while(result==PORT_RETAIL_AI_WAIT && ++ticks<300){port_battle_input_ai(0);port_camera_follow(0);result=PortRetailAi_PlayAction(&packet,&next);moving+=port_battle_motion_active();}
 CHECK(result==PORT_RETAIL_AI_DONE && next==AI_STATE_RUN_QUEUE && moving && !a->units[1].type && b->units[1].type==UNIT_T_COPTER);
 CHECK(b->units[1].fuel==packet.fuelLeft && !b->units[1].captureProgress && !(b->units[1].flags&MAP_UNIT_WAITED) && b->players[1].unitCount==1 && gRngState==planned_rng && gPlayRecords.unitsSentToOtherMap==record);
 memset(&packet,0,sizeof(packet));packet.action=27;packet.target=2;packet.unk_07=3;packet.rngState=4321;data_027c0284=1;
 result=PORT_RETAIL_AI_WAIT;for(unsigned i=0;i<4 && result==PORT_RETAIL_AI_WAIT;++i)result=PortRetailAi_PlayAction(&packet,&next);
 CHECK(result==PORT_RETAIL_AI_DONE && a->players[2].aiBehaviour==3 && b->players[2].aiBehaviour==3 && data_027c0284==1 && data_027c027c==ctx);
 data_027c0284=0;CHECK(!runtime.failed);
 puts("PASS: original cargo/HP/fuel/slot/count transfer, HQ nearest-tile tie order, atomic capacity/closed/malformed rejection, source-planned action 26 through animated native playback and action 27 on both fronts");return 0;
}
