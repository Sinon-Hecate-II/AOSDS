#include "types.h"
#include "game/map_unit.h"
#include "game/player.h"
#include "game/unit_stats.h"
#include "game/Unk_02080440.h"
#include "game/vision.h"

BOOL Unit_IsVisibleToCurrentPlayer(int);
BOOL UnitSlot_IsVisible(
    u16 unitSlot); /* guess: the unit is not hidden from the current player */

#define MAP_STATE (data_027c027c->unk_48[data_027c0284])
#define HOOKS (data_027c027c->unk_50[data_027c0284])

/* Rebuilds the per-tile unit slots after units changed: derives the
 * unk_1c4 size values (the 1e and 20 fields are signed here), runs the
 * screen's callback, then clears MapTiles.unitAt and unk_508 and fills them
 * from the unit list. unk_508 gets every unit; a unit marked SELECTED but
 * not LOCKED is skipped, and a tile holds one unit unless the unit already
 * on it is LOCKED. unitAt only gets units that are not SELECTED, and for a
 * human player only those on a visible tile and not hidden. */
void Map_RebuildUnitTiles(void) {
  int i;
  int x;
  int y;

  MAP_STATE->unk_1c4->unk_26 = (s16)MAP_STATE->unk_1c4->scrollX / 16;
  MAP_STATE->unk_1c4->unk_28 = (s16)MAP_STATE->unk_1c4->scrollY / 16;
  MAP_STATE->unk_1c4->unk_22 = *(s16*)&MAP_STATE->unk_1c4->scrollX;
  MAP_STATE->unk_1c4->unk_24 = *(s16*)&MAP_STATE->unk_1c4->scrollY;
  if (HOOKS->callback != NULL) {
    HOOKS->callback();
  }
#ifdef AWDS_NATIVE
  /* Native commits rebuild sight atomically; supply physical occupancy before
   * woods/reef and submerged-unit visibility tests inspect it. */
  if(MAP_STATE->unk_1c4->fog || MAP_STATE->unk_1c4->weather==WEATHER_RAIN){
    int observer=MAP_STATE->currentPlayer;
    if(MAP_STATE->players[observer].controller==PLAYER_CONTROLLER_AI)for(i=1;i<ARMY_SLOT_COUNT;++i)if(MAP_STATE->players[i].controller==PLAYER_CONTROLLER_HUMAN){observer=i;break;}
    for(i=0;i<ARMY_SLOT_COUNT;++i)MAP_STATE->players[i].visionGrids=i && MAP_STATE->players[i].controller?((MAP_STATE->players[i].team==MAP_STATE->players[MAP_STATE->currentPlayer].team?1:0)|(MAP_STATE->players[i].team==MAP_STATE->players[observer].team?2:0)):0;
    for(y=0;y<MAP_STATE->unk_1c4->mapHeight;++y)for(x=0;x<MAP_STATE->unk_1c4->mapWidth;++x){MAP_STATE->mapTiles->unitAt[MAP_TILE_INDEX(x,y)]=0;MAP_STATE->mapTiles->unk_508[MAP_TILE_INDEX(x,y)]=0;}
    for(i=1;i<MAP_UNIT_COUNT;++i)if(MAP_STATE->units[i].type && !(MAP_STATE->units[i].flags&MAP_UNIT_CARRIED)){
      int at=MAP_TILE_INDEX(MAP_STATE->units[i].x,MAP_STATE->units[i].y);MAP_STATE->mapTiles->unitAt[at]=i;MAP_STATE->mapTiles->unk_508[at]=i;
    }
  }
#endif
  Map_RebuildVision();

  for (y = 0; y < MAP_STATE->unk_1c4->mapHeight; y++) {
    for (x = 0; x < MAP_STATE->unk_1c4->mapWidth; x++) {
      MAP_STATE->mapTiles->unitAt[MAP_TILE_INDEX(x, y)] = 0;
      MAP_STATE->mapTiles->unk_508[MAP_TILE_INDEX(x, y)] = 0;
    }
  }

  for (i = 1; i < MAP_UNIT_COUNT; i++) {
#ifdef AWDS_NATIVE
    if (MAP_STATE->units[i].flags & MAP_UNIT_CARRIED) continue;
#endif
    if (MAP_STATE->units[i].type != UNIT_NONE &&
        (!(MAP_STATE->units[i].flags & MAP_UNIT_SELECTED) ||
         (MAP_STATE->units[i].flags & MAP_UNIT_LOCKED))) {
      if (MAP_STATE->mapTiles->unk_508[MAP_TILE_INDEX(
              MAP_STATE->units[i].x, MAP_STATE->units[i].y)] == 0 ||
          (MAP_STATE
               ->units[MAP_STATE->mapTiles->unk_508[MAP_TILE_INDEX(
                   MAP_STATE->units[i].x, MAP_STATE->units[i].y)]]
               .flags &
           MAP_UNIT_LOCKED)) {
        MAP_STATE->mapTiles->unk_508[MAP_TILE_INDEX(MAP_STATE->units[i].x,
                                                    MAP_STATE->units[i].y)] = i;
        if (!(MAP_STATE->units[i].flags & MAP_UNIT_SELECTED)) {
          if (MAP_STATE->players[MAP_STATE->currentPlayer].controller ==
                  PLAYER_CONTROLLER_AI ||
              MAP_STATE->mapTiles->inSight[MAP_TILE_INDEX(
                  MAP_STATE->units[i].x, MAP_STATE->units[i].y)] != 0) {
            MAP_STATE->mapTiles->unitAt[MAP_TILE_INDEX(
                MAP_STATE->units[i].x, MAP_STATE->units[i].y)] = i;
          }
        }
      }
    }
  }

  for (i = 1; i < MAP_UNIT_COUNT; i++) {
#ifdef AWDS_NATIVE
    if (MAP_STATE->units[i].flags & MAP_UNIT_CARRIED) continue;
#endif
    if (MAP_STATE->units[i].type != UNIT_NONE &&
        !(MAP_STATE->units[i].flags & MAP_UNIT_SELECTED) &&
        MAP_STATE->players[MAP_STATE->currentPlayer].controller !=
            PLAYER_CONTROLLER_AI) {
      if (!UnitSlot_IsVisible(i) ||
          MAP_STATE->mapTiles->inSight[MAP_TILE_INDEX(
              MAP_STATE->units[i].x, MAP_STATE->units[i].y)] == 0) {
        MAP_STATE->mapTiles->unitAt[MAP_TILE_INDEX(MAP_STATE->units[i].x,
                                                   MAP_STATE->units[i].y)] = 0;
      }
    }
  }
#ifdef AWDS_NATIVE
  if(MAP_STATE->unk_1c4->fog || MAP_STATE->unk_1c4->weather==WEATHER_RAIN){
    for(y=0;y<MAP_STATE->unk_1c4->mapHeight;++y)for(x=0;x<MAP_STATE->unk_1c4->mapWidth;++x){int at=MAP_TILE_INDEX(x,y);u8 slot=MAP_STATE->mapTiles->unitAt[at];if(!MAP_STATE->mapTiles->inSight[at] || (slot && !Unit_IsVisibleToCurrentPlayer(slot)))MAP_STATE->mapTiles->unitAt[at]=0;}
  }
#endif

}
