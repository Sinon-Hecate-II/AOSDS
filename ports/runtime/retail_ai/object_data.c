/* Immutable data used by the original object-threat and production scans.
 * Omit hardware task scripts that share the DS source data file. */
#include "types.h"
#include "game/tile_point.h"
#include "game/unit_stats.h"
#ifdef AWDS_NATIVE
extern TilePointU16 data_02167e94[1];
#else
TilePointU16 data_02167e94[]={
#include "data/main/data_02167e94.inc.c"
};
#endif
#ifdef AWDS_NATIVE
extern TilePointU16 data_02167f50[13];
#else
TilePointU16 data_02167f50[]={
#include "data/main/data_02167f50.inc.c"
};
#endif
#ifdef AWDS_NATIVE
extern TilePointU16 data_02167f84[13];
#else
TilePointU16 data_02167f84[]={
#include "data/main/data_02167f84.inc.c"
};
#endif
TilePointU16 *data_02167e98[]={data_02167e94,data_02167f50,data_02167f84};
#ifdef AWDS_NATIVE
extern int gBlackCannonShotOrigins[4];
#else
int gBlackCannonShotOrigins[]={
#include "data/main/gBlackCannonShotOrigins.inc.c"
};
#endif
#ifdef AWDS_NATIVE
extern int gMinicannonShotOrigins[8];
#else
int gMinicannonShotOrigins[]={
#include "data/main/gMinicannonShotOrigins.inc.c"
};
#endif
#ifdef AWDS_NATIVE
extern s8 data_ov000_022f4578[32];
#else
s8 data_ov000_022f4578[]={
#include "data/ov000/data_ov000_022f4578.inc.c"
};
#endif
#ifdef AWDS_NATIVE
extern s8 data_ov000_022b3850[27];
#else
const s8 data_ov000_022b3850[UNIT_TYPE_COUNT]={
#include "data/ov000/data_ov000_022b3850.inc.c"
};
#endif

#ifdef AWDS_NATIVE
extern s16 data_021663dc[12];
#else
s16 data_021663dc[]={
#include "data/main/data_021663dc.inc.c"
};
#endif
#ifdef AWDS_NATIVE
extern s16 data_021684d8[8];
#else
s16 data_021684d8[]={
#include "data/main/data_021684d8.inc.c"
};
#endif
#ifdef AWDS_NATIVE
extern s16 data_021684e8[8];
#else
s16 data_021684e8[]={
#include "data/main/data_021684e8.inc.c"
};
#endif

#ifdef AWDS_NATIVE
extern u16 gOwnerCellCodes[36];
#else
u16 gOwnerCellCodes[]={
#include "data/main/gOwnerCellCodes.inc.c"
};
#endif
#ifdef AWDS_NATIVE
extern int gMapObjectConeLengths[7];
#else
int gMapObjectConeLengths[]={
#include "data/main/gMapObjectConeLengths.inc.c"
};
#endif

/* Original supply eligibility table (not the native daily-service copy). */
#ifdef AWDS_NATIVE
extern u8 data_ov000_022f5cac[28];
#else
u8 data_ov000_022f5cac[]={
#include "data/ov000/data_ov000_022f5cac.inc.c"
};
#endif
