#include "types.h"

#ifdef AWDS_NATIVE
/* Loaded from the user ROM by port_native_survival_load. */
u16 gSurvivalMapsMode0[12], gSurvivalMapsMode1[12], gSurvivalMapsMode2[12];
u16 gSurvivalMapsMode3[12], gSurvivalMapsMode4[12], gSurvivalMapsMode5[12];
#else

u16 gSurvivalMapsMode1[] = {
#include "data/ov000/gSurvivalMapsMode1.inc.c"
};
u16 gSurvivalMapsMode2[] = {
#include "data/ov000/gSurvivalMapsMode2.inc.c"
};
u16 gSurvivalMapsMode0[] = {
#include "data/ov000/gSurvivalMapsMode0.inc.c"
};
u16 gSurvivalMapsMode3[] = {
#include "data/ov000/gSurvivalMapsMode3.inc.c"
};
u16 gSurvivalMapsMode5[] = {
#include "data/ov000/gSurvivalMapsMode5.inc.c"
};
u16 gSurvivalMapsMode4[] = {
#include "data/ov000/gSurvivalMapsMode4.inc.c"
};
#endif
