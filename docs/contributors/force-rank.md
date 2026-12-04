# Shared CO skills and information

[Detailed code walkthrough](walkthroughs/skills-and-handoff.md)

[Contributor guide index](README.md)

Campaign, War Room and Versus share the Force Rank editor but use distinct skill-set storage. `PORT_CAMPAIGN_SKILL_SET=4`, `PORT_WAR_SKILL_SET=5`; Versus chooses sets 0–3. `force_rank_open_for` reads rank, refuses rank zero, initialises cursor columns and reads the chosen set. `force_rank_toggle` removes a selected skill if already equipped, otherwise attempts to equip it within the allowed slots; slot count is derived from rank. Use `campaign_skills.c` to validate/read/write/apply skills, not direct writes to preview graphics. `force_rank_load_cycle` reads the original palette sequence; `force_rank_slot_cursor` uses icon 137 and `(frame>>2)&15` for palette timing. The campaign strip draws rank independently of the unlock flag and blanks unavailable slots.

| Identifier | Meaning |
|---|---|
| `force_rank.co`, `.rank`, `.cursorColumn`, `.cursorRow`, `.columns` | Commander, rank, current grid selection and eligible skill columns. |
| `force_rank.chosenSkills`, `.selectedSlot` | Editable equipped list and slot focus. |
| `force_rank_set`, `force_rank_origin`, `force_rank_save_failed` | Target set, screen age origin, write failure flag. |
| `force_rank_cycle_colors`, `force_rank_cycle_ready` | Original selected-slot palette bytes and load state. |
| `setup_sets[4][2]` | Selected Versus set IDs, not the skills themselves. |

`port_skill_read_for/write_for` use per-mode save format; `port_versus_skill_apply`, `port_campaign_skill_apply`, `port_war_skill_apply` equip the battle state. Keep CPU and tag partner handoff, rank limitations and cancellation intact. `co_info_view.inc.c` supplies shared info rendering; test R-page stats separately from Force Rank.

## Annotated code blocks

These source links identify the complete relevant block. Read the statements in order; the annotations explain the key locals, branches and invariants.

- [`force_rank_open_for` — lines 32–47](../../ports/runtime/frontend_force_rank.inc.c#L32-L47): `co` and `set` identify a commander and independent skill set. `rank` gates entry and available columns. Clear error state, find a nonempty column and read the existing equipped list before editing.
- [`force_rank_toggle` — lines 59–75](../../ports/runtime/frontend_force_rank.inc.c#L59-L75): `skill` is the highlighted skill ID; `count` is the number of unlocked slots. `slot` enumerates allowed slots to remove an already-equipped skill; remaining code selects/updates valid equipment. Zero represents an empty slot.
- [`force_rank_slot_cursor` — lines 23–30](../../ports/runtime/frontend_force_rank.inc.c#L23-L30): `offset` accumulates the sizes of preceding icons (32 bytes per 4bpp tile). `palette` is a local copy, and the 16-colour cycle modifies byte offset 24 without changing the shared palette.

## Source files and line references

- [`ports/runtime/frontend_force_rank.inc.c`](../../ports/runtime/frontend_force_rank.inc.c) — [function/state reference](source/ports__runtime__frontend_force_rank.inc.c.md)
- [`ports/runtime/campaign_skills.c`](../../ports/runtime/campaign_skills.c) — [function/state reference](source/ports__runtime__campaign_skills.c.md)
- [`ports/runtime/campaign_skills.h`](../../ports/runtime/campaign_skills.h) — [function/state reference](source/ports__runtime__campaign_skills.h.md)
- [`ports/runtime/co_info_view.inc.c`](../../ports/runtime/co_info_view.inc.c) — [function/state reference](source/ports__runtime__co_info_view.inc.c.md)
- [`ports/runtime/frontend_setup.inc.c`](../../ports/runtime/frontend_setup.inc.c) — [function/state reference](source/ports__runtime__frontend_setup.inc.c.md)
- [`include/game/force_rank_screen.h`](../../include/game/force_rank_screen.h) — [function/state reference](source/include__game__force_rank_screen.h.md)

## Tests and fixtures

These are validation entry points, not recorded test results. Some standalone sources need explicit compilation or inclusion in a test target; check CMake first.

- [`ports/tests/versus_skill_editor_checks.c`](../../ports/tests/versus_skill_editor_checks.c)
- [`ports/tests/versus_skill_launch_checks.c`](../../ports/tests/versus_skill_launch_checks.c)
- [`ports/tests/versus_ds_skill_checks.c`](../../ports/tests/versus_ds_skill_checks.c)
- [`ports/tests/campaign_skill_strip_checks.c`](../../ports/tests/campaign_skill_strip_checks.c)

## Campaign skill strips

The original references are `CoSelectScreen_DrawSkillSlots`, `Bg_PutSkillSlot`, `Bg_PutTile5Quad`, `CoSelectScreen_DrawColumnInfo` and `CoSelectScreen_DrawRank`. Each slot occupies a 2×2 BG block: blank tile 5 or slot tiles 21–24, with a transparent equipped OBJ from `res_skill` overlaid. Rank digits 10–39 use the seven-pixel gap; rank 100 uses the crown. Empty partners, rank-zero COs, disabled skills and clones do not display circles. Skills are gated by flag `0x27`, independent of rank display. Compare empty, partial and full strips at RGB555 precision and test editor return/redraw. Existing retail evidence covers Normal empty/equipped and Hard empty strips, not a full-screen match or Hard equipped retail comparison.
