# `ports/windows/battle_main.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/windows/battle_main.c) · 824 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static int prepare_two_front_views(void)` | [51–56](../../../ports/windows/battle_main.c#L51-L56) | `port_two_front_active`, `port_map_view_init_pair`, `port_two_front_current`, `port_map_camera_init` |
| `static int match_results_visible(void)` | [57–60](../../../ports/windows/battle_main.c#L57-L60) | `port_match_finished`, `port_campaign_busy`, `port_two_front_active`, `port_two_front_current` |
| `static void apply_battle_wipe(u32 *screen,int closing,unsigned progress)` | [67–81](../../../ports/windows/battle_main.c#L67-L81) | `Math_Ease` |
| `static unsigned advance_battle_wipe(unsigned progress)` | [83–87](../../../ports/windows/battle_main.c#L83-L87) | — |
| `static int present_frame(int front)` | [89–129](../../../ports/windows/battle_main.c#L89-L129) | `port_sdl_intro_view`, `port_front_intro_frame`, `port_sdl_dual`, `port_sdl_showing_upper`, `port_front_war_picker_active`, `port_front_war_picker_draw`, `port_sdl_upper`, `port_sdl_present`, `port_front_hard_picker_active`, `port_front_hard_picker_draw`, `port_front_draw_top`, `match_results_visible`, `port_cutscene_active`, `port_power_present_active`, `port_match_draw_upper`, `port_menu_draw_upper`, `port_power_present_draw_upper`, `port_campaign_setup_active` |
| `static void dump_frame(const char *path)` | [137–150](../../../ports/windows/battle_main.c#L137-L150) | `fopen`, `port_sdl_dual`, `port_sdl_visible_pixels`, `fprintf`, `fwrite`, `fclose` |
| `static int live_service_init(void)` | [154–160](../../../ports/windows/battle_main.c#L154-L160) | `PortRetailAi_ServiceViewInit` |
| `static void initialize(void)` | [161–247](../../../ports/windows/battle_main.c#L161-L247) | `port_campaign_reset`, `port_battle_prepare_two_maps`, `port_two_front_begin`, `port_map_view_init_pair`, `live_service_init`, `port_input_init`, `port_front_prepare_two_maps`, `port_cutscene_map_transitions`, `port_map_camera_follow`, `port_battle_save_load`, `port_map_view_init`, `port_front_prepare_design_battle`, `port_diagnostic`, `port_co_select`, `port_turn_start_battle`, `port_survival_prepare`, `port_cutscene_enable`, `port_war_prepare` |
| `static void import_retail_battle(void)` | [250](../../../ports/windows/battle_main.c#L250) | `port_battle_save_import_retail` |
| `static void use_game_asset_directory(void)` | [254–272](../../../ports/windows/battle_main.c#L254-L272) | `getenv`, `port_windows_module_folder`, `port_windows_has_prepared_assets`, `port_windows_has_assets`, `port_windows_find_assets`, `SetCurrentDirectoryW`, `_putenv_s`, `port_windows_has_directory` |
| `int main(int argc,char **argv)` | [275–824](../../../ports/windows/battle_main.c#L275-L824) | `use_game_asset_directory`, `strcmp`, `fprintf`, `port_diagnostic_open`, `perror`, `strtoul`, `port_campaign_map`, `port_diagnostic`, `puts`, `port_native_ui_load`, `port_native_startup_load`, `port_native_presentation_load`, `port_native_campaign_load`, `port_sdl_check_sound_pack`, `malloc`, `port_retail_save_read`, `free`, `port_retail_save_enabled` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static PortTaskRuntime runtime` | [47](../../../ports/windows/battle_main.c#L47) | `static PortTaskRuntime runtime;` |
| `static uint32_t pixels[256*192]` | [48](../../../ports/windows/battle_main.c#L48) | `static uint32_t pixels[256*192],upper_pixels[256*192];` |
| `static int two_front_views` | [50](../../../ports/windows/battle_main.c#L50) | `static int two_front_views,rendered_front;` |
| `static unsigned battle_wipe_close` | [62](../../../ports/windows/battle_main.c#L62) | `static unsigned battle_wipe_close,battle_wipe_open=BATTLE_WIPE_END;` |
| `static int pending_versus_launch` | [63](../../../ports/windows/battle_main.c#L63) | `static int pending_versus_launch;` |
| `static int initialization_failed` | [130](../../../ports/windows/battle_main.c#L130) | `static int initialization_failed;` |
| `static int smoke_mode` | [131](../../../ports/windows/battle_main.c#L131) | `static int smoke_mode;` |
| `static int deployment_mode` | [132](../../../ports/windows/battle_main.c#L132) | `static int deployment_mode;` |
| `static MapUnit *test_unit` | [134](../../../ports/windows/battle_main.c#L134) | `static MapUnit *test_unit;` |
| `static unsigned selected_map` | [151](../../../ports/windows/battle_main.c#L151) | `static unsigned selected_map=1;` |
| `static int design_game` | [152](../../../ports/windows/battle_main.c#L152) | `static int design_game,war_game,survival_game;` |
| `static int continue_game` | [153](../../../ports/windows/battle_main.c#L153) | `static int continue_game,campaign_game,two_front_smoke,linked_versus;` |
| `static const BattleSaveRecord *retail_battle` | [249](../../../ports/windows/battle_main.c#L249) | `static const BattleSaveRecord *retail_battle;static int retail_battle_ok;` |
| `static int retail_battle_ok` | [249](../../../ports/windows/battle_main.c#L249) | `static int retail_battle_ok;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `apply_battle_wipe` ([67–81](../../../ports/windows/battle_main.c#L67-L81)): `int curve` ([69](../../../ports/windows/battle_main.c#L69)); `int width` ([70](../../../ports/windows/battle_main.c#L70)); `int height` ([71](../../../ports/windows/battle_main.c#L71)); `int top` ([73](../../../ports/windows/battle_main.c#L73)); `int left` ([75](../../../ports/windows/battle_main.c#L75))
- `present_frame` ([89–129](../../../ports/windows/battle_main.c#L89-L129)): `int upper_visible` ([91](../../../ports/windows/battle_main.c#L91)); `int wiping` ([92](../../../ports/windows/battle_main.c#L92)); `unsigned progress` ([93](../../../ports/windows/battle_main.c#L93))
- `dump_frame` ([137–150](../../../ports/windows/battle_main.c#L137-L150)): `FILE *image` ([138](../../../ports/windows/battle_main.c#L138)); `unsigned at` ([140](../../../ports/windows/battle_main.c#L140)); `const uint32_t *output` ([140](../../../ports/windows/battle_main.c#L140)); `unsigned index` ([143](../../../ports/windows/battle_main.c#L143)); `unsigned char rgb[3]` ([145](../../../ports/windows/battle_main.c#L145))
- `initialize` ([161–247](../../../ports/windows/battle_main.c#L161-L247)): `static const unsigned design_cos[]` ([189](../../../ports/windows/battle_main.c#L189)); `unsigned p` ([241](../../../ports/windows/battle_main.c#L241)); `Player *player` ([241](../../../ports/windows/battle_main.c#L241)); `MapUnit *unit` ([241](../../../ports/windows/battle_main.c#L241))
- `main` ([275–824](../../../ports/windows/battle_main.c#L275-L824)): `const char *retail_path` ([279](../../../ports/windows/battle_main.c#L279)); `unsigned retail_profile` ([279](../../../ports/windows/battle_main.c#L279)); `int arg` ([280](../../../ports/windows/battle_main.c#L280)); `int next` ([283](../../../ports/windows/battle_main.c#L283)); `char *end` ([294](../../../ports/windows/battle_main.c#L294)); `const char *value` ([295](../../../ports/windows/battle_main.c#L295)); `unsigned long mission` ([296](../../../ports/windows/battle_main.c#L296)); `int profile` ([310](../../../ports/windows/battle_main.c#L310)); `char *end` ([310](../../../ports/windows/battle_main.c#L310)); `unsigned long value` ([310](../../../ports/windows/battle_main.c#L310)); `PortRetailSave *save` ([325](../../../ports/windows/battle_main.c#L325)); `char why[192]` ([325](../../../ports/windows/battle_main.c#L325)); `int ok` ([327](../../../ports/windows/battle_main.c#L327)); `PortRetailSave *save` ([344](../../../ports/windows/battle_main.c#L344)); `char why[192]` ([344](../../../ports/windows/battle_main.c#L344)); `unsigned frame` ([357](../../../ports/windows/battle_main.c#L357)); `uint32_t audio_song` ([358](../../../ports/windows/battle_main.c#L358)); `int audio_sound_room` ([358](../../../ports/windows/battle_main.c#L358)); +57 more candidates in source
