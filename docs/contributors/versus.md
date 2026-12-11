# Versus — Normal Battle and DS Battle

[Detailed code walkthrough](walkthroughs/skills-and-handoff.md)

[Contributor guide index](README.md)

Start opens page 13; Continue selects the saved Versus suspend. `versus_mode(ds)` filters the map catalogue for the chosen battle type. The six built-in list categories and optional Design Maps category retain independent cursors; DS Battle requires two suitable maps. Map selection opens CO setup then rules. `setup_next` returns `PORT_FRONT_LAUNCH_VERSUS` or `PORT_FRONT_LAUNCH_TWO_FRONTS`; the latter requires retail AI integration but works with either host layout.

| Identifier | Meaning |
|---|---|
| `versus_maps`, `versus_visible_count`, `versus_ds` | Filtered catalogue, valid count, DS mode flag. |
| `versus_choice`, `versus_playlist`, `versus_saved[7]` | Absolute selected map, current list, per-list relative indices. |
| `ds_first_map`, `ds_first_choice` | First DS map ID and index for back navigation. |
| `setup_co[4]`, `setup_partner[4]`, `setup_cpu[4]`, `setup_team[4]` | Per-player primary/partner CO, human/CPU and team assignments. |
| `setup_sets[4][2]` | Selected Force Rank set per player and CO row. |
| `setup_row`, `setup_blocked`, `setup_enabled` | Selected control, blocked launch and setup gate. |
| `setup_funds`, `setup_days`, `setup_goal` | Income rule, day limit, capture goal; respect rule bounds and zero/off sentinel. |
| `setup_fog`, `setup_weather`, `setup_land`, `setup_powers`, `setup_visual`, `setup_ai` | Chosen battle rules. |

`versus_start/count` find the current list bounds; `versus_neighbor/cycle` skip empty categories; `versus_page/input` update cursor within the current layout. `versus_pick` retains the first map in DS mode. `setup_co_allowed` rejects locked and duplicate partner COs; empty partners are only valid where permitted. `setup_step_co` is bounded and uses retail pick order, not numeric IDs. `setup_begin_cos` seeds initial unlocks when needed, validates defaults and restores set indices. `setup_order_row` places controllers first in navigation order. `setup_step_set` cycles four sets. `setup_change` adjusts the selected field; `setup_next` advances or launches. The launch path applies the selected skills to human and CPU commanders and both fronts. Keep selection changes out of the existing battle renderer and AI policy unless a separately verified bug requires it.

## Local Design Maps

`port_custom_maps_refresh` loads the three local `DesignMapRecord` slots (IDs 0x101–0x103) at Versus entry. The seventh list uses `MAP_CASE_DESIGN`, not a contiguous built-in category ID. Empty, malformed and over-capacity records are omitted; DS Battle accepts only two-player maps. `Map_LoadCustomIntoState` uses the saved cells, and the shared deployment adapter spawns the saved units after CO setup. The original retail selector displays a generic Design Map illustration with dimmed property icons; the native selector intentionally renders actual saved terrain and property counts using existing preview assets. Only committed saves appear, not unsaved editor drafts.

## Single-screen map selection

Normal and DS Battle setup use the same filtered map catalogue and selected map ID in both layouts. Dual screen retains its 3×9 map grid and original upper preview. Single screen instead composes the heading, category strip, five map rows, property counts and a fitted minimap in the primary lower buffer, with screen swapping disabled while this combined selector is active. This is a host layout adaptation, not a new retail mode.

