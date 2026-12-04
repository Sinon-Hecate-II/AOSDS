#include "native_data.h"
#include "native_map_data.h"
#include "native_memory.h"
#include "game/map_header.h"
#include "video.h"
#include <string.h>

enum {
    TILE_ADDRESS = 0x022b386c, TILE_BYTES = 0x159e8,
    DEPLOYMENT_ADDRESS = 0x022e6548, DEPLOYMENT_BYTES = 57165,
    PREVIEW_CODES = 1024, EXTRA_ART_ADDRESS = 0x022dbd20, CO_PICK_ADDRESS = 0x02167cd0,
    CO_PICK_BYTES = 0x88, RETAIL_HEADER_COUNT = 257
};

static struct {
    u8 tiles[TILE_BYTES];
    u8 deployments[DEPLOYMENT_BYTES];
    PortDsMapHeader headers[RETAIL_HEADER_COUNT];
    char extra_art[8];
    u8 co_pick[CO_PICK_BYTES];
    u8 preview_conversion[PREVIEW_CODES];
} maps;
#define MAP_PAYLOAD_BYTES (TILE_BYTES + DEPLOYMENT_BYTES + RETAIL_HEADER_COUNT * 160 + 8 + CO_PICK_BYTES + PREVIEW_CODES)
/* The deployment list has an odd byte count. Read the disk payload by section,
 * since the native structure pads before the aligned DS header records. */
MapHeader Ov000_gMapHeaders[MAP_COUNT];
VersusMap port_versus_catalog[PORT_VERSUS_CATALOG_COUNT];
static u8 preview_tiles[PORT_VERSUS_CATALOG_COUNT][PORT_MAP_MAX_CELLS];

static int supported_id(unsigned id)
{
    return (id >= 1 && id <= PORT_VERSUS_CATALOG_COUNT) || (id >= 188 && id <= 220) || (id >= 0xe0 && id <= 0x100);
}

static void *map_reference(u32 address, u32 base, void *region, size_t size)
{
    if (address < base || address - base >= size) return NULL;
    return (u8 *)region + (address - base);
}

static int bind_header(MapHeader *header, const PortDsMapHeader *source)
{
#define COPY(field) memcpy(&header->field, &source->field, sizeof(header->field))
    COPY(variantMapIds); COPY(name); COPY(unk_18); COPY(tileset); COPY(weather);
    COPY(fog); COPY(pad_1d); COPY(playerCount); COPY(pad_25); COPY(mapCase);
    COPY(unk_28); COPY(unk_30); COPY(unk_34); COPY(unk_38); COPY(unk_40);
    COPY(unk_41); COPY(unk_42); COPY(unk_43); COPY(co); COPY(unk_5e);
    COPY(army); COPY(team); COPY(slotFlags); COPY(tileArmy); COPY(pad_9d);
#undef COPY
    header->script = port_native_campaign_reference(source->script, 1);
    header->termsScript = port_native_campaign_reference(source->termsScript, 0);
    header->hintScript = port_native_campaign_reference(source->hintScript, 0);
    header->extraObjTileFile = map_reference(source->extraObjTileFile, EXTRA_ART_ADDRESS,
                                            maps.extra_art, sizeof(maps.extra_art));
    header->coList = map_reference(source->coList, CO_PICK_ADDRESS, maps.co_pick, sizeof(maps.co_pick));
    header->mapData = map_reference(source->mapData, TILE_ADDRESS, maps.tiles, sizeof(maps.tiles));
    header->hardMapData = map_reference(source->hardMapData, TILE_ADDRESS, maps.tiles, sizeof(maps.tiles));
    header->units = map_reference(source->units, DEPLOYMENT_ADDRESS, maps.deployments, sizeof(maps.deployments));
    header->hardUnits = map_reference(source->hardUnits, DEPLOYMENT_ADDRESS, maps.deployments, sizeof(maps.deployments));
    for (unsigned slot = 0; slot < ARMY_SLOT_COUNT; ++slot)
        for (unsigned commander = 0; commander < PLAYER_CO_COUNT; ++commander)
            if (source->skills[slot][commander]) return 0;
    return header->mapData && (!source->script || header->script) &&
           (!source->termsScript || header->termsScript) && (!source->hintScript || header->hintScript) &&
           (!source->extraObjTileFile || header->extraObjTileFile) && (!source->coList || header->coList) &&
           (!source->hardMapData || header->hardMapData) && (!source->units || header->units) &&
           (!source->hardUnits || header->hardUnits);
}

int port_native_maps_load(void)
{
    static int loaded;
    if (loaded) return 1;
    FILE *file = port_native_data_open("map_catalog.bin");
    if (!file) return 0;
    static u8 bytes[MAP_PAYLOAD_BYTES];
    char magic[4];
    int ok = fread(magic, 1, sizeof(magic), file) == sizeof(magic) &&
             memcmp(magic, "AWM2", sizeof(magic)) == 0 &&
             fread(bytes, 1, sizeof(bytes), file) == sizeof(bytes) && fgetc(file) == EOF && !ferror(file);
    fclose(file);
    if (!ok || port_native_checksum(bytes, sizeof(bytes)) != UINT64_C(0xd462c91d0731cb6f))
        return 0;

    const u8 *part = bytes;
#define LOAD(field) memcpy(maps.field, part, sizeof(maps.field)); part += sizeof(maps.field)
    LOAD(tiles);
    LOAD(deployments);
    LOAD(headers);
    LOAD(extra_art);
    LOAD(co_pick);
    LOAD(preview_conversion);
#undef LOAD
    for (unsigned i = 1; i < RETAIL_HEADER_COUNT; ++i)
        if (supported_id(i) && !bind_header(&Ov000_gMapHeaders[i], &maps.headers[i])) return 0;
    loaded = 1;
    return 1;
}

