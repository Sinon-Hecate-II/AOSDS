#include "battle_state.h"
/* Direct calls into original movement routines, before menu/action-task wiring.
 * Current supported scenario: no CO effects, clear weather, move to empty tile. */
#include "task_runtime.h"
#include "retail_ai/capture_view.h"
#include "battle_actions.h"
#include "campaign_battle.h"
#include "campaign_objects.h"
#include "game/range_map.h"
#include "game/move_path.h"
#include "game/vision.h"
#include "game/player.h"
#include "host_input.h"
#include "combat_state.h"
#include "turn_state.h"
#include "two_front.h"
#include "battle_menu.h"
#include "match_state.h"
#include "production.h"
#include "cutscene.h"
#include "move_route.h"
#include "camera_state.h"
#include "unit_audio.h"
#include "power_state.h"
#include "weather_state.h"
#include <string.h>
#include "cpu_policy.h"
#include <stdlib.h>
#include "../common/gameplay_options.h"
static Unk_02080440_50 hooks;
static int selected;
typedef enum RangePreview {
 RANGE_PREVIEW_NONE,
 RANGE_PREVIEW_MOVE,
 RANGE_PREVIEW_ATTACK
} RangePreview;

static RangePreview range_preview;
static unsigned range_preview_front;

int port_battle_range_preview_active(void)
{
 return range_preview != RANGE_PREVIEW_NONE &&
        range_preview_front == port_two_front_current();
}
/* An already-spent transport can only open its cargo menu. Do not clear
 * WAITED: that would also reset movement, attacks, and retail save state. */