- `single_map_first` is the first visible **relative** map index in the active category; it is clamped to `max(0, count - SINGLE_MAP_ROWS)` and adjusted to keep `versus_choice` visible. Category changes preserve the selected index in `versus_saved` and reset the viewport. No additional profile or save fields are written.
- `SINGLE_MAP_LIST_*`, `SINGLE_MAP_ROW_*`, `SINGLE_MAP_TRACK_*`, and `SINGLE_MAP_CATEGORY_*` define logical DS pixels shared by drawing and pointer hit testing. Use Up/Down to move one row, Left/Right to jump five, X/Y for page navigation, L/R or the visible arrows to change category, and A/B to confirm/cancel. Click a different map to highlight it; click the selected map again to confirm. Dragging rows changes the highlight without confirming. The scrollbar keeps the selected row within its moving five-row viewport and clamps drag coordinates outside the track.
- `single_map_thumb_height`, `single_map_scroll_begin`, and `single_map_scroll_to` derive proportional thumb size, grab offset and bounded relative position. `single_map_list` reuses the original first-column list background, font, corners and palette; its text colours are presentation only, not new unlock rules. The five 19-pixel rows and seven-pixel scrollbar fit entirely between the original red top and blue bottom frame tiles. The scrollbar uses the original row-edge and border colours. `single_map_title` draws only the original mode-letter sprites, not the decorative ends. `selector_properties_spaced` uses the same original property icons and counts with compact row spacing; the dual-screen wrapper retains the original 28-pixel spacing.
- `selector_tile_pixel` decodes the original four-by-four terrain pictures using the same tables as retail [`MapPreview_DrawBlock`](../../src/game/main/menus/map_preview_draw_block.c). `selector_properties` counts all map cells in the original six-icon order (base, airport, port, city, communications tower, silo), following [`MapPreview_Draw`](../../src/game/main/menus/map_preview_draw.c) and [`MapSelect_Draw`](../../src/game/main/menus/map_select_draw.c). The single-screen preview fits the whole map, preserving aspect ratio. The dual upper preview keeps its centred 48×40-tile crop. Category artwork, list frames, arrows and property icons are loaded from the original asset banks; no new retail asset is distributed.
- DS Battle retains first/second map selection and cancellation, including its original stage indicator. The selected pair is passed unchanged to linked battle initialization.

## Shared CO selection

Both layouts use `setup_draw_cos`, `setup_co_input` and the same pointer hitboxes. Single screen presents the lower CO selection buffer directly; the screen-swap binding is available again after map selection, including for the four upper skill-set previews. Left/Right selects a controller or commander control; Up/Down changes its value. A/Start advances, B returns, and Y opens the existing team editor.

`setup_skills_enabled` checks original profile flag `0x27` before drawing skill strips or accepting skill inputs. Retail [`skills_are_disabled`](../../src/game/main/skills/skills_are_disabled.c) and [`co_exp_check_first_level_up`](../../src/game/main/menus/co_exp_check_first_level_up.c) are the reference for the initial Force Rank unlock. Do not enable skills on a fresh profile merely because a different retail save displays them. When unlocked, L/R cycles the four sets, and X/Select opens the selected ranked CO's skill editor. The original [`vs_setup_handle_keys`](../../src/game/main/menus/vs_setup_handle_keys.c) and [`vs_setup_redraw_skills`](../../src/game/main/menus/vs_setup_redraw_skills.c) define this selection flow. The four upper previews and selected lower strip use the same equipped-skill data in both layouts.

## Single-screen DS Battle

The current playable world is always the lower framebuffer; the upper buffer uses the existing other-map renderer and information views. `setup_next` no longer requires dual display. Rules and hitboxes use the same DS Battle coordinates in both layouts. [`Map_IsThisMapsTurn`](../../src/game/main/map/map_is_this_maps_turn.c) defines day priority and first-front ties, and `port_two_front_after_advance` follows it. `port_front_prepare_two_maps` and the original two-front runtime remain responsible for the selected maps, COs, rules, unit transfers and merge. Tab or its remapped controller binding changes only the host view; it cannot change the active front.

In `battle_main.c`, `linked_display.front` records the last presented active front, or -1 outside single-screen linked play or deployment. `follow_ds_battle_front` returns to the lower view on entry, on a front handoff and on leaving the battle. `linked_display.wait_for_release` blocks gameplay buttons in upper view and until all DS buttons are released after returning, preventing a held input from acting on the hidden map. CPU and turn logic continue normally. Mouse input remains restricted to the lower view. `native_ds_battle_single_integration` exercises launch, preview isolation, held-input release and the first automatic handoff; `native_ds_battle_dual_integration` verifies launch with the same map IDs. These are focused tests, not a complete retail playthrough. Linked Campaign and War Room use the same host policy; retail AI and original map availability still gate linked modes.

