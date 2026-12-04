#ifdef AWDS_NATIVE
#define PORT_BATTLE_EFFECT_SOURCE
#define PORT_BATTLE_FIGHTER_SOURCE
#include "battle_fighter.h"
#include <stdint.h>
#else
#include "types.h"
#include "game/battle_fighter_task.h"

#endif
#define CUE_SPAWN 5
#define CUE_STEP \
  BATTLE_CELL_COUNT /* the last entry of BattleFighterLayout.steps */

#ifndef AWDS_NATIVE
int Battle_GetMatchupValue(int side);
#endif
#ifndef AWDS_NATIVE
void func_ov002_0235643c(const u32* table, int a1, int a2, int a3, int a4,
                         int a5, int a6, int a7, int a8, int a9, int a10,
                         int a11, int a12, int a13);
#endif
#ifndef AWDS_NATIVE
void Battle_StartCellEffectAtPoint(int side, int a1);
#endif
#ifndef AWDS_NATIVE
void Task_ResumeScript(void* task);
#endif

/* Needed to match: the original adds the offset into gMenuState at run time. */
#ifdef AWDS_NATIVE
#define MENU_WORD(offset,side) ((uintptr_t)port_battle_effects.battle.unk_48[side])
#define SPRITE_TABLE(side) (port_battle_effects.battle.unk_40[side])
#define CUE_COLOUR(side) (port_battle_effects.colours[side+6])
#else
#define MENU_WORD(offset, side) \
  (*(u32*)((u8*)&gMenuState + (side) * 4 + (offset)))
#define SPRITE_TABLE(side) ((const u32*)MENU_WORD(0x40, side))

#define CUE_COLOUR(side) (*(u16*)((u32)&gMenuState+(side)*2+12))
#endif

/* A task that waits for its sprite task to reach cue 5, then starts another
 * sprite task at the fighter's place. A guess from the fields it reads. */
void Battle_UpdateCueSpawner(BattleFighterTask* task) {
  int side;
  int scale;
  const BattleFighterLayout* layout;
  BattleCellTask* fighter;

  if (task->sprite->unk_5b == CUE_SPAWN) {
    task->sprite->unk_5b = 0;
    side = task->side;
    if (SPRITE_TABLE(side) != 0) {
      fighter = task->fighter;
      scale = task->scale;
      layout = &task->layout->fighter;
      func_ov002_0235643c(
          SPRITE_TABLE(task->side), Battle_GetMatchupValue(side), fighter->posX,
          fighter->posY, fighter->posZ, layout->steps[CUE_STEP].x * scale >> 8,
          layout->steps[CUE_STEP].y * scale >> 8, -1, scale, scale,
          CUE_COLOUR(side), 8, 0, side);
    }
    if (MENU_WORD(0x48, task->side) != 0) {
      Battle_StartCellEffectAtPoint(task->side, task->step);
    }
    task->step++;
  }
  if (task->sprite->unk_5c != 0) {
    Task_ResumeScript(task);
  }
}
