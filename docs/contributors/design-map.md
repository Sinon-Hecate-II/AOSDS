# Design Room — Map editor

[Contributor guide index](README.md)

The page-8 Map entry opens `design_open` and `PORT_FRONT_DESIGN`. The editor supports terrain, unit placement, ownership, file operations, naming, fill, guides and transition panels. `frontend_design.inc.c` owns editing state and lifecycle; `frontend_design_tools.inc.c` owns palettes/popups/confirmations and file/name operations; `frontend_design_view.inc.c` renders both displays. Retail design records and native map files are different representations. `design_retail_draft` is the editable retail record, not the committed save. Keep preview/validation separate from the act of saving. Entry follows `DesignRoom_Init` → `Ov006_ResetMapView(0)` → `Ov006_NewMap`: generate a fresh 30×20 draft, even if slot 1 exists. Saved records only affect the welcome guide and are opened through explicit slot selection. The live upper minimap follows `MapPreviewTask_Update`: clear upper/lower terrain at phases 0/1 and restore dots at phase 22 of each 64-frame cycle.

| Identifier | Meaning |
|---|---|
| `design_tiles[][]`, `design_roster[][]` | Editable terrain and unit representation. |
| `design_x/y`, `design_brush`, `design_slot` | Map cursor, selected brush and file slot. |
| `design_unit`, `design_army`, `design_unit_mode`, `design_terrain_owner` | Placement choice, army and unit/terrain mode. |
| `design_dirty`, `design_invalid`, `design_leave`, `design_status` | Unsaved/invalid/exit and status state. |
| `design_panel`, `design_panel_selection`, `design_pending_panel`, `design_pending_selection` | Current/target panel and row choices. |
| `design_transition`, `design_transition_frame`, `design_transition_applied` | Animated tool/panel transition and once-only application guard. |
| `design_stroke_active`, `design_pointer_tool` | Drag painting lifecycle and selected pointer tool. |
| `design_retail`, `design_retail_tool`, `design_retail_brush` | Retail-mode state/tool/brush. |
| `design_tile_codes`, `design_retail_draft`, `design_retail_map` | Tile-code conversion buffer, draft and selected record pointer. |
| `design_slot_present`, `design_slot_valid`, `design_slot_records` | File slot existence, validity and preview cache. |
| `design_name_edit`, `design_name_cursor`, `design_name_target` | Editable map name, cursor and target file. |

Follow `design_input`, `design_click`, `design_draw` and `design_front_action` for dispatch, plus `port_front_prepare_design_battle` for launch. `design_terrain.c` / `design_connected.c` resolve connected tile rules; preserve ownership and validity when painting/filling. `port_retail_design_save` commits a validated record. Test tools, corner bounds, drag cancellation, tile connectivity, invalid maps, load/save/name and discard confirmation; compare actual retail UI including panel transitions.

Committed local slots become available in Versus → Design Maps on entry. Only two-player records qualify for DS Battle. The selector shares saved map data, not the editor draft. See [Versus](versus.md) for the battle integration.

## Annotated code blocks

These source links identify the complete relevant block. Read the statements in order; the annotations explain the key locals, branches and invariants.

- [`design_input` — lines 906–971](../../ports/runtime/frontend_design.inc.c#L906-L971): Follow panel and transition branches before editing the map. The function is called with edge and repeated keypad states; preserve the distinction between a one-time command and a repeated movement.
- [`port_front_prepare_design_battle` — lines 624–649](../../ports/runtime/frontend_design.inc.c#L624-L649): Prepares a playable map from editor state through the battle adapter. Invalid or unsaved map state must not silently overwrite the active battle or stored design record.

## Source files and line references

- [`ports/runtime/frontend_design.inc.c`](../../ports/runtime/frontend_design.inc.c) — [function/state reference](source/ports__runtime__frontend_design.inc.c.md)
- [`ports/runtime/frontend_design_tools.inc.c`](../../ports/runtime/frontend_design_tools.inc.c) — [function/state reference](source/ports__runtime__frontend_design_tools.inc.c.md)
- [`ports/runtime/frontend_design_view.inc.c`](../../ports/runtime/frontend_design_view.inc.c) — [function/state reference](source/ports__runtime__frontend_design_view.inc.c.md)
- [`ports/runtime/design_terrain.c`](../../ports/runtime/design_terrain.c) — [function/state reference](source/ports__runtime__design_terrain.c.md)
- [`ports/runtime/design_connected.c`](../../ports/runtime/design_connected.c) — [function/state reference](source/ports__runtime__design_connected.c.md)
- [`ports/runtime/design_ui_layout.h`](../../ports/runtime/design_ui_layout.h) — [function/state reference](source/ports__runtime__design_ui_layout.h.md)
- [`ports/runtime/retail_save.c`](../../ports/runtime/retail_save.c) — [function/state reference](source/ports__runtime__retail_save.c.md)

## Tests and fixtures

These are validation entry points, not recorded test results. Some standalone sources need explicit compilation or inclusion in a test target; check CMake first.

- [`ports/tests/design_connected_checks.c`](../../ports/tests/design_connected_checks.c)
- [`ports/tests/design_ui_checks.c`](../../ports/tests/design_ui_checks.c)
- `awds_battle_menu_checks --design-entry`: requires ROM-extracted resources and a **disposable** `AWDS_DESIGN_DIR`; repeat with `AWDS_SAVE_FORMAT=retail` and a disposable `AWDS_RETAIL_SAVE`. Checks occupied slot preservation, fresh/repeated entry, explicit load and rendered dot timing.
- [`ports/tools/verify_design_melonds_x11.py`](../../ports/tools/verify_design_melonds_x11.py)

## Original editor routines and invariants

`Ov006_CheckToolAtCursor`, `MapCursor_GetAnimation`, `MapCursor_DrawAt` and `SpriteCells_Draw3d` are the cursor references. `Ov006_ScrollMapView` uses two-tile margins and four-pixel movement per update. Palette lists and toolbar reference `Ov006_AddEntryButtons`, `Ov006_AddSlotButtons` and `Ov006_QueueScreen1Sprites`. The original 18-entry terrain list is `data_ov006_0236a7a0`. Neutral property selection must not create a neutral HQ; imported cells beyond the edit area must be preserved except for intentional connected refits or HQ relocation.

Pipe refitting adapts `Ov006_FitPipeCell`, `Ov006_GetPipeLink`, `Ov006_GetPipeNeighborHold`, `Ov006_GetPipeEndCell` and cross-refit routines; river lookup uses `data_ov006_0236cadc`/`data_ov006_0236cedc` and `Ov006_RefreshNeighborRiverCells`. Zero in the river table preserves the cell, positive chooses a shape, negative invalidates to plain. The bounded worklist preserves above/below/left/right order and the 600-cell retail map limit. Reject unsupported placements safely rather than inventing tile IDs. Name entry follows `NameEntry_MoveFromKey`/`NameEntry_MoveFromControlKey`, the 5×15 keyboard and 16-byte record limit; failed saves must restore the prior name and slot. Test connected rules, file dialogs and test-battle return using the current editor and matched retail fixtures.
