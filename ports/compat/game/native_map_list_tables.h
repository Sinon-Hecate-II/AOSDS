#ifndef GAME_NATIVE_MAP_LIST_TABLES_H
#define GAME_NATIVE_MAP_LIST_TABLES_H
#include "types.h"
/* Same pointer-free menu table as game/menu_state.h. */
typedef struct MapListTables {
  u8 unk_000[4][13][4];
  u8 unk_0d0[4][13];
  u8 listOfTab[4];
  u8 subStrip;
} MapListTables;
_Static_assert(sizeof(MapListTables) == 265, "Map-list byte layout");
extern MapListTables data_0229c768;
#define TABLES data_0229c768
#endif
