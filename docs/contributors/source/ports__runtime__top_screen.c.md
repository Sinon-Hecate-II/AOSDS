# `ports/runtime/top_screen.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/top_screen.c) · 176 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static u32 ink(const u8 *p,unsigned i)` | [21](../../../ports/runtime/top_screen.c#L21) | — |
| `static void box(u32 *p,int x,int y,int w,int h,u32 colour)` | [28](../../../ports/runtime/top_screen.c#L28) | — |
| `static void draw_day_glyph(u32 *pixels,const u8 *tiles,const u8 *palette, unsigned glyph,int x)` | [29–41](../../../ports/runtime/top_screen.c#L29-L41) | `ink` |
| `void port_battle_draw_day_counter(u32 *pixels)` | [43–66](../../../ports/runtime/top_screen.c#L43-L66) | `File_UnpackTo`, `port_file_register`, `draw_day_glyph` |
| `static void summary(u32 *pixels)` | [68–87](../../../ports/runtime/top_screen.c#L68-L87) | `s32`, `box`, `MAP_TILE_TERRAIN`, `MAP_TILE_OWNER`, `port_power_draw_army_icon`, `port_power_draw_upper_number`, `port_ui_text`, `port_power_draw_upper_hud` |
| `static void survival_budget_draw(u32 *pixels)` | [88–95](../../../ports/runtime/top_screen.c#L88-L95) | `port_survival_active`, `port_survival_course_mode`, `port_survival_remaining`, `snprintf`, `box`, `port_ui_text` |
| `void port_battle_draw_top(uint32_t *pixels)` | [96–176](../../../ports/runtime/top_screen.c#L96-L176) | `int`, `Text_GetPrintWidth`, `GameFlag_IsSet`, `port_front_battle_background`, `MainLoop_GetFrameCount`, `box`, `port_battle_selected_unit_slot`, `port_battle_unit_intel`, `snprintf`, `port_ui_text`, `port_battle_draw_day_counter`, `survival_budget_draw`, `MAP_TILE_TERRAIN`, `UnitSlot_IsVisible`, `port_battle_draw_terrain_frame`, `Text_Get`, `MAP_TILE_OWNER`, `port_terrain_photo` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `unsigned glyph` | [30](../../../ports/runtime/top_screen.c#L30) | `unsigned glyph,int x)` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `ink` ([21](../../../ports/runtime/top_screen.c#L21)): `unsigned v` ([21](../../../ports/runtime/top_screen.c#L21))
- `box` ([28](../../../ports/runtime/top_screen.c#L28)): `int i` ([28](../../../ports/runtime/top_screen.c#L28))
- `draw_day_glyph` ([29–41](../../../ports/runtime/top_screen.c#L29-L41)): `const u8 *image` ([32](../../../ports/runtime/top_screen.c#L32)); `int px` ([35](../../../ports/runtime/top_screen.c#L35)); `unsigned at` ([36](../../../ports/runtime/top_screen.c#L36)); `unsigned index` ([37](../../../ports/runtime/top_screen.c#L37))
- `port_battle_draw_day_counter` ([43–66](../../../ports/runtime/top_screen.c#L43-L66)): `static u8 tiles[14*256]` ([45](../../../ports/runtime/top_screen.c#L45)); `static int ready` ([47](../../../ports/runtime/top_screen.c#L47)); `unsigned day` ([56](../../../ports/runtime/top_screen.c#L56)); `int x` ([58](../../../ports/runtime/top_screen.c#L58))
- `summary` ([68–87](../../../ports/runtime/top_screen.c#L68-L87)): `unsigned p` ([70](../../../ports/runtime/top_screen.c#L70)); `int fog` ([70](../../../ports/runtime/top_screen.c#L70)); `unsigned n` ([72](../../../ports/runtime/top_screen.c#L72)); `int top` ([72](../../../ports/runtime/top_screen.c#L72)); `unsigned i` ([74](../../../ports/runtime/top_screen.c#L74)); `int y` ([74](../../../ports/runtime/top_screen.c#L74)); `int concealed` ([75](../../../ports/runtime/top_screen.c#L75)); `unsigned x` ([78](../../../ports/runtime/top_screen.c#L78)); `unsigned t` ([78](../../../ports/runtime/top_screen.c#L78))
- `survival_budget_draw` ([88–95](../../../ports/runtime/top_screen.c#L88-L95)): `char text[40]` ([90](../../../ports/runtime/top_screen.c#L90)); `unsigned mode` ([90](../../../ports/runtime/top_screen.c#L90))
- `port_battle_draw_top` ([96–176](../../../ports/runtime/top_screen.c#L96-L176)): `static const u8 move_icons[]` ([100](../../../ports/runtime/top_screen.c#L100)); `static const u8 repair[]` ([101](../../../ports/runtime/top_screen.c#L101)); `unsigned x` ([102](../../../ports/runtime/top_screen.c#L102)); `static u8 photo[4096]` ([103](../../../ports/runtime/top_screen.c#L103)); `size_t written` ([104](../../../ports/runtime/top_screen.c#L104)); `const u8 *picture` ([105](../../../ports/runtime/top_screen.c#L105)); `MapUnit *unit` ([113](../../../ports/runtime/top_screen.c#L113)); `char health[16]` ([114](../../../ports/runtime/top_screen.c#L114)); `TerrainStats *stats` ([128](../../../ports/runtime/top_screen.c#L128)); `int visible` ([130](../../../ports/runtime/top_screen.c#L130)); `const char *name` ([136](../../../ports/runtime/top_screen.c#L136)); `unsigned t` ([142](../../../ports/runtime/top_screen.c#L142)); `unsigned offset` ([143](../../../ports/runtime/top_screen.c#L143)); `int funds` ([151](../../../ports/runtime/top_screen.c#L151)); `Player *player` ([162](../../../ports/runtime/top_screen.c#L162)); `unsigned co` ([163](../../../ports/runtime/top_screen.c#L163)); `int move` ([166](../../../ports/runtime/top_screen.c#L166))
