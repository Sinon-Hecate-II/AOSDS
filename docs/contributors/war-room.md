# War Room

[Contributor guide index](README.md)

War Room uses the original map case and four map lists; the variant list is independent from normal lists split by player count. Continue selects the War Room suspend namespace. The map selection, CO setup, skill set and record table are separate from Versus settings. `war_open` populates the catalogue from map headers and checks availability. `war_unlocked` reads map flags, with a fresh-profile initial-set fallback. `war_selected` selects the entry at the current list's saved position. The picker and launch return to the shared battle host; results update the appropriate records, not Campaign progress.

| Identifier | Meaning |
|---|---|
| `war_maps[4][WAR_ROOM_MAP_COUNT]`, `war_counts[4]` | Per-category map pointers and counts. |
| `war_positions[4]`, `war_list` | Independent cursor per category and selected category. |
| `war_table` | Selected record subtable, independent from map list. |
| `war_ready`, `war_notice` | Asset availability and notice state. |
| `war_bg_map`, `war_bars`, `war_bar_pal`, `war_rank_icons` | Original tilemap, labels, palette and grade graphics. |

Follow `port_front_war_picker_*` for CO selection and `port_war_skill_apply` for battle handoff. Verify fresh/unlocked maps, CPU turns through the original AI integration, results/rank and suspend/resume.

## Single-screen map selection

The native combined selector shares the Versus five-row list skin, title and full-map minimap renderer. War Room retains a separate viewport per category and the original record substrip and map-unlock checks. The horizontal property icons are drawn from the same original property art in six 16x32 cells at 20-pixel pitch, inset inside the frame. The 96-pixel category frame and 160-pixel ruleset frame share the second row. The ruleset uses all four original 32x16 strip pieces at native resolution, as in `MapSelect_DrawSubStrip`, and the two 32x32 retail TpIcon3 D-pad sprites are rendered at 16x16 in the existing touch regions, following `MapSelect_AddTouchButtons`. The EXP strip is not scaled. R toggles the record panel, and the on-screen R RECORD hint does the same. L advances the category; touch arrows can select either direction. Up/Down move through maps, Left/Right change the ruleset, X/Y page, A confirms and B returns. The records are read directly from `gPlayRecords.warRoomRecords` using the currently selected map and substrip, and update when either changes. The window interior uses a native 75% opacity composite over the minimap; record sprites remain opaque. This is a new layout, not an original DS screen. Dual-screen input and rendering are retained. Test both layouts with the same disposable retail profile.

## Annotated code blocks

These source links identify the complete relevant block. Read the statements in order; the annotations explain the key locals, branches and invariants.

- [`war_open` — lines 28–40](../../ports/runtime/frontend_war_room.inc.c#L28-L40): `i` enumerates the shared catalogue; `m` is the map and `h` its retail header. Filter by `MAP_CASE_WAR_ROOM`, ID range and player count. Variant maps go to list 3; other maps use `players-2`.
- [`war_unlocked` — lines 22–27](../../ports/runtime/frontend_war_room.inc.c#L22-L27): `have` ORs the map-flag bytes to detect whether initial flags exist. Use byte `10+id/8` and bit `id%8` for populated flags; the initial-set fallback is separate.

## Source files and line references

- [`ports/runtime/frontend_war_room.inc.c`](../../ports/runtime/frontend_war_room.inc.c) — [function/state reference](source/ports__runtime__frontend_war_room.inc.c.md)
- [`ports/runtime/frontend_results.inc.c`](../../ports/runtime/frontend_results.inc.c) — [function/state reference](source/ports__runtime__frontend_results.inc.c.md)
- [`ports/runtime/campaign_skills.c`](../../ports/runtime/campaign_skills.c) — [function/state reference](source/ports__runtime__campaign_skills.c.md)
- [`ports/runtime/retail_save.c`](../../ports/runtime/retail_save.c) — [function/state reference](source/ports__runtime__retail_save.c.md)
- [`ports/runtime/cpu_policy.c`](../../ports/runtime/cpu_policy.c) — [function/state reference](source/ports__runtime__cpu_policy.c.md)

## Tests and fixtures

These are validation entry points, not recorded test results. Some standalone sources need explicit compilation or inclusion in a test target; check CMake first.

- [`ports/tests/war_room_cpu_checks.inc.c`](../../ports/tests/war_room_cpu_checks.inc.c)
- [`ports/tests/battle_menu_checks.c`](../../ports/tests/battle_menu_checks.c)
- [`ports/tools/verify_war_room_cpu.py`](../../ports/tools/verify_war_room_cpu.py)

## Rules and save namespaces

Tables 0/1 use one CO; 2/3 use a tag pair. Tables 1/3 equip the War Room skill set; 0/2 do not. Score ordering is score first and days second. War Room uses retail battle record 5, Versus record 6; the native War Room path appends `.war` to the configured Versus save filename. Successful result commit clears the matching suspend. Linked War Room launch is available in both layouts when retail AI integration is enabled and `port_war_second_map` resolves a valid secondary map. The native host uses the shared linked-front display policy during setup and play. Full single-screen playthrough and suspend/resume parity still require retail-data testing.

Run `python ports/tools/verify_war_room_cpu.py /path/to/retail.sav` with the local build and disposable saves; the wrapper includes natural CPU completion and suspend cases (`--case suspend-retail`, `--case suspend-native`, `--case resume`). Never invoke the raw `--war-room-self-play` test on a real save: it clears a record table. Test day-zero and day-one saves in both directions with melonDS. Use `tools/scenarios/war_room_save.inp`, `war_room_setup_save.inp` and `war_room_resume_native.inp` for retail replay; adjust navigation for the profile. Full linked-battle and exact scoring/presentation parity require separate tests.
