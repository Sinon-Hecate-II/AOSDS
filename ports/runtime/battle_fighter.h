#ifndef PORT_BATTLE_FIGHTER_H
#define PORT_BATTLE_FIGHTER_H
#include "battle_effects.h"
typedef struct PortBattleFighterTask {PortBattleCell *fighter;BattleHitList *hitList;PortBattleActor *sprite;const BattleLayout *layout;s32 step;u16 scale;u8 side;unsigned mode,started,active,pending;} PortBattleFighterTask;
extern PortBattleFighterTask port_battle_fighters[2];
void port_battle_fighter_reset(void);
int port_battle_fighter_managed(unsigned);
void port_battle_fighter_start(unsigned);
void port_battle_fighter_tick(void);
void port_battle_fighter_pose(unsigned,unsigned);
void PortBattleFighter_Resume(void *);
void PortBattleFighter_Effect(int,int);
int Battle_GetMatchupNibble0(int);
int Battle_GetMatchupNibble1(int);
int Battle_GetMatchupValue(int);
#ifdef PORT_BATTLE_FIGHTER_SOURCE
typedef PortBattleFighterTask BattleFighterTask;
#define MENU (&port_battle_effects)
#define BATTLE_FIGHTER_ENTRY(task) (*(task))
#define BATTLE_ENTRY(side,cell) (port_battle_effects.battle.unk_310[side][cell])
#define BATTLE_SIDE_DATA(side) (port_battle_effects.battle.unk_27c[side])
#define BATTLE_OFFSET(field) offsetof(PortBattleEffects,battle.field)
#define Task_ResumeScript PortBattleFighter_Resume
#define Battle_StartCellEffectAtPoint PortBattleFighter_Effect
#define func_ov002_0235643c PortBattleEffect_Auto
#endif
#endif
