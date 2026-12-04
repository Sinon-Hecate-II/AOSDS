# `ports/runtime/frontend_design_co.inc.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/frontend_design_co.inc.c) · 104 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static void dc_lower_portrait(u32 *p,unsigned co,int offset)` | [15–21](../../../ports/runtime/frontend_design_co.inc.c#L15-L21) | `strtoul`, `snprintf`, `read_file`, `port_lz77`, `free`, `campaign_cells` |
| `static unsigned dc_co(void)` | [22](../../../ports/runtime/frontend_design_co.inc.c#L22) | — |
| `static int dc_available(unsigned cell)` | [23](../../../ports/runtime/frontend_design_co.inc.c#L23) | `shop_bit` |
| `static void dc_se(u32 id)` | [24](../../../ports/runtime/frontend_design_co.inc.c#L24) | `Sound_PlaySe` |
| `static int dc_rank_ready(void)` | [25](../../../ports/runtime/frontend_design_co.inc.c#L25) | `dc_co`, `port_campaign_skill_rank` |
| `static void dc_select(unsigned cell,int remember)` | [26](../../../ports/runtime/frontend_design_co.inc.c#L26) | `dc_available`, `dc_se` |
| `static int dc_open(void)` | [27–32](../../../ports/runtime/frontend_design_co.inc.c#L27-L32) | `load`, `dc_available`, `dc_co` |
| `static void dc_leave(void)` | [33](../../../ports/runtime/frontend_design_co.inc.c#L33) | `build_page` |
| `static void dc_save_answer(int yes)` | [34–38](../../../ports/runtime/frontend_design_co.inc.c#L34-L38) | `port_co_custom_progress_save`, `dc_se`, `dc_leave` |
| `static void dc_back(void)` | [39](../../../ports/runtime/frontend_design_co.inc.c#L39) | `dc_se`, `dc_leave` |
| `static void dc_confirm(void)` | [40–47](../../../ports/runtime/frontend_design_co.inc.c#L40-L47) | `dc_save_answer`, `dc_co`, `dc_se`, `dc_rank_ready` |
| `static void dc_move(int dx,int dy)` | [50–58](../../../ports/runtime/frontend_design_co.inc.c#L50-L58) | `dc_available`, `dc_select` |
| `static void dc_keys(unsigned pressed,unsigned repeat)` | [59–69](../../../ports/runtime/frontend_design_co.inc.c#L59-L69) | `dc_back`, `dc_confirm`, `dc_se`, `dc_move`, `dc_rank_ready` |
| `static void dc_click(int x,int y)` | [70–75](../../../ports/runtime/frontend_design_co.inc.c#L70-L75) | `dc_save_answer`, `dc_back`, `dc_available`, `dc_select`, `dc_confirm`, `dc_rank_ready` |
| `static void dc_layer(u32 *p,const u8 *tiles,size_t ts,const u8 *map,const u8 *pal,size_t ps,int scroll)` | [76](../../../ports/runtime/frontend_design_co.inc.c#L76) | `port_text_bg` |
| `static void dc_cursor(u32 *p,int x,int y,int w,int h)` | [77](../../../ports/runtime/frontend_design_co.inc.c#L77) | `corner` |
| `static void dc_draw_button(u32 *p,unsigned i)` | [78–82](../../../ports/runtime/frontend_design_co.inc.c#L78-L82) | `campaign_cells`, `dc_cursor` |
| `static int dc_draw(u32 *p,int upper)` | [83–100](../../../ports/runtime/frontend_design_co.inc.c#L83-L100) | `dc_co`, `wallpaper`, `mode_heading`, `extra_co_portrait_at`, `dc_layer`, `sprite`, `campaign_cells`, `extra_help`, `dc_lower_portrait`, `dc_available`, `dc_cursor`, `dc_draw_button`, `dc_rank_ready`, `back_button`, `port_front_draw_dialogue_frame`, `port_front_draw_dialogue_portrait`, `selector_map_name` |
| `unsigned port_front_design_co_id(void)` | [101](../../../ports/runtime/frontend_design_co.inc.c#L101) | `dc_co` |
| `unsigned port_front_design_co_variant(void)` | [102](../../../ports/runtime/frontend_design_co.inc.c#L102) | — |
| `int port_front_design_co_palette(void)` | [103](../../../ports/runtime/frontend_design_co.inc.c#L103) | — |
| `int port_front_design_co_save_prompt(void)` | [104](../../../ports/runtime/frontend_design_co.inc.c#L104) | — |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static const s8 design_co_grid[]` | [3](../../../ports/runtime/frontend_design_co.inc.c#L3) | `static const s8 design_co_grid[]={20,21,1,16,2,3,5,-1,4,6,17,22,9,10,18,23,7,8,19,24,26,13,27,15,12,14,25,11};` |
| `static const u8 dc_grid_y[]` | [4](../../../ports/runtime/frontend_design_co.inc.c#L4) | `static const u8 dc_grid_y[]={8,24,56,88,120,152,168};` |
| `static const u8 dc_button_x[]` | [5](../../../ports/runtime/frontend_design_co.inc.c#L5) | `static const u8 dc_button_x[]={8,38,69,100,131,162,193,224,118},dc_button_y[]={70,62,56,53,53,56,62,70,120};` |
| `static unsigned dc_cell` | [6](../../../ports/runtime/frontend_design_co.inc.c#L6) | `static unsigned dc_cell,dc_variant,dc_row_variant,dc_grid_row,dc_display_co,dc_slide;` |
| `static int dc_palette_mode` | [7](../../../ports/runtime/frontend_design_co.inc.c#L7) | `static int dc_palette_mode,dc_error,dc_ready,dc_prompt,dc_yes;` |
| `static u32 dc_changed` | [8](../../../ports/runtime/frontend_design_co.inc.c#L8) | `static u32 dc_changed;` |
| `static u8 dc_grid_tiles[1024]` | [9](../../../ports/runtime/frontend_design_co.inc.c#L9) | `static u8 dc_grid_tiles[1024],dc_grid_map[2048],dc_grid_pal[160],dc_top_map[2048],dc_palette_tiles[8192],dc_palette_map[2048],dc_palette_pal[32],dc_button…` |
| `static const u8 dc_lower_oam[]` | [13](../../../ports/runtime/frontend_design_co.inc.c#L13) | `static const u8 dc_lower_oam[]={8,0,0x80,0,0xb8,0xc1,0,0,0x80,0,0xf8,0xc1,0x40,0,0xc0,0,0xb8,0xc1,0x80,0,0xc0,0,0xf8,0xc1,0xc0,0,0x80,0x80,0x38,0x80,0,1,0…` |
| `static u8 dc_lower_body[16384]` | [14](../../../ports/runtime/frontend_design_co.inc.c#L14) | `static u8 dc_lower_body[16384];static unsigned dc_lower_key,dc_lower_size;` |
| `static unsigned dc_lower_key` | [14](../../../ports/runtime/frontend_design_co.inc.c#L14) | `static unsigned dc_lower_key,dc_lower_size;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `dc_lower_portrait` ([15–21](../../../ports/runtime/frontend_design_co.inc.c#L15-L21)): `unsigned pic` ([16](../../../ports/runtime/frontend_design_co.inc.c#L16)); `char path[64]` ([17](../../../ports/runtime/frontend_design_co.inc.c#L17)); `unsigned long file` ([17](../../../ports/runtime/frontend_design_co.inc.c#L17)); `u8 *raw` ([17](../../../ports/runtime/frontend_design_co.inc.c#L17)); `size_t size` ([17](../../../ports/runtime/frontend_design_co.inc.c#L17))
- `dc_confirm` ([40–47](../../../ports/runtime/frontend_design_co.inc.c#L40-L47)): `unsigned co` ([42](../../../ports/runtime/frontend_design_co.inc.c#L42))
- `dc_move` ([50–58](../../../ports/runtime/frontend_design_co.inc.c#L50-L58)): `unsigned row` ([52](../../../ports/runtime/frontend_design_co.inc.c#L52)); `unsigned cell` ([55](../../../ports/runtime/frontend_design_co.inc.c#L55)); `int step` ([56](../../../ports/runtime/frontend_design_co.inc.c#L56))
- `dc_keys` ([59–69](../../../ports/runtime/frontend_design_co.inc.c#L59-L69)): `int dx` ([63](../../../ports/runtime/frontend_design_co.inc.c#L63)); `unsigned old` ([65](../../../ports/runtime/frontend_design_co.inc.c#L65))
- `dc_click` ([70–75](../../../ports/runtime/frontend_design_co.inc.c#L70-L75)): `unsigned col` ([73](../../../ports/runtime/frontend_design_co.inc.c#L73)); `unsigned cell` ([73](../../../ports/runtime/frontend_design_co.inc.c#L73))
- `dc_draw_button` ([78–82](../../../ports/runtime/frontend_design_co.inc.c#L78-L82)): `unsigned off` ([79](../../../ports/runtime/frontend_design_co.inc.c#L79))
- `dc_draw` ([83–100](../../../ports/runtime/frontend_design_co.inc.c#L83-L100)): `unsigned co` ([86](../../../ports/runtime/frontend_design_co.inc.c#L86)); `int offset` ([86](../../../ports/runtime/frontend_design_co.inc.c#L86)); `unsigned row` ([89](../../../ports/runtime/frontend_design_co.inc.c#L89)); `const FactoryIcon *icon` ([89](../../../ports/runtime/frontend_design_co.inc.c#L89)); `static const u8 black[32]` ([94](../../../ports/runtime/frontend_design_co.inc.c#L94)); `unsigned id` ([94](../../../ports/runtime/frontend_design_co.inc.c#L94)); `int x` ([94](../../../ports/runtime/frontend_design_co.inc.c#L94)); `const u8 *face` ([94](../../../ports/runtime/frontend_design_co.inc.c#L94))
