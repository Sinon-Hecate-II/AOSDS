# `ports/runtime/frontend_setup.inc.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/frontend_setup.inc.c) · 478 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static unsigned setup_players(void)` | [15](../../../ports/runtime/frontend_setup.inc.c#L15) | — |
| `static unsigned setup_pair_start(void)` | [16](../../../ports/runtime/frontend_setup.inc.c#L16) | `setup_players` |
| `static void setup_goal_bounds(unsigned *min,unsigned *max)` | [17–22](../../../ports/runtime/frontend_setup.inc.c#L17-L22) | — |
| `static void setup_validate_teams(void)` | [23](../../../ports/runtime/frontend_setup.inc.c#L23) | `setup_players` |
| `static void setup_cycle_team(unsigned player)` | [24–27](../../../ports/runtime/frontend_setup.inc.c#L24-L27) | `setup_players` |
| `static unsigned setup_co_at(unsigned p,unsigned slot)` | [32](../../../ports/runtime/frontend_setup.inc.c#L32) | — |
| `static int setup_co_allowed(unsigned p,unsigned slot,unsigned co)` | [33–36](../../../ports/runtime/frontend_setup.inc.c#L33-L36) | `setup_co_at` |
| `static unsigned setup_step_co(unsigned p,unsigned slot,unsigned co,int delta)` | [37–42](../../../ports/runtime/frontend_setup.inc.c#L37-L42) | `ARRAY_COUNT`, `setup_co_allowed` |
| `static void setup_begin_cos(void)` | [45–57](../../../ports/runtime/frontend_setup.inc.c#L45-L57) | `shop_seed_flags`, `shop_seed_co_flags`, `setup_co_allowed`, `setup_step_co`, `port_versus_skill_set`, `setup_co_at` |
| `static unsigned setup_order_row(unsigned i)` | [59](../../../ports/runtime/frontend_setup.inc.c#L59) | `setup_players` |
| `static void setup_move_cursor(int delta)` | [60](../../../ports/runtime/frontend_setup.inc.c#L60) | `setup_players`, `setup_order_row` |
| `static void setup_step_set(int delta)` | [61](../../../ports/runtime/frontend_setup.inc.c#L61) | `setup_players`, `port_unit_audio_effect` |
| `static void setup_change(int delta)` | [62–80](../../../ports/runtime/frontend_setup.inc.c#L62-L80) | `setup_players`, `setup_step_co`, `setup_co_at`, `port_unit_audio_effect`, `setup_goal_bounds` |
| `static int setup_next(void)` | [81–98](../../../ports/runtime/frontend_setup.inc.c#L81-L98) | — |
| `static unsigned setup_skill_co(void)` | [105–110](../../../ports/runtime/frontend_setup.inc.c#L105-L110) | `setup_players` |
| `static int setup_skill_available(void)` | [112–115](../../../ports/runtime/frontend_setup.inc.c#L112-L115) | `port_campaign_skill_rank`, `setup_skill_co` |
| `static int setup_input(void)` | [117–158](../../../ports/runtime/frontend_setup.inc.c#L117-L158) | `force_rank_input`, `setup_move_cursor`, `setup_change`, `GameFlag_IsSet`, `setup_step_set`, `setup_skill_available`, `force_rank_open_for`, `setup_skill_co`, `port_unit_audio_effect`, `setup_cycle_team`, `setup_next`, `setup_players`, `setup_pair_start` |
| `static void setup_portrait(u32 *pixels,unsigned co,int x,int y)` | [159–164](../../../ports/runtime/frontend_setup.inc.c#L159-L164) | `snprintf`, `load`, `colour` |
| `static int setup_panel_x(unsigned p)` | [167](../../../ports/runtime/frontend_setup.inc.c#L167) | `setup_players` |
| `static int setup_panels_load(void)` | [169–174](../../../ports/runtime/frontend_setup.inc.c#L169-L174) | `read_file`, `port_lz77`, `free`, `memcpy` |
| `static void setup_panel_at(u32 *pixels,unsigned army,int x,int summary)` | [175–188](../../../ports/runtime/frontend_setup.inc.c#L175-L188) | `colour` |
| `static void setup_panel(u32 *pixels,unsigned player,int summary)` | [189–193](../../../ports/runtime/frontend_setup.inc.c#L189-L193) | `setup_players`, `setup_panel_x`, `setup_panel_at` |
| `static void setup_medium(u32 *pixels,unsigned co,int x,int y)` | [195–201](../../../ports/runtime/frontend_setup.inc.c#L195-L201) | `snprintf`, `load`, `sprite` |
| `static void setup_draw_skills(u32 *pixels,int x,int y,unsigned co,unsigned set)` | [202–215](../../../ports/runtime/frontend_setup.inc.c#L202-L215) | `selector_window`, `port_campaign_skill_slots`, `port_campaign_skill_rank`, `port_skill_read_for`, `sprite` |
| `static void setup_arrow(u32 *pixels,int x,int y,int down)` | [216](../../../ports/runtime/frontend_setup.inc.c#L216) | `sprite` |
| `static int setup_dual_cos(u32 *pixels,int upper)` | [217–246](../../../ports/runtime/frontend_setup.inc.c#L217-L246) | `setup_skill_co`, `GameFlag_IsSet`, `mode_heading`, `setup_draw_skills`, `port_front_icon`, `port_ui_text`, `Text_Get`, `setup_panels_load`, `setup_players`, `setup_panel_x`, `setup_panel`, `setup_arrow`, `setup_frame`, `setup_medium`, `corner`, `sprite`, `back_button` |
| `void port_front_settings_arrow(u32 *pixels,int x,int y,int down)` | [249–252](../../../ports/runtime/frontend_setup.inc.c#L249-L252) | `sprite` |
| `static void setup_draw_setting(u32 *pixels,unsigned row,SetupSettingsView view,int arrows)` | [258–284](../../../ports/runtime/frontend_setup.inc.c#L258-L284) | `port_front_icon`, `snprintf`, `port_front_settings_arrow` |
| `void port_front_roster_arrow(u32 *pixels,int x,int y,int down)` | [286–290](../../../ports/runtime/frontend_setup.inc.c#L286-L290) | `extra_resources`, `sprite` |
| `int port_front_battle_rules(u32 *pixels,int upper,unsigned selected)` | [292–330](../../../ports/runtime/frontend_setup.inc.c#L292-L330) | `extra_resources`, `map_background`, `mode_heading`, `setup_panels_load`, `setup_panel_at`, `setup_medium`, `setup_frame`, `port_front_icon`, `clipped_name`, `Text_Get`, `ARRAY_COUNT`, `setup_draw_setting`, `corner`, `back_button` |
| `static int setup_draw(u32 *pixels,int upper)` | [332–377](../../../ports/runtime/frontend_setup.inc.c#L332-L377) | `force_rank_draw`, `map_background`, `setup_dual_cos`, `mode_heading`, `setup_panels_load`, `setup_players`, `setup_panel`, `setup_medium`, `setup_frame`, `port_front_icon`, `memset`, `port_ui_text`, `clipped_name`, `Text_Get`, `setup_pair_start`, `snprintf`, `selector_window`, `setup_portrait` |
| `unsigned port_front_setup_cpu(unsigned p)` | [378](../../../ports/runtime/frontend_setup.inc.c#L378) | — |
| `static void setup_commit_skill_sets(void)` | [379–385](../../../ports/runtime/frontend_setup.inc.c#L379-L385) | `setup_players`, `setup_co_at`, `port_versus_progress_save_set_indices`, `port_diagnostic` |
| `static void setup_apply_current(unsigned front)` | [386–404](../../../ports/runtime/frontend_setup.inc.c#L386-L404) | `Map_CountPlayerProperties`, `port_co_set_pair`, `port_weather_configure`, `port_versus_skill_apply`, `port_co_refresh`, `Map_RebuildUnitTiles`, `port_cutscene_enable`, `port_map_view_init`, `port_task_fault` |
| `unsigned port_front_setup_co(unsigned p,unsigned slot)` | [406](../../../ports/runtime/frontend_setup.inc.c#L406) | — |
| `unsigned port_front_setup_skill_set(unsigned p,unsigned slot)` | [408](../../../ports/runtime/frontend_setup.inc.c#L408) | — |
| `unsigned port_front_setup_weather(void)` | [410](../../../ports/runtime/frontend_setup.inc.c#L410) | — |
| `unsigned port_front_setup_ai(void)` | [412](../../../ports/runtime/frontend_setup.inc.c#L412) | — |
| `unsigned port_front_map_players(void)` | [414](../../../ports/runtime/frontend_setup.inc.c#L414) | `setup_players` |
| `unsigned port_front_setup_option(unsigned row)` | [415](../../../ports/runtime/frontend_setup.inc.c#L415) | — |
| `static int setup_click(int x,int y)` | [417–460](../../../ports/runtime/frontend_setup.inc.c#L417-L460) | `force_rank_pointer`, `setup_next`, `GameFlag_IsSet`, `setup_skill_available`, `force_rank_open_for`, `setup_skill_co`, `setup_step_set`, `setup_players`, `setup_panel_x`, `setup_change`, `setup_pair_start`, `setup_cycle_team`, `ARRAY_COUNT` |
| `void port_front_apply_setup(void)` | [462](../../../ports/runtime/frontend_setup.inc.c#L462) | `setup_commit_skill_sets`, `setup_apply_current` |
| `int port_front_prepare_two_maps(void)` | [463–478](../../../ports/runtime/frontend_setup.inc.c#L463-L478) | `port_battle_versus_ds_map`, `port_front_second_map`, `port_battle_prepare_two_maps`, `setup_commit_skill_sets`, `setup_apply_current`, `port_map_view_init_pair`, `port_task_fault`, `PortTask_IsHalted` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `extern u8 port_co_palettes[CO_COUNT][32]` | [12](../../../ports/runtime/frontend_setup.inc.c#L12) | `extern u8 port_co_palettes[CO_COUNT][32];` |
| `extern char port_co_battle_names[CO_COUNT][4]` | [13](../../../ports/runtime/frontend_setup.inc.c#L13) | `extern char port_co_battle_names[CO_COUNT][4];` |
| `static unsigned setup_sets[4][2]` | [30](../../../ports/runtime/frontend_setup.inc.c#L30) | `static unsigned setup_sets[4][2];` |
| `static int setup_skill_picker` | [31](../../../ports/runtime/frontend_setup.inc.c#L31) | `static int setup_skill_picker;` |
| `extern char port_co_medium_names[CO_COUNT][4]` | [166](../../../ports/runtime/frontend_setup.inc.c#L166) | `extern char port_co_medium_names[CO_COUNT][4];` |
| `static u8 setup_panel_tiles[4096]` | [168](../../../ports/runtime/frontend_setup.inc.c#L168) | `static u8 setup_panel_tiles[4096],setup_panel_resource[2092];static int setup_panel_ready;` |
| `static int setup_panel_ready` | [168](../../../ports/runtime/frontend_setup.inc.c#L168) | `static int setup_panel_ready;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `setup_pair_start` ([16](../../../ports/runtime/frontend_setup.inc.c#L16)): `unsigned n` ([16](../../../ports/runtime/frontend_setup.inc.c#L16))
- `setup_goal_bounds` ([17–22](../../../ports/runtime/frontend_setup.inc.c#L17-L22)): `extern s8 Ov000_gUrbanTerrain[]` ([18](../../../ports/runtime/frontend_setup.inc.c#L18)); `const VersusMap *m` ([18](../../../ports/runtime/frontend_setup.inc.c#L18)); `unsigned i` ([18](../../../ports/runtime/frontend_setup.inc.c#L18))
- `setup_validate_teams` ([23](../../../ports/runtime/frontend_setup.inc.c#L23)): `unsigned i` ([23](../../../ports/runtime/frontend_setup.inc.c#L23))
- `setup_cycle_team` ([24–27](../../../ports/runtime/frontend_setup.inc.c#L24-L27)): `unsigned i` ([25](../../../ports/runtime/frontend_setup.inc.c#L25))
- `setup_step_co` ([37–42](../../../ports/runtime/frontend_setup.inc.c#L37-L42)): `unsigned n` ([38](../../../ports/runtime/frontend_setup.inc.c#L38)); `unsigned candidate` ([40](../../../ports/runtime/frontend_setup.inc.c#L40))
- `setup_begin_cos` ([45–57](../../../ports/runtime/frontend_setup.inc.c#L45-L57)): `unsigned have` ([47](../../../ports/runtime/frontend_setup.inc.c#L47)); `static const unsigned fallback[4][2]` ([49](../../../ports/runtime/frontend_setup.inc.c#L49))
- `setup_order_row` ([59](../../../ports/runtime/frontend_setup.inc.c#L59)): `unsigned n` ([59](../../../ports/runtime/frontend_setup.inc.c#L59))
- `setup_move_cursor` ([60](../../../ports/runtime/frontend_setup.inc.c#L60)): `unsigned n` ([60](../../../ports/runtime/frontend_setup.inc.c#L60))
- `setup_step_set` ([61](../../../ports/runtime/frontend_setup.inc.c#L61)): `unsigned *set` ([61](../../../ports/runtime/frontend_setup.inc.c#L61))
- `setup_change` ([62–80](../../../ports/runtime/frontend_setup.inc.c#L62-L80)): `unsigned p` ([64](../../../ports/runtime/frontend_setup.inc.c#L64)); `unsigned value` ([66](../../../ports/runtime/frontend_setup.inc.c#L66)); `int funds` ([74](../../../ports/runtime/frontend_setup.inc.c#L74)); `unsigned min` ([76](../../../ports/runtime/frontend_setup.inc.c#L76))
- `setup_input` ([117–158](../../../ports/runtime/frontend_setup.inc.c#L117-L158)): `u16 pressed` ([123](../../../ports/runtime/frontend_setup.inc.c#L123)); `unsigned rows` ([147](../../../ports/runtime/frontend_setup.inc.c#L147))
- `setup_portrait` ([159–164](../../../ports/runtime/frontend_setup.inc.c#L159-L164)): `static u8 portraits[CO_COUNT][960]` ([160](../../../ports/runtime/frontend_setup.inc.c#L160)); `char path[64]` ([160](../../../ports/runtime/frontend_setup.inc.c#L160)); `unsigned px` ([160](../../../ports/runtime/frontend_setup.inc.c#L160)); `unsigned at` ([163](../../../ports/runtime/frontend_setup.inc.c#L163))
- `setup_panels_load` ([169–174](../../../ports/runtime/frontend_setup.inc.c#L169-L174)): `size_t size` ([169](../../../ports/runtime/frontend_setup.inc.c#L169)); `u8 *data` ([169](../../../ports/runtime/frontend_setup.inc.c#L169))
- `setup_panel_at` ([175–188](../../../ports/runtime/frontend_setup.inc.c#L175-L188)): `const u8 *block` ([176](../../../ports/runtime/frontend_setup.inc.c#L176)); `unsigned w` ([177](../../../ports/runtime/frontend_setup.inc.c#L177)); `int row` ([177](../../../ports/runtime/frontend_setup.inc.c#L177)); `unsigned e` ([179](../../../ports/runtime/frontend_setup.inc.c#L179)); `unsigned sx` ([183](../../../ports/runtime/frontend_setup.inc.c#L183)); `int px` ([184](../../../ports/runtime/frontend_setup.inc.c#L184))
- `setup_panel` ([189–193](../../../ports/runtime/frontend_setup.inc.c#L189-L193)): `int x` ([191](../../../ports/runtime/frontend_setup.inc.c#L191))
- `setup_medium` ([195–201](../../../ports/runtime/frontend_setup.inc.c#L195-L201)): `static u8 pictures[CO_COUNT][576]` ([196](../../../ports/runtime/frontend_setup.inc.c#L196)); `char path[32]` ([196](../../../ports/runtime/frontend_setup.inc.c#L196)); `static const unsigned pieces[][5]` ([197](../../../ports/runtime/frontend_setup.inc.c#L197))
- `setup_draw_skills` ([202–215](../../../ports/runtime/frontend_setup.inc.c#L202-L215)): `ForceRankSet skills` ([203](../../../ports/runtime/frontend_setup.inc.c#L203)); `unsigned slots` ([205](../../../ports/runtime/frontend_setup.inc.c#L205)); `int px` ([208](../../../ports/runtime/frontend_setup.inc.c#L208)); `const u8 *tiles` ([211](../../../ports/runtime/frontend_setup.inc.c#L211))
- `setup_dual_cos` ([217–246](../../../ports/runtime/frontend_setup.inc.c#L217-L246)): `unsigned p` ([218](../../../ports/runtime/frontend_setup.inc.c#L218)); `int skills` ([219](../../../ports/runtime/frontend_setup.inc.c#L219)); `int x` ([222](../../../ports/runtime/frontend_setup.inc.c#L222)); `int x` ([227](../../../ports/runtime/frontend_setup.inc.c#L227)); `int left` ([234](../../../ports/runtime/frontend_setup.inc.c#L234))
- `setup_draw_setting` ([258–284](../../../ports/runtime/frontend_setup.inc.c#L258-L284)): `const int x` ([260](../../../ports/runtime/frontend_setup.inc.c#L260)); `const int y` ([261](../../../ports/runtime/frontend_setup.inc.c#L261)); `static const unsigned weather_icons[]` ([262](../../../ports/runtime/frontend_setup.inc.c#L262)); `const unsigned icons[]` ([263](../../../ports/runtime/frontend_setup.inc.c#L263)); `unsigned value` ([269](../../../ports/runtime/frontend_setup.inc.c#L269)); `char digits[12]` ([271](../../../ports/runtime/frontend_setup.inc.c#L271)); `int count` ([272](../../../ports/runtime/frontend_setup.inc.c#L272)); `int left` ([273](../../../ports/runtime/frontend_setup.inc.c#L273)); `int inset` ([277](../../../ports/runtime/frontend_setup.inc.c#L277))
- `port_front_battle_rules` ([292–330](../../../ports/runtime/frontend_setup.inc.c#L292-L330)): `const Unk_02080440_48 *battle` ([296](../../../ports/runtime/frontend_setup.inc.c#L296)); `const SetupSettingsView view` ([297](../../../ports/runtime/frontend_setup.inc.c#L297)); `unsigned count` ([305](../../../ports/runtime/frontend_setup.inc.c#L305)); `const Player *player` ([307](../../../ports/runtime/frontend_setup.inc.c#L307)); `unsigned army` ([308](../../../ports/runtime/frontend_setup.inc.c#L308)); `int x` ([310](../../../ports/runtime/frontend_setup.inc.c#L310)); `static const unsigned weather_help[]` ([317](../../../ports/runtime/frontend_setup.inc.c#L317)); `const unsigned help[]` ([318](../../../ports/runtime/frontend_setup.inc.c#L318)); `int x` ([324](../../../ports/runtime/frontend_setup.inc.c#L324))
- `setup_draw` ([332–377](../../../ports/runtime/frontend_setup.inc.c#L332-L377)): `unsigned p` ([333](../../../ports/runtime/frontend_setup.inc.c#L333)); `char line[64]` ([333](../../../ports/runtime/frontend_setup.inc.c#L333)); `int x` ([340](../../../ports/runtime/frontend_setup.inc.c#L340)); `unsigned ref` ([349](../../../ports/runtime/frontend_setup.inc.c#L349)); `unsigned row` ([352](../../../ports/runtime/frontend_setup.inc.c#L352)); `int x` ([352](../../../ports/runtime/frontend_setup.inc.c#L352)); `int left` ([359](../../../ports/runtime/frontend_setup.inc.c#L359)); `SetupSettingsView view` ([365](../../../ports/runtime/frontend_setup.inc.c#L365)); `int x` ([369](../../../ports/runtime/frontend_setup.inc.c#L369))
- `setup_commit_skill_sets` ([379–385](../../../ports/runtime/frontend_setup.inc.c#L379-L385)): `unsigned co` ([382](../../../ports/runtime/frontend_setup.inc.c#L382)); `unsigned shift` ([382](../../../ports/runtime/frontend_setup.inc.c#L382))
- `setup_apply_current` ([386–404](../../../ports/runtime/frontend_setup.inc.c#L386-L404)): `unsigned p` ([387](../../../ports/runtime/frontend_setup.inc.c#L387)); `int old_income` ([387](../../../ports/runtime/frontend_setup.inc.c#L387))
- `port_front_setup_option` ([415](../../../ports/runtime/frontend_setup.inc.c#L415)): `unsigned values[]` ([415](../../../ports/runtime/frontend_setup.inc.c#L415))
- `setup_click` ([417–460](../../../ports/runtime/frontend_setup.inc.c#L417-L460)): `int left` ([430](../../../ports/runtime/frontend_setup.inc.c#L430)); `unsigned p` ([440](../../../ports/runtime/frontend_setup.inc.c#L440)); `int left` ([443](../../../ports/runtime/frontend_setup.inc.c#L443))
- `port_front_prepare_two_maps` ([463–478](../../../ports/runtime/frontend_setup.inc.c#L463-L478)): `extern BattleSaveSkillSet data_022a72c8[ARMY_SLOT_COUNT][PLAYER_CO_COUNT]` ([469](../../../ports/runtime/frontend_setup.inc.c#L469)); `BattleSaveSkillSet first[ARMY_SLOT_COUNT]` ([470](../../../ports/runtime/frontend_setup.inc.c#L470))