int port_battle_drop_only(void)
{
 return selected && port_free_transport_enabled() &&
        (MAP_STATE->actingUnit->flags & MAP_UNIT_WAITED);
}
static unsigned selected_frame;
int MainLoop_GetFrameCount(void);
static int fire_mode,pending_move;
static unsigned pending_x,pending_y,pending_target;
static unsigned route_x[PORT_ROUTE_CAPACITY],route_y[PORT_ROUTE_CAPACITY];
static unsigned motion_x[PORT_ROUTE_CAPACITY],motion_y[PORT_ROUTE_CAPACITY],motion_count,motion_tick,motion_slot;
static int motion,queued_attack,preview,reveal_destination_menu,motion_blocked;
static PortRecordedMoveDone recorded_move_done;
static void *recorded_move_context;
int UnitPath_StopAtEnemy(int,int,int,s8 *,int);
void Map_RebuildUnitTiles(void);
BOOL MapObject_GetTargetTile(MapObject *object, s16 *tile);
#define PLAYER_MOVE_FRAMES_PER_TILE 8
static unsigned motion_frames_per_tile=PLAYER_MOVE_FRAMES_PER_TILE;
unsigned port_battle_route(unsigned x,unsigned y,const unsigned **xs,const unsigned **ys){
 unsigned count=0,i,cx=x,cy=y;
 static const int dx[]={-1,0,1,0},dy[]={0,-1,0,1};
 *xs=route_x;*ys=route_y;
 if(!selected || x>=MAP_STATE->unk_1c4->mapWidth || y>=MAP_STATE->unk_1c4->mapHeight || MAP_STATE->rangeMap[y][x]<0 || MAP_STATE->rangeMap[y][x]>110)return 0;
 while(count<PORT_ROUTE_CAPACITY){
  int best=MAP_STATE->rangeMap[cy][cx],next=-1;unsigned bx=cx,by=cy;
  route_x[count]=cx;route_y[count++]=cy;
  if(cx==MAP_STATE->actingUnit->x && cy==MAP_STATE->actingUnit->y)break;
  for(i=0;i<4;++i){
   int nx=(int)cx+dx[i],ny=(int)cy+dy[i],cost;
   if(nx<0 || ny<0 || nx>=MAP_STATE->unk_1c4->mapWidth || ny>=MAP_STATE->unk_1c4->mapHeight)continue;
   cost=MAP_STATE->rangeMap[ny][nx];
   if(cost>=0 && cost<best){best=cost;next=(int)i;bx=(unsigned)nx;by=(unsigned)ny;}
  }
  if(next<0)return 0;
  cx=bx;cy=by;
 }
 if(cx!=MAP_STATE->actingUnit->x || cy!=MAP_STATE->actingUnit->y)return 0;
 for(i=0;i<count/2;++i){unsigned t=route_x[i];route_x[i]=route_x[count-1-i];route_x[count-1-i]=t;t=route_y[i];route_y[i]=route_y[count-1-i];route_y[count-1-i]=t;}
 return count;
}
int port_battle_path_clear(unsigned x,unsigned y){
 const unsigned *xs,*ys;unsigned i,n=port_battle_route(x,y,&xs,&ys);
 if(!n)return 0;
 for(i=1;i<n;++i){unsigned slot=MAP_STATE->mapTiles->unk_508[MAP_STATE->mapTiles->rowStart[ys[i]]+xs[i]];if(slot && MAP_STATE->players[(slot>>6)+1].team!=MAP_STATE->players[MAP_STATE->currentPlayer].team)return 0;}
 return 1;
}
int port_battle_motion_active(void){return motion;}
int port_battle_forced_wait(void){return motion_blocked;}
int port_battle_motion_direction(unsigned slot){
 unsigned segment;if(!motion || slot!=motion_slot || motion_count<2)return -1;
 segment=motion_tick/motion_frames_per_tile;if(segment>=motion_count-1)segment=motion_count-2;
 if(motion_x[segment+1]!=motion_x[segment])return motion_x[segment+1]>motion_x[segment]?1:0;
 return motion_y[segment+1]>motion_y[segment]?2:3;
}
unsigned port_battle_motion_clock(void){return motion_tick;}
int port_battle_motion_facing(unsigned slot){
 unsigned segment;
 if(!motion || slot!=motion_slot || motion_count<2)return 0;
 segment=motion_tick/motion_frames_per_tile;if(segment>=motion_count-1)segment=motion_count-2;
 return motion_x[segment+1]>motion_x[segment]?1:motion_x[segment+1]<motion_x[segment]?-1:0;
}
int port_battle_motion_position(unsigned slot,float *x,float *y){
 unsigned segment;float phase;
 if(!motion && preview && slot==MAP_STATE->actingUnitIndex){*x=(float)pending_x;*y=(float)pending_y;return 1;}
 if(!motion || slot!=motion_slot || motion_count<2)return 0;
 segment=motion_tick/motion_frames_per_tile;if(segment>=motion_count-1)segment=motion_count-2;
 phase=(float)(motion_tick-segment*motion_frames_per_tile)/motion_frames_per_tile;if(phase>1)phase=1;
 *x=motion_x[segment]+((float)motion_x[segment+1]-motion_x[segment])*phase;
 *y=motion_y[segment]+((float)motion_y[segment+1]-motion_y[segment])*phase;
 return 1;
}
int port_battle_queue_action(int attack){
 const unsigned *xs,*ys;unsigned x,y;
 if(!selected || port_battle_drop_only() || motion || (attack && !pending_target))return 0;
 if(preview){preview=0;return attack?port_battle_confirm_attack():port_battle_confirm_wait();}
 x=pending_move?pending_x:MAP_STATE->actingUnit->x;y=pending_move?pending_y:MAP_STATE->actingUnit->y;
 motion_count=port_battle_route(x,y,&xs,&ys);if(!motion_count)return 0;
 if(motion_count==1)return attack?port_battle_confirm_attack():port_battle_confirm_wait();
 memcpy(motion_x,xs,motion_count*sizeof(*xs));memcpy(motion_y,ys,motion_count*sizeof(*ys));
 /* Use retail hidden-enemy path truncation before starting host playback. */
 {s8 steps[PORT_ROUTE_CAPACITY+1];unsigned i;
  for(i=1;i<motion_count;++i)steps[i-1]=motion_x[i]<motion_x[i-1]?PATH_STEP_LEFT:motion_x[i]>motion_x[i-1]?PATH_STEP_RIGHT:motion_y[i]>motion_y[i-1]?PATH_STEP_DOWN:PATH_STEP_UP;
  steps[motion_count-1]=PATH_STEP_END;
  MAP_STATE->actingUnitDestX=x;MAP_STATE->actingUnitDestY=y;
  motion_blocked=UnitPath_StopAtEnemy(MAP_STATE->actingUnit->x,MAP_STATE->actingUnit->y,MAP_STATE->actingUnit->type,steps,PATH_STEP_END);
  if(motion_blocked){
   pending_x=MAP_STATE->actingUnitDestX;pending_y=MAP_STATE->actingUnitDestY;pending_move=1;
   MAP_STATE->cursorX=pending_x;MAP_STATE->cursorY=pending_y;
   for(i=0;i<motion_count && steps[i]!=PATH_STEP_BLOCKED;++i){}
   motion_count=i+1;attack=0;port_menu_close();reveal_destination_menu=0;
   if(motion_count==1){motion_blocked=0;return port_battle_confirm_wait();}
  }
 }
 {unsigned step=port_unit_show_step(MAP_STATE->actingUnit->type,MAP_STATE->visualMode);if(!step)return 0;motion_frames_per_tile=(16u+step-1u)/step;}motion_tick=0;motion_slot=MAP_STATE->actingUnitIndex;queued_attack=attack;motion=1;port_unit_audio_move(MAP_STATE->actingUnit);return 1;
}
/* Complete retail AI bridge: accept the already rolled/packed route. This
 * entry point deliberately does not call port_battle_route or commit an action. */
