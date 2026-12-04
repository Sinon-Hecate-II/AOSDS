# `ports/runtime/native_map_data.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/native_map_data.c) · 207 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static int supported_id(unsigned id)` | [30–33](../../../ports/runtime/native_map_data.c#L30-L33) | — |
| `static void *map_reference(u32 address, u32 base, void *region, size_t size)` | [35–39](../../../ports/runtime/native_map_data.c#L35-L39) | — |
| `static int bind_header(MapHeader *header, const PortDsMapHeader *source)` | [41–68](../../../ports/runtime/native_map_data.c#L41-L68) | `COPY`, `port_native_campaign_reference`, `map_reference` |
| `int port_native_maps_load(void)` | [70–98](../../../ports/runtime/native_map_data.c#L70-L98) | `port_native_data_open`, `fread`, `memcmp`, `fgetc`, `ferror`, `fclose`, `port_native_checksum`, `UINT64_C`, `LOAD`, `supported_id`, `bind_header` |
| `void port_native_register_map_tiles(void)` | [100–103](../../../ports/runtime/native_map_data.c#L100-L103) | `port_memory_blob` |
| `int port_battle_map_supported(unsigned id)` | [105–108](../../../ports/runtime/native_map_data.c#L105-L108) | `supported_id`, `port_native_maps_load` |
| `unsigned port_battle_map_players(unsigned id)` | [110–113](../../../ports/runtime/native_map_data.c#L110-L113) | `port_battle_map_supported` |
| `static int read_tiles(const u8 *packed, u8 *tiles)` | [115–122](../../../ports/runtime/native_map_data.c#L115-L122) | `port_lz77` |
| `int port_campaign_recap_tiles(unsigned id,int hard,u16 *codes,unsigned *width,unsigned *height)` | [125–139](../../../ports/runtime/native_map_data.c#L125-L139) | `port_native_maps_load`, `read_tiles` |
| `static int map_size(unsigned id, unsigned width, unsigned height, int hard)` | [141–148](../../../ports/runtime/native_map_data.c#L141-L148) | `port_battle_map_supported`, `read_tiles` |
| `int port_battle_map_size(unsigned id, unsigned width, unsigned height)` | [150–153](../../../ports/runtime/native_map_data.c#L150-L153) | `map_size` |
| `int port_battle_hard_map_size(unsigned id, unsigned width, unsigned height)` | [155–158](../../../ports/runtime/native_map_data.c#L155-L158) | `map_size` |
| `int port_versus_catalog_load(void)` | [160–184](../../../ports/runtime/native_map_data.c#L160-L184) | `port_native_maps_load`, `read_tiles` |
| `int port_survival_preview(unsigned id, VersusMap *preview, u8 *pixels, size_t capacity)` | [186–201](../../../ports/runtime/native_map_data.c#L186-L201) | `port_native_maps_load`, `map_reference`, `read_tiles` |
| `unsigned port_survival_enemy_co(unsigned id, unsigned slot, unsigned row)` | [202–207](../../../ports/runtime/native_map_data.c#L202-L207) | `port_native_maps_load` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `MapHeader Ov000_gMapHeaders[MAP_COUNT]` | [26](../../../ports/runtime/native_map_data.c#L26) | `MapHeader Ov000_gMapHeaders[MAP_COUNT];` |
| `VersusMap port_versus_catalog[PORT_VERSUS_CATALOG_COUNT]` | [27](../../../ports/runtime/native_map_data.c#L27) | `VersusMap port_versus_catalog[PORT_VERSUS_CATALOG_COUNT];` |
| `static u8 preview_tiles[PORT_VERSUS_CATALOG_COUNT][PORT_MAP_MAX_CELLS]` | [28](../../../ports/runtime/native_map_data.c#L28) | `static u8 preview_tiles[PORT_VERSUS_CATALOG_COUNT][PORT_MAP_MAX_CELLS];` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `port_native_maps_load` ([70–98](../../../ports/runtime/native_map_data.c#L70-L98)): `static int loaded` ([72](../../../ports/runtime/native_map_data.c#L72)); `FILE *file` ([74](../../../ports/runtime/native_map_data.c#L74)); `static u8 bytes[MAP_PAYLOAD_BYTES]` ([76](../../../ports/runtime/native_map_data.c#L76)); `char magic[4]` ([77](../../../ports/runtime/native_map_data.c#L77)); `int ok` ([78](../../../ports/runtime/native_map_data.c#L78)); `const u8 *part` ([85](../../../ports/runtime/native_map_data.c#L85))
- `read_tiles` ([115–122](../../../ports/runtime/native_map_data.c#L115-L122)): `size_t written` ([118](../../../ports/runtime/native_map_data.c#L118))
- `port_campaign_recap_tiles` ([125–139](../../../ports/runtime/native_map_data.c#L125-L139)): `const MapHeader *h` ([129](../../../ports/runtime/native_map_data.c#L129)); `u8 raw[2 + 2 * PORT_MAP_MAX_CELLS]` ([130](../../../ports/runtime/native_map_data.c#L130))
- `map_size` ([141–148](../../../ports/runtime/native_map_data.c#L141-L148)): `const MapHeader *header` ([144](../../../ports/runtime/native_map_data.c#L144)); `u8 tiles[2 + 2 * PORT_MAP_MAX_CELLS]` ([145](../../../ports/runtime/native_map_data.c#L145)); `const u8 *packed` ([146](../../../ports/runtime/native_map_data.c#L146))
- `port_versus_catalog_load` ([160–184](../../../ports/runtime/native_map_data.c#L160-L184)): `static int loaded` ([162](../../../ports/runtime/native_map_data.c#L162)); `unsigned index` ([165](../../../ports/runtime/native_map_data.c#L165)); `const MapHeader *header` ([168](../../../ports/runtime/native_map_data.c#L168)); `u8 tiles[2 + 2 * PORT_MAP_MAX_CELLS]` ([170](../../../ports/runtime/native_map_data.c#L170)); `unsigned code` ([173](../../../ports/runtime/native_map_data.c#L173))
- `port_survival_preview` ([186–201](../../../ports/runtime/native_map_data.c#L186-L201)): `const PortDsMapHeader *h` ([190](../../../ports/runtime/native_map_data.c#L190)); `u8 tiles[2 + 2 * PORT_MAP_MAX_CELLS]` ([191](../../../ports/runtime/native_map_data.c#L191)); `const u8 *packed` ([192](../../../ports/runtime/native_map_data.c#L192)); `unsigned code` ([195](../../../ports/runtime/native_map_data.c#L195))
