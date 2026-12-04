#include "task_runtime.h"
#include "retail_ai/capture_view.h"
#include "turn_state.h"
#include "two_front.h"
#include "day_banner.h"
#ifdef AWDS_RETAIL_AI_INTEGRATION
#include "retail_ai/service.h"
#endif
#include "campaign_battle.h"
#include "match_state.h"
#include "cutscene.h"
#include "co_state.h"
#include "power_state.h"
#include "weather_state.h"
#include "battle_actions.h"
#include "cpu_policy.h"
#include "game/player.h"
#include "game/unit_stats.h"
#include <stdlib.h>
u8 gSlotControllers[ARMY_SLOT_COUNT];
#ifdef AWDS_NATIVE
extern u16 data_02139348[8];
#else
u16 data_02139348[]={
#include "data/main/data_02139348.inc.c"
};
#endif
#ifdef AWDS_NATIVE
extern s8 Ov000_gIncomeTerrain[32];
#else
s8 Ov000_gIncomeTerrain[]={
#include "data/ov000/Ov000_gIncomeTerrain.inc.c"
};
#endif
unsigned port_player_ui_dirty;
void Turn_AdvanceToNextPlayer(void);
void Map_CountPlayerProperties(void);
void CurrentPlayer_SyncState(void);
void CurrentPlayer_StartTurn(void);
void Player_RefreshUnits(void);
void Map_RebuildUnitTiles(void);
BOOL Player_IsInGame(u8);
/* Native renderer refreshes map colours each frame. The original power-panel
 * graphics are deferred until HUD/menu integration; this request stays visible. */
void Palette_LoadPlayerArmyBgRow(int);
void CurrentPlayer_LoadPalettes(void) { Palette_LoadPlayerArmyBgRow(MAP_STATE->currentPlayer); port_player_ui_dirty=1; }