int port_battle_play_recorded(unsigned slot,const unsigned *xs,const unsigned *ys,
                              unsigned count,PortRecordedMoveDone done,void *context){
 s8 steps[PORT_ROUTE_CAPACITY+1];MapUnit *unit;unsigned i;
 if(!xs || !ys || !done || !count || count>17 || motion || selected ||
    port_cutscene_active() || port_power_present_active() || !slot || slot>=MAP_UNIT_COUNT)return 0;
 unit=&MAP_STATE->units[slot];
 {unsigned step=port_unit_show_step(unit->type,MAP_STATE->visualMode);
  if(!step)return 0;
  motion_frames_per_tile=(16u+step-1u)/step;
 }
 if(!unit->type || (slot>>6)+1!=MAP_STATE->currentPlayer || xs[0]!=unit->x || ys[0]!=unit->y)return 0;
 for(i=0;i<count;++i){
  if(xs[i]>=MAP_STATE->unk_1c4->mapWidth || ys[i]>=MAP_STATE->unk_1c4->mapHeight)return 0;
  if(i){
   int dx=(int)xs[i]-(int)xs[i-1],dy=(int)ys[i]-(int)ys[i-1];
   if(abs(dx)+abs(dy)!=1)return 0;
   steps[i-1]=dx<0?PATH_STEP_LEFT:dx>0?PATH_STEP_RIGHT:dy>0?PATH_STEP_DOWN:PATH_STEP_UP;
  }
 }
 steps[count-1]=PATH_STEP_END;
 MAP_STATE->actingUnitIndex=slot;MAP_STATE->actingUnit=unit;
 MAP_STATE->actingUnitStartX=unit->x;MAP_STATE->actingUnitStartY=unit->y;
 MAP_STATE->actingUnitDestX=xs[count-1];MAP_STATE->actingUnitDestY=ys[count-1];
 unit->flags&=~MAP_UNIT_LOCKED;
 memcpy(motion_x,xs,count*sizeof(*xs));memcpy(motion_y,ys,count*sizeof(*ys));motion_count=count;
 motion_blocked=UnitPath_StopAtEnemy(unit->x,unit->y,unit->type,steps,PATH_STEP_END);
 if(motion_blocked){
  for(i=0;i<count-1 && steps[i]!=PATH_STEP_BLOCKED;++i){}
  motion_count=i+1;
 }
 recorded_move_done=done;recorded_move_context=context;
 if(motion_count==1){
  int blocked=motion_blocked;motion_blocked=0;recorded_move_done=0;recorded_move_context=0;
  done(blocked,motion_x[0],motion_y[0],context);return 1;
 }
 motion_tick=0;motion_slot=slot;queued_attack=-2;motion=1;
 port_unit_audio_move(unit);return 1;
}
static void preview_start(void){
 if(preview || motion || !pending_move)return;
 if(pending_x==MAP_STATE->actingUnit->x && pending_y==MAP_STATE->actingUnit->y){preview=1;reveal_destination_menu=0;return;}
 if(port_battle_queue_action(0)){
  if(motion && !motion_blocked)queued_attack=-1;
 }
}
static void menu_after_move(int attack){
 reveal_destination_menu=attack?2:1;
 preview_start();
 /* Same-tile commands need no playback. A trapped path commits its forced
  * wait instead; ordinary moves open the menu only from the playback tail. */
 if(!motion && !motion_blocked && selected){reveal_destination_menu=0;if(attack)port_menu_open_attack();else port_menu_open_destination();}
}
void port_battle_preview_cancel(void){
 if(!selected)return;
 port_unit_audio_stop();motion=preview=fire_mode=pending_move=0;pending_target=0;motion_count=0;
 MAP_STATE->cursorX=MAP_STATE->actingUnit->x;MAP_STATE->cursorY=MAP_STATE->actingUnit->y;
 reveal_destination_menu=0;{void Map_RebuildUnitTiles(void);Map_RebuildUnitTiles();}
}
int port_battle_preview_active(void){return preview;}
BOOL UnitSlot_IsVisible(int);

static int can_target_unit(unsigned slot, unsigned from_x, unsigned from_y)
{
 return slot && slot < MAP_UNIT_COUNT && UnitSlot_IsVisible(slot) &&
        port_combat_can_attack_from(MAP_STATE->actingUnitIndex, slot, from_x, from_y);
}

static int destination_target(unsigned *target){
 unsigned slot,x,y;
 if(!selected || port_battle_drop_only())return 0;
 x=pending_move?pending_x:MAP_STATE->actingUnit->x;y=pending_move?pending_y:MAP_STATE->actingUnit->y;
 for(slot=1;slot<MAP_UNIT_COUNT;++slot){
  const MapUnit *unit = &MAP_STATE->units[slot];
  if (unit->type && unit->x < MAP_STATE->unk_1c4->mapWidth &&
      unit->y < MAP_STATE->unk_1c4->mapHeight &&
      MAP_STATE->mapTiles->unitAt[MAP_TILE_INDEX(unit->x, unit->y)] == slot &&
      can_target_unit(slot, x, y)) {
   *target = slot;
   return 1;
  }
 }
 return 0;
}
static int destination_object(unsigned *target_x, unsigned *target_y)
{
 if (!selected || port_battle_drop_only() || MAP_STATE->gameMode != GAME_MODE_CAMPAIGN) return 0;
 MapUnit *unit = MAP_STATE->actingUnit;
 unsigned from_x = pending_move ? pending_x : unit->x;
 unsigned from_y = pending_move ? pending_y : unit->y;
 for (MapObject *object = MAP_STATE->objects; object->kind; ++object) {
  s16 target[2];
  if (!MapObject_GetTargetTile(object,target)) continue;
  if (!port_campaign_object_target(from_x,from_y,target[0],target[1])) continue;
  *target_x = target[0];
  *target_y = target[1];
  return 1;
 }
 return port_campaign_find_pipe_target(from_x,from_y,target_x,target_y);
}

