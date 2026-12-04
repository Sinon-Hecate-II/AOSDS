/* Native presentation boundary for the original UnitAction packet. Strategies
 * stay in retail code; unsupported action branches fail rather than fall back. */
#include "retail_ai_host.h"
#include "cross_front.h"
#include "service.h"
#include "dive_view.h"
#include "capture_view.h"
#include "tile_effects.h"
#include "blast_effects.h"
#include "cargo_view.h"
#include "task_runtime.h"
#include "battle_actions.h"
#include "move_route.h"
#include "combat_state.h"
#include "co_state.h"
#include "power_state.h"
#include "cutscene.h"
#include "match_state.h"
#include "unit_audio.h"
#include "game/move_path.h"
#include "game/terrain.h"
#include "game/repair_task.h"
#include "game/keypad.h"
#include "camera_state.h"
#include <string.h>
static UnitAction packet;
static unsigned state,resume,focus_started,focus_frames;
static int failed;
static unsigned fuel_finalized,starting_path,arrival_fence;
BOOL UnitSlot_IsVisible(int slot);

/* A CPU move has its own playback position. Keep the marker off hidden
 * units, and use the target tile only while the action is previewing it. */
int PortRetailAi_CursorPosition(int *pixel_x,int *pixel_y,int *targeting)
{
 if (!state || !packet.unitIndex) return -1;
 int x=MAP_STATE->cursorX,y=MAP_STATE->cursorY;
 if (state==4) {
  x=packet.target;
  y=packet.unk_07;
  if (packet.action==AI_ACTION_ATTACK_UNIT) {
   const MapUnit *target=&MAP_STATE->units[packet.target];
   x=target->x;
   y=target->y;
  }
  *targeting=1;
  *pixel_x=x*16+8;
  *pixel_y=y*16+8;
 } else {
  const MapUnit *unit=&MAP_STATE->units[packet.unitIndex];
  if (!unit->type || !UnitSlot_IsVisible(packet.unitIndex)) return 0;
  float motion_x=unit->x,motion_y=unit->y;
  port_battle_motion_position(packet.unitIndex,&motion_x,&motion_y);
  x=(int)motion_x;
  y=(int)motion_y;
  *pixel_x=(int)(motion_x*16)+8;
  *pixel_y=(int)(motion_y*16)+8;
 }
 return MAP_STATE->mapTiles->unk_2338[MAP_TILE_INDEX(x,y)]!=0;
}

