# `ports/runtime/frontend_survival.inc.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/frontend_survival.inc.c) · 251 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static unsigned survival_mode(void)` | [14](../../../ports/runtime/frontend_survival.inc.c#L14) | — |
| `unsigned port_front_survival_mode(void)` | [15](../../../ports/runtime/frontend_survival.inc.c#L15) | `survival_mode` |
| `unsigned port_front_survival_records(void)` | [16](../../../ports/runtime/frontend_survival.inc.c#L16) | — |
| `static unsigned survival_rows(void)` | [17](../../../ports/runtime/frontend_survival.inc.c#L17) | `GameFlag_IsSet` |
| `static unsigned survival_count(void)` | [18](../../../ports/runtime/frontend_survival.inc.c#L18) | `survival_mode`, `Survival_GetMapCount` |
| `unsigned port_front_survival_map(void)` | [19](../../../ports/runtime/frontend_survival.inc.c#L19) | `survival_count`, `Survival_GetMapId`, `survival_mode` |
| `static int survival_load(void)` | [20–39](../../../ports/runtime/frontend_survival.inc.c#L20-L39) | `read_file`, `port_lz77`, `memcpy`, `free`, `load` |
| `static int survival_open(unsigned base)` | [40–43](../../../ports/runtime/frontend_survival.inc.c#L40-L43) | `survival_load` |
| `static void survival_leave(void)` | [44](../../../ports/runtime/frontend_survival.inc.c#L44) | `build_page` |
| `void port_front_survival_return(void)` | [45](../../../ports/runtime/frontend_survival.inc.c#L45) | — |
| `void port_front_survival_exit(void)` | [47](../../../ports/runtime/frontend_survival.inc.c#L47) | `port_front_resume` |
| `static int survival_resume_front(void)` | [48–55](../../../ports/runtime/frontend_survival.inc.c#L48-L55) | `port_survival_resume`, `port_survival_course_mode`, `survival_open`, `port_survival_abandon`, `port_battle_save_select` |
| `void port_front_survival_summary(void)` | [56](../../../ports/runtime/frontend_survival.inc.c#L56) | `port_survival_summary`, `survival_open`, `port_task_fault` |
| `void port_front_survival_next(void)` | [57](../../../ports/runtime/frontend_survival.inc.c#L57) | — |
| `static void survival_confirm(void)` | [58–62](../../../ports/runtime/frontend_survival.inc.c#L58-L62) | `sound_se`, `port_survival_start`, `survival_mode` |
| `static void survival_keys(unsigned pressed,unsigned repeat)` | [63–73](../../../ports/runtime/frontend_survival.inc.c#L63-L73) | `port_front_survival_return`, `survival_confirm`, `survival_leave`, `survival_count`, `survival_rows` |
| `static void survival_click(int x,int y)` | [74–81](../../../ports/runtime/frontend_survival.inc.c#L74-L81) | `port_front_survival_return`, `survival_confirm`, `survival_leave`, `survival_rows` |
| `static void survival_panel_draw(u32 *p,int x,int y)` | [82–86](../../../ports/runtime/frontend_survival.inc.c#L82-L86) | `sprite` |
| `static void survival_value(char *text,size_t n,unsigned mode,unsigned value)` | [87–91](../../../ports/runtime/frontend_survival.inc.c#L87-L91) | `snprintf` |
| `static void survival_rank(u32 *p,int x,int y,unsigned mode)` | [92–96](../../../ports/runtime/frontend_survival.inc.c#L92-L96) | `SurvivalRecord_GetRankIcon`, `sprite` |
| `static void survival_course(u32 *p,int x,int y,unsigned mode)` | [97–108](../../../ports/runtime/frontend_survival.inc.c#L97-L108) | `Survival_GetModeBudget`, `survival_panel_draw`, `sprite`, `snprintf`, `Survival_GetMapCount`, `selector_map_name`, `survival_value`, `survival_rank`, `war_face` |
| `static void survival_draw_preview(u32 *p,const VersusMap *m)` | [109–120](../../../ports/runtime/frontend_survival.inc.c#L109-L120) | `ARRAY_COUNT`, `colour` |
| `static void survival_map_value(char *text,size_t n,unsigned mode,unsigned index,unsigned cos[2])` | [121–129](../../../ports/runtime/frontend_survival.inc.c#L121-L129) | `Survival_GetRecordIndex`, `snprintf`, `memcpy` |
| `static void survival_next_heading(u32 *p)` | [133–140](../../../ports/runtime/frontend_survival.inc.c#L133-L140) | `Text_Get`, `sprite` |
| `static void survival_enemy_label(u32 *p,int y)` | [143–150](../../../ports/runtime/frontend_survival.inc.c#L143-L150) | `sprite` |
| `static int survival_wall_at(u32 *p,int upper,unsigned age)` | [153–158](../../../ports/runtime/frontend_survival.inc.c#L153-L158) | `port_text_bg`, `colour` |
| `static int survival_progress_wall(u32 *p,int upper)` | [159](../../../ports/runtime/frontend_survival.inc.c#L159) | `survival_wall_at` |
| `int port_front_survival_intro_wall(u32 *p,unsigned age)` | [160](../../../ports/runtime/frontend_survival.inc.c#L160) | `survival_wall_at` |
| `static int survival_draw_next(u32 *p,int upper)` | [161–180](../../../ports/runtime/frontend_survival.inc.c#L161-L180) | `port_survival_course_mode`, `port_survival_map_index`, `port_survival_current_map`, `Survival_GetMapCount`, `mode_heading`, `survival_next_heading`, `extra_bar`, `selector_map_name`, `survival_value`, `port_survival_remaining`, `memcpy`, `sprite`, `snprintf`, `port_survival_preview`, `survival_draw_preview`, `Text_Get`, `survival_enemy_label`, `war_face` |
| `static int survival_draw_summary(u32 *p,int upper)` | [185–217](../../../ports/runtime/frontend_survival.inc.c#L185-L217) | `port_survival_summary`, `mode_heading`, `design_striped_window`, `snprintf`, `Survival_GetMapCount`, `Text_Get`, `selector_map_name`, `survival_value`, `sprite`, `war_face`, `ExperienceToRank`, `result_next_button` |
| `static int survival_draw(u32 *p,int upper)` | [218–251](../../../ports/runtime/frontend_survival.inc.c#L218-L251) | `survival_progress_wall`, `survival_draw_summary`, `survival_draw_next`, `wallpaper`, `mode_heading`, `survival_course`, `survival_mode`, `survival_rows`, `corner`, `sprite`, `back_button`, `selector_window`, `selector_map_name`, `survival_count`, `port_front_survival_map`, `memcpy`, `port_survival_preview`, `survival_draw_preview` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static unsigned survival_base` | [8](../../../ports/runtime/frontend_survival.inc.c#L8) | `static unsigned survival_base,survival_row,survival_cursor,survival_wall_origin;` |
| `static int survival_ready` | [9](../../../ports/runtime/frontend_survival.inc.c#L9) | `static int survival_ready,survival_records,survival_notice;` |
| `static u8 survival_labels[2048]` | [10](../../../ports/runtime/frontend_survival.inc.c#L10) | `static u8 survival_labels[2048],survival_palette[32],survival_panel[28*8*2],survival_ranks[2432],survival_strip[10304],survival_record_label[512],survival…` |
| `static u8 survival_tiles[PORT_MAP_MAX_CELLS]` | [11](../../../ports/runtime/frontend_survival.inc.c#L11) | `static u8 survival_tiles[PORT_MAP_MAX_CELLS];` |
| `static u8 survival_grade_art[4][2048]` | [12](../../../ports/runtime/frontend_survival.inc.c#L12) | `static u8 survival_grade_art[4][2048],survival_grade_pal[4][32];` |
| `static VersusMap survival_preview` | [13](../../../ports/runtime/frontend_survival.inc.c#L13) | `static VersusMap survival_preview;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `survival_rows` ([17](../../../ports/runtime/frontend_survival.inc.c#L17)): `static const unsigned flags[]` ([17](../../../ports/runtime/frontend_survival.inc.c#L17))
- `survival_count` ([18](../../../ports/runtime/frontend_survival.inc.c#L18)): `unsigned mode` ([18](../../../ports/runtime/frontend_survival.inc.c#L18))
- `survival_load` ([20–39](../../../ports/runtime/frontend_survival.inc.c#L20-L39)): `u8 *res` ([22](../../../ports/runtime/frontend_survival.inc.c#L22)); `size_t n` ([22](../../../ports/runtime/frontend_survival.inc.c#L22)); `int ok` ([24](../../../ports/runtime/frontend_survival.inc.c#L24)); `static const unsigned offsets[]` ([31](../../../ports/runtime/frontend_survival.inc.c#L31))
- `survival_resume_front` ([48–55](../../../ports/runtime/frontend_survival.inc.c#L48-L55)): `int resume` ([49](../../../ports/runtime/frontend_survival.inc.c#L49)); `unsigned mode` ([50](../../../ports/runtime/frontend_survival.inc.c#L50))
- `port_front_survival_summary` ([56](../../../ports/runtime/frontend_survival.inc.c#L56)): `unsigned mode` ([56](../../../ports/runtime/frontend_survival.inc.c#L56))
- `survival_keys` ([63–73](../../../ports/runtime/frontend_survival.inc.c#L63-L73)): `unsigned n` ([69](../../../ports/runtime/frontend_survival.inc.c#L69))
- `survival_click` ([74–81](../../../ports/runtime/frontend_survival.inc.c#L74-L81)): `unsigned row` ([80](../../../ports/runtime/frontend_survival.inc.c#L80))
- `survival_panel_draw` ([82–86](../../../ports/runtime/frontend_survival.inc.c#L82-L86)): `unsigned at` ([84](../../../ports/runtime/frontend_survival.inc.c#L84))
- `survival_rank` ([92–96](../../../ports/runtime/frontend_survival.inc.c#L92-L96)): `unsigned id` ([93](../../../ports/runtime/frontend_survival.inc.c#L93))
- `survival_course` ([97–108](../../../ports/runtime/frontend_survival.inc.c#L97-L108)): `const SurvivalRecord *r` ([98](../../../ports/runtime/frontend_survival.inc.c#L98)); `unsigned budget` ([98](../../../ports/runtime/frontend_survival.inc.c#L98)); `char text[40]` ([101](../../../ports/runtime/frontend_survival.inc.c#L101)); `static const char *budget_labels[]` ([103](../../../ports/runtime/frontend_survival.inc.c#L103))
- `survival_draw_preview` ([109–120](../../../ports/runtime/frontend_survival.inc.c#L109-L120)): `int ox` ([112](../../../ports/runtime/frontend_survival.inc.c#L112)); `unsigned tile` ([114](../../../ports/runtime/frontend_survival.inc.c#L114)); `unsigned above` ([116](../../../ports/runtime/frontend_survival.inc.c#L116)); `unsigned at` ([118](../../../ports/runtime/frontend_survival.inc.c#L118)); `unsigned ink` ([118](../../../ports/runtime/frontend_survival.inc.c#L118)); `int px` ([118](../../../ports/runtime/frontend_survival.inc.c#L118))
- `survival_map_value` ([121–129](../../../ports/runtime/frontend_survival.inc.c#L121-L129)): `unsigned i` ([123](../../../ports/runtime/frontend_survival.inc.c#L123)); `const SurvivalRecordFunds *record` ([124](../../../ports/runtime/frontend_survival.inc.c#L124)); `u32 packed[3]` ([124](../../../ports/runtime/frontend_survival.inc.c#L124)); `unsigned co` ([124](../../../ports/runtime/frontend_survival.inc.c#L124))
- `survival_next_heading` ([133–140](../../../ports/runtime/frontend_survival.inc.c#L133-L140)): `const char *text` ([134](../../../ports/runtime/frontend_survival.inc.c#L134)); `unsigned width` ([134](../../../ports/runtime/frontend_survival.inc.c#L134)); `unsigned c` ([135](../../../ports/runtime/frontend_survival.inc.c#L135)); `int x` ([136](../../../ports/runtime/frontend_survival.inc.c#L136)); `unsigned c` ([137](../../../ports/runtime/frontend_survival.inc.c#L137))
- `survival_enemy_label` ([143–150](../../../ports/runtime/frontend_survival.inc.c#L143-L150)): `unsigned offset` ([144](../../../ports/runtime/frontend_survival.inc.c#L144))
- `survival_wall_at` ([153–158](../../../ports/runtime/frontend_survival.inc.c#L153-L158)): `unsigned scroll` ([154](../../../ports/runtime/frontend_survival.inc.c#L154))
- `survival_draw_next` ([161–180](../../../ports/runtime/frontend_survival.inc.c#L161-L180)): `unsigned mode` ([162](../../../ports/runtime/frontend_survival.inc.c#L162)); `static const u32 heading[]` ([165](../../../ports/runtime/frontend_survival.inc.c#L165)); `static const char *labels[]` ([165](../../../ports/runtime/frontend_survival.inc.c#L165)); `char text[32]` ([165](../../../ports/runtime/frontend_survival.inc.c#L165)); `unsigned n` ([170](../../../ports/runtime/frontend_survival.inc.c#L170)); `u8 pal[32]` ([171](../../../ports/runtime/frontend_survival.inc.c#L171)); `int x` ([172](../../../ports/runtime/frontend_survival.inc.c#L172)); `char text[16]` ([173](../../../ports/runtime/frontend_survival.inc.c#L173))
- `survival_draw_summary` ([185–217](../../../ports/runtime/frontend_survival.inc.c#L185-L217)): `const PortSurvivalSummary *s` ([186](../../../ports/runtime/frontend_survival.inc.c#L186)); `static const u32 headings[]` ([188](../../../ports/runtime/frontend_survival.inc.c#L188)); `static const u32 budget_text[]` ([189](../../../ports/runtime/frontend_survival.inc.c#L189)); `static const u32 used_text[]` ([190](../../../ports/runtime/frontend_survival.inc.c#L190)); `char text[48]` ([191](../../../ports/runtime/frontend_survival.inc.c#L191)); `unsigned grade` ([203](../../../ports/runtime/frontend_survival.inc.c#L203)); `unsigned co` ([208](../../../ports/runtime/frontend_survival.inc.c#L208)); `int x` ([209](../../../ports/runtime/frontend_survival.inc.c#L209)); `unsigned old` ([213](../../../ports/runtime/frontend_survival.inc.c#L213))
- `survival_draw` ([218–251](../../../ports/runtime/frontend_survival.inc.c#L218-L251)): `static const u32 heading[]` ([219](../../../ports/runtime/frontend_survival.inc.c#L219)); `int y` ([226](../../../ports/runtime/frontend_survival.inc.c#L226)); `unsigned n` ([232](../../../ports/runtime/frontend_survival.inc.c#L232)); `unsigned total` ([233](../../../ports/runtime/frontend_survival.inc.c#L233)); `u8 strip_pal[2][32]` ([234](../../../ports/runtime/frontend_survival.inc.c#L234)); `int x` ([236](../../../ports/runtime/frontend_survival.inc.c#L236)); `const u8 *pal` ([236](../../../ports/runtime/frontend_survival.inc.c#L236)); `unsigned page` ([239](../../../ports/runtime/frontend_survival.inc.c#L239)); `int x` ([239](../../../ports/runtime/frontend_survival.inc.c#L239)); `char text[32]` ([244](../../../ports/runtime/frontend_survival.inc.c#L244)); `unsigned cos[2]` ([244](../../../ports/runtime/frontend_survival.inc.c#L244))