int port_battle_destination_can_fire(void)
{
 unsigned x, y;
 return destination_target(&x) || destination_object(&x,&y);
}
int port_battle_destination_fire_blocked(void){
 MapUnit *unit=MAP_STATE->actingUnit;
 return selected && !port_battle_drop_only() && Ov000_gUnitStats[unit->type].minRange>ATTACK_DIRECT &&
  (!pending_move || (pending_x==unit->x && pending_y==unit->y)) && !port_battle_destination_can_fire();
}
int port_battle_targeting_active(void)
{
 return selected && fire_mode && !motion;
}

static int fire_target_at(unsigned x, unsigned y)
{
 if (x >= MAP_STATE->unk_1c4->mapWidth || y >= MAP_STATE->unk_1c4->mapHeight)
  return 0;
 const MapUnit *unit = MAP_STATE->actingUnit;
 unsigned from_x = pending_move ? pending_x : unit->x;
 unsigned from_y = pending_move ? pending_y : unit->y;
 unsigned slot = MAP_STATE->mapTiles->unitAt[MAP_TILE_INDEX(x,y)];
 return slot ? can_target_unit(slot, from_x, from_y) :
               port_campaign_object_target(from_x, from_y, x, y);
}

/* TargetListPicker_Update cycles the row-major FireTargets_Build order.
 * Right/down advance and left/up go back, wrapping around either end. */
static void cycle_fire_target(unsigned repeat)
{
 int direction = 0;
 if (repeat & (PAD_KEY_RIGHT | PAD_KEY_DOWN)) ++direction;
 if (repeat & (PAD_KEY_LEFT | PAD_KEY_UP)) --direction;
 if (!direction) return;

 int width = MAP_STATE->unk_1c4->mapWidth;
 int count = width * MAP_STATE->unk_1c4->mapHeight;
 int current = MAP_STATE->cursorY * width + MAP_STATE->cursorX;
 for (int offset = 1; offset < count; ++offset) {
  int tile = (current + count + direction * offset) % count;
  unsigned x = tile % width, y = tile / width;
  if (!fire_target_at(x, y)) continue;
  MAP_STATE->cursorX = x;
  MAP_STATE->cursorY = y;
  port_unit_audio_effect(0x1000b);
  return;
 }
}

