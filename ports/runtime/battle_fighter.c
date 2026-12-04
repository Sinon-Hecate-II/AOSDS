/* Runs original combined-formation cue callbacks against host-owned actors. */
#include "battle_fighter.h"
#include "game/unit_stats.h"
#include <string.h>
PortBattleFighterTask port_battle_fighters[2];
void BattleCellSpriteTask_Init(PortBattleFighterTask *);
void BattleFighterTask_Setup(PortBattleFighterTask *);
void BattleFighterTask_RespawnSprite(PortBattleFighterTask *);
void BattleFighterTask_SpawnStep(PortBattleFighterTask *);
void BattleFighterTask_SpawnStepOrFinish(PortBattleFighterTask *);
void Battle_UpdateCueSpawner(PortBattleFighterTask *);
void port_battle_fighter_reset(void){memset(port_battle_fighters,0,sizeof(port_battle_fighters));}
int Battle_GetMatchupNibble0(int s){return port_battle_effects.matchup[s][0];}
int Battle_GetMatchupNibble1(int s){return port_battle_effects.matchup[s][1];}
int Battle_GetMatchupValue(int s){return port_battle_effects.matchup[s][2];}
int port_battle_fighter_managed(unsigned s){unsigned type=BATTLE_SIDE_UNIT_TYPE(s);if(!port_battle_effects.sides[s].unk_48)return 0;if(Ov002_gBattleScene->sides[s].usesSecondary)return type==UNIT_MEGATANK || type==UNIT_CRUISER;return type==UNIT_BATTLESHIP || type==UNIT_CARRIER || type==UNIT_MEGATANK || type==UNIT_PIPERUNNER || type==30 || type==UNIT_CRUISER;}
void port_battle_fighter_start(unsigned s){PortBattleFighterTask *t=&port_battle_fighters[s];if(t->started)return;t->side=s;t->scale=port_battle_effects.battle.unk_310[s][0].unk_00->scale;t->mode=Ov002_gBattleScene->sides[s].usesSecondary?2:BATTLE_SIDE_UNIT_TYPE(s)==UNIT_CRUISER?1:0;t->started=t->active=t->pending=1;}
void PortBattleFighter_Resume(void *task){((PortBattleFighterTask*)task)->active=0;}
void PortBattleFighter_Effect(int s,int slot){if(slot>=0 && slot<5)port_battle_effects_start(s,slot);}
void port_battle_fighter_tick(void){
 PortBattleEffects *e=&port_battle_effects;
 for(unsigned s=0;s<2;++s){PortBattleFighterTask *t=&port_battle_fighters[s];if(!t->active)continue;
  e->created_role=3;e->created_side=s;e->created_slot=t->step<5?(unsigned)t->step:4;
  if(t->pending){t->pending=0;if(t->mode==0)BattleCellSpriteTask_Init(t);else if(t->mode==1)BattleFighterTask_Setup(t);else BattleFighterTask_RespawnSprite(t);}
  if(!t->sprite){t->active=0;continue;}
  if(t->mode==0)BattleFighterTask_SpawnStepOrFinish(t);else if(t->mode==1)BattleFighterTask_SpawnStep(t);else Battle_UpdateCueSpawner(t);
 }
}

void Battle_PutFighterSprite(int,int);
void port_battle_fighter_pose(unsigned side,unsigned pose){PortBattleEffects *e=&port_battle_effects;if(!e->battle.unk_40[side])return;e->created_role=4;e->created_side=side;e->created_slot=pose;Battle_PutFighterSprite(side,pose);}
