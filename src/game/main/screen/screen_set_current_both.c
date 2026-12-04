#if defined(AWDS_NATIVE)
#include "types.h"
void Screen_SetCurrentGfx(void *state);
void Screen_SetCurrent(void *state);
void Screen_SetCurrentBoth(void *state) {
  Screen_SetCurrentGfx(state);
  Screen_SetCurrent(state);
}
#else
#include "types.h"

void Screen_SetCurrentGfx(void);
int Screen_SetCurrent(int);

int Screen_SetCurrentBoth(int a0) {
  Screen_SetCurrentGfx();
  return Screen_SetCurrent(a0);
}

#endif
