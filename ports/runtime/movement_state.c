/* Native backing storage for original move search. CO table/skill setup
 * is owned by co_state.c; this reset only clears the search workspace. */
#include "task_runtime.h"
#include "game/range_map.h"
#include "game/co_data.h"
#include <string.h>
static MoveSearch search;
MoveSearch *data_027c0758=&search;
MoveSearchNode *data_027c0754,*data_027c075c;
s8 data_027c074c;
int data_027c0750;
void port_movement_prepare(void) { memset(&search,0,sizeof(search)); }

#ifdef AWDS_NATIVE
extern u16 Ov000_gPlayerTileOwnerBits[5];
#else
u16 Ov000_gPlayerTileOwnerBits[]={
#include "data/ov000/Ov000_gPlayerTileOwnerBits.inc.c"
};
#endif
