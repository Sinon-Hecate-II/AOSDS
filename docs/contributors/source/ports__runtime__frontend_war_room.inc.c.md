# `ports/runtime/frontend_war_room.inc.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/frontend_war_room.inc.c) · 367 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static int war_load(void)` | [12–22](../../../ports/runtime/frontend_war_room.inc.c#L12-L22) | `load`, `read_file`, `port_lz77`, `memcpy`, `free` |
| `static const VersusMap *war_selected(void)` | [23](../../../ports/runtime/frontend_war_room.inc.c#L23) | — |
| `static int war_unlocked(unsigned id)` | [24–29](../../../ports/runtime/frontend_war_room.inc.c#L24-L29) | — |
| `static int war_open(void)` | [30–43](../../../ports/runtime/frontend_war_room.inc.c#L30-L43) | `war_load`, `memset` |
| `unsigned port_front_war_map(void)` | [44](../../../ports/runtime/frontend_war_room.inc.c#L44) | `war_selected` |
| `unsigned port_front_war_list(void)` | [45](../../../ports/runtime/frontend_war_room.inc.c#L45) | — |
| `unsigned port_front_war_table(void)` | [46](../../../ports/runtime/frontend_war_room.inc.c#L46) | — |
| `int port_front_war_records_visible(void)` | [47](../../../ports/runtime/frontend_war_room.inc.c#L47) | — |
| `unsigned port_front_war_count(void)` | [48](../../../ports/runtime/frontend_war_room.inc.c#L48) | — |
| `unsigned port_front_war_position(void)` | [49](../../../ports/runtime/frontend_war_room.inc.c#L49) | — |
| `static void war_page(int delta)` | [50–55](../../../ports/runtime/frontend_war_room.inc.c#L50-L55) | — |
| `static void war_row(int delta)` | [56–61](../../../ports/runtime/frontend_war_room.inc.c#L56-L61) | — |
| `static void war_confirm(void)` | [62–73](../../../ports/runtime/frontend_war_room.inc.c#L62-L73) | `war_selected`, `war_unlocked`, `port_war_second_map` |
| `void port_front_war_return(void)` | [74–77](../../../ports/runtime/frontend_war_room.inc.c#L74-L77) | `war_open`, `build_page`, `port_input_init` |
| `void port_front_war_save_choice(u32 *p,int no)` | [78–83](../../../ports/runtime/frontend_war_room.inc.c#L78-L83) | `Text_Get`, `port_ui_text`, `MainLoop_GetFrameCount`, `sprite` |
| `static void war_leave(void)` | [84](../../../ports/runtime/frontend_war_room.inc.c#L84) | `build_page` |
| `static void war_keys(unsigned pressed,unsigned repeat)` | [85–102](../../../ports/runtime/frontend_war_room.inc.c#L85-L102) | `war_leave`, `war_row`, `war_page`, `war_confirm` |
| `static unsigned war_visible_start(void)` | [104–112](../../../ports/runtime/frontend_war_room.inc.c#L104-L112) | — |
| `static int war_pointer_index(int x,int y)` | [115–121](../../../ports/runtime/frontend_war_room.inc.c#L115-L121) | `war_visible_start` |
| `static void war_scroll_to(int y)` | [123–135](../../../ports/runtime/frontend_war_room.inc.c#L123-L135) | `war_visible_start`, `single_map_thumb_height` |
| `static void war_scroll_begin(int y)` | [136–144](../../../ports/runtime/frontend_war_room.inc.c#L136-L144) | `war_visible_start`, `single_map_thumb_height`, `war_scroll_to` |
| `static void war_click(int x,int y)` | [145–172](../../../ports/runtime/frontend_war_room.inc.c#L145-L172) | `war_leave`, `single_map_track_hit`, `war_scroll_begin`, `war_pointer_index`, `war_confirm`, `war_page` |
| `static void war_strip(u32 *p,int centre,int y,unsigned art)` | [173–175](../../../ports/runtime/frontend_war_room.inc.c#L173-L175) | `sprite` |
| `static void war_face(u32 *p,int x,int y,unsigned co,int flip)` | [176–188](../../../ports/runtime/frontend_war_room.inc.c#L176-L188) | `port_co_small_face`, `sprite`, `colour` |
| `static const WarRoomRecord *war_record(unsigned id,unsigned place)` | [189](../../../ports/runtime/frontend_war_room.inc.c#L189) | — |
| `static void war_rank(u32 *p,int x,int y,unsigned score)` | [190–194](../../../ports/runtime/frontend_war_room.inc.c#L190-L194) | `sprite` |
| `static void war_number(u32 *p,int x,int y,unsigned n)` | [195–197](../../../ports/runtime/frontend_war_room.inc.c#L195-L197) | `selector_icon` |
| `static void war_single_records(u32 *p,const VersusMap *m)` | [200–221](../../../ports/runtime/frontend_war_room.inc.c#L200-L221) | `memset`, `selector_window`, `war_record_blend`, `selector_icon`, `war_record`, `war_unlocked`, `war_face`, `war_number` |
| `static void war_single_category(u32 *p)` | [222–230](../../../ports/runtime/frontend_war_room.inc.c#L222-L230) | `selector_window`, `memset`, `war_strip`, `single_map_blit`, `single_map_category_arrow` |
| `static void war_single_rule_pad(u32 *p,int x,int right)` | [234–239](../../../ports/runtime/frontend_war_room.inc.c#L234-L239) | `memset`, `sprite`, `single_map_blit` |
| `static void war_single_rules(u32 *p)` | [240–248](../../../ports/runtime/frontend_war_room.inc.c#L240-L248) | `selector_window`, `war_strip`, `war_single_rule_pad` |
| `static int war_single_draw(u32 *p)` | [249–274](../../../ports/runtime/frontend_war_room.inc.c#L249-L274) | `war_selected`, `war_visible_start`, `map_background`, `single_map_title`, `selector_window`, `selector_properties_grid`, `war_unlocked`, `war_single_category`, `war_single_rules`, `single_map_list_begin`, `single_map_draw_row`, `single_map_track`, `single_map_preview_area`, `war_single_records`, `selector_map_name`, `back_button` |
| `static int war_draw(u32 *p,int upper)` | [275–307](../../../ports/runtime/frontend_war_room.inc.c#L275-L307) | `war_selected`, `map_selector_preview`, `war_unlocked`, `sprite`, `war_face`, `war_single_draw`, `map_background`, `port_text_bg`, `war_strip`, `selector_icon`, `war_record`, `war_number`, `selector_map_name`, `Text_Get`, `war_rank`, `corner`, `selector_number`, `back_button` |
| `static unsigned war_co_at(unsigned slot)` | [312](../../../ports/runtime/frontend_war_room.inc.c#L312) | — |
| `static int war_co_pickable(unsigned slot)` | [313](../../../ports/runtime/frontend_war_room.inc.c#L313) | `war_co_at`, `port_war_co_available` |
| `static void war_pick_seek(unsigned co)` | [314–317](../../../ports/runtime/frontend_war_room.inc.c#L314-L317) | `war_co_at`, `war_co_pickable` |
| `int port_front_war_picker_open(void)` | [318–323](../../../ports/runtime/frontend_war_room.inc.c#L318-L323) | `port_war_setup_active`, `port_war_setup_partner`, `war_pick_seek` |
| `int port_front_war_picker_active(void)` | [324](../../../ports/runtime/frontend_war_room.inc.c#L324) | — |
| `static int war_pick_accept(void)` | [325–331](../../../ports/runtime/frontend_war_room.inc.c#L325-L331) | `war_co_pickable`, `war_co_at`, `port_war_requires_partner`, `war_pick_seek`, `port_war_choose_cos` |
| `static void war_pick_move(int delta)` | [332–335](../../../ports/runtime/frontend_war_room.inc.c#L332-L335) | `war_co_pickable` |
| `int port_front_war_picker_input(u16 held)` | [336–347](../../../ports/runtime/frontend_war_room.inc.c#L336-L347) | `port_input_update`, `force_rank_input`, `port_war_choose_cos`, `war_pick_seek`, `war_co_pickable`, `force_rank_open_for`, `war_co_at`, `war_pick_move`, `war_pick_accept` |
| `int port_front_war_picker_click(int x,int y)` | [348–354](../../../ports/runtime/frontend_war_room.inc.c#L348-L354) | `force_rank_pointer`, `port_war_choose_cos`, `war_pick_seek`, `force_rank_open_for`, `war_co_at`, `war_co_pickable`, `war_pick_accept` |
| `int port_front_war_picker_draw(u32 *p,int top)` | [355–367](../../../ports/runtime/frontend_war_room.inc.c#L355-L367) | `force_rank_draw`, `map_background`, `war_co_at`, `mode_heading`, `selector_window`, `setup_medium`, `clipped_name`, `Text_Get`, `snprintf`, `port_campaign_skill_rank`, `port_ui_text`, `war_co_pickable`, `war_face`, `corner`, `back_button` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static const VersusMap *war_maps[4][WAR_ROOM_MAP_COUNT]` | [7](../../../ports/runtime/frontend_war_room.inc.c#L7) | `static const VersusMap *war_maps[4][WAR_ROOM_MAP_COUNT];` |
| `static unsigned war_counts[4]` | [8](../../../ports/runtime/frontend_war_room.inc.c#L8) | `static unsigned war_counts[4],war_positions[4],war_list,war_table;` |
| `static int war_ready` | [9](../../../ports/runtime/frontend_war_room.inc.c#L9) | `static int war_ready,war_notice,war_records_visible;` |
| `static unsigned war_first[4]` | [10](../../../ports/runtime/frontend_war_room.inc.c#L10) | `static unsigned war_first[4];` |
| `static u8 war_bg_map[2048]` | [11](../../../ports/runtime/frontend_war_room.inc.c#L11) | `static u8 war_bg_map[2048],war_bars[12288],war_bar_pal[32],war_rank_icons[2432];` |
| `static int war_drag_anchor` | [122](../../../ports/runtime/frontend_war_room.inc.c#L122) | `static int war_drag_anchor;` |
| `static unsigned war_pick` | [310](../../../ports/runtime/frontend_war_room.inc.c#L310) | `static unsigned war_pick,war_pick_row,war_draft[2];` |
| `static int war_picker` | [311](../../../ports/runtime/frontend_war_room.inc.c#L311) | `static int war_picker,war_skills;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `war_load` ([12–22](../../../ports/runtime/frontend_war_room.inc.c#L12-L22)): `u8 *res` ([13](../../../ports/runtime/frontend_war_room.inc.c#L13)); `size_t rs` ([13](../../../ports/runtime/frontend_war_room.inc.c#L13)); `int result` ([13](../../../ports/runtime/frontend_war_room.inc.c#L13))
- `war_unlocked` ([24–29](../../../ports/runtime/frontend_war_room.inc.c#L24-L29)): `unsigned have` ([27](../../../ports/runtime/frontend_war_room.inc.c#L27))
- `war_open` ([30–43](../../../ports/runtime/frontend_war_room.inc.c#L30-L43)): `const VersusMap *m` ([34](../../../ports/runtime/frontend_war_room.inc.c#L34)); `const MapHeader *h` ([34](../../../ports/runtime/frontend_war_room.inc.c#L34)); `unsigned list` ([36](../../../ports/runtime/frontend_war_room.inc.c#L36))
- `port_front_war_map` ([44](../../../ports/runtime/frontend_war_room.inc.c#L44)): `const VersusMap *m` ([44](../../../ports/runtime/frontend_war_room.inc.c#L44))
- `war_page` ([50–55](../../../ports/runtime/frontend_war_room.inc.c#L50-L55)): `unsigned size` ([51](../../../ports/runtime/frontend_war_room.inc.c#L51)); `unsigned *p` ([52](../../../ports/runtime/frontend_war_room.inc.c#L52)); `unsigned next` ([53](../../../ports/runtime/frontend_war_room.inc.c#L53))
- `war_row` ([56–61](../../../ports/runtime/frontend_war_room.inc.c#L56-L61)): `unsigned *p` ([57](../../../ports/runtime/frontend_war_room.inc.c#L57)); `unsigned base` ([59](../../../ports/runtime/frontend_war_room.inc.c#L59))
- `war_confirm` ([62–73](../../../ports/runtime/frontend_war_room.inc.c#L62-L73)): `const VersusMap *m` ([63](../../../ports/runtime/frontend_war_room.inc.c#L63))
- `port_front_war_save_choice` ([78–83](../../../ports/runtime/frontend_war_room.inc.c#L78-L83)): `const char *choices` ([79](../../../ports/runtime/frontend_war_room.inc.c#L79)); `unsigned t` ([81](../../../ports/runtime/frontend_war_room.inc.c#L81))
- `war_visible_start` ([104–112](../../../ports/runtime/frontend_war_room.inc.c#L104-L112)): `unsigned count` ([106](../../../ports/runtime/frontend_war_room.inc.c#L106)); `unsigned first` ([107](../../../ports/runtime/frontend_war_room.inc.c#L107))
- `war_pointer_index` ([115–121](../../../ports/runtime/frontend_war_room.inc.c#L115-L121)): `unsigned index` ([119](../../../ports/runtime/frontend_war_room.inc.c#L119))
- `war_scroll_to` ([123–135](../../../ports/runtime/frontend_war_room.inc.c#L123-L135)): `unsigned count` ([125](../../../ports/runtime/frontend_war_room.inc.c#L125)); `unsigned limit` ([126](../../../ports/runtime/frontend_war_room.inc.c#L126)); `unsigned row` ([127](../../../ports/runtime/frontend_war_room.inc.c#L127)); `int travel` ([128](../../../ports/runtime/frontend_war_room.inc.c#L128)); `int offset` ([129](../../../ports/runtime/frontend_war_room.inc.c#L129))
- `war_scroll_begin` ([136–144](../../../ports/runtime/frontend_war_room.inc.c#L136-L144)): `unsigned count` ([138](../../../ports/runtime/frontend_war_room.inc.c#L138)); `unsigned thumb` ([139](../../../ports/runtime/frontend_war_room.inc.c#L139)); `unsigned top` ([140](../../../ports/runtime/frontend_war_room.inc.c#L140)); `int offset` ([141](../../../ports/runtime/frontend_war_room.inc.c#L141))
- `war_click` ([145–172](../../../ports/runtime/frontend_war_room.inc.c#L145-L172)): `int index` ([158](../../../ports/runtime/frontend_war_room.inc.c#L158)); `int delta` ([164](../../../ports/runtime/frontend_war_room.inc.c#L164)); `unsigned index` ([169](../../../ports/runtime/frontend_war_room.inc.c#L169))
- `war_face` ([176–188](../../../ports/runtime/frontend_war_room.inc.c#L176-L188)): `extern u8 port_co_palettes[CO_COUNT][32]` ([177](../../../ports/runtime/frontend_war_room.inc.c#L177)); `const u8 *face` ([179](../../../ports/runtime/frontend_war_room.inc.c#L179)); `const u8 *pal` ([180](../../../ports/runtime/frontend_war_room.inc.c#L180)); `unsigned sx` ([183](../../../ports/runtime/frontend_war_room.inc.c#L183)); `unsigned at` ([184](../../../ports/runtime/frontend_war_room.inc.c#L184)); `unsigned ink` ([185](../../../ports/runtime/frontend_war_room.inc.c#L185)); `int px` ([185](../../../ports/runtime/frontend_war_room.inc.c#L185))
- `war_rank` ([190–194](../../../ports/runtime/frontend_war_room.inc.c#L190-L194)): `unsigned id` ([191](../../../ports/runtime/frontend_war_room.inc.c#L191))
- `war_single_records` ([200–221](../../../ports/runtime/frontend_war_room.inc.c#L200-L221)): `unsigned at` ([205](../../../ports/runtime/frontend_war_room.inc.c#L205)); `u32 ink` ([205](../../../ports/runtime/frontend_war_room.inc.c#L205)); `int border` ([206](../../../ports/runtime/frontend_war_room.inc.c#L206)); `const WarRoomRecord *r` ([212](../../../ports/runtime/frontend_war_room.inc.c#L212)); `int y` ([212](../../../ports/runtime/frontend_war_room.inc.c#L212))
- `war_single_draw` ([249–274](../../../ports/runtime/frontend_war_room.inc.c#L249-L274)): `const VersusMap *m` ([251](../../../ports/runtime/frontend_war_room.inc.c#L251)); `unsigned first` ([251](../../../ports/runtime/frontend_war_room.inc.c#L251)); `unsigned index` ([262](../../../ports/runtime/frontend_war_room.inc.c#L262)); `const VersusMap *item` ([262](../../../ports/runtime/frontend_war_room.inc.c#L262))
- `war_draw` ([275–307](../../../ports/runtime/frontend_war_room.inc.c#L275-L307)): `const VersusMap *m` ([276](../../../ports/runtime/frontend_war_room.inc.c#L276)); `unsigned position` ([276](../../../ports/runtime/frontend_war_room.inc.c#L276)); `unsigned offset` ([279](../../../ports/runtime/frontend_war_room.inc.c#L279)); `const WarRoomRecord *r` ([293](../../../ports/runtime/frontend_war_room.inc.c#L293)); `int y` ([293](../../../ports/runtime/frontend_war_room.inc.c#L293)); `const VersusMap *item` ([297](../../../ports/runtime/frontend_war_room.inc.c#L297)); `const WarRoomRecord *best` ([299](../../../ports/runtime/frontend_war_room.inc.c#L299)); `int y` ([301](../../../ports/runtime/frontend_war_room.inc.c#L301))
- `war_co_pickable` ([313](../../../ports/runtime/frontend_war_room.inc.c#L313)): `unsigned co` ([313](../../../ports/runtime/frontend_war_room.inc.c#L313))
- `war_pick_move` ([332–335](../../../ports/runtime/frontend_war_room.inc.c#L332-L335)): `unsigned next` ([333](../../../ports/runtime/frontend_war_room.inc.c#L333))
- `port_front_war_picker_input` ([336–347](../../../ports/runtime/frontend_war_room.inc.c#L336-L347)): `unsigned pressed` ([337](../../../ports/runtime/frontend_war_room.inc.c#L337))
- `port_front_war_picker_click` ([348–354](../../../ports/runtime/frontend_war_room.inc.c#L348-L354)): `unsigned slot` ([352](../../../ports/runtime/frontend_war_room.inc.c#L352))
- `port_front_war_picker_draw` ([355–367](../../../ports/runtime/frontend_war_room.inc.c#L355-L367)): `unsigned co` ([358](../../../ports/runtime/frontend_war_room.inc.c#L358)); `char text[32]` ([359](../../../ports/runtime/frontend_war_room.inc.c#L359)); `unsigned c` ([361](../../../ports/runtime/frontend_war_room.inc.c#L361)); `int x` ([361](../../../ports/runtime/frontend_war_room.inc.c#L361))