void port_battle_target_fire(void){
 unsigned target;
 if(destination_target(&target)){preview_start();fire_mode=1;pending_target=target;MAP_STATE->cursorX=MAP_STATE->units[target].x;MAP_STATE->cursorY=MAP_STATE->units[target].y;}
 else {
  unsigned x,y;
  if (!destination_object(&x,&y)) return;
  preview_start();
  fire_mode=1;
  pending_target=0;
  MAP_STATE->cursorX=x;
  MAP_STATE->cursorY=y;
 }
}
void port_movement_prepare(void);
void Map_RebuildUnitTiles(void);
void RangeMap_FillUnitMoves(MapUnit *);
BOOL ActingUnit_CanMoveTo(int,int);
void ActingUnit_CommitMove(void);
void Unit_SubtractMoveFuel(MapUnit *,int);
#include "support_actions.inc.c"
#ifdef AWDS_RETAIL_AI_INTEGRATION
void PortRetailAi_LiveMapReset(void);
#endif
void port_battle_no_co_init(void) {
 PortRetailAi_CaptureViewReset();
#ifdef AWDS_RETAIL_AI_INTEGRATION
 PortRetailAi_LiveMapReset();
#endif
 port_cpu_reset_profile();
 unsigned p;
 port_power_reset();
 port_cutscene_reset();
 port_movement_prepare(); selected=fire_mode=pending_move=motion=preview=motion_blocked=0;pending_target=0;motion_count=motion_tick=0;
 data_027c027c->unk_50[0]=data_027c027c->unk_50[1]=&hooks;
 MAP_STATE->coEffectsOn=0;
 MAP_STATE->currentPlayer=1; MAP_STATE->currentUnitBase=0;
 MAP_STATE->visionGrid0=0; MAP_STATE->visionGrid1=1;
 for(p=1;p<ARMY_SLOT_COUNT;++p) {
  MAP_STATE->players[p].team=MAP_STATE->team[p];
  MAP_STATE->players[p].controller=MAP_STATE->slotControllers[p];
  MAP_STATE->players[p].armyColour=MAP_STATE->army[p];
  MAP_STATE->players[p].armyStyle=(u8)p;
 }
 port_weather_reset();
 Map_RebuildUnitTiles();
}
int port_battle_select(unsigned x,unsigned y) {
 if(port_two_front_active() && !port_two_front_can_act())return 0;
 if(port_match_finished() || port_power_present_active() || PortRetailAi_CaptureViewPending())return 0;
 unsigned slot;
 if(selected || x>=MAP_STATE->unk_1c4->mapWidth || y>=MAP_STATE->unk_1c4->mapHeight) return 0;
 slot=MAP_STATE->mapTiles->unitAt[MAP_STATE->mapTiles->rowStart[y]+x];
 if(!slot || (slot>>6)+1!=MAP_STATE->currentPlayer) return 0;
 MapUnit *unit=&MAP_STATE->units[slot];
 int drop_only=!!(unit->flags&MAP_UNIT_WAITED);
 if(drop_only && (!free_transport_for(unit) ||
    !( (unit->cargo[0] && Transport_CanUnloadCargo(unit,x,y,0)) ||
       (unit->cargo[1] && Transport_CanUnloadCargo(unit,x,y,1)) )))return 0;
 MAP_STATE->actingUnitIndex=slot; MAP_STATE->actingUnit=&MAP_STATE->units[slot];
 MAP_STATE->unk_1e=MAP_STATE->currentPlayer;
 RangeMap_SetBuffer(MAP_STATE->mapTiles->rangeMapTiles);
 if(drop_only){RangeMap_Fill(-1);MAP_STATE->rangeMap[y][x]=0;}
 else RangeMap_FillUnitMoves(MAP_STATE->actingUnit);
 range_preview=RANGE_PREVIEW_NONE;
 selected=1;selected_frame=(unsigned)MainLoop_GetFrameCount(); fire_mode=0;pending_move=0;if(!drop_only)port_campaign_selected(MAP_STATE->actingUnit); return 1;
}
int port_battle_move(unsigned x,unsigned y) {
 int cost;
 MapUnit *unit;
 if(!selected || port_battle_drop_only() || x>=MAP_STATE->unk_1c4->mapWidth || y>=MAP_STATE->unk_1c4->mapHeight) return 0;
 unit=MAP_STATE->actingUnit;
 if(!port_battle_path_clear(x,y))return 0;
 if(MAP_STATE->mapTiles->unitAt[MAP_STATE->mapTiles->rowStart[y]+x]) return 0;
 if(!ActingUnit_CanMoveTo((int)x,(int)y)) return 0;
 cost=MAP_STATE->rangeMap[y][x];
 MAP_STATE->actingUnitStartX=unit->x; MAP_STATE->actingUnitStartY=unit->y;
 MAP_STATE->actingUnitDestX=(u8)x; MAP_STATE->actingUnitDestY=(u8)y;
 ActingUnit_CommitMove(); Unit_SubtractMoveFuel(unit,cost);
 unit->flags|=MAP_UNIT_WAITED; port_battle_cancel();Map_RebuildUnitTiles();return 1;
}
void port_battle_cancel(void) { range_preview=RANGE_PREVIEW_NONE; if(!port_cutscene_active())port_unit_audio_stop(); recorded_move_done=0;recorded_move_context=0;selected=0;fire_mode=0;pending_move=0;pending_target=0;motion=preview=motion_blocked=0;motion_count=0;dropping=-1;repairing=0;reveal_destination_menu=0; }
void port_battle_choose_action(int fire) { fire_mode=fire!=0 && !port_battle_drop_only(); }
int port_battle_confirm_wait(void) {
 if(!selected || port_battle_drop_only()) return 0;
 if(pending_move && (pending_x!=MAP_STATE->actingUnit->x || pending_y!=MAP_STATE->actingUnit->y)) {
  int result=port_battle_move(pending_x,pending_y);pending_move=0;return result;
 }
 MAP_STATE->actingUnit->flags|=MAP_UNIT_WAITED;port_battle_cancel();return 1;
}

