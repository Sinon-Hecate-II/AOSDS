# Retail and native saves

[Detailed code walkthrough](walkthroughs/save-boundaries.md)

[Contributor guide index](README.md)

Retail compatibility is a core requirement; the native format remains available as a separate fallback. Do not change raw struct layouts or checksums without verifying original files in melonDS. `retail_save.h` is the public API for imported retail data, profile/ending state, progress and feature-specific record updates. `battle_save.c` handles suspended battle state. Mode-specific callers should use public adapters, not directly seek into a save file.

### APIs and state boundaries
Custom Normal Battle suspends keep the full battlefield independent of the original Design Room slot. Native format uses its existing full-cell snapshot; retail format uses the original `BattleSave_Save` design slots 3/4 (records 10/11) in addition to the ordinary battle record. Primary-front custom DS Battle retail suspend/resume is supported; secondary-front custom retail writes/imports are explicitly guarded pending active-first ordering verification. Editor Test Battles and native-format two-front suspends retain their previous restrictions.

| API / state | Purpose |
|---|---|
| `port_retail_save_read`, `port_retail_save_install`, `port_retail_save_prepare`, `port_retail_save_enabled` | Validate/import/prepare and distinguish retail mode. |
| `port_retail_progress_load`, `port_campaign_progress_open`, `port_campaign_active_profile` | Load persistent progress and select campaign profile. |
| `port_retail_battle_read_profile`, `port_retail_battle_write` | Retail suspend record operations, preserving mode/profile distinction. |
| `port_battle_save_map_for`, `port_battle_save_select` | Determine availability and select suspend namespace. |
| `port_campaign_progress_finish`, `port_campaign_progress_awards` | Mission completion and ending reward persistence. |
| `port_versus_progress_save_set_indices`, `port_versus_progress_save_skills` | Persist Versus set choice and contents separately. |
| `port_survival_progress_read/commit`, `port_combat_checkpoint_read/commit` | Survival run and Combat between-stage checkpoint. |
| `port_retail_design_save`, `port_co_custom_progress_save`, `port_front_wallpaper_store` | Design map, colour and wallpaper changes. |
| `gPlayRecords`, `gGameFlagsMid`, `gGameFlagsHigh`, `data_02290118` | Original record, flags and campaign state; retain field semantics and byte layout. |

For regressions, copy a local test save into a temporary test directory, hash the untouched original, test import → edit → write → reload → retail read. Check untouched sections and mode namespaces, not just successful return codes. Never put a real save or derived private data into Git. Continue visibility must be based on validated state; failed saves must not be reported as successes.

## Source files and line references

- [`ports/runtime/retail_save.c`](../../ports/runtime/retail_save.c) — [function/state reference](source/ports__runtime__retail_save.c.md)
- [`ports/runtime/retail_save.h`](../../ports/runtime/retail_save.h) — [function/state reference](source/ports__runtime__retail_save.h.md)
- [`ports/runtime/battle_save.c`](../../ports/runtime/battle_save.c) — [function/state reference](source/ports__runtime__battle_save.c.md)
- [`ports/runtime/battle_save.h`](../../ports/runtime/battle_save.h) — [function/state reference](source/ports__runtime__battle_save.h.md)
- [`include/game/play_records.h`](../../include/game/play_records.h) — [function/state reference](source/include__game__play_records.h.md)
- [`ports/windows/launcher_save_import.h`](../../ports/windows/launcher_save_import.h) — [function/state reference](source/ports__windows__launcher_save_import.h.md)

## Tests and fixtures

These are validation entry points, not recorded test results. Some standalone sources need explicit compilation or inclusion in a test target; check CMake first.

- [`ports/tests/retail_save_checks.inc.c`](../../ports/tests/retail_save_checks.inc.c)
- [`ports/tests/versus_skill_launch_checks.c`](../../ports/tests/versus_skill_launch_checks.c)
- [`ports/tests/battle_menu_checks.c`](../../ports/tests/battle_menu_checks.c)
