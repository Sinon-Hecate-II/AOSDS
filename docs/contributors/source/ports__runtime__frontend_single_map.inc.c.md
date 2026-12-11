# `ports/runtime/frontend_single_map.inc.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/frontend_single_map.inc.c) · 219 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static unsigned single_map_visible_start(void)` | [6–17](../../../ports/runtime/frontend_single_map.inc.c#L6-L17) | `versus_count`, `versus_start` |
| `static int single_map_track_hit(int x,int y)` | [19–23](../../../ports/runtime/frontend_single_map.inc.c#L19-L23) | — |
| `static unsigned single_map_thumb_height(unsigned count)` | [28–33](../../../ports/runtime/frontend_single_map.inc.c#L28-L33) | — |
| `static void single_map_scroll_to(int y)` | [35–47](../../../ports/runtime/frontend_single_map.inc.c#L35-L47) | `versus_count`, `single_map_visible_start`, `versus_start`, `single_map_thumb_height` |
| `static void single_map_scroll_begin(int y)` | [49–62](../../../ports/runtime/frontend_single_map.inc.c#L49-L62) | `versus_count`, `single_map_visible_start`, `single_map_thumb_height`, `single_map_scroll_to` |
| `static void single_map_blit(u32 *pixels,const u32 *source, int sx,int sy,unsigned sw,unsigned sh, int dx,int dy,unsigned dw,unsigned dh)` | [66–75](../../../ports/runtime/frontend_single_map.inc.c#L66-L75) | — |
| `static void single_map_category_arrow(u32 *pixels,int x,int y,int right)` | [79–88](../../../ports/runtime/frontend_single_map.inc.c#L79-L88) | `colour` |
| `static void single_map_title(u32 *pixels)` | [92–102](../../../ports/runtime/frontend_single_map.inc.c#L92-L102) | `Text_Get`, `sprite` |
| `static void single_map_category(u32 *pixels)` | [104–112](../../../ports/runtime/frontend_single_map.inc.c#L104-L112) | `selector_window`, `memset`, `playlist_strip`, `single_map_blit`, `single_map_category_arrow` |
| `static void single_map_track(u32 *pixels,unsigned first,unsigned count)` | [117–131](../../../ports/runtime/frontend_single_map.inc.c#L117-L131) | `single_map_thumb_height` |
| `static int single_map_list_begin(u32 *pixels)` | [133–138](../../../ports/runtime/frontend_single_map.inc.c#L133-L138) | `selector_window`, `port_text_bg` |
| `static void single_map_draw_row(u32 *pixels,unsigned row,const VersusMap *map, int selected,int unlocked)` | [140–159](../../../ports/runtime/frontend_single_map.inc.c#L140-L159) | `single_map_blit`, `selector_map_name`, `port_versus_map_name`, `corner` |
| `static int single_map_list(u32 *pixels)` | [160–171](../../../ports/runtime/frontend_single_map.inc.c#L160-L171) | `versus_count`, `versus_start`, `single_map_visible_start`, `single_map_list_begin`, `single_map_draw_row`, `single_map_track` |
| `static void single_map_preview_area(u32 *pixels,const VersusMap *map, int area_x,int area_y,unsigned area_w,unsigned area_h)` | [176–192](../../../ports/runtime/frontend_single_map.inc.c#L176-L192) | `selector_tile_pixel` |
| `static void single_map_preview(u32 *pixels,const VersusMap *map)` | [194–197](../../../ports/runtime/frontend_single_map.inc.c#L194-L197) | `single_map_preview_area` |
| `static int single_map_draw(u32 *pixels)` | [199–219](../../../ports/runtime/frontend_single_map.inc.c#L199-L219) | `map_background`, `single_map_title`, `single_map_category`, `single_map_list`, `selector_window`, `selector_properties_spaced`, `single_map_preview`, `sprite`, `back_button` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static int single_map_drag_anchor` | [27](../../../ports/runtime/frontend_single_map.inc.c#L27) | `static int single_map_drag_anchor;` |
| `int sx` | [67](../../../ports/runtime/frontend_single_map.inc.c#L67) | `int sx,int sy,unsigned sw,unsigned sh,` |
| `int dx` | [68](../../../ports/runtime/frontend_single_map.inc.c#L68) | `int dx,int dy,unsigned dw,unsigned dh)` |
| `int selected` | [141](../../../ports/runtime/frontend_single_map.inc.c#L141) | `int selected,int unlocked)` |
| `int area_x` | [177](../../../ports/runtime/frontend_single_map.inc.c#L177) | `int area_x,int area_y,unsigned area_w,unsigned area_h)` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `single_map_visible_start` ([6–17](../../../ports/runtime/frontend_single_map.inc.c#L6-L17)): `unsigned count` ([8](../../../ports/runtime/frontend_single_map.inc.c#L8)); `unsigned selected` ([9](../../../ports/runtime/frontend_single_map.inc.c#L9)); `unsigned limit` ([10](../../../ports/runtime/frontend_single_map.inc.c#L10))
- `single_map_thumb_height` ([28–33](../../../ports/runtime/frontend_single_map.inc.c#L28-L33)): `const unsigned height` ([30](../../../ports/runtime/frontend_single_map.inc.c#L30)); `unsigned thumb` ([31](../../../ports/runtime/frontend_single_map.inc.c#L31))
- `single_map_scroll_to` ([35–47](../../../ports/runtime/frontend_single_map.inc.c#L35-L47)): `unsigned count` ([37](../../../ports/runtime/frontend_single_map.inc.c#L37)); `unsigned limit` ([38](../../../ports/runtime/frontend_single_map.inc.c#L38)); `unsigned row` ([39](../../../ports/runtime/frontend_single_map.inc.c#L39)); `int travel` ([40](../../../ports/runtime/frontend_single_map.inc.c#L40)); `int offset` ([41](../../../ports/runtime/frontend_single_map.inc.c#L41))
- `single_map_scroll_begin` ([49–62](../../../ports/runtime/frontend_single_map.inc.c#L49-L62)): `unsigned count` ([51](../../../ports/runtime/frontend_single_map.inc.c#L51)); `unsigned thumb` ([52](../../../ports/runtime/frontend_single_map.inc.c#L52)); `unsigned travel` ([53](../../../ports/runtime/frontend_single_map.inc.c#L53)); `unsigned top` ([54](../../../ports/runtime/frontend_single_map.inc.c#L54)); `int offset` ([55](../../../ports/runtime/frontend_single_map.inc.c#L55))
- `single_map_blit` ([66–75](../../../ports/runtime/frontend_single_map.inc.c#L66-L75)): `u32 ink` ([71](../../../ports/runtime/frontend_single_map.inc.c#L71)); `int px` ([72](../../../ports/runtime/frontend_single_map.inc.c#L72))
- `single_map_category_arrow` ([79–88](../../../ports/runtime/frontend_single_map.inc.c#L79-L88)): `const u8 *tiles` ([81](../../../ports/runtime/frontend_single_map.inc.c#L81)); `unsigned sx` ([83](../../../ports/runtime/frontend_single_map.inc.c#L83)); `unsigned at` ([84](../../../ports/runtime/frontend_single_map.inc.c#L84)); `unsigned ink` ([85](../../../ports/runtime/frontend_single_map.inc.c#L85))
- `single_map_title` ([92–102](../../../ports/runtime/frontend_single_map.inc.c#L92-L102)): `const char *text` ([94](../../../ports/runtime/frontend_single_map.inc.c#L94)); `int x` ([95](../../../ports/runtime/frontend_single_map.inc.c#L95)); `unsigned ch` ([97](../../../ports/runtime/frontend_single_map.inc.c#L97)); `unsigned glyph` ([98](../../../ports/runtime/frontend_single_map.inc.c#L98))
- `single_map_track` ([117–131](../../../ports/runtime/frontend_single_map.inc.c#L117-L131)): `const unsigned height` ([119](../../../ports/runtime/frontend_single_map.inc.c#L119)); `const unsigned thumb` ([120](../../../ports/runtime/frontend_single_map.inc.c#L120)); `const unsigned top` ([121](../../../ports/runtime/frontend_single_map.inc.c#L121)); `const u32 white` ([122](../../../ports/runtime/frontend_single_map.inc.c#L122)); `const u32 shadow` ([123](../../../ports/runtime/frontend_single_map.inc.c#L123)); `const u32 red` ([124](../../../ports/runtime/frontend_single_map.inc.c#L124)); `u32 ink` ([126](../../../ports/runtime/frontend_single_map.inc.c#L126))
- `single_map_draw_row` ([140–159](../../../ports/runtime/frontend_single_map.inc.c#L140-L159)): `int y` ([143](../../../ports/runtime/frontend_single_map.inc.c#L143)); `unsigned flag_byte` ([147](../../../ports/runtime/frontend_single_map.inc.c#L147)); `int marked` ([148](../../../ports/runtime/frontend_single_map.inc.c#L148)); `int x` ([154](../../../ports/runtime/frontend_single_map.inc.c#L154))
- `single_map_list` ([160–171](../../../ports/runtime/frontend_single_map.inc.c#L160-L171)): `unsigned count` ([162](../../../ports/runtime/frontend_single_map.inc.c#L162)); `unsigned index` ([165](../../../ports/runtime/frontend_single_map.inc.c#L165))
- `single_map_preview_area` ([176–192](../../../ports/runtime/frontend_single_map.inc.c#L176-L192)): `unsigned source_w` ([179](../../../ports/runtime/frontend_single_map.inc.c#L179)); `unsigned width` ([180](../../../ports/runtime/frontend_single_map.inc.c#L180)); `int ox` ([186](../../../ports/runtime/frontend_single_map.inc.c#L186)); `unsigned sx` ([188](../../../ports/runtime/frontend_single_map.inc.c#L188)); `u32 ink` ([189](../../../ports/runtime/frontend_single_map.inc.c#L189))
- `single_map_draw` ([199–219](../../../ports/runtime/frontend_single_map.inc.c#L199-L219)): `const VersusMap *map` ([201](../../../ports/runtime/frontend_single_map.inc.c#L201)); `unsigned tile` ([213](../../../ports/runtime/frontend_single_map.inc.c#L213))