static int attack_origin(unsigned target,unsigned *x,unsigned *y){
 unsigned cx,cy;int best=111;
 *x=pending_move?pending_x:MAP_STATE->actingUnit->x;*y=pending_move?pending_y:MAP_STATE->actingUnit->y;
 if(port_combat_can_attack_from(MAP_STATE->actingUnitIndex,target,*x,*y))return 1;
 if(pending_move)return 0;
 for(cy=0;cy<MAP_STATE->unk_1c4->mapHeight;++cy)for(cx=0;cx<MAP_STATE->unk_1c4->mapWidth;++cx){
  int cost=MAP_STATE->rangeMap[cy][cx];
  if(cost>=0 && cost<best && port_combat_can_attack_from(MAP_STATE->actingUnitIndex,target,cx,cy)){best=cost;*x=cx;*y=cy;}
 }
 return best<111;
}
int port_battle_forecast(PortCombatForecast *out){
 unsigned target,x,y;
 if(!selected || port_battle_drop_only() || motion || port_cutscene_active())return 0;
 target=MAP_STATE->mapTiles->unitAt[MAP_STATE->mapTiles->rowStart[MAP_STATE->cursorY]+MAP_STATE->cursorX];
 if(!target || !UnitSlot_IsVisible(target))return 0;
 if(fire_mode && !fire_target_at(MAP_STATE->cursorX, MAP_STATE->cursorY))return 0;
 if(!attack_origin(target,&x,&y))return 0;
 return port_combat_forecast_from(MAP_STATE->actingUnitIndex,target,x,y,out);
}
int port_battle_confirm_attack(void) {
 int result;
 if(!selected || port_battle_drop_only() || !pending_target)return 0;
 result=port_combat_attack_from(MAP_STATE->actingUnitIndex,pending_target,pending_move?pending_x:MAP_STATE->actingUnit->x,pending_move?pending_y:MAP_STATE->actingUnit->y);
 if(result)port_battle_cancel();
 return result;
}
int port_battle_move_selection_active(void) { return selected && !fire_mode; }
int port_battle_selection_active(void) { return selected; }

unsigned port_battle_selected_unit_slot(void)
{
 if(!selected)return 0;
 unsigned slot=MAP_STATE->actingUnitIndex;
 if(!slot || slot>=MAP_UNIT_COUNT)return 0;
 unsigned type=MAP_STATE->units[slot].type;
 return type && type<UNIT_TYPE_COUNT?slot:0;
}
void MapCursor_MoveByKeysFree(void);
static int show_unit_range(RangePreview mode)
{
 BOOL Unit_CanAttackDirect(MapUnit *);
 BOOL Unit_CanAttackIndirect(MapUnit *);
 void RangeMap_MarkDirectAttackRange(int);
 void RangeMap_MarkAttackRange(int, int, MapUnit *);

 int x = MAP_STATE->cursorX, y = MAP_STATE->cursorY;
 if (x < 0 || y < 0 || x >= MAP_STATE->unk_1c4->mapWidth ||
     y >= MAP_STATE->unk_1c4->mapHeight) return 0;
 unsigned slot = MAP_STATE->mapTiles->unitAt[MAP_TILE_INDEX(x, y)];
 if (!slot || slot >= MAP_UNIT_COUNT) return 0;
 MapUnit *unit = &MAP_STATE->units[slot];
 if (!unit->type || (unit->flags & MAP_UNIT_CARRIED)) return 0;

 unsigned owner = MAP_UNIT_OWNER(MAP_STATE, unit);
 if (mode == RANGE_PREVIEW_MOVE &&
     MAP_STATE->players[owner].team == MAP_STATE->players[MAP_STATE->currentPlayer].team)
  return 0;
 if (range_preview == mode && port_battle_range_preview_active()) {
  range_preview = RANGE_PREVIEW_NONE;
  return 1;
 }

 int direct = mode == RANGE_PREVIEW_ATTACK && Unit_CanAttackDirect(unit);
 int indirect = mode == RANGE_PREVIEW_ATTACK && Unit_CanAttackIndirect(unit);
 if (mode == RANGE_PREVIEW_ATTACK && !direct && !indirect) {
  port_unit_audio_effect(0x10008);
  return 1;
 }

 /* MapCursor_ShowRange uses the inspected unit's army for movement costs. */
 RangeMap_SetBuffer(MAP_STATE->mapTiles->rangeMapTiles);
 if (direct || mode == RANGE_PREVIEW_MOVE) {
  unsigned saved_owner = MAP_STATE->unk_1e;
  MAP_STATE->unk_1e = owner;
  RangeMap_FillUnitMoves(unit);
  MAP_STATE->unk_1e = saved_owner;
 } else {
  RangeMap_Fill(-1);
 }
 if (direct) {
  MAP_STATE->rangeMap[y][x] = 0;
  RangeMap_MarkDirectAttackRange(64);
  MAP_STATE->rangeMap[y][x] = -1;
 }
 if (indirect) {
  RangeMap_MarkAttackRange(x, y, unit);
  if (direct) {
   if (x > 0) MAP_STATE->rangeMap[y][x - 1] = 0;
   if (y > 0) MAP_STATE->rangeMap[y - 1][x] = 0;
   if (x + 1 < MAP_STATE->unk_1c4->mapWidth) MAP_STATE->rangeMap[y][x + 1] = 0;
   if (y + 1 < MAP_STATE->unk_1c4->mapHeight) MAP_STATE->rangeMap[y + 1][x] = 0;
  }
 }
 range_preview = mode;
 range_preview_front = port_two_front_current();
 port_unit_audio_effect(0x10007);
 return 1;
}

