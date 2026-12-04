#ifdef AWDS_NATIVE
#define PORT_BATTLE_EFFECT_SOURCE
#include "battle_effects.h"
#else
#include "types.h"
#include "game/menu_state.h"
#define FX_HANDLE(value) ((s32)(value))
#define CELL_TASK_TYPE BattleSpriteTask
#endif

/* Needed to match: the original adds the offset of motions to the
 * displacement of each load, not to the address of gMenuState. */
typedef struct MotionView {
  u8 pad_00[0x74];
  BattleMotion motion;
} MotionView;

#ifdef AWDS_NATIVE
#define MOTION (*motion)
#else
#define MOTION (view->motion)
#endif
/* TRUE when the motion's next position is left of x = -128 or outside y = -256 to 256. */
BOOL Battle_IsMotionOutOfBounds(int side, int slot) {
#ifdef AWDS_NATIVE
  PortBattleMotion *motion=&gMenuState.battle.motions[side][slot];
#else
  MotionView* view =
      (MotionView*)((u8*)&gMenuState + side * sizeof(BattleMotion[5]) +
                    slot * sizeof(BattleMotion));
#endif

  if (MOTION.x + MOTION.speedX < -128 ||
      MOTION.y + MOTION.speedY < -256 ||
      MOTION.y + MOTION.speedY > 256) {
    return TRUE;
  }
  return FALSE;
}