/* DailySupply_Step's service rules without its popup/script lifecycle. */
#ifdef AWDS_NATIVE
extern u8 port_direct_data_ov000_022f5cac[28];
#define supplied_types port_direct_data_ov000_022f5cac
#else
static const u8 supplied_types[]={
#include "data/ov000/data_ov000_022f5cac.inc.c"
};
#endif
#ifdef AWDS_NATIVE
extern u8 port_direct_data_ov000_022f5ce4[28];
#define supplier_types port_direct_data_ov000_022f5ce4
#else
static const u8 supplier_types[]={
#include "data/ov000/data_ov000_022f5ce4.inc.c"
};
#endif
static int refill(MapUnit *u){int Unit_Rearm(MapUnit*,BOOL);int Unit_Refuel(MapUnit*,BOOL);int cost=Unit_Rearm(u,FALSE);return cost+Unit_Refuel(u,FALSE);}
static void supply_notice(MapUnit *u,int cost){
#ifdef AWDS_RETAIL_AI_INTEGRATION
 if(!(u->flags&MAP_UNIT_CARRIED))PortRetailAi_DailyQueue(u->x,u->y,cost,1); /* current-player units are visible after the turn vision rebuild */
#else
 (void)u;(void)cost;
#endif
}
int Unit_Repair(MapUnit *,s16,BOOL);
int Player_GetDailyRepairHp(int);
void port_turn_repair(void){
 unsigned i,base=MAP_STATE->currentUnitBase;
 for(i=base+1;i<base+51;++i){MapUnit *u=&MAP_STATE->units[i];unsigned tile;
  if(!u->type || (u->flags&MAP_UNIT_CARRIED))continue;
  tile=MAP_STATE->mapTiles->tiles[MAP_STATE->mapTiles->rowStart[u->y]+u->x];
  if(MAP_TILE_OWNER(tile)!=MAP_STATE->currentPlayer || !Ov000_gUnitStats[u->type].repairTerrain[MAP_TILE_TERRAIN(tile)])continue;
  int cost=refill(u),repair=Unit_Repair(u,Player_GetDailyRepairHp(MAP_STATE->currentPlayer),TRUE);supply_notice(u,repair?repair:cost);
 }
}
void port_turn_supply(void){
 unsigned i,j,base=MAP_STATE->currentUnitBase;
 for(i=base+1;i<base+51;++i){
  MapUnit *u=&MAP_STATE->units[i];if(!u->type || (u->flags&MAP_UNIT_CARRIED))continue;
  if(u->type==UNIT_CRUISER || u->type==UNIT_CARRIER){int cost=0;for(j=0;j<2;++j)if(u->cargo[j])cost+=refill(&MAP_STATE->units[u->cargo[j]]);supply_notice(u,cost);}
  if(!supplied_types[u->type])continue;
  for(j=base+1;j<base+51;++j){MapUnit *other=&MAP_STATE->units[j];
   if(other->type && !(other->flags&MAP_UNIT_CARRIED) && supplier_types[other->type] && abs((int)u->x-other->x)+abs((int)u->y-other->y)==1){int cost=refill(u);supply_notice(u,cost);break;}
  }
 }
}
#ifdef AWDS_NATIVE
extern u8 Ov000_gFuelFreeTerrain[28];
#else
u8 Ov000_gFuelFreeTerrain[]={
#include "data/ov000/Ov000_gFuelFreeTerrain.inc.c"
};
#endif
void port_turn_burn_fuel(void){
 BOOL Unit_BurnDailyFuel(MapUnit *);void PortNative_UnitDestroyed(MapUnit *);
 unsigned i,base=MAP_STATE->currentUnitBase,removed=0;
 /* Game_State8_PickNextState skips the fuel task for all of day one. */
 if(MAP_STATE->day<2)return;
 for(i=base+1;i<base+51;++i){MapUnit *unit=&MAP_STATE->units[i];
  if(unit->type && Unit_BurnDailyFuel(unit)){PortNative_UnitDestroyed(unit);removed=1;}
 }
 if(removed)Map_RebuildUnitTiles();
}
void port_turn_resume_front(void) {
 if(MAP_STATE->coEffectsOn)port_co_refresh();
 Map_CountPlayerProperties();CurrentPlayer_SyncState();CurrentPlayer_StartTurn();
 port_power_refresh_units();port_turn_burn_fuel();port_match_check();
 if(port_match_finished())return;
 port_turn_repair();port_turn_supply();Map_RebuildUnitTiles();port_day_banner_start();
 port_campaign_turn();
}
void port_turn_start_battle(void) {
 unsigned p;
 for(p=1;p<ARMY_SLOT_COUNT;++p) {
  if(p>MAP_STATE->unk_1c4->playerCount) MAP_STATE->players[p].controller=PLAYER_CONTROLLER_NONE;
 }
 MAP_STATE->day=1;
 if(MAP_STATE->coEffectsOn)port_co_refresh();
 Map_CountPlayerProperties();
 CurrentPlayer_SyncState();
 CurrentPlayer_StartTurn();
 port_power_refresh_units();
 port_turn_burn_fuel();
 port_match_check();if(port_match_finished())return;
 if(MAP_STATE->gameMode!=GAME_MODE_CAMPAIGN || MAP_STATE->day!=1 || MAP_STATE->currentPlayer!=1){port_turn_repair();port_turn_supply();}
 Map_RebuildUnitTiles();port_day_banner_start();
}
static int turn_end_commit(int weather_prepared) {
 unsigned p,active=0;

#ifdef AWDS_RETAIL_AI_INTEGRATION
 if(PortRetailAi_DailyPending())return 0;
#endif
 if(port_day_banner_active() || PortRetailAi_CaptureViewPending() || port_cutscene_active() || port_power_present_active() || port_match_finished() || MAP_STATE->players[MAP_STATE->currentPlayer].tagPowerHalf==TAG_POWER_FRONT)return 0;
 if((MAP_STATE->secondMapId || MAP_STATE->twoMaps) && !port_two_front_active()) { port_task_fault("two-front turns require lifecycle initialization");return 0; }
 if(port_two_front_active() && (!port_two_front_can_act() || port_campaign_busy()))return 0;
 for(p=1;p<ARMY_SLOT_COUNT;++p) if(Player_IsInGame((u8)p)) ++active;
 if(!active) return 0;
 if(port_match_end_day())return 1;
 if(!weather_prepared)port_cpu_reset_profile();
 MAP_STATE->players[MAP_STATE->currentPlayer].savedCursorX=(u8)MAP_STATE->cursorX;
 MAP_STATE->players[MAP_STATE->currentPlayer].savedCursorY=(u8)MAP_STATE->cursorY;
 port_battle_cancel();
 /* Paralysis lasts through one full action phase, then clears. */
 if(!weather_prepared)for(p=MAP_STATE->currentUnitBase+1;p<(unsigned)MAP_STATE->currentUnitBase+51;++p)MAP_STATE->units[p].flags&=~MAP_UNIT_PARALYSED;
 if(!weather_prepared)port_weather_prepare_next();
 Turn_AdvanceToNextPlayer();
 port_two_front_after_advance();
 CurrentPlayer_SyncState();
 port_weather_apply_next();
 port_power_start_turn();
 if(MAP_STATE->coEffectsOn)port_co_refresh();
 Map_CountPlayerProperties();
 CurrentPlayer_StartTurn();
 port_power_refresh_units();
 port_turn_burn_fuel();
 port_match_check();if(port_match_finished())return 1;
 port_turn_repair();
 port_turn_supply();
 Map_RebuildUnitTiles();
 port_day_banner_start();port_campaign_turn();
 return 1;
}

int port_turn_end(void){if(port_campaign_menu(0x29,NULL))return 0;return turn_end_commit(0);}
/* The staged retail service validates first, then calls the unchanged
 * func_020ddb38 (weather, RNG snapshot, cursor, refresh). Advance that prepared
 * turn without touching the legacy planner or refreshing carried units. */
int port_turn_can_end_ai(void){
 unsigned player,active=0;

#ifdef AWDS_RETAIL_AI_INTEGRATION
 if(PortRetailAi_DailyPending())return 0;
#endif
 if(port_day_banner_active() || PortRetailAi_CaptureViewPending() || port_cutscene_active() || port_power_present_active() || port_match_finished() ||
    MAP_STATE->players[MAP_STATE->currentPlayer].tagPowerHalf==TAG_POWER_FRONT)return 0;
 if (MAP_STATE->secondMapId || MAP_STATE->twoMaps) {
  if ((MAP_STATE->gameMode != GAME_MODE_VERSUS && MAP_STATE->gameMode != GAME_MODE_WAR_ROOM && !port_campaign_linked()) ||
      !port_two_front_can_act() || port_campaign_busy()) {
   return 0;
  }
 }
 for(player=1;player<ARMY_SLOT_COUNT;++player)if(Player_IsInGame((u8)player))++active;
 return active!=0;
}
int port_turn_end_ai(void){
 if(!port_turn_can_end_ai())return 0;
 return turn_end_commit(1);
}
