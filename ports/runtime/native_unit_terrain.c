#include "native_presentation.h"
#include "game/unit_stats.h"
#include "game/terrain.h"
#include <string.h>

enum { UNIT_TERRAIN_ADDRESS = 0x022f4538, TERRAIN_PICTURE_ADDRESS = 0x022caf24 };
UnitStats Ov000_gUnitStats[UNIT_TYPE_COUNT];
TerrainStats Ov000_gTerrainStats[TERRAIN_ID_COUNT];
s8 data_ov000_02350340[32], data_ov000_02350360[32], data_ov000_02350380[32];

static void *terrain_picture(u32 address)
{
    if (address < TERRAIN_PICTURE_ADDRESS ||
        address - TERRAIN_PICTURE_ADDRESS >= sizeof(terrain_picture_bytes)) return NULL;
    return terrain_picture_bytes + (address - TERRAIN_PICTURE_ADDRESS);
}

static u8 *unit_reference(u32 address)
{
    switch (address) {
    case 0x02350340: return (u8 *)data_ov000_02350340;
    case 0x02350360: return (u8 *)data_ov000_02350360;
    case 0x02350380: return (u8 *)data_ov000_02350380;
    default:
        if (address < UNIT_TERRAIN_ADDRESS ||
            address - UNIT_TERRAIN_ADDRESS >= sizeof(unit_terrain_bytes)) return NULL;
        return unit_terrain_bytes + (address - UNIT_TERRAIN_ADDRESS);
    }
}

int port_native_bind_unit_terrain(void)
{
    for (unsigned i = 0; i < UNIT_TYPE_COUNT; ++i) {
        PortDsUnitStats ds;
        const size_t offset = 0x022f4fb8 - UNIT_TERRAIN_ADDRESS + i * sizeof(ds);
        memcpy(&ds, unit_terrain_bytes + offset, sizeof(ds));
        UnitStats *unit = &Ov000_gUnitStats[i];
        memcpy(unit, &ds, offsetof(PortDsUnitStats, carryTypes));
        memcpy(&unit->unitClass, &ds.unitClass,
               offsetof(PortDsUnitStats, repairTerrain) - offsetof(PortDsUnitStats, unitClass));
        unit->carryTypes = unit_reference(ds.carryTypes);
        unit->repairTerrain = (s8 *)unit_reference(ds.repairTerrain);
        unit->dailyFuel = (s8 *)unit_reference(ds.dailyFuel);
        if ((ds.carryTypes && !unit->carryTypes) || (ds.repairTerrain && !unit->repairTerrain) ||
            (ds.dailyFuel && !unit->dailyFuel)) return 0;
    }
    for (unsigned i = 0; i < TERRAIN_ID_COUNT; ++i) {
        PortDsTerrainStats ds;
        const size_t offset = 0x022f4cb8 - UNIT_TERRAIN_ADDRESS + i * sizeof(ds);
        memcpy(&ds, unit_terrain_bytes + offset, sizeof(ds));
        TerrainStats *terrain = &Ov000_gTerrainStats[i];
        *terrain = (TerrainStats){terrain_picture(ds.picture), terrain_picture(ds.palette),
                                   ds.unk_08, ds.name, ds.description, ds.defenseStars};
        if ((ds.picture && !terrain->picture) || (ds.palette && !terrain->palette)) return 0;
    }
    return 1;
}

const u8 *port_terrain_photo(unsigned id, unsigned army, unsigned *size, const u8 **palette)
{
    *size = 0;
    *palette = NULL;
    if (id >= TERRAIN_ID_COUNT) return NULL;
    const u8 *picture = Ov000_gTerrainStats[id].picture;
    *palette = Ov000_gTerrainStats[id].palette;
    if (army < 6) {
        const u32 *row = id == TERRAIN_HQ ? terrain_owned_hq[army] :
                         id == TERRAIN_CITY ? terrain_owned_city[army] : NULL;
        if (row) {
            picture = terrain_picture(row[0]);
            *palette = terrain_picture(row[1]);
        }
    }
    if (!picture) picture = terrain_picture_bytes;
    const u32 address = TERRAIN_PICTURE_ADDRESS + (u32)(picture - terrain_picture_bytes);
    static const struct { u32 address; unsigned size; } sizes[] = {
#include "terrain_picture_layout.inc"
    };
    for (unsigned i = 0; i < ARRAY_COUNT(sizes); ++i) {
        if (sizes[i].address == address) {
            *size = sizes[i].size;
            return picture;
        }
    }
    return NULL;
}
