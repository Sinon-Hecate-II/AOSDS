/* Native action-queue adapter over original profiles, threat maps and scoring. */
#include "task_runtime.h"
#include "cpu_policy.h"
#include "game/ai_unit_action.h"
#include "game/map_header.h"
#include "game/unit_stats.h"
#include <string.h>
static AiProfile profile;
AiProfile *gAiProfile=&profile;
AiUnitProfile *gAiActiveUnitProfile;
static AiTurnState turn_state;
AiTurnState *gAiTurnState=&turn_state;
static unsigned key[6],valid,power_checks;
void AiTurn_FindUnitDomains(void);
unsigned port_cpu_template(unsigned,unsigned);unsigned port_cpu_mods(unsigned);
void AiProfile_Build(AiProfile *,int,int);
void Ai_ClearThreatMaps(void);void Ai_AddEnemyThreat(u8);
int AiAttack_Score(u32,s16 *);BOOL Ai_UnitUsesThreatMaps(int);
void port_cpu_reset_profile(void){valid=power_checks=0;memset(&turn_state,0,sizeof(turn_state));}
void port_cpu_prepare_profile(void){
 unsigned player=MAP_STATE->currentPlayer,map=MAP_STATE->unk_1c4->mapId;
 Player *p=&MAP_STATE->players[player];
 unsigned next[6]={map,MAP_STATE->day,player,p->aiBehaviour,p->front.id,p->back.id|(p->tagPowerHalf<<8)|(MAP_STATE->coEffectsOn<<16)};
 if(valid && !memcmp(key,next,sizeof(key)))return;
 unsigned set=map<MAP_COUNT?Ov000_gMapHeaders[map].unk_41:0,co=p->front.id&CO_ID_MASK;
 if(!set)set=1;else if(!MAP_STATE->coEffectsOn)co=0;
 AiProfile_Build(gAiProfile,port_cpu_mods(set),port_cpu_template(set,co));
 AiTurn_FindUnitDomains();memcpy(key,next,sizeof(key));valid=1;
}
void port_cpu_build_threats(void){
 s8 saved[0x508];unsigned saved_enemy=MAP_STATE->unk_1e;
 memcpy(saved,MAP_STATE->mapTiles->rangeMapTiles,sizeof(saved));
 Ai_ClearThreatMaps();
 for(unsigned p=1;p<=4;++p)if(p!=MAP_STATE->currentPlayer && !MAP_STATE->players[p].defeated && MAP_STATE->players[p].controller && MAP_STATE->players[p].team!=MAP_STATE->players[MAP_STATE->currentPlayer].team)Ai_AddEnemyThreat((u8)p);
 memcpy(MAP_STATE->mapTiles->rangeMapTiles,saved,sizeof(saved));MAP_STATE->unk_1e=saved_enemy;
 if(MAP_STATE->actingUnit && MAP_STATE->actingUnit->type)gAiActiveUnitProfile=&profile.units[MAP_STATE->actingUnit->type-1];
}
int port_cpu_tile_safe(unsigned x,unsigned y){
 unsigned type=MAP_STATE->actingUnit->type,at=MAP_STATE->mapTiles->rowStart[y]+x;
 if(!Ai_UnitUsesThreatMaps(type))return 1;
 AiUnitProfile *p=&profile.units[type-1];
 return MAP_STATE->mapTiles->threatMax[at]<p->threatMaxLimit && MAP_STATE->mapTiles->threatSum[at]<p->threatSumLimit;
}

/* Retail planners stop at the action boundary, as their original queue does.
 * Restore occupancy and range before committing through the native animator. */
void port_cpu_emit_action(int,int,int,int,int);
int port_cpu_run_plan(void (*)(void),int *);
void AiUnit_PlanAttack(void);void AiUnit_AttackAdjacent(void);
int Rng_Next(void);int Unit_GetUsableMovement(MapUnit *);
void AiUnit_PerformAction(s16 x,s16 y,u8 action,u8 target,u8 arg){port_cpu_emit_action(x,y,action,target,arg);}
int port_cpu_plan_attack(int out[5]){
 MapUnit *u=MAP_STATE->actingUnit;unsigned at=MAP_STATE->mapTiles->rowStart[u->y]+u->x;
 unsigned occupied=MAP_STATE->mapTiles->unitAt[at];
 s8 saved[0x508];memcpy(saved,MAP_STATE->mapTiles->rangeMapTiles,sizeof(saved));
 MAP_STATE->mapTiles->unitAt[at]=0;
 MAP_STATE->actingUnitStartX=u->x;MAP_STATE->actingUnitStartY=u->y;
 gAiTurnState->roll=(u32)Rng_Next()%100;gAiTurnState->unk_05=Unit_GetUsableMovement(u);gAiTurnState->stepFlags=0;
 int fog=MAP_STATE->unk_1c4->fog || MAP_STATE->unk_1c4->weather==WEATHER_RAIN;
 int found=port_cpu_run_plan(fog && u->aiOrder==7?AiUnit_AttackAdjacent:AiUnit_PlanAttack,out);
 MAP_STATE->mapTiles->unitAt[at]=occupied;
 memcpy(MAP_STATE->mapTiles->rangeMapTiles,saved,sizeof(saved));
 return found;
}

/* Checked translation of the retail profile's ARM callback descriptor. */
BOOL (*port_cpu_power_hook)(int);
BOOL (*port_cpu_lookup_power_hook(u32))(int);
void AiPlayer_TryUsePower(void);
void AiProfile_RerollThreatLimits(AiProfile *,int,int);
static int power_action;
void AiPlayer_PerformAction(int action){power_action=action;}
void AiProfile_RerandomiseForPlayer(int player){
 unsigned map=MAP_STATE->unk_1c4->mapId;
 unsigned set=map<MAP_COUNT?Ov000_gMapHeaders[map].unk_41:0;
 if(!set)set=1;
 AiProfile_RerollThreatLimits(&profile,port_cpu_mods(set),port_cpu_template(set,MAP_STATE->players[player].front.id&CO_ID_MASK));
}
int port_cpu_choose_power(unsigned end){
 unsigned bit=end?2:1;
 if(power_checks&bit)return 0;
 power_checks|=bit;
 gAiTurnState->phase=end?(MAP_STATE->unk_1c4->fog || MAP_STATE->unk_1c4->weather==WEATHER_RAIN?32:27):3;
 gAiTurnState->roll=(u32)Rng_Next()%100;
 port_cpu_power_hook=port_cpu_lookup_power_hook(profile.unk_00);
 power_action=0;AiPlayer_TryUsePower();
 return power_action==18?3:power_action==17?2:power_action==16?1:0;
}

void AiTurn_RunPowerStep(void);
int port_cpu_finish_power(void){power_action=0;AiTurn_RunPowerStep();return power_action==15;}
