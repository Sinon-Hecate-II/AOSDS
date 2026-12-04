# `ports/runtime/frontend_war_room.inc.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/frontend_war_room.inc.c) · 221 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static int war_load(void)` | [10–20](../../../ports/runtime/frontend_war_room.inc.c#L10-L20) | `load`, `read_file`, `port_lz77`, `memcpy`, `free` |
| `static const VersusMap *war_selected(void)` | [21](../../../ports/runtime/frontend_war_room.inc.c#L21) | — |
| `static int war_unlocked(unsigned id)` | [22–27](../../../ports/runtime/frontend_war_room.inc.c#L22-L27) | — |
| `static int war_open(void)` | [28–40](../../../ports/runtime/frontend_war_room.inc.c#L28-L40) | `war_load`, `memset` |
| `unsigned port_front_war_map(void)` | [41](../../../ports/runtime/frontend_war_room.inc.c#L41) | `war_selected` |
| `unsigned port_front_war_list(void)` | [42](../../../ports/runtime/frontend_war_room.inc.c#L42) | — |
| `unsigned port_front_war_table(void)` | [43](../../../ports/runtime/frontend_war_room.inc.c#L43) | — |
| `unsigned port_front_war_count(void)` | [44](../../../ports/runtime/frontend_war_room.inc.c#L44) | — |
| `unsigned port_front_war_position(void)` | [45](../../../ports/runtime/frontend_war_room.inc.c#L45) | — |
| `static void war_page(int delta)` | [46–50](../../../ports/runtime/frontend_war_room.inc.c#L46-L50) | — |
| `static void war_row(int delta)` | [51–54](../../../ports/runtime/frontend_war_room.inc.c#L51-L54) | — |
| `static void war_confirm(void)` | [55–66](../../../ports/runtime/frontend_war_room.inc.c#L55-L66) | `war_selected`, `war_unlocked`, `port_war_second_map` |
| `void port_front_war_return(void)` | [67–70](../../../ports/runtime/frontend_war_room.inc.c#L67-L70) | `war_open`, `build_page`, `port_input_init` |
| `void port_front_war_save_choice(u32 *p,int no)` | [71–76](../../../ports/runtime/frontend_war_room.inc.c#L71-L76) | `Text_Get`, `port_ui_text`, `MainLoop_GetFrameCount`, `sprite` |
| `static void war_leave(void)` | [77](../../../ports/runtime/frontend_war_room.inc.c#L77) | `build_page` |
| `static void war_keys(unsigned pressed,unsigned repeat)` | [78–90](../../../ports/runtime/frontend_war_room.inc.c#L78-L90) | `war_leave`, `war_row`, `war_page`, `war_confirm` |
| `static void war_click(int x,int y)` | [91–104](../../../ports/runtime/frontend_war_room.inc.c#L91-L104) | `war_leave`, `war_page`, `war_confirm` |
| `static void war_strip(u32 *p,int centre,int y,unsigned art)` | [105–107](../../../ports/runtime/frontend_war_room.inc.c#L105-L107) | `sprite` |
| `static void war_face(u32 *p,int x,int y,unsigned co,int flip)` | [108–120](../../../ports/runtime/frontend_war_room.inc.c#L108-L120) | `port_co_small_face`, `sprite`, `colour` |
| `static const WarRoomRecord *war_record(unsigned id,unsigned place)` | [121](../../../ports/runtime/frontend_war_room.inc.c#L121) | — |
| `static void war_rank(u32 *p,int x,int y,unsigned score)` | [122–126](../../../ports/runtime/frontend_war_room.inc.c#L122-L126) | `sprite` |
| `static void war_number(u32 *p,int x,int y,unsigned n)` | [127–129](../../../ports/runtime/frontend_war_room.inc.c#L127-L129) | `selector_icon` |
| `static int war_draw(u32 *p,int upper)` | [130–161](../../../ports/runtime/frontend_war_room.inc.c#L130-L161) | `war_selected`, `map_selector_preview`, `war_unlocked`, `sprite`, `war_face`, `map_background`, `port_text_bg`, `war_strip`, `selector_icon`, `war_record`, `war_number`, `selector_map_name`, `Text_Get`, `war_rank`, `corner`, `selector_number`, `back_button`, `selector_window` |
| `static unsigned war_co_at(unsigned slot)` | [166](../../../ports/runtime/frontend_war_room.inc.c#L166) | — |
| `static int war_co_pickable(unsigned slot)` | [167](../../../ports/runtime/frontend_war_room.inc.c#L167) | `war_co_at`, `port_war_co_available` |
| `static void war_pick_seek(unsigned co)` | [168–171](../../../ports/runtime/frontend_war_room.inc.c#L168-L171) | `war_co_at`, `war_co_pickable` |
| `int port_front_war_picker_open(void)` | [172–177](../../../ports/runtime/frontend_war_room.inc.c#L172-L177) | `port_war_setup_active`, `port_war_setup_partner`, `war_pick_seek` |
| `int port_front_war_picker_active(void)` | [178](../../../ports/runtime/frontend_war_room.inc.c#L178) | — |
| `static int war_pick_accept(void)` | [179–185](../../../ports/runtime/frontend_war_room.inc.c#L179-L185) | `war_co_pickable`, `war_co_at`, `port_war_requires_partner`, `war_pick_seek`, `port_war_choose_cos` |
| `static void war_pick_move(int delta)` | [186–189](../../../ports/runtime/frontend_war_room.inc.c#L186-L189) | `war_co_pickable` |
| `int port_front_war_picker_input(u16 held)` | [190–201](../../../ports/runtime/frontend_war_room.inc.c#L190-L201) | `port_input_update`, `force_rank_input`, `port_war_choose_cos`, `war_pick_seek`, `war_co_pickable`, `force_rank_open_for`, `war_co_at`, `war_pick_move`, `war_pick_accept` |
| `int port_front_war_picker_click(int x,int y)` | [202–208](../../../ports/runtime/frontend_war_room.inc.c#L202-L208) | `force_rank_pointer`, `port_war_choose_cos`, `war_pick_seek`, `force_rank_open_for`, `war_co_at`, `war_co_pickable`, `war_pick_accept` |
| `int port_front_war_picker_draw(u32 *p,int top)` | [209–221](../../../ports/runtime/frontend_war_room.inc.c#L209-L221) | `force_rank_draw`, `map_background`, `war_co_at`, `mode_heading`, `selector_window`, `setup_medium`, `clipped_name`, `Text_Get`, `snprintf`, `port_campaign_skill_rank`, `port_ui_text`, `war_co_pickable`, `war_face`, `corner`, `back_button` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static const VersusMap *war_maps[4][WAR_ROOM_MAP_COUNT]` | [6](../../../ports/runtime/frontend_war_room.inc.c#L6) | `static const VersusMap *war_maps[4][WAR_ROOM_MAP_COUNT];` |
| `static unsigned war_counts[4]` | [7](../../../ports/runtime/frontend_war_room.inc.c#L7) | `static unsigned war_counts[4],war_positions[4],war_list,war_table;` |
| `static int war_ready` | [8](../../../ports/runtime/frontend_war_room.inc.c#L8) | `static int war_ready,war_notice;` |
| `static u8 war_bg_map[2048]` | [9](../../../ports/runtime/frontend_war_room.inc.c#L9) | `static u8 war_bg_map[2048],war_bars[12288],war_bar_pal[32],war_rank_icons[2432];` |
| `static unsigned war_pick` | [164](../../../ports/runtime/frontend_war_room.inc.c#L164) | `static unsigned war_pick,war_pick_row,war_draft[2];` |
| `static int war_picker` | [165](../../../ports/runtime/frontend_war_room.inc.c#L165) | `static int war_picker,war_skills;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `war_load` ([10–20](../../../ports/runtime/frontend_war_room.inc.c#L10-L20)): `u8 *res` ([11](../../../ports/runtime/frontend_war_room.inc.c#L11)); `size_t rs` ([11](../../../ports/runtime/frontend_war_room.inc.c#L11)); `int result` ([11](../../../ports/runtime/frontend_war_room.inc.c#L11))
- `war_unlocked` ([22–27](../../../ports/runtime/frontend_war_room.inc.c#L22-L27)): `unsigned have` ([25](../../../ports/runtime/frontend_war_room.inc.c#L25))
- `war_open` ([28–40](../../../ports/runtime/frontend_war_room.inc.c#L28-L40)): `const VersusMap *m` ([32](../../../ports/runtime/frontend_war_room.inc.c#L32)); `const MapHeader *h` ([32](../../../ports/runtime/frontend_war_room.inc.c#L32)); `unsigned list` ([34](../../../ports/runtime/frontend_war_room.inc.c#L34))
- `port_front_war_map` ([41](../../../ports/runtime/frontend_war_room.inc.c#L41)): `const VersusMap *m` ([41](../../../ports/runtime/frontend_war_room.inc.c#L41))
- `war_page` ([46–50](../../../ports/runtime/frontend_war_room.inc.c#L46-L50)): `unsigned *p` ([47](../../../ports/runtime/frontend_war_room.inc.c#L47)); `unsigned next` ([48](../../../ports/runtime/frontend_war_room.inc.c#L48))
- `war_row` ([51–54](../../../ports/runtime/frontend_war_room.inc.c#L51-L54)): `unsigned *p` ([52](../../../ports/runtime/frontend_war_room.inc.c#L52))
- `war_confirm` ([55–66](../../../ports/runtime/frontend_war_room.inc.c#L55-L66)): `const VersusMap *m` ([56](../../../ports/runtime/frontend_war_room.inc.c#L56))
- `port_front_war_save_choice` ([71–76](../../../ports/runtime/frontend_war_room.inc.c#L71-L76)): `const char *choices` ([72](../../../ports/runtime/frontend_war_room.inc.c#L72)); `unsigned t` ([74](../../../ports/runtime/frontend_war_room.inc.c#L74))
- `war_click` ([91–104](../../../ports/runtime/frontend_war_room.inc.c#L91-L104)): `int delta` ([96](../../../ports/runtime/frontend_war_room.inc.c#L96)); `unsigned index` ([101](../../../ports/runtime/frontend_war_room.inc.c#L101))
- `war_face` ([108–120](../../../ports/runtime/frontend_war_room.inc.c#L108-L120)): `extern u8 port_co_palettes[CO_COUNT][32]` ([109](../../../ports/runtime/frontend_war_room.inc.c#L109)); `const u8 *face` ([111](../../../ports/runtime/frontend_war_room.inc.c#L111)); `const u8 *pal` ([112](../../../ports/runtime/frontend_war_room.inc.c#L112)); `unsigned sx` ([115](../../../ports/runtime/frontend_war_room.inc.c#L115)); `unsigned at` ([116](../../../ports/runtime/frontend_war_room.inc.c#L116)); `unsigned ink` ([117](../../../ports/runtime/frontend_war_room.inc.c#L117)); `int px` ([117](../../../ports/runtime/frontend_war_room.inc.c#L117))
- `war_rank` ([122–126](../../../ports/runtime/frontend_war_room.inc.c#L122-L126)): `unsigned id` ([123](../../../ports/runtime/frontend_war_room.inc.c#L123))
- `war_draw` ([130–161](../../../ports/runtime/frontend_war_room.inc.c#L130-L161)): `const VersusMap *m` ([131](../../../ports/runtime/frontend_war_room.inc.c#L131)); `unsigned position` ([131](../../../ports/runtime/frontend_war_room.inc.c#L131)); `unsigned offset` ([134](../../../ports/runtime/frontend_war_room.inc.c#L134)); `const WarRoomRecord *r` ([147](../../../ports/runtime/frontend_war_room.inc.c#L147)); `int y` ([147](../../../ports/runtime/frontend_war_room.inc.c#L147)); `const VersusMap *item` ([151](../../../ports/runtime/frontend_war_room.inc.c#L151)); `const WarRoomRecord *best` ([153](../../../ports/runtime/frontend_war_room.inc.c#L153)); `int y` ([155](../../../ports/runtime/frontend_war_room.inc.c#L155))
- `war_co_pickable` ([167](../../../ports/runtime/frontend_war_room.inc.c#L167)): `unsigned co` ([167](../../../ports/runtime/frontend_war_room.inc.c#L167))
- `war_pick_move` ([186–189](../../../ports/runtime/frontend_war_room.inc.c#L186-L189)): `unsigned next` ([187](../../../ports/runtime/frontend_war_room.inc.c#L187))
- `port_front_war_picker_input` ([190–201](../../../ports/runtime/frontend_war_room.inc.c#L190-L201)): `unsigned pressed` ([191](../../../ports/runtime/frontend_war_room.inc.c#L191))
- `port_front_war_picker_click` ([202–208](../../../ports/runtime/frontend_war_room.inc.c#L202-L208)): `unsigned slot` ([206](../../../ports/runtime/frontend_war_room.inc.c#L206))
- `port_front_war_picker_draw` ([209–221](../../../ports/runtime/frontend_war_room.inc.c#L209-L221)): `unsigned co` ([212](../../../ports/runtime/frontend_war_room.inc.c#L212)); `char text[32]` ([213](../../../ports/runtime/frontend_war_room.inc.c#L213)); `unsigned c` ([215](../../../ports/runtime/frontend_war_room.inc.c#L215)); `int x` ([215](../../../ports/runtime/frontend_war_room.inc.c#L215))
