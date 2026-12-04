# `ports/runtime/frontend_history.inc.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/frontend_history.inc.c) · 209 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static int history_load(void)` | [110–123](../../../ports/runtime/frontend_history.inc.c#L110-L123) | `read_file`, `memset`, `HISTORY_UNPACK`, `memcpy`, `free` |
| `static unsigned history_count(void)` | [124](../../../ports/runtime/frontend_history.inc.c#L124) | — |
| `static unsigned history_page_count(void)` | [126](../../../ports/runtime/frontend_history.inc.c#L126) | `history_count` |
| `static unsigned history_rows(void)` | [127](../../../ports/runtime/frontend_history.inc.c#L127) | `history_count` |
| `static unsigned history_index(void)` | [128](../../../ports/runtime/frontend_history.inc.c#L128) | — |
| `static u32 history_value(unsigned i)` | [129](../../../ports/runtime/frontend_history.inc.c#L129) | `memcpy`, `offsetof` |
| `static unsigned history_earned(void)` | [130](../../../ports/runtime/frontend_history.inc.c#L130) | `history_value` |
| `static void history_clamp(void)` | [131](../../../ports/runtime/frontend_history.inc.c#L131) | `history_rows` |
| `static void history_page(int dir)` | [132](../../../ports/runtime/frontend_history.inc.c#L132) | `history_page_count`, `history_clamp` |
| `static void history_switch(unsigned tab)` | [133](../../../ports/runtime/frontend_history.inc.c#L133) | `history_clamp` |
| `static int history_open(void)` | [134](../../../ports/runtime/frontend_history.inc.c#L134) | `history_load`, `memset` |
| `static void history_leave(void)` | [135](../../../ports/runtime/frontend_history.inc.c#L135) | `build_page` |
| `static void history_keys(unsigned pressed,unsigned repeat)` | [136–146](../../../ports/runtime/frontend_history.inc.c#L136-L146) | `history_leave`, `history_rows`, `history_switch`, `history_page` |
| `static void history_click(int x,int y)` | [147–152](../../../ports/runtime/frontend_history.inc.c#L147-L152) | `history_switch`, `history_leave`, `history_page`, `history_rows` |
| `unsigned port_front_history_tab(void)` | [153](../../../ports/runtime/frontend_history.inc.c#L153) | — |
| `unsigned port_front_history_page(void)` | [154](../../../ports/runtime/frontend_history.inc.c#L154) | — |
| `unsigned port_front_history_cell(void)` | [155](../../../ports/runtime/frontend_history.inc.c#L155) | — |
| `static void history_blit_map(u32 *pixels,int upper)` | [156–159](../../../ports/runtime/frontend_history.inc.c#L156-L159) | `port_text_bg` |
| `static void history_fill(u32 *p,int x,int y,int w,int h,u32 c)` | [160](../../../ports/runtime/frontend_history.inc.c#L160) | — |
| `static void history_digit(u32 *p,int x,int y,unsigned digit)` | [161](../../../ports/runtime/frontend_history.inc.c#L161) | `sprite` |
| `static void history_draw_value(u32 *p,unsigned i,int y)` | [162–171](../../../ports/runtime/frontend_history.inc.c#L162-L171) | `history_value`, `result_stats_number`, `selector_map_name`, `history_digit` |
| `static int history_draw(u32 *pixels,int upper)` | [172–209](../../../ports/runtime/frontend_history.inc.c#L172-L209) | `wallpaper`, `history_blit_map`, `mode_heading`, `history_earned`, `sprite`, `selector_map_name`, `Text_Get`, `result_stats_number`, `history_fill`, `history_index`, `history_value`, `port_ui_text`, `memcpy`, `history_rows`, `design_unit_icon_tiles`, `history_draw_value`, `corner`, `selector_number` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static const unsigned history_starts[]` | [106](../../../ports/runtime/frontend_history.inc.c#L106) | `static const unsigned history_starts[]={0,43,68,93,100};` |
| `static unsigned history_tab` | [107](../../../ports/runtime/frontend_history.inc.c#L107) | `static unsigned history_tab,history_pages[4],history_row,history_col;` |
| `static u8 history_tabs[4096]` | [108](../../../ports/runtime/frontend_history.inc.c#L108) | `static u8 history_tabs[4096],history_item_tiles[768],history_item_palette[32],history_upper_tiles[4096],history_upper_obj[17920],history_upper_pal[160],hi…` |
| `static int history_loaded` | [109](../../../ports/runtime/frontend_history.inc.c#L109) | `static int history_loaded;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `history_load` ([110–123](../../../ports/runtime/frontend_history.inc.c#L110-L123)): `u8 *res` ([111](../../../ports/runtime/frontend_history.inc.c#L111)); `size_t rs` ([111](../../../ports/runtime/frontend_history.inc.c#L111)); `int result` ([111](../../../ports/runtime/frontend_history.inc.c#L111))
- `history_rows` ([127](../../../ports/runtime/frontend_history.inc.c#L127)): `unsigned n` ([127](../../../ports/runtime/frontend_history.inc.c#L127))
- `history_value` ([129](../../../ports/runtime/frontend_history.inc.c#L129)): `u32 v` ([129](../../../ports/runtime/frontend_history.inc.c#L129))
- `history_earned` ([130](../../../ports/runtime/frontend_history.inc.c#L130)): `unsigned n` ([130](../../../ports/runtime/frontend_history.inc.c#L130)); `u32 v` ([130](../../../ports/runtime/frontend_history.inc.c#L130))
- `history_page` ([132](../../../ports/runtime/frontend_history.inc.c#L132)): `unsigned n` ([132](../../../ports/runtime/frontend_history.inc.c#L132))
- `history_click` ([147–152](../../../ports/runtime/frontend_history.inc.c#L147-L152)): `unsigned row` ([151](../../../ports/runtime/frontend_history.inc.c#L151))
- `history_draw_value` ([162–171](../../../ports/runtime/frontend_history.inc.c#L162-L171)): `u32 v` ([163](../../../ports/runtime/frontend_history.inc.c#L163)); `unsigned sec` ([164](../../../ports/runtime/frontend_history.inc.c#L164))
- `history_draw` ([172–209](../../../ports/runtime/frontend_history.inc.c#L172-L209)): `unsigned earned` ([176](../../../ports/runtime/frontend_history.inc.c#L176)); `unsigned level` ([176](../../../ports/runtime/frontend_history.inc.c#L176)); `const u8 *pal` ([182](../../../ports/runtime/frontend_history.inc.c#L182)); `const u8 *tiles` ([182](../../../ports/runtime/frontend_history.inc.c#L182)); `unsigned i` ([186](../../../ports/runtime/frontend_history.inc.c#L186)); `const u8 *text` ([187](../../../ports/runtime/frontend_history.inc.c#L187)); `char line[80]` ([187](../../../ports/runtime/frontend_history.inc.c#L187)); `unsigned n` ([187](../../../ports/runtime/frontend_history.inc.c#L187)); `u8 dim[32]` ([192](../../../ports/runtime/frontend_history.inc.c#L192)); `unsigned c` ([192](../../../ports/runtime/frontend_history.inc.c#L192)); `int y` ([193](../../../ports/runtime/frontend_history.inc.c#L193)); `unsigned i` ([193](../../../ports/runtime/frontend_history.inc.c#L193)); `const struct HistoryEntry *e` ([196](../../../ports/runtime/frontend_history.inc.c#L196)); `int x` ([196](../../../ports/runtime/frontend_history.inc.c#L196)); `const u8 *tiles` ([197](../../../ports/runtime/frontend_history.inc.c#L197)); `extern u16 gArmyPalettes[][16]` ([197](../../../ports/runtime/frontend_history.inc.c#L197)); `unsigned width` ([199](../../../ports/runtime/frontend_history.inc.c#L199)); `u32 v` ([199](../../../ports/runtime/frontend_history.inc.c#L199)); +1 more candidates in source