void port_native_register_map_tiles(void)
{
    port_memory_blob(maps.tiles, sizeof(maps.tiles));
}

int port_battle_map_supported(unsigned id)
{
    return supported_id(id) && port_native_maps_load();
}

unsigned port_battle_map_players(unsigned id)
{
    return port_battle_map_supported(id) ? Ov000_gMapHeaders[id].playerCount : 0;
}

static int read_tiles(const u8 *packed, u8 *tiles)
{
    if (!packed) return 0;
    size_t written, used, available = sizeof(maps.tiles) - (size_t)(packed - maps.tiles);
    if (port_lz77(packed, available, tiles, 2 + 2 * PORT_MAP_MAX_CELLS, &written, &used) ||
        written < 2 || !tiles[0] || !tiles[1]) return 0;
    return written == 2 + 2 * (size_t)tiles[0] * tiles[1];
}

/* Read-only access to the same map variant used by retail CampaignRecap. */
int port_campaign_recap_tiles(unsigned id,int hard,u16 *codes,unsigned *width,unsigned *height)
{
    if (!codes || !width || !height || !port_native_maps_load() || id < MAP_CAMPAIGN_FIRST ||
        id >= RETAIL_HEADER_COUNT || Ov000_gMapHeaders[id].mapCase != MAP_CASE_CAMPAIGN) return 0;
    const MapHeader *h = &Ov000_gMapHeaders[id];
    u8 raw[2 + 2 * PORT_MAP_MAX_CELLS];
    if (!read_tiles(hard && h->hardMapData ? h->hardMapData : h->mapData,raw) ||
        raw[0]>40 || raw[1]>40 || (unsigned)raw[0]*raw[1]>PORT_MAP_MAX_CELLS) return 0;
    *width=raw[0];*height=raw[1];
    for(unsigned i=0;i<*width**height;++i) {
        codes[i]=raw[2+2*i]|(u16)raw[3+2*i]<<8;
        if(codes[i]>=1024)return 0;
    }
    return 1;
}

static int map_size(unsigned id, unsigned width, unsigned height, int hard)
{
    if (!port_battle_map_supported(id)) return 0;
    const MapHeader *header = &Ov000_gMapHeaders[id];
    u8 tiles[2 + 2 * PORT_MAP_MAX_CELLS];
    const u8 *packed = hard && header->hardMapData ? header->hardMapData : header->mapData;
    return read_tiles(packed, tiles) && tiles[0] == width && tiles[1] == height;
}

int port_battle_map_size(unsigned id, unsigned width, unsigned height)
{
    return map_size(id, width, height, 0);
}

int port_battle_hard_map_size(unsigned id, unsigned width, unsigned height)
{
    return id >= 0xe0 && map_size(id, width, height, 1);
}

int port_versus_catalog_load(void)
{
    static int loaded;
    if (loaded) return 1;
    if (!port_native_maps_load()) return 0;
    unsigned index = 0;
    for (unsigned category = 2; category <= 7; ++category) {
        for (unsigned id = 1; id <= PORT_VERSUS_CATALOG_COUNT; ++id) {
            const MapHeader *header = &Ov000_gMapHeaders[id];
            if ((header->mapCase == MAP_CASE_WAR_ROOM_DS ? MAP_CASE_WAR_ROOM : header->mapCase) != category) continue;
            u8 tiles[2 + 2 * PORT_MAP_MAX_CELLS];
            if (index >= PORT_VERSUS_CATALOG_COUNT || !read_tiles(header->mapData, tiles)) return 0;
            for (unsigned j = 0; j < (unsigned)tiles[0] * tiles[1]; ++j) {
                unsigned code = tiles[2 + 2*j] | (unsigned)tiles[3 + 2*j] << 8;
                if (code >= sizeof(maps.preview_conversion)) return 0;
                preview_tiles[index][j] = maps.preview_conversion[code];
            }
            port_versus_catalog[index] = (VersusMap){id, header->name.id, tiles[0], tiles[1],
                                                     category, header->playerCount, preview_tiles[index]};
            ++index;
        }
    }
    loaded = index == PORT_VERSUS_CATALOG_COUNT;
    return loaded;
}

int port_survival_preview(unsigned id, VersusMap *preview, u8 *pixels, size_t capacity)
{
    if (!preview || !pixels || !port_native_maps_load() || id >= RETAIL_HEADER_COUNT ||
        maps.headers[id].mapCase != MAP_CASE_SURVIVAL) return 0;
    const PortDsMapHeader *h = &maps.headers[id];
    u8 tiles[2 + 2 * PORT_MAP_MAX_CELLS];
    const u8 *packed = map_reference(h->mapData, TILE_ADDRESS, maps.tiles, sizeof(maps.tiles));
    if (!read_tiles(packed, tiles) || (size_t)tiles[0]*tiles[1] > capacity) return 0;
    for (unsigned j = 0; j < (unsigned)tiles[0]*tiles[1]; ++j) {
        unsigned code = tiles[2+2*j] | (unsigned)tiles[3+2*j] << 8;
        if (code >= sizeof(maps.preview_conversion)) return 0;
        pixels[j] = maps.preview_conversion[code];
    }
    *preview = (VersusMap){id, h->name.id, tiles[0], tiles[1], h->mapCase, h->playerCount, pixels};
    return 1;
}
unsigned port_survival_enemy_co(unsigned id, unsigned slot, unsigned row)
{
    if (!port_native_maps_load() || id >= RETAIL_HEADER_COUNT || slot >= 5 || row >= 2 ||
        maps.headers[id].mapCase != MAP_CASE_SURVIVAL) return 0;
    return maps.headers[id].co[slot][row];
}
