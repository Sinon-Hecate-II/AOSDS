# Choosing the right regression test

[Contributor index](README.md) · [Verification workflow](verification.md)

A C file in `ports/tests/` is not automatically a CTest test. Use the [CMake build definitions](../../CMakeLists.txt) and the configured test list (`ctest --test-dir build/core -N` or the corresponding full build directory) as the authority. Do not infer a passing test from its filename.

## ROM-free baseline

```sh
cmake -S . -B build/core -G Ninja -DAWDS_BUILD_SDL=OFF -DAWDS_BUILD_BATTLE=OFF -DAWDS_BUILD_LAUNCHER=OFF -DAWDS_BUILD_ROM_TESTS=OFF
cmake --build build/core
ctest --test-dir build/core --output-on-failure
```

The following 15 checks are registered in the ROM-free configuration. They need no cartridge dump or extracted game data.

| CTest name | Source and purpose |
|---|---|
| `original_core_and_video` | [core_checks.c](../../ports/tests/core_checks.c): portable core and video primitives. |
| `native_combat_mode_setup` | [combat_mode_checks.c](../../ports/tests/combat_mode_checks.c): Combat setup. |
| `native_combat_arena` | [combat_arena_checks.c](../../ports/tests/combat_arena_checks.c): Combat arena logic. |
| `launcher_update_daily_schedule` | [launcher_update_schedule_checks.c](../../ports/tests/launcher_update_schedule_checks.c): update cadence. |
| `campaign_rank_order_and_timeline` | [campaign_rank_checks.c](../../ports/tests/campaign_rank_checks.c): rank/reward ordering and timeline. |
| `input_bindings_and_controller_mapping` | [input_bindings_checks.c](../../ports/tests/input_bindings_checks.c): defaults, validation, remapping and persistence. |
| `launcher_ui_geometry` | [launcher_ui_checks.c](../../ports/tests/launcher_ui_checks.c): layout, Mods notice and checkpoint title contracts. |
| `launcher_setup_progress_records` | [launcher_setup_progress_checks.c](../../ports/tests/launcher_setup_progress_checks.c): extraction progress parsing. |
| `native_design_ui_geometry_and_cursor` | [design_ui_checks.c](../../ports/tests/design_ui_checks.c): editor hitboxes/cursor. |
| `native_design_connected_terrain` | [design_connected_checks.c](../../ports/tests/design_connected_checks.c): connected map terrain. |
| `intro_wallpaper_parser` | [intro_wallpaper_checks.c](../../ports/tests/intro_wallpaper_checks.c): intro wallpaper parsing. |
| `intro_data_reader` | [intro_data_reader_checks.c](../../ports/tests/intro_data_reader_checks.c): intro resources reader. |
| `background_and_sprite_composition` | [compose_checks.c](../../ports/tests/compose_checks.c): compositor. |
| `original_task_scheduler` | [task_checks.c](../../ports/tests/task_checks.c): reconstructed task interpreter. |
| `native_linked_display_policy` | [linked_display_checks.c](../../ports/tests/linked_display_checks.c): linked view handoff and preview input isolation. |

Example: `ctest --test-dir build/core -R '^launcher_' --output-on-failure` runs the launcher-related portable tests, not the actual Win32 launcher.

## Full integration and optional targets

Follow [setup](../setup.md) to extract your own matching ROM resources and configure `AWDS_BUILD_BATTLE=ON`. These are registered test names (not recorded test results):

| Area | Test names or additional conditions |
|---|---|
| Controller backend | `native_sdl_virtual_controller` (SDL virtual-device test; skips if API unavailable or physical device attached) |
| Main menu / display | `native_single_menu_integration`, `native_single_map_integration`, `native_battle_menu_integration`, `native_display_default_integration`, `native_release_startup_diagnostics` |
| Versus CO selection | `native_versus_co_layout_integration` (shared renderer, locked/unlocked skill sets and map swap policy) |
| History / War Room | `native_history_integration`, `native_war_room_integration` (linked map launch in both layouts with retail AI) |
| Linked display | `native_ds_battle_single_integration`, `native_ds_battle_dual_integration`, `native_linked_campaign_single_integration` (retail AI and local data) |
| Campaign mission openings | `native_campaign_opening_*` (56 difficulty/map fixtures), `native_campaign_audit_*` (early and middle objective regressions) |
| Campaign tutorial meter | `native_campaign_power_meter` (Normal 1–5 and Hard 1 opening-turn HUD visibility) |
| Battle renderer | `native_battlefield_ambient`, `native_hq_army_styles`, `native_power_highlight_timing`, `native_active_power_glow` |
| Optional gameplay | `native_optional_free_transport`, `native_optional_free_transport_native_save`, `native_optional_free_transport_retail_save` |
| Results / audio | `native_retail_results`, `native_co_music_integration`, `native_audio_integration` |
| Retail AI enabled | `native_delete_unit_and_clouds`, `native_repeated_dual_strikes`, `native_field_destruction`, `native_retail_special_suspend`, `native_campaign_finale`, `native_campaign_after_omens`, `native_campaign_labs` |
| Extended checks enabled | `native_cutscene_integration`, `native_co_integration`, `native_menu_integration`, `native_versus_integration`, `native_fuel_integration`, `native_weather_integration`, `native_match_integration`, `native_battle_reactions`, `native_display_single_integration` |
| Extended checks + retail AI | `native_sub_audio_channel`, `native_retail_ai_services` |
| ROM tests enabled | `original_text_against_rom`, `original_font_rendering` |
| Local generated portrait exists | `native_asset_load_and_render` |

`AWDS_EXTENDED_CHECKS` is configured within the battle-build branch. The default release configuration disables it. Some full integration tests specify their own temporary save paths, while others use defaults; inspect `set_tests_properties` and the test source before running. Keep full integration tests in a disposable checkout and never expose personal save paths.

## Standalone regression fixtures

The [campaign skill strip](../../ports/tests/campaign_skill_strip_checks.c), [Normal selector capture](../../ports/tests/normal_campaign_selector_capture.c), [Hard selector capture](../../ports/tests/hard_campaign_selector_capture.c), [Versus skill editor](../../ports/tests/versus_skill_editor_checks.c), [Versus skill launch](../../ports/tests/versus_skill_launch_checks.c) and [DS Battle skill handoff](../../ports/tests/versus_ds_skill_checks.c) are useful specialist fixtures, but the current CMake file does not register them as independent CTest targets. Read each fixture's entry point and link against the matching runtime, or explicitly register a new target with the required resources and isolated save paths. Files ending `.inc.c` are fragments, not standalone executables.

## GitHub contributor checks

[The workflow](../../.github/workflows/contributor-checks.yml) checks documentation and builds the portable configuration on pull requests and pushes. It deliberately uses read-only repository permissions and does not upload ROMs, saves or screenshots. The local equivalent is the ROM-free command above plus `python3 ports/tools/check_contributor_docs.py`.

The documentation checker also requires the launcher checkpoint macro to match the first checkpoint heading in CHANGELOG.md. Launcher geometry tests validate the version/title/note contract instead of hard-coding an old version and old changelog text. Update both checkpoint sources together when releasing, then run `python3 ports/tools/generate_launcher_changelog.py`. The checker rejects stale embedded history; the portable launcher test verifies the entire text (including content beyond 32K) and viewport geometry.

The workflow is not a Windows build, SDL gameplay test, melonDS comparison or complete save-compatibility check. Those remain separate review steps.
