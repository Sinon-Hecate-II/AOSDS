#include "types.h"
#include "game/map_unit.h"

#ifdef AWDS_NATIVE
extern u16 Ov000_gPlayerFirstUnitSlot[5];
#else
u16 Ov000_gPlayerFirstUnitSlot[] = {
#include "data/ov000/Ov000_gPlayerFirstUnitSlot.inc.c"
};
#endif
#ifdef AWDS_NATIVE
extern u32 data_ov000_022f5c38[3];
#else
u32 data_ov000_022f5c38[] = {
#include "data/ov000/data_ov000_022f5c38.inc.c"
};
#endif
#ifdef AWDS_NATIVE
extern u8 data_ov000_022f5c44[12];
#else
u8 data_ov000_022f5c44[] = {
#include "data/ov000/data_ov000_022f5c44.inc.c"
};
#endif
