#include "types.h"

#ifdef AWDS_NATIVE
/* Loaded from the user ROM by port_native_survival_load. */
int gSurvivalModeBudgets[6];
#else

int gSurvivalModeBudgets[] = {
#include "data/main/gSurvivalModeBudgets.inc.c"
};
#endif
