# Combat — real-time standalone mode

[Contributor guide index](README.md)

Combat is a distinct real-time arena, not the turn-based Versus battlefield. The main page supports Start, Continue and Manual, with difficulty choices unlocked by flag 41. `cm_open` resets setup; `cm_unlocks` reads CO flags 50–53. `cm_keys/click` dispatch based on `CmPage`: CO selection, shop, manual, preview, arena. `cm_finish` verifies setup readiness, decodes the stage and calls `ca_begin`. `cm_resume` decodes the 24-byte validated between-stage checkpoint; it is not an arbitrary mid-arena suspend. `cm_back` refunds or returns without mixing game modes.

| Identifier | Meaning |
|---|---|
| `cm_page` | Current Combat substate. |
| `cm_setup` | Purchased roster, CO choice and setup state. |
| `cm_map` | Decoded Combat map, independent of normal battle terrain. |
| `cm_difficulty`, `cm_stage`, `cm_shop_kind`, `cm_return_page` | Difficulty, stage index, unit purchase row and parent page. |
| `cm_dead`, `cm_result_saved` | Persisted stage/death state and result-save guard. |
| `cm_menu_loaded`, `cm_manual_loaded`, `cm_map_error` | Resource flags and failure state. |
| `cm_cos`, `cm_unit_text` | Original CO list and text IDs. |

`port_cm_*` functions validate setup, purchase/refund, map/checkpoint decoding. `frontend_combat_arena.inc.c` bridges `ca_*` input, rendering and stage progression to `combat_arena.c`/`combat_state.c`. Test every difficulty, unlock boundary, unit type, map edge, pickup/power, result and checkpoint.

## Annotated code blocks

These source links identify the complete relevant block. Read the statements in order; the annotations explain the key locals, branches and invariants.

- [`cm_load_map` — lines 43–49](../../ports/runtime/frontend_combat_mode.inc.c#L43-L49): `raw` is compressed stage data, `decoded` is a bounded stack buffer, `len/n/used` describe input/output sizes. Reject an out-of-range stage, invalid decoding or invalid terrain index before using the data.
- [`cm_resume` — lines 52–55](../../ports/runtime/frontend_combat_mode.inc.c#L52-L55): `raw[24]` is a checkpoint record; decode into setup, stage, difficulty and lost-unit mask, then call `cm_finish`. Only enter Combat if the arena actually opens.

## Source files and line references

- [`ports/runtime/frontend_combat_mode.inc.c`](../../ports/runtime/frontend_combat_mode.inc.c) — [function/state reference](source/ports__runtime__frontend_combat_mode.inc.c.md)
- [`ports/runtime/frontend_combat_arena.inc.c`](../../ports/runtime/frontend_combat_arena.inc.c) — [function/state reference](source/ports__runtime__frontend_combat_arena.inc.c.md)
- [`ports/runtime/combat_mode_setup.c`](../../ports/runtime/combat_mode_setup.c) — [function/state reference](source/ports__runtime__combat_mode_setup.c.md)
- [`ports/runtime/combat_arena.c`](../../ports/runtime/combat_arena.c) — [function/state reference](source/ports__runtime__combat_arena.c.md)
- [`ports/runtime/combat_state.c`](../../ports/runtime/combat_state.c) — [function/state reference](source/ports__runtime__combat_state.c.md)
- [`ports/runtime/retail_save.c`](../../ports/runtime/retail_save.c) — [function/state reference](source/ports__runtime__retail_save.c.md)

## Tests and fixtures

These are validation entry points, not recorded test results. Some standalone sources need explicit compilation or inclusion in a test target; check CMake first.

- [`ports/tests/combat_mode_checks.c`](../../ports/tests/combat_mode_checks.c)
- [`ports/tests/combat_arena_checks.c`](../../ports/tests/combat_arena_checks.c)

## Arena checkpoint format

Retail global record 0 stores the 24-byte Combat checkpoint at progress offset `0x15a4`: 20 roster bytes, cell count, CO number, next stage and difficulty. Roster state 1 is reserve and 3 is defeated. Stage zero is not resumable. Continue validates the block; stage wins write the next checkpoint, stage six clears it and records the difficulty clear. Failed writes and aborting a resumed run retain the previous checkpoint. No mid-arena retail suspend is provided. Compare natural stage completion, both directions of retail checkpoint interoperability and final awards; an injected checkpoint is not a full playthrough. Combat's own arena AI and power rules are independent of the turn-based AI.

The setup budget is 20,000, capped at 20 units, with Mech/Recon/Tank/Artillery costs 1,000/3,000/5,000/6,000 respectively. Verify unlock combinations, refunds and nonempty deployment. `AWDSCM02` contains original stage and charge/time records; the launcher generates this pack from the ROM. Do not embed it in the source.
