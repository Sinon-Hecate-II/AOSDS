#include "types.h"
#include "game/Unk_0216e2b0.h"

#if defined(AWDS_NATIVE)
int func_02007748(void) { return ((u32)data_0216e2b0.unk_00 << 28) >> 28; }
#else
int func_02007748(void) { return (u32)(data_0216e2b0.unk_00 << 28) >> 28; }
#endif
