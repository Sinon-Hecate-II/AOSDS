# Versus — Normal Battle and DS Battle

[Detailed code walkthrough](walkthroughs/skills-and-handoff.md)

[Contributor guide index](README.md)

Start opens page 13; Continue selects the saved Versus suspend. `versus_mode(ds)` filters the map catalogue for the chosen battle type. The six list categories retain independent cursors; DS Battle requires two suitable maps. Map selection opens CO setup then rules. `setup_next` returns `PORT_FRONT_LAUNCH_VERSUS` or `PORT_FRONT_LAUNCH_TWO_FRONTS`; the latter is currently gated by retail AI integration and dual layout. Do not claim single-screen DS Battle support from main-menu parity.

| Identifier | Meaning |
|---|---|
| `versus_maps`, `versus_visible_count`, `versus_ds` | Filtered catalogue, valid count, DS mode flag. |
| `versus_choice`, `versus_playlist`, `versus_saved[6]` | Absolute selected map, current list, per-list relative indices. |
| `ds_first_map`, `ds_first_choice` | First DS map ID and index for back navigation. |
| `setup_co[4]`, `setup_partner[4]`, `setup_cpu[4]`, `setup_team[4]` | Per-player primary/partner CO, human/CPU and team assignments. |
| `setup_sets[4][2]` | Selected Force Rank set per player and CO row. |
| `setup_row`, `setup_blocked`, `setup_enabled` | Selected control, blocked launch and setup gate. |
| `setup_funds`, `setup_days`, `setup_goal` | Income rule, day limit, capture goal; respect rule bounds and zero/off sentinel. |
| `setup_fog`, `setup_weather`, `setup_land`, `setup_powers`, `setup_visual`, `setup_ai` | Chosen battle rules. |

`versus_start/count` find the current list bounds; `versus_neighbor/cycle` skip empty categories; `versus_page/input` update cursor within the current layout. `versus_pick` retains the first map in DS mode. `setup_co_allowed` rejects locked and duplicate partner COs; empty partners are only valid where permitted. `setup_step_co` is bounded and uses retail pick order, not numeric IDs. `setup_begin_cos` seeds initial unlocks when needed, validates defaults and restores set indices. `setup_order_row` places controllers first in navigation order. `setup_step_set` cycles four sets. `setup_change` adjusts the selected field; `setup_next` advances or launches. The launch path applies the selected skills to human and CPU commanders and both fronts. Keep selection changes out of the existing battle renderer and AI policy unless a separately verified bug requires it.

## Annotated code blocks

These source links identify the complete relevant block. Read the statements in order; the annotations explain the key locals, branches and invariants.

- [`versus_mode` — lines 52–59](../../ports/runtime/frontend.c#L52-L59): `ds` is a mode flag; `i` enumerates the full catalogue and `m` points to an entry. `versus_visible_count` grows only for qualifying maps. Clear saved list positions when switching battle type.
- [`setup_goal_bounds` — lines 17–22](../../ports/runtime/frontend_setup.inc.c#L17-L22): `counts[5]` counts urban tiles per encoded owner, `total` counts all urban tiles and `most` is the largest existing player count. Low five tile bits identify terrain; upper bits identify owner. `min` and `max` constrain the capture rule.
- [`setup_step_co` — lines 37–42](../../ports/runtime/frontend_setup.inc.c#L37-L42): `n` includes the optional empty CO sentinel; `i` locates the current ID in the extracted retail order. `step` bounds cycling even if the unlock flags are invalid. `candidate` is checked before returning.
- [`setup_begin_cos` — lines 45–57](../../ports/runtime/frontend_setup.inc.c#L45-L57): `have` checks whether retail unlock bytes are populated. `p` is a zero-based player; `slot` is primary/partner; persisted skill-set lookups use `p+1` for the game player ID. Preserve this distinction.

## Source files and line references

- [`ports/runtime/frontend.c`](../../ports/runtime/frontend.c) — [function/state reference](source/ports__runtime__frontend.c.md)
- [`ports/runtime/frontend_setup.inc.c`](../../ports/runtime/frontend_setup.inc.c) — [function/state reference](source/ports__runtime__frontend_setup.inc.c.md)
- [`ports/runtime/frontend_map_skin.inc.c`](../../ports/runtime/frontend_map_skin.inc.c) — [function/state reference](source/ports__runtime__frontend_map_skin.inc.c.md)
- [`ports/runtime/native_map_data.c`](../../ports/runtime/native_map_data.c) — [function/state reference](source/ports__runtime__native_map_data.c.md)
- [`ports/runtime/campaign_skills.c`](../../ports/runtime/campaign_skills.c) — [function/state reference](source/ports__runtime__campaign_skills.c.md)
- [`ports/runtime/two_front.c`](../../ports/runtime/two_front.c) — [function/state reference](source/ports__runtime__two_front.c.md)
- [`ports/runtime/cross_front.c`](../../ports/runtime/cross_front.c) — [function/state reference](source/ports__runtime__cross_front.c.md)

## Tests and fixtures

These are validation entry points, not recorded test results. Some standalone sources need explicit compilation or inclusion in a test target; check CMake first.

- [`ports/tests/versus_checks.c`](../../ports/tests/versus_checks.c)
- [`ports/tests/versus_co_setup_checks.c`](../../ports/tests/versus_co_setup_checks.c)
- [`ports/tests/versus_skill_editor_checks.c`](../../ports/tests/versus_skill_editor_checks.c)
- [`ports/tests/versus_skill_launch_checks.c`](../../ports/tests/versus_skill_launch_checks.c)
- [`ports/tests/versus_ds_skill_checks.c`](../../ports/tests/versus_ds_skill_checks.c)
- [`ports/tests/ds_selector_checks.inc.c`](../../ports/tests/ds_selector_checks.inc.c)
- [`ports/tests/two_maps_checks.inc.c`](../../ports/tests/two_maps_checks.inc.c)
