# `ports/runtime/frontend_combat_mode.inc.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/frontend_combat_mode.inc.c) · 126 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static unsigned cm_unlocks(void)` | [23](../../../ports/runtime/frontend_combat_mode.inc.c#L23) | `GameFlag_IsSet` |
| `static const char *cm_text(u32 id,const char *fallback)` | [24](../../../ports/runtime/frontend_combat_mode.inc.c#L24) | `Text_Get` |
| `static int cm_unpack(const u8 *src,size_t len,size_t off,u8 *dst,size_t cap,size_t expect)` | [25](../../../ports/runtime/frontend_combat_mode.inc.c#L25) | `memset`, `port_lz77` |
| `static int cm_load_menu(void)` | [26–36](../../../ports/runtime/frontend_combat_mode.inc.c#L26-L36) | `read_file`, `cm_unpack`, `memcpy`, `free`, `load` |
| `static int cm_open(unsigned difficulty,unsigned return_page)` | [37](../../../ports/runtime/frontend_combat_mode.inc.c#L37) | `cm_load_menu`, `port_cm_reset` |
| `static int cm_manual_open(void)` | [38–41](../../../ports/runtime/frontend_combat_mode.inc.c#L38-L41) | `read_file`, `cm_unpack`, `memcpy`, `free` |
| `static void cm_leave(void)` | [42](../../../ports/runtime/frontend_combat_mode.inc.c#L42) | `build_page` |
| `static int cm_load_map(unsigned index)` | [43–49](../../../ports/runtime/frontend_combat_mode.inc.c#L43-L49) | `snprintf`, `read_file`, `port_lz77`, `port_cm_map_decode`, `free`, `load` |
| `static void cm_finish(void)` | [50](../../../ports/runtime/frontend_combat_mode.inc.c#L50) | `port_cm_ready`, `cm_load_map`, `port_diagnostic`, `ca_begin` |
| `static int cm_can_resume(void)` | [51](../../../ports/runtime/frontend_combat_mode.inc.c#L51) | `port_combat_checkpoint_read` |
| `static int cm_resume(void)` | [52–55](../../../ports/runtime/frontend_combat_mode.inc.c#L52-L55) | `port_combat_checkpoint_read`, `cm_load_menu`, `port_cm_checkpoint_decode`, `cm_finish` |
| `static void cm_back(void)` | [56](../../../ports/runtime/frontend_combat_mode.inc.c#L56) | `port_cm_refund`, `cm_leave` |
| `static void cm_keys(unsigned pressed,unsigned repeat)` | [57–65](../../../ports/runtime/frontend_combat_mode.inc.c#L57-L65) | `ca_keys`, `cm_leave`, `cm_back`, `cm_unlocks`, `port_cm_move`, `port_cm_buy`, `cm_finish` |
| `static void cm_click(int x,int y)` | [66–73](../../../ports/runtime/frontend_combat_mode.inc.c#L66-L73) | `ca_click`, `cm_back`, `port_cm_co_available`, `cm_unlocks`, `port_cm_select`, `cm_finish`, `port_cm_refund`, `port_cm_buy` |
| `static int cm_layer(u32 *p,const u8 *tiles,size_t ts,const u8 *map,const u8 *pal)` | [74](../../../ports/runtime/frontend_combat_mode.inc.c#L74) | `port_text_bg` |
| `static void cm_lines(u32 *p,int x,int y,unsigned width,unsigned rows,const char *s)` | [75](../../../ports/runtime/frontend_combat_mode.inc.c#L75) | `selector_map_name` |
| `static void cm_face(u32 *p,unsigned slot,int x,int y,int locked)` | [76](../../../ports/runtime/frontend_combat_mode.inc.c#L76) | `sprite` |
| `static void cm_unit_icon(u32 *p,int x,int y,unsigned kind)` | [77](../../../ports/runtime/frontend_combat_mode.inc.c#L77) | `sprite` |
| `static void cm_cursor(u32 *p,int x,int y,int w,int h)` | [78](../../../ports/runtime/frontend_combat_mode.inc.c#L78) | `corner` |
| `static int cm_draw_manual(u32 *p,int upper)` | [79–82](../../../ports/runtime/frontend_combat_mode.inc.c#L79-L82) | `mode_heading`, `selector_window`, `cm_lines`, `Text_Get`, `sprite`, `back_button` |
| `static void cm_draw_preview_map(u32 *p)` | [83–87](../../../ports/runtime/frontend_combat_mode.inc.c#L83-L87) | `ARRAY_COUNT`, `colour` |
| `static void cm_draw_roster(u32 *p,int x,int y)` | [88](../../../ports/runtime/frontend_combat_mode.inc.c#L88) | `cm_unit_icon` |
| `static void cm_shop_picture(u32 *p)` | [99–105](../../../ports/runtime/frontend_combat_mode.inc.c#L99-L105) | `sprite` |
| `static void cm_name(u32 *p,unsigned co,int x,int y)` | [106](../../../ports/runtime/frontend_combat_mode.inc.c#L106) | `campaign_cells` |
| `static void cm_right_number(u32 *p,int x,int y,unsigned value,int grey)` | [107](../../../ports/runtime/frontend_combat_mode.inc.c#L107) | `snprintf`, `strlen`, `selector_map_name` |
| `static void cm_help_band(u32 *p,const char *text)` | [108](../../../ports/runtime/frontend_combat_mode.inc.c#L108) | `shop_box`, `port_ui_text` |
| `static void cm_roster_dots(u32 *p)` | [109](../../../ports/runtime/frontend_combat_mode.inc.c#L109) | — |
| `static int cm_draw(u32 *p,int upper)` | [111–126](../../../ports/runtime/frontend_combat_mode.inc.c#L111-L126) | `ca_draw`, `wallpaper`, `cm_draw_manual`, `mode_heading`, `cm_draw_preview_map`, `selector_window`, `selector_map_name`, `cm_face`, `cm_draw_roster`, `snprintf`, `back_button`, `cm_layer`, `read_file`, `port_lz77`, `free`, `campaign_cells`, `extra_bar`, `shop_box` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static enum CmPage cm_page` | [10](../../../ports/runtime/frontend_combat_mode.inc.c#L10) | `static enum CmPage cm_page;` |
| `static PortCombatSetup cm_setup` | [11](../../../ports/runtime/frontend_combat_mode.inc.c#L11) | `static PortCombatSetup cm_setup;` |
| `static PortCombatMap cm_map` | [12](../../../ports/runtime/frontend_combat_mode.inc.c#L12) | `static PortCombatMap cm_map;` |
| `static unsigned cm_difficulty` | [13](../../../ports/runtime/frontend_combat_mode.inc.c#L13) | `static unsigned cm_difficulty,cm_shop_kind,cm_return_page,cm_stage;` |
| `static uint32_t cm_dead` | [14](../../../ports/runtime/frontend_combat_mode.inc.c#L14) | `static uint32_t cm_dead;` |
| `static int cm_result_saved` | [15](../../../ports/runtime/frontend_combat_mode.inc.c#L15) | `static int cm_result_saved;` |
| `static int cm_menu_loaded` | [16](../../../ports/runtime/frontend_combat_mode.inc.c#L16) | `static int cm_menu_loaded,cm_manual_loaded,cm_map_error;` |
| `static u8 cm_top_map[2048]` | [17](../../../ports/runtime/frontend_combat_mode.inc.c#L17) | `static u8 cm_top_map[2048],cm_shop_map[2048],cm_co_map[2048];` |
| `static u8 cm_co_tiles[1408]` | [18](../../../ports/runtime/frontend_combat_mode.inc.c#L18) | `static u8 cm_co_tiles[1408],cm_co_palette[32],cm_unit_icons[640],cm_unit_palette[32];` |
| `static u8 cm_shop_art[8704]` | [19](../../../ports/runtime/frontend_combat_mode.inc.c#L19) | `static u8 cm_shop_art[8704],cm_shop_pal[96],cm_star[32],cm_power_icon[128],cm_icon_pal[32];` |
| `static u8 cm_manual_icons[640]` | [20](../../../ports/runtime/frontend_combat_mode.inc.c#L20) | `static u8 cm_manual_icons[640],cm_manual_palette[32],cm_terrain[1024];` |
| `static const unsigned cm_cos[]` | [21](../../../ports/runtime/frontend_combat_mode.inc.c#L21) | `static const unsigned cm_cos[]={CO_ANDY,CO_MAX,CO_SAMI,CO_FLAK,CO_LASH,CO_ADDER,CO_HAWKE};` |
| `static const u32 cm_unit_text[]` | [22](../../../ports/runtime/frontend_combat_mode.inc.c#L22) | `static const u32 cm_unit_text[]={0xc0000001,0xc0000005,0xc0000004,0xc0000007};` |
| `static const u16 cm_shop_cells[8][5][3]` | [91](../../../ports/runtime/frontend_combat_mode.inc.c#L91) | `static const u16 cm_shop_cells[8][5][3]={` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `cm_unlocks` ([23](../../../ports/runtime/frontend_combat_mode.inc.c#L23)): `unsigned mask` ([23](../../../ports/runtime/frontend_combat_mode.inc.c#L23))
- `cm_text` ([24](../../../ports/runtime/frontend_combat_mode.inc.c#L24)): `const char *s` ([24](../../../ports/runtime/frontend_combat_mode.inc.c#L24))
- `cm_unpack` ([25](../../../ports/runtime/frontend_combat_mode.inc.c#L25)): `size_t n` ([25](../../../ports/runtime/frontend_combat_mode.inc.c#L25))
- `cm_load_menu` ([26–36](../../../ports/runtime/frontend_combat_mode.inc.c#L26-L36)): `u8 *res` ([27](../../../ports/runtime/frontend_combat_mode.inc.c#L27)); `size_t len` ([27](../../../ports/runtime/frontend_combat_mode.inc.c#L27)); `int fail` ([29](../../../ports/runtime/frontend_combat_mode.inc.c#L29)); `u8 *icons` ([32](../../../ports/runtime/frontend_combat_mode.inc.c#L32)); `size_t iconlen` ([32](../../../ports/runtime/frontend_combat_mode.inc.c#L32))
- `cm_manual_open` ([38–41](../../../ports/runtime/frontend_combat_mode.inc.c#L38-L41)): `u8 *res` ([39](../../../ports/runtime/frontend_combat_mode.inc.c#L39)); `size_t len` ([39](../../../ports/runtime/frontend_combat_mode.inc.c#L39)); `int fail` ([39](../../../ports/runtime/frontend_combat_mode.inc.c#L39))
- `cm_load_map` ([43–49](../../../ports/runtime/frontend_combat_mode.inc.c#L43-L49)): `u8 *raw` ([44](../../../ports/runtime/frontend_combat_mode.inc.c#L44)); `size_t len` ([44](../../../ports/runtime/frontend_combat_mode.inc.c#L44)); `char path[40]` ([44](../../../ports/runtime/frontend_combat_mode.inc.c#L44)); `int fail` ([46](../../../ports/runtime/frontend_combat_mode.inc.c#L46))
- `cm_can_resume` ([51](../../../ports/runtime/frontend_combat_mode.inc.c#L51)): `u8 raw[24]` ([51](../../../ports/runtime/frontend_combat_mode.inc.c#L51))
- `cm_resume` ([52–55](../../../ports/runtime/frontend_combat_mode.inc.c#L52-L55)): `u8 raw[24]` ([53](../../../ports/runtime/frontend_combat_mode.inc.c#L53))
- `cm_keys` ([57–65](../../../ports/runtime/frontend_combat_mode.inc.c#L57-L65)): `unsigned mask` ([62](../../../ports/runtime/frontend_combat_mode.inc.c#L62))
- `cm_click` ([66–73](../../../ports/runtime/frontend_combat_mode.inc.c#L66-L73)): `unsigned slot` ([69](../../../ports/runtime/frontend_combat_mode.inc.c#L69))
- `cm_lines` ([75](../../../ports/runtime/frontend_combat_mode.inc.c#L75)): `char line[128]` ([75](../../../ports/runtime/frontend_combat_mode.inc.c#L75)); `unsigned n` ([75](../../../ports/runtime/frontend_combat_mode.inc.c#L75)); `unsigned ch` ([75](../../../ports/runtime/frontend_combat_mode.inc.c#L75))
- `cm_face` ([76](../../../ports/runtime/frontend_combat_mode.inc.c#L76)): `unsigned co` ([76](../../../ports/runtime/frontend_combat_mode.inc.c#L76)); `static const u8 black[32]` ([76](../../../ports/runtime/frontend_combat_mode.inc.c#L76)); `const u8 *face` ([76](../../../ports/runtime/frontend_combat_mode.inc.c#L76))
- `cm_unit_icon` ([77](../../../ports/runtime/frontend_combat_mode.inc.c#L77)): `unsigned index` ([77](../../../ports/runtime/frontend_combat_mode.inc.c#L77))
- `cm_draw_preview_map` ([83–87](../../../ports/runtime/frontend_combat_mode.inc.c#L83-L87)): `int ox` ([84](../../../ports/runtime/frontend_combat_mode.inc.c#L84)); `unsigned code` ([85](../../../ports/runtime/frontend_combat_mode.inc.c#L85)); `unsigned at` ([85](../../../ports/runtime/frontend_combat_mode.inc.c#L85)); `unsigned ink` ([86](../../../ports/runtime/frontend_combat_mode.inc.c#L86)); `int dx` ([86](../../../ports/runtime/frontend_combat_mode.inc.c#L86))
- `cm_draw_roster` ([88](../../../ports/runtime/frontend_combat_mode.inc.c#L88)): `unsigned kind` ([88](../../../ports/runtime/frontend_combat_mode.inc.c#L88))
- `cm_shop_picture` ([99–105](../../../ports/runtime/frontend_combat_mode.inc.c#L99-L105)): `static const u8 ids[2][4]` ([100](../../../ports/runtime/frontend_combat_mode.inc.c#L100)); `static const u8 widths[3][4]` ([101](../../../ports/runtime/frontend_combat_mode.inc.c#L101)); `unsigned id` ([102](../../../ports/runtime/frontend_combat_mode.inc.c#L102)); `const u16 *c` ([103](../../../ports/runtime/frontend_combat_mode.inc.c#L103)); `unsigned shape` ([103](../../../ports/runtime/frontend_combat_mode.inc.c#L103))
- `cm_right_number` ([107](../../../ports/runtime/frontend_combat_mode.inc.c#L107)): `char text[12]` ([107](../../../ports/runtime/frontend_combat_mode.inc.c#L107)); `int w` ([107](../../../ports/runtime/frontend_combat_mode.inc.c#L107))
- `cm_roster_dots` ([109](../../../ports/runtime/frontend_combat_mode.inc.c#L109)): `int x` ([109](../../../ports/runtime/frontend_combat_mode.inc.c#L109))
- `cm_draw` ([111–126](../../../ports/runtime/frontend_combat_mode.inc.c#L111-L126)): `unsigned co` ([113](../../../ports/runtime/frontend_combat_mode.inc.c#L113)); `char summary[64]` ([115](../../../ports/runtime/frontend_combat_mode.inc.c#L115)); `char path[64]` ([116](../../../ports/runtime/frontend_combat_mode.inc.c#L116)); `u8 *data` ([116](../../../ports/runtime/frontend_combat_mode.inc.c#L116)); `size_t len` ([116](../../../ports/runtime/frontend_combat_mode.inc.c#L116)); `unsigned mask` ([117](../../../ports/runtime/frontend_combat_mode.inc.c#L117)); `int x` ([117](../../../ports/runtime/frontend_combat_mode.inc.c#L117)); `int y` ([120](../../../ports/runtime/frontend_combat_mode.inc.c#L120)); `static const char *stats[]` ([122](../../../ports/runtime/frontend_combat_mode.inc.c#L122)); `static const u8 ratings[4][4]` ([122](../../../ports/runtime/frontend_combat_mode.inc.c#L122))
