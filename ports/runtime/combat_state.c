#include "task_runtime.h"
#include "combat_state.h"
#include "match_state.h"
#include "power_state.h"
#include "unit_audio.h"
#include "cutscene.h"
#include "battle_actions.h"
#ifdef AWDS_RETAIL_AI_INTEGRATION
#include "retail_ai/tile_effects.h"
#endif
#include "game/unit_stats.h"
#include "game/combatant.h"
#include <stdlib.h>
#include <string.h>
void OS_Terminate(void){port_task_fault("original AI combat requested an empty defender slot");}
void Map_RebuildUnitTiles(void);
static int visibility_held;
static u8 prior_units[0x508];
static s8 prior_sight[0x508],prior_observer[0x508];
void port_combat_finish_visibility(void){
 if(!visibility_held)return;
 visibility_held=0;Map_RebuildUnitTiles();
}

void Combat_SimulateBattle(s16,s16,s16 *);
void Combat_ApplyResult(void);
void Map_RebuildUnitTiles(void);
void Unit_Remove(int,int);
int GetUnitMaxRange(int,int);
int UnitType_GetChartDamage(int,int,int);
int DamageChart_GetColumn(int,BOOL);
void PortNative_UnitDestroyed(MapUnit *unit) {
#ifdef AWDS_RETAIL_AI_INTEGRATION
 PortTile_UnitDestroyedEffect(unit);
#endif
 Unit_Remove((int)(unit-MAP_STATE->units),1);
}
void ActingUnit_CommitMove(void);
void Unit_SubtractMoveFuel(MapUnit *,int);
BOOL ActingUnit_CanMoveTo(int,int);
int port_combat_can_attack_from(unsigned attacker,unsigned defender,unsigned x,unsigned y) {
 MapUnit *a,*b; int distance;
 if(port_cutscene_active() || port_match_finished())return 0;
 if(attacker==0 || defender==0 || attacker>=MAP_UNIT_COUNT || defender>=MAP_UNIT_COUNT) return 0;
 a=&MAP_STATE->units[attacker]; b=&MAP_STATE->units[defender];
 if((a->flags|b->flags)&MAP_UNIT_CARRIED)return 0;
 if(!a->type || !b->type || !a->hp || !b->hp || (a->flags&MAP_UNIT_WAITED)) return 0;
 if((attacker>>6)+1!=MAP_STATE->currentPlayer || MAP_STATE->players[(attacker>>6)+1].team==MAP_STATE->players[(defender>>6)+1].team) return 0;
 if((MAP_STATE->unk_1c4->fog || MAP_STATE->unk_1c4->weather==WEATHER_RAIN) && MAP_STATE->mapTiles->unitAt[MAP_STATE->mapTiles->rowStart[b->y]+b->x]!=defender)return 0;
 if(x>=MAP_STATE->unk_1c4->mapWidth || y>=MAP_STATE->unk_1c4->mapHeight) return 0;
 if(x!=a->x || y!=a->y) {
  if(MAP_STATE->actingUnit!=a || Ov000_gUnitStats[a->type].minRange>=2 || MAP_STATE->mapTiles->unitAt[MAP_STATE->mapTiles->rowStart[y]+x] || !ActingUnit_CanMoveTo((int)x,(int)y)) return 0;
 }
 distance=abs((int)x-b->x)+abs((int)y-b->y);
 if(!distance) return 0;
 {
  UnitStats *stats=&Ov000_gUnitStats[a->type];
  int column=DamageChart_GetColumn(b->type,b->flags&MAP_UNIT_DIVED);
  int secondary=distance==1 && UnitType_GetChartDamage(a->type,column,1)>0;
  int primary=a->ammo && stats->minRange<=distance && distance<=GetUnitMaxRange((attacker>>6)+1,a->type) && UnitType_GetChartDamage(a->type,column,0)>0;
  if(!primary && !secondary) return 0;
 }
 return 1;
}
/* Original forecast field, calculated locally with luck disabled. */
int port_combat_forecast_from(unsigned attacker,unsigned defender,unsigned x,unsigned y,PortCombatForecast *out){
 Combatant ca={0},cb={0};MapUnit *unit;u8 old_x,old_y,old_luck;int distance;
 void Combatant_Init(Combatant *,s16);
 void Combatant_PickWeapon(Combatant *,Combatant *,s16,int);
 void Combatant_CalcDamage(Combatant *,int,int);
 void Combat_StrikeAndCounter(Combatant *,Combatant *);
 void Combat_ClampHp(Combatant *,Combatant *);BOOL CounterFirst(int);
 if(!out || !port_combat_can_attack_from(attacker,defender,x,y))return 0;
 unit=&MAP_STATE->units[attacker];old_x=unit->x;old_y=unit->y;old_luck=MAP_STATE->luckOnRequestOnly;
 unit->x=(u8)x;unit->y=(u8)y;MAP_STATE->luckOnRequestOnly=1;
 Combatant_Init(&ca,(s16)attacker);Combatant_Init(&cb,(s16)defender);
 distance=abs((int)x-cb.unit->x)+abs((int)y-cb.unit->y);
 Combatant_PickWeapon(&ca,&cb,(s16)distance,1);Combatant_PickWeapon(&cb,&ca,(s16)distance,0);
 Combatant_CalcDamage(&ca,0,0);Combatant_CalcDamage(&cb,1,0);
 if(CounterFirst((defender>>6)+1))Combat_StrikeAndCounter(&cb,&ca);else Combat_StrikeAndCounter(&ca,&cb);
 Combat_ClampHp(&ca,&cb);
 unit->x=old_x;unit->y=old_y;MAP_STATE->luckOnRequestOnly=old_luck;
 if(PortTask_IsHalted())return 0;
 *out=(PortCombatForecast){attacker,defender,x,y,ca.damageNoLuck,cb.hp};return 1;
}
int port_combat_attack_from(unsigned attacker,unsigned defender,unsigned x,unsigned y) {
 MapUnit *a,*b; s16 position[2];int cost=0;
 if(!port_combat_can_attack_from(attacker,defender,x,y))return 0;
 a=&MAP_STATE->units[attacker];b=&MAP_STATE->units[defender];
 if(x!=a->x || y!=a->y)cost=MAP_STATE->rangeMap[y][x];
 /* Retain the committed field view until the battle presentation finishes. */
 if(MAP_STATE->unk_1c4->fog || MAP_STATE->unk_1c4->weather==WEATHER_RAIN){
  memcpy(prior_units,MAP_STATE->mapTiles->unitAt,sizeof(prior_units));
  memcpy(prior_sight,MAP_STATE->mapTiles->inSight,sizeof(prior_sight));
  memcpy(prior_observer,MAP_STATE->mapTiles->unk_2338,sizeof(prior_observer));
 }
 position[0]=(s16)x;position[1]=(s16)y;
 Combat_SimulateBattle((s16)attacker,(s16)defender,position);
 if(MAP_STATE->combatants[0].weapon==COMBAT_WEAPON_NONE) return 0;
 if(x!=a->x || y!=a->y) {
  {unsigned occupied=MAP_STATE->mapTiles->unk_508[MAP_STATE->mapTiles->rowStart[y]+x];if(occupied && occupied!=attacker)return 0;}
  MAP_STATE->actingUnitStartX=a->x;MAP_STATE->actingUnitStartY=a->y;
  MAP_STATE->actingUnitDestX=(u8)x;MAP_STATE->actingUnitDestY=(u8)y;
  if((MAP_STATE->unk_1c4->fog || MAP_STATE->unk_1c4->weather==WEATHER_RAIN) && !port_battle_path_clear(x,y))return 0;
  ActingUnit_CommitMove();Unit_SubtractMoveFuel(a,cost);
 }
 if(port_cutscene_begin(a,b,&MAP_STATE->combatants[0],&MAP_STATE->combatants[1])<0)return 0;
 if(!port_cutscene_active()){port_unit_audio_effect(port_unit_audio_sound(a->type,MAP_STATE->combatants[0].weapon==COMBAT_WEAPON_SECONDARY?2:1));
#ifndef AWDS_RETAIL_AI_INTEGRATION
  if(!MAP_STATE->combatants[1].hp)port_unit_audio_effect(port_unit_audio_sound(b->type,5));
#endif
 }
 port_power_charge_battle(a,b,&MAP_STATE->combatants[0],&MAP_STATE->combatants[1]);
 Combat_ApplyResult();
 if(a->type) a->flags|=MAP_UNIT_WAITED;
 Map_RebuildUnitTiles();
 port_match_check();
 if(port_cutscene_active() && (MAP_STATE->unk_1c4->fog || MAP_STATE->unk_1c4->weather==WEATHER_RAIN)){
  visibility_held=1;
  memcpy(MAP_STATE->mapTiles->unitAt,prior_units,sizeof(prior_units));
  memcpy(MAP_STATE->mapTiles->inSight,prior_sight,sizeof(prior_sight));
  memcpy(MAP_STATE->mapTiles->unk_2338,prior_observer,sizeof(prior_observer));
 }
 return 1;
}