void Rng_SetState(u32);
void Map_RebuildUnitTiles(void);
void ActingUnit_ResetCaptureIfMoved(void);
void PortRetailAi_CaptureCommit(void);
void PortRetailAi_ActingUnit_AttackObject(int,int,int);
void PortRetailAi_SiloDamage(int,int);
void Units_DamageAroundTile(int,int,int,int);
void MapSiteList_RefreshTiles(void);
void func_020c4018(void);
void Unit_CountDestroyed(MapUnit*);void Unit_Remove(int,int);
void UnitAction_Board(void);void UnitAction_Join(void);
void ActingUnit_UnloadCargo(int);
void UnitType_PlayUnloadSound(int);
int Supply_ResupplyUnit(MapUnit*);
int Unit_Rearm(MapUnit*,BOOL);int Unit_Refuel(MapUnit*,BOOL);
int Unit_Repair(MapUnit*,s16,BOOL);
BOOL Tile_HasUnitToSupply(s16,s16);
int Unit_GetFuelUsed(MapUnit*,int);
extern int data_022a6dd4;
extern s16 data_021663dc[],data_021684d8[];
void PortRetailAi_ResetPlayback(void){PortRetailAi_CargoReset();PortRetailAi_CaptureViewReset();PortRetailAi_DiveViewReset();PortRetailAi_ServiceReset();fuel_finalized=starting_path=arrival_fence=0;state=resume=focus_started=focus_frames=0;failed=0;memset(&packet,0,sizeof(packet));}
static void fault(const char *message){failed=1;port_task_fault(message);}
static void commit_fuel(void){
 if(!fuel_finalized && MAP_STATE->actingUnit && MAP_STATE->actingUnit->type){
  MAP_STATE->actingUnit->fuel=packet.fuelLeft;MAP_STATE->unk_46=0;fuel_finalized=1;
 }
}
static void finish(void){
 MapUnit *u=MAP_STATE->actingUnit;
 if(!u || !u->type)return;
 commit_fuel();ActingUnit_ResetCaptureIfMoved();u->x=packet.x;u->y=packet.y;
 u->flags|=MAP_UNIT_WAITED;u->flags&=~MAP_UNIT_LOCKED;
 if(u->flags&MAP_UNIT_CARRIED)u->flags|=MAP_UNIT_SELECTED;
 Map_RebuildUnitTiles();port_match_check();
}
void PortRetailAi_FinishUnitAction(void){finish();}
static void moved(int blocked,unsigned x,unsigned y,void *context){
 (void)context;
 if(blocked){
  packet.action=AI_ACTION_WAIT;packet.target=packet.unk_07=0;
 }
 /* Finish interpolation at the destination without rebuilding held sight or occupancy. */
 if(MAP_STATE->actingUnit){MAP_STATE->actingUnit->x=(u8)x;MAP_STATE->actingUnit->y=(u8)y;}
 packet.x=(u8)x;packet.y=(u8)y;
 MAP_STATE->actingUnitDestX=(u8)x;MAP_STATE->actingUnitDestY=(u8)y;
 /* Windows pumps motion before the AI; retail completes its unit-show
  * task after Game_RunStateFrame. An asynchronous arrival therefore needs
  * final path-command update before display step 2 can run. A zero-step
  * route still goes through SCRIPT -> MOVE -> final command in retail. */
 arrival_fence=starting_path?1:2;state=8;PortRetailAi_Trace(PORT_AI_TRACE_MOVE_DONE,&packet);
}
static int is_player_action(unsigned action){return (action>=15 && action<=18) || action==27;}
int PortRetailAi_ActionSupported(unsigned action){
 switch(action){
 case AI_ACTION_ATTACK_TILE:case AI_ACTION_LAUNCH_SILO:case 23:case AI_ACTION_WAIT:case AI_ACTION_CAPTURE:case AI_ACTION_OOZIUM_EAT:case AI_ACTION_ATTACK_UNIT:case AI_ACTION_BOARD:
 case AI_ACTION_JOIN:case AI_ACTION_SUPPLY:case AI_ACTION_HIDE:
 case AI_ACTION_APPEAR:case AI_ACTION_REPAIR:case AI_ACTION_UNLOAD:
 case 15:case 16:case 17:case 18:case 26:case 27:return 1;
 default:return 0;
 }
}
static int commit(void){
 MapUnit *u=MAP_STATE->actingUnit;
 if(is_player_action(packet.action)){
  if(packet.action==27)return port_cross_front_set_ai(packet.target,packet.unk_07);
  if(packet.action==15){
   if(!port_co_swap_ai())return 0;
   resume=MAP_STATE->players[MAP_STATE->currentPlayer].tagPowerHalf==TAG_POWER_BACK?AI_STATE_START:6;
   return 1;
  }
  return port_power_activate(packet.action==18?3:packet.action==17?POWER_SUPER:POWER_CO);
 }
 if(!u || !u->type)return 0;
 u->flags|=MAP_UNIT_WAITED;
 if(packet.action==AI_ACTION_ATTACK_UNIT)
  return port_combat_attack_recorded(packet.unitIndex,packet.target,packet.x,packet.y);
 /* AiShowAction_Step2 places the unit before applying its action, while
  * physical occupancy still names any transport/join partner at the tile. */
 u->x=packet.x;u->y=packet.y;
 switch(packet.action){
 case AI_ACTION_WAIT:finish();return 1;
 case 26:
  if(!port_cross_front_can_transfer(packet.unitIndex,packet.x,packet.y))return 0;
  finish();return port_cross_front_transfer(packet.unitIndex);
 case AI_ACTION_ATTACK_TILE:PortRetailAi_ActingUnit_AttackObject(packet.target,packet.unk_07,0);return 4;
 case AI_ACTION_LAUNCH_SILO:
  if(!PortBlast_SiloStart(packet.x,packet.y,packet.target,packet.unk_07))return 0;
  finish();return 4;
 case 23: /* AiShowAction_BlackBombExplode removes the actor before blast. */
  if(!PortBlast_BombStart(packet.x,packet.y))return 0;
  u->hp=0;finish();Unit_Remove(packet.unitIndex,0);Map_RebuildUnitTiles();return 4;
 case AI_ACTION_CAPTURE:{
  unsigned at=MAP_TILE_INDEX(packet.x,packet.y),old=MAP_STATE->mapTiles->tiles[at];
  PortRetailAi_CaptureCommit();
  if(MAP_TILE_OWNER(MAP_STATE->mapTiles->tiles[at])!=MAP_TILE_OWNER(old) &&
     (MAP_TILE_TERRAIN(old)==TERRAIN_HQ || MAP_TILE_TERRAIN(old)==TERRAIN_LAB))
   port_match_capture(MAP_TILE_OWNER(old),MAP_STATE->currentPlayer,packet.x,packet.y);
  finish();return 4;
 }
 case AI_ACTION_OOZIUM_EAT:{
  /* func_020dd89c/UnitDestroyTask_PlayEffectAndRemove: remove the
   * destination victim and all cargo through the original loss counters. */
  unsigned victim=MAP_STATE->mapTiles->unk_508[MAP_TILE_INDEX(packet.x,packet.y)];
  if(!victim || victim==packet.unitIndex || !MAP_STATE->units[victim].type ||
     MAP_STATE->players[(victim>>6)+1].team==MAP_STATE->players[MAP_STATE->currentPlayer].team)return 0;
  if(!PortTile_OoziumStart(victim))return 0;
  finish();return 4;
 }
 case AI_ACTION_BOARD:UnitAction_Board();finish();return 1;
 case AI_ACTION_JOIN:commit_fuel();UnitAction_Join();finish();return 1;
 case AI_ACTION_SUPPLY:
  return PortRetailAi_ServiceStart(AI_ACTION_SUPPLY,0)?2:0;
 case AI_ACTION_HIDE:
  if(!PortRetailAi_DiveViewStart(u->type,0))return 0;
  u->flags|=MAP_UNIT_DIVED;finish();return 3;
 case AI_ACTION_APPEAR:
  if(!PortRetailAi_DiveViewStart(u->type,1))return 0;
  u->flags&=~MAP_UNIT_DIVED;finish();return 3;
 case AI_ACTION_REPAIR:
  if(!packet.target || !PortRetailAi_ServiceStart(AI_ACTION_REPAIR,(unsigned)packet.target-1))return 0;
  /* Retail creates the repair task, then finishes the actor immediately.
   * The task services its target later and owns completion until its popup ends. */
  finish();return 2;
 case AI_ACTION_UNLOAD:
  if(!PortRetailAi_CargoStart(&packet))return 0;
  gAiTurnState->actionStep=10;return 5;
 default:fault("retail AI action commit not connected");return 0;
 }
}
int PortRetailAi_PlayAction(const UnitAction *action,unsigned *next){
 if(failed || !action || !next)return PORT_RETAIL_AI_FAILED;
 if(!state){
  if(!PortRetailAi_ActionSupported(action->action))return PORT_RETAIL_AI_FAILED;
  if((action->action==AI_ACTION_SUPPLY || action->action==AI_ACTION_REPAIR) &&
     !PortRetailAi_ServicePresentationReady())return PORT_RETAIL_AI_FAILED;
  if((action->action==AI_ACTION_HIDE || action->action==AI_ACTION_APPEAR) && !PortRetailAi_DiveViewReady())return PORT_RETAIL_AI_FAILED;
  if(action->action==AI_ACTION_CAPTURE && !PortRetailAi_CaptureViewReady())return PORT_RETAIL_AI_FAILED;
  if(action->action==AI_ACTION_UNLOAD && !PortRetailAi_CargoReady())return PORT_RETAIL_AI_FAILED;
  if(action->action==26 && !port_cross_front_can_transfer(action->unitIndex,action->x,action->y))return PORT_RETAIL_AI_FAILED;
  if(action->action==27 && (!action->target || action->target>=ARMY_SLOT_COUNT || action->unk_07>3))return PORT_RETAIL_AI_FAILED;
  packet=*action;fuel_finalized=0;resume=AI_STATE_RUN_QUEUE;focus_started=focus_frames=0;Rng_SetState(packet.rngState);
  PortRetailAi_Trace(PORT_AI_TRACE_ACTION_BEGIN,&packet);
  if(is_player_action(packet.action)){state=2;gAiTurnState->actionStep=2;}
  else {
   if(!packet.unitIndex || packet.unitIndex>=MAP_UNIT_COUNT || !MAP_STATE->units[packet.unitIndex].type)return PORT_RETAIL_AI_FAILED;
   MAP_STATE->actingUnitIndex=packet.unitIndex;MAP_STATE->actingUnit=&MAP_STATE->units[packet.unitIndex];
   MAP_STATE->actingUnitStartX=packet.fromX;MAP_STATE->actingUnitStartY=packet.fromY;
   MAP_STATE->actingUnitDestX=packet.x;MAP_STATE->actingUnitDestY=packet.y;
   MAP_STATE->actingUnit->flags&=~MAP_UNIT_LOCKED;
   (void)port_camera_scroll_tile(MAP_STATE->actingUnit->x,MAP_STATE->actingUnit->y,0);
   state=6;gAiTurnState->actionStep=1;
  }
  /* Original Step0 only restores the action and sets up the actor. */
  return PORT_RETAIL_AI_WAIT;
 }
 if(state==6){
   PortRetailAiPath path;unsigned xs[UNIT_SHOW_PATH_LENGTH+1],ys[UNIT_SHOW_PATH_LENGTH+1],i;
   Map_RebuildUnitTiles();
   if(!PortRetailAi_DecodePath(&packet,&path))return PORT_RETAIL_AI_FAILED;
   for(i=0;i<path.count;++i){xs[i]=path.x[i];ys[i]=path.y[i];}
   state=1;starting_path=1;
   if(!port_battle_play_recorded(packet.unitIndex,xs,ys,path.count,moved,0)){starting_path=0;state=0;return PORT_RETAIL_AI_FAILED;}
   starting_path=0;
   /* UnitPath_StopAtEnemy runs synchronously before interpolation. Derive
    * the truncated fuel before fog/rain charges it, including a zero-step
    * collision whose completion callback has already run. */
   if(port_battle_forced_wait() || packet.x!=action->x || packet.y!=action->y){
    MapUnit* unit=MAP_STATE->actingUnit;
    packet.fuelLeft=(u8)(unit->fuel-Unit_GetFuelUsed(unit,MAP_STATE->unk_46));
   }
   /* func_020c8290: fog/rain charges at movement start; clear weather
    * charges at FinishAction. Join explicitly charges before combining. */
   if(MAP_STATE->unk_1c4->fog || MAP_STATE->unk_1c4->weather==WEATHER_RAIN)commit_fuel();
   gAiTurnState->actionStep=2;
   /* Original Step1 cannot dispatch Step2 in the same call. */
   return PORT_RETAIL_AI_WAIT;
 }
 if(state==8){if(arrival_fence){--arrival_fence;return PORT_RETAIL_AI_WAIT;}state=2;}
 if(state==7)state=2;
 if(state==1)return PORT_RETAIL_AI_WAIT;
 if(state==2 && !focus_started){
  int tx=packet.target,ty=packet.unk_07,hold=0,shown=0;
  focus_started=1;
  if(!is_player_action(packet.action)){
   MapUnit *unit=MAP_STATE->actingUnit;
   unit->x=packet.x;unit->y=packet.y;unit->flags|=MAP_UNIT_WAITED;
  }
  if(packet.action==AI_ACTION_ATTACK_UNIT){
   if(!packet.target || packet.target>=MAP_UNIT_COUNT || !MAP_STATE->units[packet.target].type)return PORT_RETAIL_AI_FAILED;
   tx=MAP_STATE->units[packet.target].x;ty=MAP_STATE->units[packet.target].y;hold=1;
  }
  if(packet.action==AI_ACTION_ATTACK_UNIT || packet.action==AI_ACTION_ATTACK_TILE || packet.action==AI_ACTION_LAUNCH_SILO){
   if(tx<0 || ty<0 || tx>=MAP_STATE->unk_1c4->mapWidth || ty>=MAP_STATE->unk_1c4->mapHeight)return PORT_RETAIL_AI_FAILED;
   shown=MAP_STATE->mapTiles->unk_2338[MAP_TILE_INDEX(tx,ty)]!=0;
   if(packet.action!=AI_ACTION_ATTACK_UNIT)hold=shown;
   if(shown){MAP_STATE->cursorX=tx;MAP_STATE->cursorY=ty;port_camera_scroll_tile(tx,ty,0);}
  }
  if(hold){
   /* AiShowAction_Step2 puts the actor at its destination and marks it
    * waited before Step7/8/9's original >30-frame or A-button hold. */
   MapUnit *unit=MAP_STATE->actingUnit;
   unit->x=packet.x;unit->y=packet.y;unit->flags|=MAP_UNIT_WAITED;
   gAiTurnState->actionStep=packet.action==AI_ACTION_ATTACK_UNIT?7:packet.action==AI_ACTION_ATTACK_TILE?8:9;
   state=4;return PORT_RETAIL_AI_WAIT;
  }
  if(packet.action==AI_ACTION_ATTACK_TILE || packet.action==AI_ACTION_LAUNCH_SILO){
   gAiTurnState->actionStep=packet.action==AI_ACTION_ATTACK_TILE?4:5;
   state=7;return PORT_RETAIL_AI_WAIT;
  }
 }
 if(state==4){
  if(++focus_frames<=30 && !(gKeypad->held&PAD_BUTTON_A))return PORT_RETAIL_AI_WAIT;
  gAiTurnState->actionStep=packet.action==AI_ACTION_ATTACK_UNIT?3:packet.action==AI_ACTION_ATTACK_TILE?4:5;
  state=7;return PORT_RETAIL_AI_WAIT;
 }
 if(state==2){int result=commit();if(!result)return PORT_RETAIL_AI_FAILED;state=result==2?5:result==3?9:result==4?10:result==5?11:3;if(result==5)return PORT_RETAIL_AI_WAIT;}
 if(state==11){if(PortRetailAi_CargoPending())return PORT_RETAIL_AI_WAIT;PortRetailAi_CargoReset();finish();state=3;}
 if(state==10){if(PortRetailAi_CaptureViewPending())return PORT_RETAIL_AI_WAIT;state=3;}
 if(state==9){if(PortRetailAi_DiveViewPending())return PORT_RETAIL_AI_WAIT;state=3;}
 if(state==5){
  int result=PortRetailAi_ServiceTick();
  if(result==PORT_RETAIL_AI_FAILED)return PORT_RETAIL_AI_FAILED;
  if(result==PORT_RETAIL_AI_WAIT)return PORT_RETAIL_AI_WAIT;
  state=3;
 }
 if (port_cutscene_active() || port_power_present_active() ||
     (packet.action == AI_ACTION_ATTACK_UNIT && PortRetailAi_CaptureViewPending()))
  return PORT_RETAIL_AI_WAIT;
 if(!is_player_action(packet.action))commit_fuel();
 PortRetailAi_Trace(PORT_AI_TRACE_ACTION_DONE,&packet);
 *next=resume;state=0;return PORT_RETAIL_AI_DONE;
}
