# `ports/windows/battle_main.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/windows/battle_main.c) · 899 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static int single_ds_battle(int frontend)` | [56–62](../../../ports/windows/battle_main.c#L56-L62) | `port_sdl_dual`, `port_two_front_active`, `port_campaign_setup_active`, `port_war_setup_active` |
| `static void follow_ds_battle_front(int frontend)` | [63–69](../../../ports/windows/battle_main.c#L63-L69) | `single_ds_battle`, `port_linked_display_follow`, `port_two_front_current`, `port_sdl_show_bottom` |
| `static uint16_t ds_battle_visible_input(int frontend,uint16_t held)` | [70–73](../../../ports/windows/battle_main.c#L70-L73) | `port_linked_display_input`, `single_ds_battle`, `port_sdl_showing_upper` |
| `static int prepare_two_front_views(void)` | [75–80](../../../ports/windows/battle_main.c#L75-L80) | `port_two_front_active`, `port_map_view_init_pair`, `port_two_front_current`, `port_map_camera_init` |
| `static int match_results_visible(void)` | [81–84](../../../ports/windows/battle_main.c#L81-L84) | `port_match_finished`, `port_campaign_busy`, `port_two_front_active`, `port_two_front_current` |
| `static void apply_battle_wipe(u32 *screen,int closing,unsigned progress)` | [91–105](../../../ports/windows/battle_main.c#L91-L105) | `Math_Ease` |
| `static unsigned advance_battle_wipe(unsigned progress)` | [107–111](../../../ports/windows/battle_main.c#L107-L111) | — |
| `static int present_frame(int front)` | [113–157](../../../ports/windows/battle_main.c#L113-L157) | `port_sdl_set_swap_allowed`, `port_front_screen_swap_allowed`, `port_sdl_intro_view`, `port_front_intro_frame`, `follow_ds_battle_front`, `port_sdl_dual`, `port_sdl_showing_upper`, `port_front_war_picker_active`, `port_front_war_picker_draw`, `port_sdl_upper`, `port_sdl_present`, `port_front_hard_picker_active`, `port_front_hard_picker_draw`, `port_front_draw_top`, `match_results_visible`, `port_cutscene_active`, `port_power_present_active`, `port_match_draw_upper` |
| `static void dump_frame(const char *path)` | [165–178](../../../ports/windows/battle_main.c#L165-L178) | `fopen`, `port_sdl_dual`, `port_sdl_visible_pixels`, `fprintf`, `fwrite`, `fclose` |
| `static int live_service_init(void)` | [182–188](../../../ports/windows/battle_main.c#L182-L188) | `PortRetailAi_ServiceViewInit` |
| `static void initialize(void)` | [189–275](../../../ports/windows/battle_main.c#L189-L275) | `port_campaign_reset`, `port_battle_prepare_two_maps`, `port_two_front_begin`, `port_map_view_init_pair`, `live_service_init`, `port_input_init`, `port_front_prepare_two_maps`, `port_cutscene_map_transitions`, `port_map_camera_follow`, `port_battle_save_load`, `port_map_view_init`, `port_front_prepare_design_battle`, `port_diagnostic`, `port_co_select`, `port_turn_start_battle`, `port_survival_prepare`, `port_cutscene_enable`, `port_war_prepare` |
| `static void import_retail_battle(void)` | [278](../../../ports/windows/battle_main.c#L278) | `port_battle_save_import_retail` |
| `static void use_game_asset_directory(void)` | [282–300](../../../ports/windows/battle_main.c#L282-L300) | `getenv`, `port_windows_module_folder`, `port_windows_has_prepared_assets`, `port_windows_has_assets`, `port_windows_find_assets`, `SetCurrentDirectoryW`, `_putenv_s`, `port_windows_has_directory` |
| `int main(int argc,char **argv)` | [303–899](../../../ports/windows/battle_main.c#L303-L899) | `use_game_asset_directory`, `strcmp`, `fprintf`, `port_diagnostic_open`, `perror`, `strtoul`, `port_campaign_map`, `port_diagnostic`, `puts`, `port_native_ui_load`, `port_native_startup_load`, `port_native_presentation_load`, `port_native_campaign_load`, `port_sdl_check_sound_pack`, `malloc`, `port_retail_save_read`, `free`, `port_retail_save_enabled` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static PortTaskRuntime runtime` | [48](../../../ports/windows/battle_main.c#L48) | `static PortTaskRuntime runtime;` |
| `static uint32_t pixels[256*192]` | [49](../../../ports/windows/battle_main.c#L49) | `static uint32_t pixels[256*192],upper_pixels[256*192];` |
| `static int two_front_views` | [51](../../../ports/windows/battle_main.c#L51) | `static int two_front_views,rendered_front;` |
| `static PortLinkedDisplay linked_display` | [55](../../../ports/windows/battle_main.c#L55) | `static PortLinkedDisplay linked_display = {.front = -1};` |
| `static unsigned battle_wipe_close` | [86](../../../ports/windows/battle_main.c#L86) | `static unsigned battle_wipe_close,battle_wipe_open=BATTLE_WIPE_END;` |
| `static int pending_versus_launch` | [87](../../../ports/windows/battle_main.c#L87) | `static int pending_versus_launch;` |
| `static int initialization_failed` | [158](../../../ports/windows/battle_main.c#L158) | `static int initialization_failed;` |
| `static int smoke_mode` | [159](../../../ports/windows/battle_main.c#L159) | `static int smoke_mode;` |
| `static int deployment_mode` | [160](../../../ports/windows/battle_main.c#L160) | `static int deployment_mode;` |
| `static MapUnit *test_unit` | [162](../../../ports/windows/battle_main.c#L162) | `static MapUnit *test_unit;` |
| `static unsigned selected_map` | [179](../../../ports/windows/battle_main.c#L179) | `static unsigned selected_map=1;` |
| `static int design_game` | [180](../../../ports/windows/battle_main.c#L180) | `static int design_game,war_game,survival_game;` |
| `static int continue_game` | [181](../../../ports/windows/battle_main.c#L181) | `static int continue_game,campaign_game,two_front_smoke,linked_versus;` |
| `static const BattleSaveRecord *retail_battle` | [277](../../../ports/windows/battle_main.c#L277) | `static const BattleSaveRecord *retail_battle;static int retail_battle_ok;` |
| `static int retail_battle_ok` | [277](../../../ports/windows/battle_main.c#L277) | `static int retail_battle_ok;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `follow_ds_battle_front` ([63–69](../../../ports/windows/battle_main.c#L63-L69)): `int enabled` ([65](../../../ports/windows/battle_main.c#L65))
- `apply_battle_wipe` ([91–105](../../../ports/windows/battle_main.c#L91-L105)): `int curve` ([93](../../../ports/windows/battle_main.c#L93)); `int width` ([94](../../../ports/windows/battle_main.c#L94)); `int height` ([95](../../../ports/windows/battle_main.c#L95)); `int top` ([97](../../../ports/windows/battle_main.c#L97)); `int left` ([99](../../../ports/windows/battle_main.c#L99))
- `present_frame` ([113–157](../../../ports/windows/battle_main.c#L113-L157)): `int upper_visible` ([119](../../../ports/windows/battle_main.c#L119)); `int wiping` ([120](../../../ports/windows/battle_main.c#L120)); `unsigned progress` ([121](../../../ports/windows/battle_main.c#L121))
- `dump_frame` ([165–178](../../../ports/windows/battle_main.c#L165-L178)): `FILE *image` ([166](../../../ports/windows/battle_main.c#L166)); `unsigned at` ([168](../../../ports/windows/battle_main.c#L168)); `const uint32_t *output` ([168](../../../ports/windows/battle_main.c#L168)); `unsigned index` ([171](../../../ports/windows/battle_main.c#L171)); `unsigned char rgb[3]` ([173](../../../ports/windows/battle_main.c#L173))
- `initialize` ([189–275](../../../ports/windows/battle_main.c#L189-L275)): `static const unsigned design_cos[]` ([217](../../../ports/windows/battle_main.c#L217)); `unsigned p` ([269](../../../ports/windows/battle_main.c#L269)); `Player *player` ([269](../../../ports/windows/battle_main.c#L269)); `MapUnit *unit` ([269](../../../ports/windows/battle_main.c#L269))
- `main` ([303–899](../../../ports/windows/battle_main.c#L303-L899)): `const char *retail_path` ([307](../../../ports/windows/battle_main.c#L307)); `unsigned retail_profile` ([307](../../../ports/windows/battle_main.c#L307)); `int arg` ([308](../../../ports/windows/battle_main.c#L308)); `int next` ([311](../../../ports/windows/battle_main.c#L311)); `char *end` ([322](../../../ports/windows/battle_main.c#L322)); `const char *value` ([323](../../../ports/windows/battle_main.c#L323)); `unsigned long mission` ([324](../../../ports/windows/battle_main.c#L324)); `int profile` ([338](../../../ports/windows/battle_main.c#L338)); `char *end` ([338](../../../ports/windows/battle_main.c#L338)); `unsigned long value` ([338](../../../ports/windows/battle_main.c#L338)); `PortRetailSave *save` ([353](../../../ports/windows/battle_main.c#L353)); `char why[192]` ([353](../../../ports/windows/battle_main.c#L353)); `int ok` ([355](../../../ports/windows/battle_main.c#L355)); `PortRetailSave *save` ([372](../../../ports/windows/battle_main.c#L372)); `char why[192]` ([372](../../../ports/windows/battle_main.c#L372)); `unsigned frame` ([386](../../../ports/windows/battle_main.c#L386)); `uint32_t audio_song` ([387](../../../ports/windows/battle_main.c#L387)); `int audio_sound_room` ([387](../../../ports/windows/battle_main.c#L387)); +58 more candidates in source
