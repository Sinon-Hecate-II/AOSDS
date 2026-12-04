#include "retail_ai_host.h"
#include "game/Unk_02080440.h"
#include "game/range_map.h"
void func_020c4448(void);
/* Run only after the map terrain, properties and units have loaded. Retail's
 * indexed site list has a sentinel and feeds capture claims and build groups. */
int PortRetailAi_PrepareMap(void){
 if(!MAP_STATE || !MAP_STATE->mapTiles || !MAP_STATE->unk_1c4)return 0;
 MAP_STATE->unk_6088=MAP_STATE->unk_6088Buf;
 func_020c4448();
 RangeMap_SetBuffer(MAP_STATE->mapTiles->rangeMapTiles);
 return 1;
}
