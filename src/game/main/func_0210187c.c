#include "types.h"
#if defined(AWDS_NATIVE)
#include "game/native_flags.h"
#else
#include "game/battle_save.h"
#endif

extern u8 gGameFlagsLow[];

void func_0210187c(void) {
  int i;

  for (i = 0; i < GAME_FLAGS_LOW_SIZE; i++) {
    gGameFlagsLow[i] = 0;
  }
}