## Annotated code blocks

These source links identify the complete relevant block. Read the statements in order; the annotations explain the key locals, branches and invariants.

- [`versus_mode` — lines 67–74](../../ports/runtime/frontend.c#L67-L74): `ds` is a mode flag; `i` enumerates the full catalogue and `m` points to an entry. `versus_visible_count` grows only for qualifying maps. Clear saved list positions when switching battle type.
- [`setup_goal_bounds` — lines 17–22](../../ports/runtime/frontend_setup.inc.c#L17-L22): `counts[5]` counts urban tiles per encoded owner, `total` counts all urban tiles and `most` is the largest existing player count. Low five tile bits identify terrain; upper bits identify owner. `min` and `max` constrain the capture rule.
- [`setup_step_co` — lines 37–42](../../ports/runtime/frontend_setup.inc.c#L37-L42): `n` includes the optional empty CO sentinel; `i` locates the current ID in the extracted retail order. `step` bounds cycling even if the unlock flags are invalid. `candidate` is checked before returning.
- [`setup_begin_cos` — lines 45–57](../../ports/runtime/frontend_setup.inc.c#L45-L57): `have` checks whether retail unlock bytes are populated. `p` is a zero-based player; `slot` is primary/partner; persisted skill-set lookups use `p+1` for the game player ID. Preserve this distinction.

## Source files and line references

- [`ports/runtime/frontend.c`](../../ports/runtime/frontend.c) — [function/state reference](source/ports__runtime__frontend.c.md)
- [`ports/runtime/frontend_setup.inc.c`](../../ports/runtime/frontend_setup.inc.c) — [function/state reference](source/ports__runtime__frontend_setup.inc.c.md)
- [`ports/runtime/frontend_single_map.inc.c`](../../ports/runtime/frontend_single_map.inc.c) — [function/state reference](source/ports__runtime__frontend_single_map.inc.c.md)
- [`ports/runtime/frontend_map_skin.inc.c`](../../ports/runtime/frontend_map_skin.inc.c) — [function/state reference](source/ports__runtime__frontend_map_skin.inc.c.md)
- [`ports/runtime/native_map_data.c`](../../ports/runtime/native_map_data.c) — [function/state reference](source/ports__runtime__native_map_data.c.md)
- [`ports/runtime/campaign_skills.c`](../../ports/runtime/campaign_skills.c) — [function/state reference](source/ports__runtime__campaign_skills.c.md)
- [`ports/runtime/two_front.c`](../../ports/runtime/two_front.c) — [function/state reference](source/ports__runtime__two_front.c.md)
- [`ports/runtime/cross_front.c`](../../ports/runtime/cross_front.c) — [function/state reference](source/ports__runtime__cross_front.c.md)

## Tests and fixtures

These are validation entry points, not recorded test results. Some standalone sources need explicit compilation or inclusion in a test target; check CMake first.

- [`ports/tests/single_map_checks.c`](../../ports/tests/single_map_checks.c) — `native_single_map_integration` (all catalogue entries, scrolling, input, screen-swap policy and first DS map handoff).
- [`ports/tests/versus_co_layout_checks.c`](../../ports/tests/versus_co_layout_checks.c) — `native_versus_co_layout_integration` (shared framebuffers, unlock gating, skill editing and map transition).
- [`ports/tests/versus_checks.c`](../../ports/tests/versus_checks.c)
- [`ports/tests/versus_co_setup_checks.c`](../../ports/tests/versus_co_setup_checks.c)
- [`ports/tests/versus_skill_editor_checks.c`](../../ports/tests/versus_skill_editor_checks.c)
- [`ports/tests/versus_skill_launch_checks.c`](../../ports/tests/versus_skill_launch_checks.c)
- [`ports/tests/versus_ds_skill_checks.c`](../../ports/tests/versus_ds_skill_checks.c)
- [`ports/tests/ds_selector_checks.inc.c`](../../ports/tests/ds_selector_checks.inc.c)
- [`ports/tests/two_maps_checks.inc.c`](../../ports/tests/two_maps_checks.inc.c)
