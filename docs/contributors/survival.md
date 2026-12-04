# Survival — Money, Time and Turn

[Contributor guide index](README.md)

Page 4 offers start/resume; page 9 maps action kinds 13–15 to internal mode IDs `{1,2,0}`. These IDs are not display order. `survival_open` prepares the chosen list; `survival_confirm` selects a course; `survival_keys/click` navigate. `survival_resume_front` restores an active run through the save adapter. `port_front_survival_next`, `port_front_survival_summary` and `survival_draw_next/summary` handle between-map and end-of-run screens. Record views are separate from active progress.

| Identifier | Meaning |
|---|---|
| `survival_base`, `survival_row`, `survival_cursor` | Base mode (0–2), standard/alternate course row, and record-map cursor. `survival_mode()` returns `survival_base + 3*survival_row`. |
| `survival_wall_origin` | Wallpaper presentation age origin. |
| `survival_ready`, `survival_records`, `survival_notice` | Resource readiness, records view and notice state (1 confirmation, 2 next mission, 3 summary). |
| `survival_preview`, `survival_tiles` | Preview map metadata and tile buffer. |
| `survival_labels`, `survival_ranks`, `survival_panel`, `survival_strip` | Original presentation resources. |

`survival_value` formats values by mode; don't interpret time as a raw turn count. `port_survival_progress_read/commit` persists run state and battle linkage. Test each mode's limit, progression, next opponent/tag label, summary and resume; compare both screens in melonDS.

## Annotated code blocks

These source links identify the complete relevant block. Read the statements in order; the annotations explain the key locals, branches and invariants.

- [`survival_count` — line 18](../../ports/runtime/frontend_survival.inc.c#L18-L18): `mode` selects a course; `n` is the original map count. For alternate courses, clamp accessible record maps against the recorded value. A zero count must not be used as a modulo divisor.
- [`survival_resume_front` — lines 48–55](../../ports/runtime/frontend_survival.inc.c#L48-L55): `resume==2` means a suspended battle and produces a Continue launch. Otherwise the next-mission notice is shown. `mode%3` gives the base; `mode/3` gives the course row.

## Source files and line references

- [`ports/runtime/frontend_survival.inc.c`](../../ports/runtime/frontend_survival.inc.c) — [function/state reference](source/ports__runtime__frontend_survival.inc.c.md)
- [`ports/runtime/frontend_results.inc.c`](../../ports/runtime/frontend_results.inc.c) — [function/state reference](source/ports__runtime__frontend_results.inc.c.md)
- [`ports/runtime/retail_save.c`](../../ports/runtime/retail_save.c) — [function/state reference](source/ports__runtime__retail_save.c.md)
- [`ports/runtime/battle_menu.c`](../../ports/runtime/battle_menu.c) — [function/state reference](source/ports__runtime__battle_menu.c.md)
- [`ports/runtime/turn_state.c`](../../ports/runtime/turn_state.c) — [function/state reference](source/ports__runtime__turn_state.c.md)

## Tests and fixtures

These are validation entry points, not recorded test results. Some standalone sources need explicit compilation or inclusion in a test target; check CMake first.

- [`ports/tests/survival_battle_checks.inc.c`](../../ports/tests/survival_battle_checks.inc.c)
- [`ports/tools/verify_survival.py`](../../ports/tools/verify_survival.py)
