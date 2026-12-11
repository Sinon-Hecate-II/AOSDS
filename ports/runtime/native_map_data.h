#ifndef AWDS_NATIVE_MAP_DATA_H
#define AWDS_NATIVE_MAP_DATA_H

#include "types.h"
#include <stddef.h>
#include "game/design_map.h"

enum { PORT_VERSUS_CATALOG_COUNT = 187, PORT_MAP_MAX_CELLS = 0x508 };
typedef struct VersusMap {
    unsigned id, name, width, height, category, players;
    const u8 *tiles;
} VersusMap;

int port_versus_catalog_load(void);
/* Local Design Room slots; refresh only at menu entry, not during a battle. */
void port_custom_maps_refresh(void);
int port_custom_map_valid(const DesignMapRecord *record);
int port_custom_map_install(unsigned id,const DesignMapRecord *record);
const DesignMapRecord *port_custom_map_record(unsigned id);
int port_custom_map_preview(unsigned id, VersusMap *preview);
const char *port_versus_map_name(const VersusMap *map);
/* Original Survival maps, with a separate menu preview adapter. */
int port_survival_preview(unsigned id, VersusMap *preview, u8 *pixels, size_t capacity);
int port_campaign_recap_tiles(unsigned id,int hard,u16 *codes,unsigned *width,unsigned *height);
extern VersusMap port_versus_catalog[PORT_VERSUS_CATALOG_COUNT];
unsigned port_survival_enemy_co(unsigned id, unsigned slot, unsigned row);
void port_native_register_map_tiles(void);

#endif
