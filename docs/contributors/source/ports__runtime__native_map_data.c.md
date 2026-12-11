# `ports/runtime/native_map_data.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/native_map_data.c) · 353 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static int read_custom_record(unsigned slot, DesignMapRecord *out)` | [47–67](../../../ports/runtime/native_map_data.c#L47-L67) | `port_retail_design_map`, `port_retail_save_enabled`, `getenv`, `snprintf`, `fopen`, `strcat`, `fread`, `fgetc`, `ferror`, `fclose`, `port_retail_design_record_valid` |
| `int port_custom_map_valid(const DesignMapRecord *r)` | [69–81](../../../ports/runtime/native_map_data.c#L69-L81) | `port_native_maps_load`, `port_retail_design_record_valid`, `MAP_TILE_OWNER`, `MAP_TILE_TERRAIN` |
| `int port_custom_map_install(unsigned id,const DesignMapRecord *record)` | [86–121](../../../ports/runtime/native_map_data.c#L86-L121) | `port_custom_map_valid`, `memset`, `memcpy`, `snprintf` |
| `void port_custom_maps_refresh(void)` | [123–135](../../../ports/runtime/native_map_data.c#L123-L135) | `port_native_maps_load`, `memset`, `read_custom_record`, `port_custom_map_install` |
| `static struct CustomMapSlot *custom_slot(unsigned id)` | [137–143](../../../ports/runtime/native_map_data.c#L137-L143) | `port_custom_maps_refresh` |
| `const DesignMapRecord *port_custom_map_record(unsigned id)` | [144–148](../../../ports/runtime/native_map_data.c#L144-L148) | `custom_slot` |
| `const void *DesignMap_GetName(u8 slot)` | [149–153](../../../ports/runtime/native_map_data.c#L149-L153) | `custom_slot` |
| `u8 DesignMap_GetPlayerCount(u8 slot)` | [154–158](../../../ports/runtime/native_map_data.c#L154-L158) | `port_custom_map_record` |
| `int port_custom_map_preview(unsigned id, VersusMap *preview)` | [159–165](../../../ports/runtime/native_map_data.c#L159-L165) | `custom_slot` |
| `const char *port_versus_map_name(const VersusMap *map)` | [167–170](../../../ports/runtime/native_map_data.c#L167-L170) | `MAP_IS_CUSTOM`, `DesignMap_GetName`, `Text_Get` |
| `static int supported_id(unsigned id)` | [172–175](../../../ports/runtime/native_map_data.c#L172-L175) | — |
| `static void *map_reference(u32 address, u32 base, void *region, size_t size)` | [177–181](../../../ports/runtime/native_map_data.c#L177-L181) | — |
| `static int bind_header(MapHeader *header, const PortDsMapHeader *source)` | [183–210](../../../ports/runtime/native_map_data.c#L183-L210) | `COPY`, `port_native_campaign_reference`, `map_reference` |
| `int port_native_maps_load(void)` | [212–240](../../../ports/runtime/native_map_data.c#L212-L240) | `port_native_data_open`, `fread`, `memcmp`, `fgetc`, `ferror`, `fclose`, `port_native_checksum`, `UINT64_C`, `LOAD`, `supported_id`, `bind_header` |
| `void port_native_register_map_tiles(void)` | [242–245](../../../ports/runtime/native_map_data.c#L242-L245) | `port_memory_blob` |
| `int port_battle_map_supported(unsigned id)` | [247–250](../../../ports/runtime/native_map_data.c#L247-L250) | `MAP_IS_CUSTOM`, `port_custom_map_record`, `supported_id`, `port_native_maps_load` |
| `unsigned port_battle_map_players(unsigned id)` | [252–255](../../../ports/runtime/native_map_data.c#L252-L255) | `port_battle_map_supported` |
| `static int read_tiles(const u8 *packed, u8 *tiles)` | [257–264](../../../ports/runtime/native_map_data.c#L257-L264) | `port_lz77` |
| `int port_campaign_recap_tiles(unsigned id,int hard,u16 *codes,unsigned *width,unsigned *height)` | [267–281](../../../ports/runtime/native_map_data.c#L267-L281) | `port_native_maps_load`, `read_tiles` |
| `static int map_size(unsigned id, unsigned width, unsigned height, int hard)` | [283–294](../../../ports/runtime/native_map_data.c#L283-L294) | `port_battle_map_supported`, `MAP_IS_CUSTOM`, `port_custom_map_record`, `read_tiles` |
| `int port_battle_map_size(unsigned id, unsigned width, unsigned height)` | [296–299](../../../ports/runtime/native_map_data.c#L296-L299) | `map_size` |
| `int port_battle_hard_map_size(unsigned id, unsigned width, unsigned height)` | [301–304](../../../ports/runtime/native_map_data.c#L301-L304) | `map_size` |
| `int port_versus_catalog_load(void)` | [306–330](../../../ports/runtime/native_map_data.c#L306-L330) | `port_native_maps_load`, `read_tiles` |
| `int port_survival_preview(unsigned id, VersusMap *preview, u8 *pixels, size_t capacity)` | [332–347](../../../ports/runtime/native_map_data.c#L332-L347) | `port_native_maps_load`, `map_reference`, `read_tiles` |
| `unsigned port_survival_enemy_co(unsigned id, unsigned slot, unsigned row)` | [348–353](../../../ports/runtime/native_map_data.c#L348-L353) | `port_native_maps_load` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `MapHeader Ov000_gMapHeaders[MAP_COUNT]` | [31](../../../ports/runtime/native_map_data.c#L31) | `MapHeader Ov000_gMapHeaders[MAP_COUNT];` |
| `VersusMap port_versus_catalog[PORT_VERSUS_CATALOG_COUNT]` | [32](../../../ports/runtime/native_map_data.c#L32) | `VersusMap port_versus_catalog[PORT_VERSUS_CATALOG_COUNT];` |
| `static u8 preview_tiles[PORT_VERSUS_CATALOG_COUNT][PORT_MAP_MAX_CELLS]` | [33](../../../ports/runtime/native_map_data.c#L33) | `static u8 preview_tiles[PORT_VERSUS_CATALOG_COUNT][PORT_MAP_MAX_CELLS];` |
| `static int custom_initialized` | [45](../../../ports/runtime/native_map_data.c#L45) | `static int custom_initialized;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `read_custom_record` ([47–67](../../../ports/runtime/native_map_data.c#L47-L67)): `const DesignMapRecord *imported` ([49](../../../ports/runtime/native_map_data.c#L49)); `const char *dir` ([51](../../../ports/runtime/native_map_data.c#L51)); `char path[1024]` ([52](../../../ports/runtime/native_map_data.c#L52)); `int n` ([53](../../../ports/runtime/native_map_data.c#L53)); `FILE *f` ([55](../../../ports/runtime/native_map_data.c#L55)); `int ok` ([58](../../../ports/runtime/native_map_data.c#L58))
- `port_custom_map_valid` ([69–81](../../../ports/runtime/native_map_data.c#L69-L81)): `unsigned sites` ([72](../../../ports/runtime/native_map_data.c#L72)); `extern s8 Ov000_gUrbanTerrain[]` ([73](../../../ports/runtime/native_map_data.c#L73)); `unsigned tile` ([75](../../../ports/runtime/native_map_data.c#L75)); `unsigned terrain` ([77](../../../ports/runtime/native_map_data.c#L77))
- `port_custom_map_install` ([86–121](../../../ports/runtime/native_map_data.c#L86-L121)): `unsigned slot` ([90](../../../ports/runtime/native_map_data.c#L90)); `struct CustomMapSlot *m` ([91](../../../ports/runtime/native_map_data.c#L91)); `MapHeader *h` ([92](../../../ports/runtime/native_map_data.c#L92)); `const DesignMapRecord *r` ([96](../../../ports/runtime/native_map_data.c#L96)); `unsigned count` ([97](../../../ports/runtime/native_map_data.c#L97)); `unsigned unit` ([105](../../../ports/runtime/native_map_data.c#L105))
- `port_custom_maps_refresh` ([123–135](../../../ports/runtime/native_map_data.c#L123-L135)): `unsigned id` ([128](../../../ports/runtime/native_map_data.c#L128)); `DesignMapRecord record` ([132](../../../ports/runtime/native_map_data.c#L132))
- `custom_slot` ([137–143](../../../ports/runtime/native_map_data.c#L137-L143)): `struct CustomMapSlot *m` ([141](../../../ports/runtime/native_map_data.c#L141))
- `port_custom_map_record` ([144–148](../../../ports/runtime/native_map_data.c#L144-L148)): `struct CustomMapSlot *m` ([146](../../../ports/runtime/native_map_data.c#L146))
- `DesignMap_GetName` ([149–153](../../../ports/runtime/native_map_data.c#L149-L153)): `struct CustomMapSlot *m` ([151](../../../ports/runtime/native_map_data.c#L151))
- `DesignMap_GetPlayerCount` ([154–158](../../../ports/runtime/native_map_data.c#L154-L158)): `const DesignMapRecord *r` ([156](../../../ports/runtime/native_map_data.c#L156))
- `port_custom_map_preview` ([159–165](../../../ports/runtime/native_map_data.c#L159-L165)): `struct CustomMapSlot *m` ([161](../../../ports/runtime/native_map_data.c#L161))
- `port_native_maps_load` ([212–240](../../../ports/runtime/native_map_data.c#L212-L240)): `static int loaded` ([214](../../../ports/runtime/native_map_data.c#L214)); `FILE *file` ([216](../../../ports/runtime/native_map_data.c#L216)); `static u8 bytes[MAP_PAYLOAD_BYTES]` ([218](../../../ports/runtime/native_map_data.c#L218)); `char magic[4]` ([219](../../../ports/runtime/native_map_data.c#L219)); `int ok` ([220](../../../ports/runtime/native_map_data.c#L220)); `const u8 *part` ([227](../../../ports/runtime/native_map_data.c#L227))
- `read_tiles` ([257–264](../../../ports/runtime/native_map_data.c#L257-L264)): `size_t written` ([260](../../../ports/runtime/native_map_data.c#L260))
- `port_campaign_recap_tiles` ([267–281](../../../ports/runtime/native_map_data.c#L267-L281)): `const MapHeader *h` ([271](../../../ports/runtime/native_map_data.c#L271)); `u8 raw[2 + 2 * PORT_MAP_MAX_CELLS]` ([272](../../../ports/runtime/native_map_data.c#L272))
- `map_size` ([283–294](../../../ports/runtime/native_map_data.c#L283-L294)): `const DesignMapRecord *r` ([287](../../../ports/runtime/native_map_data.c#L287)); `const MapHeader *header` ([290](../../../ports/runtime/native_map_data.c#L290)); `u8 tiles[2 + 2 * PORT_MAP_MAX_CELLS]` ([291](../../../ports/runtime/native_map_data.c#L291)); `const u8 *packed` ([292](../../../ports/runtime/native_map_data.c#L292))
- `port_versus_catalog_load` ([306–330](../../../ports/runtime/native_map_data.c#L306-L330)): `static int loaded` ([308](../../../ports/runtime/native_map_data.c#L308)); `unsigned index` ([311](../../../ports/runtime/native_map_data.c#L311)); `const MapHeader *header` ([314](../../../ports/runtime/native_map_data.c#L314)); `u8 tiles[2 + 2 * PORT_MAP_MAX_CELLS]` ([316](../../../ports/runtime/native_map_data.c#L316)); `unsigned code` ([319](../../../ports/runtime/native_map_data.c#L319))
- `port_survival_preview` ([332–347](../../../ports/runtime/native_map_data.c#L332-L347)): `const PortDsMapHeader *h` ([336](../../../ports/runtime/native_map_data.c#L336)); `u8 tiles[2 + 2 * PORT_MAP_MAX_CELLS]` ([337](../../../ports/runtime/native_map_data.c#L337)); `const u8 *packed` ([338](../../../ports/runtime/native_map_data.c#L338)); `unsigned code` ([341](../../../ports/runtime/native_map_data.c#L341))
