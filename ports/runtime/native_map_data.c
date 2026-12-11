#include "native_data.h"
#include "native_map_data.h"
#include "native_memory.h"
#include "game/map_header.h"
#include "video.h"
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include "retail_save.h"
#include "game/Unk_02080440.h"
#include "game/terrain.h"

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

/* The retail table has no full headers for the three local Design Room IDs.
 * Supply only the metadata and deployment rows needed by shared host services.
 * The map cells themselves always come from the original DesignMapRecord. */
static struct CustomMapSlot {
    DesignMapRecord record;
    char name[sizeof(((DesignMapRecord *)0)->name)+1];
    u8 preview[600];
    PredeployedUnit deployment[600+ARMY_SLOT_COUNT];
    int present;
} custom[LINK_DESIGN_MAPS_PER_PLAYER];
static int custom_initialized;

static int read_custom_record(unsigned slot, DesignMapRecord *out)
{
    const DesignMapRecord *imported=port_retail_design_map(slot);
    if (!port_retail_save_enabled()) {
        const char *dir=getenv("AWDS_DESIGN_DIR");
        char path[1024];
        int n=snprintf(path,sizeof path,"%s/awds-design-new-%u.map",dir && *dir?dir:".",slot+1);
        if (n<0 || (size_t)n>=sizeof path-4) return 0;
        FILE *f=fopen(path,"rb");
        if (!f && errno==ENOENT) { strcat(path,".bak"); f=fopen(path,"rb"); }
        if (f) {
            int ok=fread(out,1,sizeof *out,f)==sizeof *out && fgetc(f)==EOF && !ferror(f);
            fclose(f);
            return ok && port_retail_design_record_valid(out);
        }
        if (errno!=ENOENT) return 0;
    }
    if (!imported) return 0;
    *out=*imported;
    return port_retail_design_record_valid(out);
}

int port_custom_map_valid(const DesignMapRecord *r)
{
    if (!r || !port_native_maps_load() || !port_retail_design_record_valid(r)) return 0;
    unsigned sites=0;
    extern s8 Ov000_gUrbanTerrain[];
    for (unsigned cell=0;cell<r->width*r->height;++cell) {
        unsigned tile=maps.preview_conversion[r->tileCodes[cell]];
        if (MAP_TILE_OWNER(tile)>r->playerCount) return 0;
        unsigned terrain=MAP_TILE_TERRAIN(tile);
        if (Ov000_gUrbanTerrain[terrain] || terrain==16) ++sites;
    }
    return sites<MAP_SITE_COUNT;
}

/* Install a bounded record for a local slot. Native suspend restoration also
 * uses this adapter to reconstruct the original battlefield from saved cells,
 * independently of later edits to the user's Design Room slots. */
int port_custom_map_install(unsigned id,const DesignMapRecord *record)
{
    if (id<MAP_CUSTOM_FIRST || id>=MAP_CUSTOM_FIRST+LINK_DESIGN_MAPS_PER_PLAYER ||
        !port_custom_map_valid(record)) return 0;
    unsigned slot=id-MAP_CUSTOM_FIRST;
    struct CustomMapSlot *m=&custom[slot];
    MapHeader *h=&Ov000_gMapHeaders[id];
    memset(m,0,sizeof *m); memset(h,0,sizeof *h);
    h->mapCase=MAP_CASE_DESIGN;
    m->record=*record;
    const DesignMapRecord *r=&m->record;
    unsigned count=r->width*r->height, n=0;
    for (unsigned cell=0;cell<count;++cell)
        m->preview[cell]=maps.preview_conversion[r->tileCodes[cell]];
    memcpy(m->name,r->name,sizeof r->name);
    if (!m->name[0]) snprintf(m->name,sizeof m->name,"Map %u",slot+1);
    for (unsigned p=1;p<=r->playerCount;++p) {
        m->deployment[n++]=(PredeployedUnit){.x=PREDEPLOYED_ARMY,.y=p};
        for (unsigned cell=0;cell<count;++cell) {
            unsigned unit=r->units[cell];
            if (unit && (unit>>6)+1==p)
                m->deployment[n++]=(PredeployedUnit){.x=cell%r->width,.y=cell/r->width,
                    .type=unit&63,.hp=100,.ammo=PREDEPLOYED_AMMO_FULL,.fuel=99,.unk_0a=1};
        }
    }
    m->deployment[n].x=PREDEPLOYED_END;
    h->playerCount=r->playerCount;
    h->units=m->deployment;
    for (unsigned p=0;p<ARMY_SLOT_COUNT;++p) {
        h->slotFlags[p].unk_0=0xff;
        h->army[p]=p && p<=r->playerCount?r->armyColours[p]:p;
        h->team[p]=p?p-1:0;
    }
    m->present=1;
    return 1;
}

void port_custom_maps_refresh(void)
{
    custom_initialized=1;
    if (!port_native_maps_load()) return;
    for (unsigned slot=0;slot<LINK_DESIGN_MAPS_PER_PLAYER;++slot) {
        unsigned id=MAP_CUSTOM_FIRST+slot;
        memset(&custom[slot],0,sizeof custom[slot]);
        memset(&Ov000_gMapHeaders[id],0,sizeof Ov000_gMapHeaders[id]);
        Ov000_gMapHeaders[id].mapCase=MAP_CASE_DESIGN;
        DesignMapRecord record;
        if (read_custom_record(slot,&record)) port_custom_map_install(id,&record);
    }
}

static struct CustomMapSlot *custom_slot(unsigned id)
{
    if (id<MAP_CUSTOM_FIRST || id>=MAP_CUSTOM_FIRST+LINK_DESIGN_MAPS_PER_PLAYER) return NULL;
    if (!custom_initialized) port_custom_maps_refresh();
    struct CustomMapSlot *m=&custom[id-MAP_CUSTOM_FIRST];
    return m->present?m:NULL;
}
const DesignMapRecord *port_custom_map_record(unsigned id)
{
    struct CustomMapSlot *m=custom_slot(id);
    return m?&m->record:NULL;
}
const void *DesignMap_GetName(u8 slot)
{
    struct CustomMapSlot *m=custom_slot(MAP_CUSTOM_FIRST+slot);
    return m?m->name:"";
}
u8 DesignMap_GetPlayerCount(u8 slot)
{
    const DesignMapRecord *r=port_custom_map_record(MAP_CUSTOM_FIRST+slot);
    return r?r->playerCount:0;
}
int port_custom_map_preview(unsigned id, VersusMap *preview)
{
    struct CustomMapSlot *m=custom_slot(id);
    if (!m || !preview) return 0;
    *preview=(VersusMap){id,0,m->record.width,m->record.height,MAP_CASE_DESIGN,m->record.playerCount,m->preview};
    return 1;
}
extern const void *Text_Get(u32);
const char *port_versus_map_name(const VersusMap *map)
{
    return MAP_IS_CUSTOM(map->id)?DesignMap_GetName(map->id-MAP_CUSTOM_FIRST):Text_Get(map->name);
}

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
    return MAP_IS_CUSTOM(id)?port_custom_map_record(id)!=NULL:supported_id(id) && port_native_maps_load();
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
    if (MAP_IS_CUSTOM(id)) {
        const DesignMapRecord *r=port_custom_map_record(id);
        return !hard && r && r->width==width && r->height==height;
    }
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
