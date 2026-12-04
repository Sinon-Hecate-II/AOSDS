# Design Room — CO colour editor

[Contributor guide index](README.md)

Page 8 kind 16 opens `dc_open`. The fixed `design_co_grid` uses original roster IDs and a -1 hole. `dc_available` gates availability and `dc_co` resolves current cell. The mode toggles between CO selection and palette/variant editing, with a save confirmation. Customisations change live `gPlayRecords` immediately and `dc_changed` tracks affected COs. Answering No skips persistence but retains the live appearance until reload, matching retail; do not unlock palette variants simply because their assets exist.

| Identifier | Meaning |
|---|---|
| `dc_cell`, `dc_grid_row` | CO grid selection and row. |
| `dc_variant`, `dc_row_variant`, `dc_display_co`, `dc_slide` | Selected picture variant and portrait presentation state. |
| `dc_palette_mode`, `dc_error`, `dc_ready`, `dc_prompt`, `dc_yes` | Editing mode, resource/error and confirmation state. |
| `dc_changed` | Bitmask of changed commander records. |
| `dc_grid_tiles/map/pal`, `dc_palette_tiles/map/pal` | Original grid and palette selector assets. |
| `gPlayRecords.coRecords[co]` | Original saved CO customisation fields; `pictureVariant` and `paletteVariant` are separate. |

`dc_keys/click/draw` handle interaction and rendering; `port_co_custom_progress_save` persists changed records. Test unlocked colours, alternate portraits, save/discard, restart and rendering in other modes.

## Annotated code blocks

These source links identify the complete relevant block. Read the statements in order; the annotations explain the key locals, branches and invariants.

- [`dc_confirm` — lines 40–47](../../ports/runtime/frontend_design_co.inc.c#L40-L47): `co` resolves current cell, `dc_variant==8` denotes alternate picture rather than a palette. Rank gate controls the alternate picture; other choices update `paletteVariant`. Track the changed CO bit for saving.
- [`dc_move` — lines 50–58](../../ports/runtime/frontend_design_co.inc.c#L50-L58): `row/col` derive from `dc_cell`; `dx/dy` are directions and `cell` the target. If locked, `step/cs` choose search directions with bounded column/row loops. `dc_grid_row` retains the desired horizontal row.

## Source files and line references

- [`ports/runtime/frontend_design_co.inc.c`](../../ports/runtime/frontend_design_co.inc.c) — [function/state reference](source/ports__runtime__frontend_design_co.inc.c.md)
- [`ports/runtime/retail_save.c`](../../ports/runtime/retail_save.c) — [function/state reference](source/ports__runtime__retail_save.c.md)
- [`include/game/play_records.h`](../../include/game/play_records.h) — [function/state reference](source/include__game__play_records.h.md)

## Tests and fixtures

These are validation entry points, not recorded test results. Some standalone sources need explicit compilation or inclusion in a test target; check CMake first.

- [`ports/tools/verify_extra_rooms.py`](../../ports/tools/verify_extra_rooms.py)
