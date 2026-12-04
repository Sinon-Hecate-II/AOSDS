/* Remaining work areas. The original ai_sea_units.c owns the turn/profile,
 * queues, site arrays and transport flags; do not define a second copy here. */
#include "retail_ai_host.h"
#include "game/ai_reach_tile.h"
#include "game/unit_target_entry.h"
jmp_buf data_0229ea0c;
u16 gAiEnemyHpByType[27];
u16 gAiOwnHpByType[27];
UnitAction data_0229d8c8;
/* Source data_02168314 and func_020bb02c point both list views at this same
 * 151-entry work area. Consumers use one view at a time. */
UnitTargetEntry data_022a6dd8[TARGET_LIST_ENTRIES];
UnitTargetEntry *data_022a6dcc=data_022a6dd8;
AiReachTile *data_022a6dd0=(AiReachTile*)data_022a6dd8;
int data_022a6dd4;

/* Original event-script skip latch; zero at native startup. */
/* gEventSkipState is shared with the native campaign event transport. */
