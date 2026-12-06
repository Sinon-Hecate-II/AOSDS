# `ports/runtime/frontend_setup.inc.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/frontend_setup.inc.c) · 465 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static unsigned setup_players(void)` | [14](../../../ports/runtime/frontend_setup.inc.c#L14) | — |
| `static void setup_goal_bounds(unsigned *min,unsigned *max)` | [15–20](../../../ports/runtime/frontend_setup.inc.c#L15-L20) | — |
| `static void setup_validate_teams(void)` | [21](../../../ports/runtime/frontend_setup.inc.c#L21) | `setup_players` |
| `static void setup_cycle_team(unsigned player)` | [22–25](../../../ports/runtime/frontend_setup.inc.c#L22-L25) | `setup_players` |
| `static unsigned setup_co_at(unsigned p,unsigned slot)` | [30](../../../ports/runtime/frontend_setup.inc.c#L30) | — |
| `static int setup_co_allowed(unsigned p,unsigned slot,unsigned co)` | [31–34](../../../ports/runtime/frontend_setup.inc.c#L31-L34) | `setup_co_at` |
| `static unsigned setup_step_co(unsigned p,unsigned slot,unsigned co,int delta)` | [35–40](../../../ports/runtime/frontend_setup.inc.c#L35-L40) | `ARRAY_COUNT`, `setup_co_allowed` |
| `static void setup_begin_cos(void)` | [43–55](../../../ports/runtime/frontend_setup.inc.c#L43-L55) | `shop_seed_flags`, `shop_seed_co_flags`, `setup_co_allowed`, `setup_step_co`, `port_versus_skill_set`, `setup_co_at` |
| `static unsigned setup_order_row(unsigned i)` | [57](../../../ports/runtime/frontend_setup.inc.c#L57) | `setup_players` |
| `static void setup_move_cursor(int delta)` | [58](../../../ports/runtime/frontend_setup.inc.c#L58) | `setup_players`, `setup_order_row` |
| `static void setup_step_set(int delta)` | [59](../../../ports/runtime/frontend_setup.inc.c#L59) | `setup_players`, `port_unit_audio_effect` |
| `static void setup_change(int delta)` | [60–78](../../../ports/runtime/frontend_setup.inc.c#L60-L78) | `setup_players`, `setup_step_co`, `setup_co_at`, `port_unit_audio_effect`, `setup_goal_bounds` |
| `static int setup_next(void)` | [79–96](../../../ports/runtime/frontend_setup.inc.c#L79-L96) | — |
| `static unsigned setup_skill_co(void)` | [103–108](../../../ports/runtime/frontend_setup.inc.c#L103-L108) | `setup_players` |
| `static int setup_skills_enabled(void)` | [113–116](../../../ports/runtime/frontend_setup.inc.c#L113-L116) | `GameFlag_IsSet` |
| `static void setup_open_skills(void)` | [118–126](../../../ports/runtime/frontend_setup.inc.c#L118-L126) | `setup_skills_enabled`, `setup_skill_co`, `port_campaign_skill_rank`, `port_unit_audio_effect`, `force_rank_open_for` |
| `static int setup_co_input(u16 pressed,u16 repeat)` | [130–149](../../../ports/runtime/frontend_setup.inc.c#L130-L149) | `setup_move_cursor`, `setup_change`, `setup_skills_enabled`, `setup_step_set`, `setup_open_skills`, `setup_cycle_team`, `setup_next` |
| `static int setup_input(void)` | [151–169](../../../ports/runtime/frontend_setup.inc.c#L151-L169) | `force_rank_input`, `setup_co_input`, `setup_change`, `setup_next` |
| `static int setup_panel_x(unsigned p)` | [172](../../../ports/runtime/frontend_setup.inc.c#L172) | `setup_players` |
| `static int setup_panels_load(void)` | [174–179](../../../ports/runtime/frontend_setup.inc.c#L174-L179) | `read_file`, `port_lz77`, `free`, `memcpy` |
| `static void setup_panel_at(u32 *pixels,unsigned army,int x,int summary)` | [180–193](../../../ports/runtime/frontend_setup.inc.c#L180-L193) | `colour` |
| `static void setup_panel(u32 *pixels,unsigned player,int summary)` | [194–198](../../../ports/runtime/frontend_setup.inc.c#L194-L198) | `setup_players`, `setup_panel_x`, `setup_panel_at` |
| `static void setup_medium(u32 *pixels,unsigned co,int x,int y)` | [200–206](../../../ports/runtime/frontend_setup.inc.c#L200-L206) | `snprintf`, `load`, `sprite` |
| `static void setup_draw_skills(u32 *pixels,int x,int y,unsigned co,unsigned set)` | [207–220](../../../ports/runtime/frontend_setup.inc.c#L207-L220) | `selector_window`, `port_campaign_skill_slots`, `port_campaign_skill_rank`, `port_skill_read_for`, `sprite` |
| `static void setup_arrow(u32 *pixels,int x,int y,int down)` | [221](../../../ports/runtime/frontend_setup.inc.c#L221) | `sprite` |
| `static int setup_draw_cos(u32 *pixels,int upper)` | [223–252](../../../ports/runtime/frontend_setup.inc.c#L223-L252) | `setup_skill_co`, `setup_skills_enabled`, `mode_heading`, `setup_draw_skills`, `port_front_icon`, `port_ui_text`, `Text_Get`, `setup_panels_load`, `setup_players`, `setup_panel_x`, `setup_panel`, `setup_arrow`, `setup_frame`, `setup_medium`, `corner`, `sprite`, `back_button` |
| `void port_front_settings_arrow(u32 *pixels,int x,int y,int down)` | [255–258](../../../ports/runtime/frontend_setup.inc.c#L255-L258) | `sprite` |
| `static void setup_draw_setting(u32 *pixels,unsigned row,SetupSettingsView view,int arrows)` | [264–290](../../../ports/runtime/frontend_setup.inc.c#L264-L290) | `port_front_icon`, `snprintf`, `port_front_settings_arrow` |
| `void port_front_roster_arrow(u32 *pixels,int x,int y,int down)` | [292–296](../../../ports/runtime/frontend_setup.inc.c#L292-L296) | `extra_resources`, `sprite` |
| `int port_front_battle_rules(u32 *pixels,int upper,unsigned selected)` | [298–336](../../../ports/runtime/frontend_setup.inc.c#L298-L336) | `extra_resources`, `map_background`, `mode_heading`, `setup_panels_load`, `setup_panel_at`, `setup_medium`, `setup_frame`, `port_front_icon`, `clipped_name`, `Text_Get`, `ARRAY_COUNT`, `setup_draw_setting`, `corner`, `back_button` |
| `static int setup_draw(u32 *pixels,int upper)` | [338–369](../../../ports/runtime/frontend_setup.inc.c#L338-L369) | `force_rank_draw`, `map_background`, `setup_draw_cos`, `mode_heading`, `setup_panels_load`, `setup_players`, `setup_panel`, `setup_medium`, `setup_frame`, `port_front_icon`, `memset`, `clipped_name`, `Text_Get`, `port_ui_text`, `ARRAY_COUNT`, `setup_draw_setting`, `corner`, `sprite` |
| `unsigned port_front_setup_cpu(unsigned p)` | [370](../../../ports/runtime/frontend_setup.inc.c#L370) | — |
| `static void setup_commit_skill_sets(void)` | [371–377](../../../ports/runtime/frontend_setup.inc.c#L371-L377) | `setup_players`, `setup_co_at`, `port_versus_progress_save_set_indices`, `port_diagnostic` |
| `static void setup_apply_current(unsigned front)` | [378–396](../../../ports/runtime/frontend_setup.inc.c#L378-L396) | `Map_CountPlayerProperties`, `port_co_set_pair`, `port_weather_configure`, `port_versus_skill_apply`, `port_co_refresh`, `Map_RebuildUnitTiles`, `port_cutscene_enable`, `port_map_view_init`, `port_task_fault` |
| `unsigned port_front_setup_co(unsigned p,unsigned slot)` | [398](../../../ports/runtime/frontend_setup.inc.c#L398) | — |
| `unsigned port_front_setup_skill_set(unsigned p,unsigned slot)` | [400](../../../ports/runtime/frontend_setup.inc.c#L400) | — |
| `unsigned port_front_setup_weather(void)` | [402](../../../ports/runtime/frontend_setup.inc.c#L402) | — |
| `unsigned port_front_setup_ai(void)` | [404](../../../ports/runtime/frontend_setup.inc.c#L404) | — |
| `unsigned port_front_map_players(void)` | [406](../../../ports/runtime/frontend_setup.inc.c#L406) | `setup_players` |
| `unsigned port_front_setup_option(unsigned row)` | [407](../../../ports/runtime/frontend_setup.inc.c#L407) | — |
| `static int setup_click(int x,int y)` | [409–447](../../../ports/runtime/frontend_setup.inc.c#L409-L447) | `force_rank_pointer`, `setup_next`, `setup_skills_enabled`, `setup_open_skills`, `setup_step_set`, `setup_players`, `setup_panel_x`, `setup_change`, `ARRAY_COUNT` |
| `void port_front_apply_setup(void)` | [449](../../../ports/runtime/frontend_setup.inc.c#L449) | `setup_commit_skill_sets`, `setup_apply_current` |
| `int port_front_prepare_two_maps(void)` | [450–465](../../../ports/runtime/frontend_setup.inc.c#L450-L465) | `port_battle_versus_ds_map`, `port_front_second_map`, `port_battle_prepare_two_maps`, `setup_commit_skill_sets`, `setup_apply_current`, `port_map_view_init_pair`, `port_task_fault`, `PortTask_IsHalted` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `extern u8 port_co_palettes[CO_COUNT][32]` | [12](../../../ports/runtime/frontend_setup.inc.c#L12) | `extern u8 port_co_palettes[CO_COUNT][32];` |
| `static unsigned setup_sets[4][2]` | [28](../../../ports/runtime/frontend_setup.inc.c#L28) | `static unsigned setup_sets[4][2];` |
| `static int setup_skill_picker` | [29](../../../ports/runtime/frontend_setup.inc.c#L29) | `static int setup_skill_picker;` |
| `extern char port_co_medium_names[CO_COUNT][4]` | [171](../../../ports/runtime/frontend_setup.inc.c#L171) | `extern char port_co_medium_names[CO_COUNT][4];` |
| `static u8 setup_panel_tiles[4096]` | [173](../../../ports/runtime/frontend_setup.inc.c#L173) | `static u8 setup_panel_tiles[4096],setup_panel_resource[2092];static int setup_panel_ready;` |
| `static int setup_panel_ready` | [173](../../../ports/runtime/frontend_setup.inc.c#L173) | `static int setup_panel_ready;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `setup_goal_bounds` ([15–20](../../../ports/runtime/frontend_setup.inc.c#L15-L20)): `extern s8 Ov000_gUrbanTerrain[]` ([16](../../../ports/runtime/frontend_setup.inc.c#L16)); `const VersusMap *m` ([16](../../../ports/runtime/frontend_setup.inc.c#L16)); `unsigned i` ([16](../../../ports/runtime/frontend_setup.inc.c#L16))
- `setup_validate_teams` ([21](../../../ports/runtime/frontend_setup.inc.c#L21)): `unsigned i` ([21](../../../ports/runtime/frontend_setup.inc.c#L21))
- `setup_cycle_team` ([22–25](../../../ports/runtime/frontend_setup.inc.c#L22-L25)): `unsigned i` ([23](../../../ports/runtime/frontend_setup.inc.c#L23))
- `setup_step_co` ([35–40](../../../ports/runtime/frontend_setup.inc.c#L35-L40)): `unsigned n` ([36](../../../ports/runtime/frontend_setup.inc.c#L36)); `unsigned candidate` ([38](../../../ports/runtime/frontend_setup.inc.c#L38))
- `setup_begin_cos` ([43–55](../../../ports/runtime/frontend_setup.inc.c#L43-L55)): `unsigned have` ([45](../../../ports/runtime/frontend_setup.inc.c#L45)); `static const unsigned fallback[4][2]` ([47](../../../ports/runtime/frontend_setup.inc.c#L47))
- `setup_order_row` ([57](../../../ports/runtime/frontend_setup.inc.c#L57)): `unsigned n` ([57](../../../ports/runtime/frontend_setup.inc.c#L57))
- `setup_move_cursor` ([58](../../../ports/runtime/frontend_setup.inc.c#L58)): `unsigned n` ([58](../../../ports/runtime/frontend_setup.inc.c#L58))
- `setup_step_set` ([59](../../../ports/runtime/frontend_setup.inc.c#L59)): `unsigned *set` ([59](../../../ports/runtime/frontend_setup.inc.c#L59))
- `setup_change` ([60–78](../../../ports/runtime/frontend_setup.inc.c#L60-L78)): `unsigned p` ([62](../../../ports/runtime/frontend_setup.inc.c#L62)); `unsigned value` ([64](../../../ports/runtime/frontend_setup.inc.c#L64)); `int funds` ([72](../../../ports/runtime/frontend_setup.inc.c#L72)); `unsigned min` ([74](../../../ports/runtime/frontend_setup.inc.c#L74))
- `setup_open_skills` ([118–126](../../../ports/runtime/frontend_setup.inc.c#L118-L126)): `unsigned co` ([121](../../../ports/runtime/frontend_setup.inc.c#L121))
- `setup_input` ([151–169](../../../ports/runtime/frontend_setup.inc.c#L151-L169)): `const unsigned rows` ([160](../../../ports/runtime/frontend_setup.inc.c#L160))
- `setup_panels_load` ([174–179](../../../ports/runtime/frontend_setup.inc.c#L174-L179)): `size_t size` ([174](../../../ports/runtime/frontend_setup.inc.c#L174)); `u8 *data` ([174](../../../ports/runtime/frontend_setup.inc.c#L174))
- `setup_panel_at` ([180–193](../../../ports/runtime/frontend_setup.inc.c#L180-L193)): `const u8 *block` ([181](../../../ports/runtime/frontend_setup.inc.c#L181)); `unsigned w` ([182](../../../ports/runtime/frontend_setup.inc.c#L182)); `int row` ([182](../../../ports/runtime/frontend_setup.inc.c#L182)); `unsigned e` ([184](../../../ports/runtime/frontend_setup.inc.c#L184)); `unsigned sx` ([188](../../../ports/runtime/frontend_setup.inc.c#L188)); `int px` ([189](../../../ports/runtime/frontend_setup.inc.c#L189))
- `setup_panel` ([194–198](../../../ports/runtime/frontend_setup.inc.c#L194-L198)): `int x` ([196](../../../ports/runtime/frontend_setup.inc.c#L196))
- `setup_medium` ([200–206](../../../ports/runtime/frontend_setup.inc.c#L200-L206)): `static u8 pictures[CO_COUNT][576]` ([201](../../../ports/runtime/frontend_setup.inc.c#L201)); `char path[32]` ([201](../../../ports/runtime/frontend_setup.inc.c#L201)); `static const unsigned pieces[][5]` ([202](../../../ports/runtime/frontend_setup.inc.c#L202))
- `setup_draw_skills` ([207–220](../../../ports/runtime/frontend_setup.inc.c#L207-L220)): `ForceRankSet skills` ([208](../../../ports/runtime/frontend_setup.inc.c#L208)); `unsigned slots` ([210](../../../ports/runtime/frontend_setup.inc.c#L210)); `int px` ([213](../../../ports/runtime/frontend_setup.inc.c#L213)); `const u8 *tiles` ([216](../../../ports/runtime/frontend_setup.inc.c#L216))
- `setup_draw_cos` ([223–252](../../../ports/runtime/frontend_setup.inc.c#L223-L252)): `unsigned p` ([224](../../../ports/runtime/frontend_setup.inc.c#L224)); `int skills` ([225](../../../ports/runtime/frontend_setup.inc.c#L225)); `int x` ([228](../../../ports/runtime/frontend_setup.inc.c#L228)); `int x` ([233](../../../ports/runtime/frontend_setup.inc.c#L233)); `int left` ([240](../../../ports/runtime/frontend_setup.inc.c#L240))
- `setup_draw_setting` ([264–290](../../../ports/runtime/frontend_setup.inc.c#L264-L290)): `const int x` ([266](../../../ports/runtime/frontend_setup.inc.c#L266)); `const int y` ([267](../../../ports/runtime/frontend_setup.inc.c#L267)); `static const unsigned weather_icons[]` ([268](../../../ports/runtime/frontend_setup.inc.c#L268)); `const unsigned icons[]` ([269](../../../ports/runtime/frontend_setup.inc.c#L269)); `unsigned value` ([275](../../../ports/runtime/frontend_setup.inc.c#L275)); `char digits[12]` ([277](../../../ports/runtime/frontend_setup.inc.c#L277)); `int count` ([278](../../../ports/runtime/frontend_setup.inc.c#L278)); `int left` ([279](../../../ports/runtime/frontend_setup.inc.c#L279)); `int inset` ([283](../../../ports/runtime/frontend_setup.inc.c#L283))
- `port_front_battle_rules` ([298–336](../../../ports/runtime/frontend_setup.inc.c#L298-L336)): `const Unk_02080440_48 *battle` ([302](../../../ports/runtime/frontend_setup.inc.c#L302)); `const SetupSettingsView view` ([303](../../../ports/runtime/frontend_setup.inc.c#L303)); `unsigned count` ([311](../../../ports/runtime/frontend_setup.inc.c#L311)); `const Player *player` ([313](../../../ports/runtime/frontend_setup.inc.c#L313)); `unsigned army` ([314](../../../ports/runtime/frontend_setup.inc.c#L314)); `int x` ([316](../../../ports/runtime/frontend_setup.inc.c#L316)); `static const unsigned weather_help[]` ([323](../../../ports/runtime/frontend_setup.inc.c#L323)); `const unsigned help[]` ([324](../../../ports/runtime/frontend_setup.inc.c#L324)); `int x` ([330](../../../ports/runtime/frontend_setup.inc.c#L330))
- `setup_draw` ([338–369](../../../ports/runtime/frontend_setup.inc.c#L338-L369)): `unsigned p` ([339](../../../ports/runtime/frontend_setup.inc.c#L339)); `int x` ([346](../../../ports/runtime/frontend_setup.inc.c#L346)); `unsigned ref` ([354](../../../ports/runtime/frontend_setup.inc.c#L354)); `SetupSettingsView view` ([357](../../../ports/runtime/frontend_setup.inc.c#L357)); `int x` ([361](../../../ports/runtime/frontend_setup.inc.c#L361))
- `setup_commit_skill_sets` ([371–377](../../../ports/runtime/frontend_setup.inc.c#L371-L377)): `unsigned co` ([374](../../../ports/runtime/frontend_setup.inc.c#L374)); `unsigned shift` ([374](../../../ports/runtime/frontend_setup.inc.c#L374))
- `setup_apply_current` ([378–396](../../../ports/runtime/frontend_setup.inc.c#L378-L396)): `unsigned p` ([379](../../../ports/runtime/frontend_setup.inc.c#L379)); `int old_income` ([379](../../../ports/runtime/frontend_setup.inc.c#L379))
- `port_front_setup_option` ([407](../../../ports/runtime/frontend_setup.inc.c#L407)): `unsigned values[]` ([407](../../../ports/runtime/frontend_setup.inc.c#L407))
- `setup_click` ([409–447](../../../ports/runtime/frontend_setup.inc.c#L409-L447)): `int left` ([422](../../../ports/runtime/frontend_setup.inc.c#L422)); `int left` ([431](../../../ports/runtime/frontend_setup.inc.c#L431))
- `port_front_prepare_two_maps` ([450–465](../../../ports/runtime/frontend_setup.inc.c#L450-L465)): `extern BattleSaveSkillSet data_022a72c8[ARMY_SLOT_COUNT][PLAYER_CO_COUNT]` ([456](../../../ports/runtime/frontend_setup.inc.c#L456)); `BattleSaveSkillSet first[ARMY_SLOT_COUNT]` ([457](../../../ports/runtime/frontend_setup.inc.c#L457))
