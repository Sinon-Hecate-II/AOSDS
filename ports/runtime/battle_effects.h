#ifndef PORT_BATTLE_EFFECTS_H
#define PORT_BATTLE_EFFECTS_H
#include "battle_cell.h"
#include "game/battle_scene.h"
#include "game/battle_layout.h"
typedef struct PortBattleEffectParams {BattlePoint offset;u16 delay;BattlePoint velocity,acceleration,unk_26,direction,unk_2e;} PortBattleEffectParams;
typedef struct PortBattleEffectSide {u8 unk_48;const BattleLayout *layout;PortBattleEffectParams *effects[9];} PortBattleEffectSide;
typedef struct PortBattleMotion {PortBattleActor *unk_00;s16 x,y,speedX,speedY,velocityX,velocityY;u16 delay;} PortBattleMotion;
typedef struct PortBattleIncoming {PortBattleActor *task;BattlePoint pos,step,direction,target;u8 cell,unk_14_3,unk_14_hi;} PortBattleIncoming;
typedef struct PortBattleEffects {
 struct {
  PortBattleEffectSide *unk_27c[2];
  struct {PortBattleCell *unk_00;} unk_310[2][5];
  const u32 *unk_48[2],*hitSpriteTables[2],*spriteTables[2],*spriteTables2[2],*unk_40[2];
  BattleHitList hitLists[2];
  PortBattleMotion motions[2][5];PortBattleIncoming cellSprites[2][5];
 } battle;
 u16 colours[16];
 PortBattleActor outgoing[2][5],incoming[2][5];
 PortBattleEffectSide sides[2];PortBattleEffectParams params[2];
 unsigned matchup[2][3];
 PortBattleActor *(*spawn_actor)(void *,unsigned,unsigned,u32,unsigned);
 unsigned created_role,created_side,created_slot,arrived[2],launches[2],arrivals[2];
 void *context;
 void (*init_actor)(void *,PortBattleActor *,u32,unsigned);
 PortBattleActor *(*impact)(void *,unsigned,unsigned,u32);
} PortBattleEffects;
extern PortBattleEffects port_battle_effects;
void port_battle_effects_reset(void);
void port_battle_effects_start(unsigned,unsigned);
int port_battle_effects_defer(unsigned,unsigned);
void port_battle_effects_tick(void);
int BattleCellTask_GetOffsetX(PortBattleCell *);
int BattleCellTask_GetOffsetY(PortBattleCell *);
PortBattleActor *PortBattleEffect_Create(const u32 *,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int);
PortBattleActor *PortBattleEffect_Default(const u32 *,int,int,int,int,int,int,int,int,int,int,int,int,int);
PortBattleActor *PortBattleEffect_IfSet(const u32 *,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int);
void PortBattleEffect_Destroy(void *);
void PortBattleEffect_Auto(const void *,int,int,int,int,int,int,int,int,int,int,int,int,int);
#ifdef PORT_BATTLE_EFFECT_SOURCE
typedef PortBattleEffects MenuState;
typedef PortBattleCell BattleCellTask;
typedef PortBattleActor BattleSpriteTask;
typedef PortBattleEffectSide BattleSideData;
#define gMenuState port_battle_effects
#define Task PortBattleActor
#define Task_Destroy PortBattleEffect_Destroy
#define BattleSpriteTask_Create PortBattleEffect_Create
#define BattleSpriteTask_CreateIfSet PortBattleEffect_IfSet
#define func_ov002_02356604 PortBattleEffect_Default
#define CELL_TASK_ENTRY(task) (*(task))
#define FX_HANDLE(value) (value)
#define CELL_TASK_TYPE PortBattleCell
#else
/* Non-source callers use explicit host state and never cast DS IDs to data. */
#endif
#endif