int port_combat_attack(unsigned attacker,unsigned defender) {
 if(attacker>=MAP_UNIT_COUNT) return 0;
 return port_combat_attack_from(attacker,defender,MAP_STATE->units[attacker].x,MAP_STATE->units[attacker].y);
}

/* The retail AI already validated and recorded this action and route. Do not
 * perform the player-facing reach/path search again or charge movement twice. */
int port_combat_attack_recorded(unsigned attacker,unsigned defender,unsigned x,unsigned y){
 MapUnit *a,*b;s16 pos[2];int fog;
 void ActingUnit_ResetCaptureIfMoved(void);
 if(port_cutscene_active() || port_match_finished() || !attacker || !defender ||
    attacker>=MAP_UNIT_COUNT || defender>=MAP_UNIT_COUNT ||
    x>=MAP_STATE->unk_1c4->mapWidth || y>=MAP_STATE->unk_1c4->mapHeight)return 0;
 a=&MAP_STATE->units[attacker];b=&MAP_STATE->units[defender];
 if(!a->type || !b->type || !a->hp || !b->hp || (attacker>>6)+1!=MAP_STATE->currentPlayer ||
    MAP_STATE->players[(attacker>>6)+1].team==MAP_STATE->players[(defender>>6)+1].team)return 0;
 fog=MAP_STATE->unk_1c4->fog || MAP_STATE->unk_1c4->weather==WEATHER_RAIN;
 if(fog){
  memcpy(prior_units,MAP_STATE->mapTiles->unitAt,sizeof(prior_units));
  memcpy(prior_sight,MAP_STATE->mapTiles->inSight,sizeof(prior_sight));
  memcpy(prior_observer,MAP_STATE->mapTiles->unk_2338,sizeof(prior_observer));
 }
 pos[0]=(s16)x;pos[1]=(s16)y;
 Combat_SimulateBattle((s16)attacker,(s16)defender,pos);
 if(MAP_STATE->combatants[0].weapon==COMBAT_WEAPON_NONE)return 0;
 MAP_STATE->actingUnit=a;MAP_STATE->actingUnitIndex=attacker;
 MAP_STATE->actingUnitDestX=(u8)x;MAP_STATE->actingUnitDestY=(u8)y;
 ActingUnit_ResetCaptureIfMoved();a->x=(u8)x;a->y=(u8)y;
 if(port_cutscene_begin(a,b,&MAP_STATE->combatants[0],&MAP_STATE->combatants[1])<0)return 0;
 if(!port_cutscene_active()){
  port_unit_audio_effect(port_unit_audio_sound(a->type,MAP_STATE->combatants[0].weapon==COMBAT_WEAPON_SECONDARY?2:1));
  
#ifndef AWDS_RETAIL_AI_INTEGRATION
  if(!MAP_STATE->combatants[1].hp)port_unit_audio_effect(port_unit_audio_sound(b->type,5));
#endif
 
 }
 port_power_charge_battle(a,b,&MAP_STATE->combatants[0],&MAP_STATE->combatants[1]);
 Combat_ApplyResult();if(a->type)a->flags|=MAP_UNIT_WAITED;
 Map_RebuildUnitTiles();port_match_check();
 if(port_cutscene_active() && fog){
  visibility_held=1;
  memcpy(MAP_STATE->mapTiles->unitAt,prior_units,sizeof(prior_units));
  memcpy(MAP_STATE->mapTiles->inSight,prior_sight,sizeof(prior_sight));
  memcpy(MAP_STATE->mapTiles->unk_2338,prior_observer,sizeof(prior_observer));
 }
 return 1;
}