static void battle_confirm_tile(void)
{
 if(selected) {
  unsigned x=(unsigned)MAP_STATE->cursorX,y=(unsigned)MAP_STATE->cursorY;
  unsigned target=MAP_STATE->mapTiles->unitAt[MAP_STATE->mapTiles->rowStart[y]+x];
  MapUnit *unit = MAP_STATE->actingUnit;
  unsigned from_x = pending_move ? pending_x : unit->x;
  unsigned from_y = pending_move ? pending_y : unit->y;
  if(port_battle_drop_only()){
   if(x==unit->x && y==unit->y)port_menu_open_destination();
   return;
  }
  if (fire_mode && !fire_target_at(x,y)) return;
  if (!target && fire_mode) {
   MAP_STATE->actingUnitStartX=unit->x;
   MAP_STATE->actingUnitStartY=unit->y;
   MAP_STATE->actingUnitDestX=from_x;
   MAP_STATE->actingUnitDestY=from_y;
   if (from_x!=unit->x || from_y!=unit->y) {
    int cost=MAP_STATE->rangeMap[from_y][from_x];
    ActingUnit_CommitMove();
    Unit_SubtractMoveFuel(unit,cost);
    Map_RebuildUnitTiles();
   }
   if (port_campaign_object_attack(x,y)) port_battle_cancel();
   return;
  }
  if(target && target!=MAP_STATE->actingUnitIndex) {
   unsigned from_x,from_y,old_x=pending_x,old_y=pending_y;int old_move=pending_move;
   pending_x=x;pending_y=y;pending_move=1;
   if(!fire_mode && (port_battle_support_available(2) || port_battle_support_available(9))){menu_after_move(0);return;}
   pending_x=old_x;pending_y=old_y;pending_move=old_move;
   if(attack_origin(target,&from_x,&from_y)){
    pending_x=from_x;pending_y=from_y;pending_move=1;pending_target=target;
    if(fire_mode)port_battle_queue_action(1);else menu_after_move(1);
   }
  } else if(fire_mode && target) {
   unsigned from_x=pending_move?pending_x:MAP_STATE->actingUnit->x;
   unsigned from_y=pending_move?pending_y:MAP_STATE->actingUnit->y;
   if(port_combat_attack_from(MAP_STATE->actingUnitIndex,target,from_x,from_y)) port_battle_cancel();
  } else if(!fire_mode && (target==MAP_STATE->actingUnitIndex || (!target && ActingUnit_CanMoveTo((int)x,(int)y)))) {
   pending_x=x;pending_y=y;pending_move=1;menu_after_move(0);
  }
 }
 else if(show_unit_range(RANGE_PREVIEW_MOVE)) return;
 else if(port_battle_select(MAP_STATE->cursorX,MAP_STATE->cursorY)) { if(port_battle_drop_only())port_menu_open_destination(); /* Otherwise range selection starts immediately. */ }
 else if(port_production_open(MAP_STATE->cursorX,MAP_STATE->cursorY)) port_menu_open_factory();
 else if(!MAP_STATE->mapTiles->unitAt[MAP_STATE->mapTiles->rowStart[MAP_STATE->cursorY]+MAP_STATE->cursorX])port_menu_open_battle();
}

void port_battle_pointer(const PortPointerEvent *event)
{
 static int tracking,menu_press,start_x,start_y,dragged;
 extern s16 gEventScriptOwnsInput;
 if(event->phase==PORT_POINTER_PRESS)tracking=0;
 if(event->phase==PORT_POINTER_CANCEL || gEventScriptOwnsInput || motion ||
    port_camera_pointer_blocked() ||
    port_cutscene_active() || PortRetailAi_CaptureViewPending() ||
    (port_two_front_active() && !port_two_front_can_act())){
  tracking=0;
  return;
 }
 int in_menu=port_menu_active()!=0;
 int x,y=0;
 if(in_menu)x=port_menu_pointer_row(event->x,event->y);
 else if(!port_camera_screen_tile(event->x,event->y,MAP_STATE->unk_1c4->mapWidth,
                                  MAP_STATE->unk_1c4->mapHeight,&x,&y))x=-1;

 if(event->phase==PORT_POINTER_PRESS){
  if(x<0)return;
  tracking=1;
  menu_press=in_menu;
  start_x=x;
  start_y=y;
  dragged=0;
 }
 if(!tracking || menu_press!=in_menu){tracking=0;return;}
 if(x!=start_x || y!=start_y)dragged=1;
 int tap=event->phase==PORT_POINTER_RELEASE && !dragged;
 if(event->phase==PORT_POINTER_RELEASE)tracking=0;
 if(x<0)return;
 if(in_menu){
  port_menu_choose_row(x,tap);
  return;
 }
 if(port_battle_targeting_active() && !fire_target_at(x,y))return;
 if(MAP_STATE->cursorX!=x || MAP_STATE->cursorY!=y){
  range_preview=RANGE_PREVIEW_NONE;
  port_unit_audio_effect(0x10000);
 }
 MAP_STATE->cursorX=x;
 MAP_STATE->cursorY=y;
 if(!tap)return;
 if(port_campaign_setup_active() || port_war_setup_active()){port_menu_open_battle();return;}
 if(repairing)repair_confirm(x,y);
 else if(dropping>=0)drop_confirm(x,y);
 else if(!port_menu_field_input(PAD_BUTTON_A))battle_confirm_tile();
}

