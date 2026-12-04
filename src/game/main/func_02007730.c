#include "types.h"
#include "game/Unk_0216e2b0.h"

#if defined(AWDS_NATIVE)
int func_02007730(void) { return ((u32)data_0216e2b0.unk_00 << 24) >> 28; }
#else
int func_02007730(void) { return (u32)(data_0216e2b0.unk_00 << 24) >> 28; }
#endif
