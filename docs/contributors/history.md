# History — records and medals

[Contributor guide index](README.md)

History reads `gPlayRecords` and presents counters and medals, not an independent statistics database. `history_entries` maps text/help/optional unit and army presentation. `history_starts` defines four table ranges: 0,43,68,93,100. `history_count/page_count/rows/index` convert tab/page/row into a bounded record index; `history_clamp` repairs row selection on shorter pages. `history_value` reads the matching `medal_rules[i].counter` from the record layout using `memcpy`, preserving alignment. `history_earned` counts achieved thresholds, not just number of distinct counters.

| Identifier | Meaning |
|---|---|
| `history_tab`, `history_pages[4]` | Active record tab and retained page per tab. |
| `history_row`, `history_col` | Selected row and medal/help column. |
| `history_loaded` | Resources cached. |
| `history_tabs`, `history_maps`, `history_upper_obj`, `history_obj_pal` | Original tab, map, object and palette assets. |
| `medal_rules`, `gPlayRecords.playFrames` | Original record-index/threshold rules and record counter base. |

`history_open/leave`, `history_keys/click`, `history_draw` cover entry, exit, selection and both screens. Keep viewing records read-only. Compare retail save with known counters, tab/page boundaries, medals and contextual help.

## Annotated code blocks

These source links identify the complete relevant block. Read the statements in order; the annotations explain the key locals, branches and invariants.

- [`history_index` — line 128](../../ports/runtime/frontend_history.inc.c#L128-L128): The start offset for the active tab plus `history_pages[history_tab]*9 + history_row` yields the original record index.
- [`history_value` — line 129](../../ports/runtime/frontend_history.inc.c#L129-L129): `i` is the record index, `v` is the returned 32-bit counter. `offsetof(PlayRecords,playFrames)` locates the counter base and the medal-rule counter index selects the field; `memcpy` avoids unaligned typed access.

## Source files and line references

- [`ports/runtime/frontend_history.inc.c`](../../ports/runtime/frontend_history.inc.c) — [function/state reference](source/ports__runtime__frontend_history.inc.c.md)
- [`ports/runtime/frontend_medals.inc.c`](../../ports/runtime/frontend_medals.inc.c) — [function/state reference](source/ports__runtime__frontend_medals.inc.c.md)
- [`ports/runtime/retail_save.c`](../../ports/runtime/retail_save.c) — [function/state reference](source/ports__runtime__retail_save.c.md)
- [`include/game/play_records.h`](../../include/game/play_records.h) — [function/state reference](source/include__game__play_records.h.md)

## Tests and fixtures

These are validation entry points, not recorded test results. Some standalone sources need explicit compilation or inclusion in a test target; check CMake first.

- [`ports/tests/battle_menu_checks.c`](../../ports/tests/battle_menu_checks.c)