static void battle_input(unsigned held,int passive) {
 port_input_update((u16)held);
 if(port_two_front_active() && !port_two_front_can_act())return;
 if(PortRetailAi_CaptureViewPending())return;
 if(motion){
  if(motion_tick && motion_tick%motion_frames_per_tile==0){unsigned segment=motion_tick/motion_frames_per_tile;if(segment<motion_count)port_unit_audio_map_step(MAP_STATE->actingUnit,motion_x[segment],motion_y[segment]);}
  if(!passive && (gKeypad->pressed&PAD_BUTTON_B) && queued_attack==-1 && !motion_blocked){port_menu_close();port_battle_preview_cancel();return;}
  ++motion_tick;
  if(queued_attack==-2){float x,y;
   if(port_battle_motion_position(motion_slot,&x,&y))port_camera_ai_follow_pixel((int)(x*16),(int)(y*16));
  }
  if(motion_tick>=(motion_count-1)*motion_frames_per_tile){
   int blocked=motion_blocked,attack=motion_blocked?0:queued_attack;
   if(queued_attack==-2){
    PortRecordedMoveDone done=recorded_move_done;void *context=recorded_move_context;
    unsigned x=motion_x[motion_count-1],y=motion_y[motion_count-1];
    recorded_move_done=0;recorded_move_context=0;motion_blocked=0;motion=0;port_unit_audio_stop();
    if(done)done(blocked,x,y,context);
    return;
   }
   motion_blocked=0;motion=0;port_unit_audio_stop();
   if(attack==-1){preview=1;if(reveal_destination_menu){int menu=reveal_destination_menu;reveal_destination_menu=0;if(menu==2)port_menu_open_attack();else port_menu_open_destination();}}else if(attack)port_battle_confirm_attack();else port_battle_confirm_wait();
  }
  return;
 }
 if(port_cutscene_active()){port_cutscene_input(gKeypad->pressed);return;}
 if(passive){range_preview=RANGE_PREVIEW_NONE;return;}
 if(port_menu_active()) { port_menu_input();return; }
 int old_x=MAP_STATE->cursorX,old_y=MAP_STATE->cursorY;
 if (port_battle_targeting_active()) cycle_fire_target(gKeypad->repeat);
 else MapCursor_MoveByKeysFree();
 if(old_x!=MAP_STATE->cursorX || old_y!=MAP_STATE->cursorY)
  range_preview=RANGE_PREVIEW_NONE;
 if(port_campaign_setup_active() || port_war_setup_active()){
  if(gKeypad->pressed&(PAD_BUTTON_A|PAD_BUTTON_START|PAD_BUTTON_SELECT))port_menu_open_battle();
  return;
 }
 if(port_menu_field_input(gKeypad->pressed))return;
 if(repairing){if(gKeypad->pressed&PAD_BUTTON_B){repairing=0;port_menu_open_destination();}else if(gKeypad->pressed&PAD_BUTTON_A)repair_confirm(MAP_STATE->cursorX,MAP_STATE->cursorY);return;}
 if(dropping>=0){if(gKeypad->pressed&PAD_BUTTON_B){dropping=-1;port_menu_open_destination();}else if(gKeypad->pressed&PAD_BUTTON_A)drop_confirm(MAP_STATE->cursorX,MAP_STATE->cursorY);return;}
 if(gKeypad->pressed&PAD_BUTTON_START) { range_preview=RANGE_PREVIEW_NONE;port_menu_open_battle(); return; }
 if(!selected && (gKeypad->pressed&PAD_BUTTON_B) && show_unit_range(RANGE_PREVIEW_ATTACK))return;
 if(gKeypad->pressed&PAD_BUTTON_B) { if(selected && fire_mode){port_battle_preview_cancel();}else port_battle_cancel();return; }
 if(gKeypad->pressed&PAD_BUTTON_A)battle_confirm_tile();
}

void port_battle_input(unsigned held){battle_input(held,0);}
void port_battle_input_ai(unsigned held){battle_input(held,1);}

#ifndef AWDS_RETAIL_AI_INTEGRATION
#include "cpu_turn.inc.c"
#endif

/* UnitShowTask_Spawn starts animation 1 for players 1/3, otherwise 0,
 * at the selected tile; selecting does not consume fuel or start move audio. */
int port_battle_selected_pose(unsigned slot,unsigned *direction,unsigned *clock){
 if(!selected || motion || slot!=MAP_STATE->actingUnitIndex)return 0;
 unsigned owner=(slot>>6)+1;*direction=owner==1 || owner==3?1:0;
 *clock=(unsigned)MainLoop_GetFrameCount()-selected_frame;return 1;
}
