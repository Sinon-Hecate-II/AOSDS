# `ports/runtime/frontend_map_skin.inc.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/frontend_map_skin.inc.c) · 165 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static int map_skin_load(void)` | [15–29](../../../ports/runtime/frontend_map_skin.inc.c#L15-L29) | `load`, `read_file`, `port_lz77`, `free`, `memcpy` |
| `static int map_background(u32 *pixels,int upper)` | [30–35](../../../ports/runtime/frontend_map_skin.inc.c#L30-L35) | `port_text_bg`, `colour` |
| `static void selector_icon(u32 *pixels,int x,int y,unsigned id)` | [36–41](../../../ports/runtime/frontend_map_skin.inc.c#L36-L41) | `sprite` |
| `static void selector_number(u32 *pixels,int x,int y,unsigned value,unsigned first)` | [42–45](../../../ports/runtime/frontend_map_skin.inc.c#L42-L45) | `snprintf`, `selector_icon` |
| `static void selector_window(u32 *pixels,int x,int y,unsigned w,unsigned h)` | [47–52](../../../ports/runtime/frontend_map_skin.inc.c#L47-L52) | `sprite` |
| `static void clipped_name(u32 *pixels,int x,int y,unsigned width,const char *text,u32 ink)` | [53–58](../../../ports/runtime/frontend_map_skin.inc.c#L53-L58) | `memset`, `port_ui_text` |
| `static void selector_map_name(u32 *pixels,int x,int y,unsigned width,const char *text,int grey)` | [62–69](../../../ports/runtime/frontend_map_skin.inc.c#L62-L69) | `Font_DrawGlyph`, `colour` |
| `static void playlist_strip(u32 *pixels,int centre,unsigned list)` | [70–73](../../../ports/runtime/frontend_map_skin.inc.c#L70-L73) | `sprite` |
| `static int map_selector_bottom(u32 *pixels)` | [74–89](../../../ports/runtime/frontend_map_skin.inc.c#L74-L89) | `versus_start`, `versus_count`, `map_background`, `port_text_bg`, `sprite`, `playlist_strip`, `versus_neighbor`, `selector_map_name`, `Text_Get`, `corner`, `back_button`, `selector_number`, `selector_icon` |
| `static u32 selector_tile_pixel(const VersusMap *map,unsigned tx,unsigned ty, unsigned x,unsigned y)` | [92–108](../../../ports/runtime/frontend_map_skin.inc.c#L92-L108) | `colour` |
| `static void selector_properties_spaced(u32 *pixels,const VersusMap *map,int unlocked, int x,int y,int row_spacing)` | [112–132](../../../ports/runtime/frontend_map_skin.inc.c#L112-L132) | `sprite`, `selector_number` |
| `static void selector_properties(u32 *pixels,const VersusMap *map,int unlocked,int x,int y)` | [135–138](../../../ports/runtime/frontend_map_skin.inc.c#L135-L138) | `selector_properties_spaced` |
| `static int map_selector_preview(u32 *pixels,const VersusMap *m,int unlocked)` | [140–155](../../../ports/runtime/frontend_map_skin.inc.c#L140-L155) | `map_background`, `selector_tile_pixel`, `selector_window`, `selector_map_name`, `Text_Get`, `selector_properties`, `mode_heading` |
| `static int map_selector_top(u32 *pixels)` | [157](../../../ports/runtime/frontend_map_skin.inc.c#L157) | `map_selector_preview` |
| `int port_front_battle_background(u32 *pixels,unsigned tick)` | [159–165](../../../ports/runtime/frontend_map_skin.inc.c#L159-L165) | `map_skin_load`, `port_text_bg`, `colour` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static FrontBg map_wall` | [3](../../../ports/runtime/frontend_map_skin.inc.c#L3) | `static FrontBg map_wall;` |
| `static unsigned map_origin` | [4](../../../ports/runtime/frontend_map_skin.inc.c#L4) | `static unsigned map_origin;` |
| `static u8 map_frame_tiles[1728]` | [5](../../../ports/runtime/frontend_map_skin.inc.c#L5) | `static u8 map_frame_tiles[1728],map_list_map[2048],map_bar_tiles[9216],map_bar_palette[32],map_tp3[3584],map_icon_bank[21504];` |
| `unsigned x` | [93](../../../ports/runtime/frontend_map_skin.inc.c#L93) | `unsigned x,unsigned y)` |
| `int x` | [113](../../../ports/runtime/frontend_map_skin.inc.c#L113) | `int x,int y,int row_spacing)` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `map_skin_load` ([15–29](../../../ports/runtime/frontend_map_skin.inc.c#L15-L29)): `u8 *data` ([16](../../../ports/runtime/frontend_map_skin.inc.c#L16)); `size_t size` ([16](../../../ports/runtime/frontend_map_skin.inc.c#L16))
- `map_background` ([30–35](../../../ports/runtime/frontend_map_skin.inc.c#L30-L35)): `unsigned i` ([31](../../../ports/runtime/frontend_map_skin.inc.c#L31))
- `selector_icon` ([36–41](../../../ports/runtime/frontend_map_skin.inc.c#L36-L41)): `unsigned i` ([37](../../../ports/runtime/frontend_map_skin.inc.c#L37))
- `selector_number` ([42–45](../../../ports/runtime/frontend_map_skin.inc.c#L42-L45)): `char text[12]` ([43](../../../ports/runtime/frontend_map_skin.inc.c#L43)); `unsigned i` ([43](../../../ports/runtime/frontend_map_skin.inc.c#L43))
- `selector_window` ([47–52](../../../ports/runtime/frontend_map_skin.inc.c#L47-L52)): `unsigned dx` ([48](../../../ports/runtime/frontend_map_skin.inc.c#L48)); `unsigned tile` ([49](../../../ports/runtime/frontend_map_skin.inc.c#L49))
- `clipped_name` ([53–58](../../../ports/runtime/frontend_map_skin.inc.c#L53-L58)): `unsigned dx` ([54](../../../ports/runtime/frontend_map_skin.inc.c#L54)); `int px` ([55](../../../ports/runtime/frontend_map_skin.inc.c#L55))
- `selector_map_name` ([62–69](../../../ports/runtime/frontend_map_skin.inc.c#L62-L69)): `unsigned used` ([63](../../../ports/runtime/frontend_map_skin.inc.c#L63)); `u16 glyph[64]` ([64](../../../ports/runtime/frontend_map_skin.inc.c#L64)); `int w` ([64](../../../ports/runtime/frontend_map_skin.inc.c#L64)); `unsigned index` ([65](../../../ports/runtime/frontend_map_skin.inc.c#L65)); `int px` ([65](../../../ports/runtime/frontend_map_skin.inc.c#L65))
- `playlist_strip` ([70–73](../../../ports/runtime/frontend_map_skin.inc.c#L70-L73)): `static const unsigned art[]` ([71](../../../ports/runtime/frontend_map_skin.inc.c#L71)); `unsigned part` ([71](../../../ports/runtime/frontend_map_skin.inc.c#L71))
- `map_selector_bottom` ([74–89](../../../ports/runtime/frontend_map_skin.inc.c#L74-L89)): `unsigned i` ([75](../../../ports/runtime/frontend_map_skin.inc.c#L75)); `unsigned tile` ([78](../../../ports/runtime/frontend_map_skin.inc.c#L78))
- `selector_tile_pixel` ([92–108](../../../ports/runtime/frontend_map_skin.inc.c#L92-L108)): `unsigned tile` ([95](../../../ports/runtime/frontend_map_skin.inc.c#L95)); `unsigned terrain` ([96](../../../ports/runtime/frontend_map_skin.inc.c#L96)); `unsigned above` ([100](../../../ports/runtime/frontend_map_skin.inc.c#L100)); `unsigned at` ([104](../../../ports/runtime/frontend_map_skin.inc.c#L104)); `unsigned ink` ([106](../../../ports/runtime/frontend_map_skin.inc.c#L106))
- `selector_properties_spaced` ([112–132](../../../ports/runtime/frontend_map_skin.inc.c#L112-L132)): `static const unsigned properties[]` ([115](../../../ports/runtime/frontend_map_skin.inc.c#L115)); `unsigned counts[6]` ([117](../../../ports/runtime/frontend_map_skin.inc.c#L117)); `u8 dim_palette[32]` ([118](../../../ports/runtime/frontend_map_skin.inc.c#L118)); `const u8 *pal` ([119](../../../ports/runtime/frontend_map_skin.inc.c#L119)); `unsigned c` ([124](../../../ports/runtime/frontend_map_skin.inc.c#L124)); `int px` ([128](../../../ports/runtime/frontend_map_skin.inc.c#L128))
- `map_selector_preview` ([140–155](../../../ports/runtime/frontend_map_skin.inc.c#L140-L155)): `unsigned x` ([141](../../../ports/runtime/frontend_map_skin.inc.c#L141)); `int origin_x` ([142](../../../ports/runtime/frontend_map_skin.inc.c#L142)); `int origin_y` ([143](../../../ports/runtime/frontend_map_skin.inc.c#L143)); `int tx` ([146](../../../ports/runtime/frontend_map_skin.inc.c#L146)); `u32 ink` ([148](../../../ports/runtime/frontend_map_skin.inc.c#L148))
- `port_front_battle_background` ([159–165](../../../ports/runtime/frontend_map_skin.inc.c#L159-L165)): `unsigned i` ([160](../../../ports/runtime/frontend_map_skin.inc.c#L160))
