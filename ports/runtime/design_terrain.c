#include <string.h>

#include "design_terrain.h"
#include "game/Unk_02080440.h"
#include "game/terrain.h"

void Map_BuildRowStarts(void);
void Ov006_SetMapCell(int x, int y, int cell);
s16 Ov006_GetShoalGraphic(int x, int y);
void func_ov006_0235cc6c(void);

/* For a rejected shoal, the DS editor's full TurnToSea routine also
 * changes live property and river-editing state. A draft only needs the
 * sea terrain and its base cell. The refit pass resolves its coastline. */
void Ov006_TurnToSea(int x, int y)
{
    Ov006_SetMapCell(x, y, PORT_DESIGN_SEA_CELL);
}

void port_design_refit_map(void)
{
    /* Remove invalid shoals before selecting shapes for their neighbours.
     * A shoal and sea are both water for the retail neighbour mask. */
    for (int y = 0; y < MAP_STATE->unk_1c4->mapHeight; ++y) {
        for (int x = 0; x < MAP_STATE->unk_1c4->mapWidth; ++x) {
            if (MAP_TILE_AT(x, y) == TERRAIN_SHOAL &&
                Ov006_GetShoalGraphic(x, y) < 0) {
                Ov006_TurnToSea(x, y);
            }
        }
    }

    func_ov006_0235cc6c();
}

void port_design_refit_draft(u16 *cells, const u8 *terrain,
                             unsigned width, unsigned height)
{
    /* MapTiles ends in the variable-length row start table. */
    static union {
        MapTiles tiles;
        u8 storage[sizeof(MapTiles) + 40 * sizeof(u16)];
    } draft;
    Unk_02080440_1c4 header = {.mapWidth = width, .mapHeight = height};
    Unk_02080440_1c4 *saved_header = MAP_STATE->unk_1c4;
    MapTiles *saved_tiles = MAP_STATE->mapTiles;
    size_t count = width * height;

    memcpy(draft.tiles.mapCells, cells, count * sizeof(*cells));
    memcpy(draft.tiles.tiles, terrain, count * sizeof(*terrain));
    MAP_STATE->unk_1c4 = &header;
    MAP_STATE->mapTiles = &draft.tiles;
    Map_BuildRowStarts();
    port_design_refit_map();
    MAP_STATE->mapTiles = saved_tiles;
    MAP_STATE->unk_1c4 = saved_header;

    memcpy(cells, draft.tiles.mapCells, count * sizeof(*cells));
}
