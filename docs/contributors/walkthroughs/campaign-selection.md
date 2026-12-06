# Campaign deployment: profiles, list indices and reversible selection

[Contributor index](../README.md) · [Walkthrough index](README.md)

Companion to [Campaign](../campaign.md) and [Force Rank](../force-rank.md). The names `hard_*` are historical: many helpers now serve Normal Campaign too.

## Profile selection

[`campaign_slots_refresh`](../../../ports/runtime/frontend_campaign_slots.inc.c#L6-L15) clears `campaign_occupied`; for each profile it looks up that profile's suspend map and profile state. Either a suspend or a nonempty progress record sets the corresponding bit. The result is a bitmask, not a count.

[`campaign_slots_open`](../../../ports/runtime/frontend_campaign_slots.inc.c#L46-L61) uses `resume` to select occupied slots or their complement, masked to `SAVE_PROFILE_COUNT`. `campaign_new_hard` stores the requested new difficulty, not necessarily the currently loaded difficulty. If no slot is eligible it returns; otherwise it cycles to an eligible profile. With no occupied profiles, it confirms directly instead of showing an empty slot page.

[`campaign_slot_confirm`](../../../ports/runtime/frontend_campaign_slots.inc.c#L17-L44) validates the bit before switching profiles. It saves play counters, loads the new profile and opens progress. Starting a new game clears campaign state and writes `hardMode`; continuing does not reset progress. `campaign_hard` reflects the loaded state. A retail ending marker (`unk_04 == 0xff`) must take precedence over a suspend. Return value 2 requests Continue; other successful front-end opens return zero.

## Roster and indices

[`campaign_reset_choices`](../../../ports/runtime/frontend_campaign.inc.c#L105-L130) constructs the Hard list from `hard_co_order` and the CO records' `available` field. If fewer than two candidates exist, the current fallback supplies Jake/Rachel. A zero terminates the list. `slot` is 0–7: `slot/2` identifies an army row, `slot%2` identifies primary/partner. The retail `coPicksMode0` array uses `slot/2+1` for the army index. `saved` is a CO ID masked by `CO_ID_MASK`; `i` is the corresponding list index. Only header entries marked `CO_PLAYER_PICKS` are edited. The last while-loop skips duplicate choices already claimed by prior slots.

| Concept | Example | Important distinction |
|---|---|---|
| Grid position | row 2, column 1 → 9 | Fixed cell in 4×5 or 4×7 table. |
| Pick-list index | `campaign_choices[slot]` | Index into the eligible, zero-terminated list. |
| CO ID | `picker_list_co(cell)` | Actual commander ID, may be `CO_NONE`. |
| Hole | `0xff` in Normal grid | Never a selectable CO. |
| Fixed assignment | header is not `CO_PLAYER_PICKS` | Resolve from the mission header, not pick list. |

[`hard_picker_co`](../../../ports/runtime/frontend_campaign.inc.c#L669-L669) returns a fixed header CO or resolves the pick-list index. [`hard_slot_available`](../../../ports/runtime/frontend_campaign.inc.c#L671-L671) checks bounds, rejects holes and checks membership. Normal uses 5 rows with a 24-pixel pitch; Hard uses 7 rows with a 16-pixel pitch. Do not use the Versus global unlock ordering for Normal missions.

## Preview, accept and undo

[`campaign_picker_begin`](../../../ports/runtime/frontend_campaign.inc.c#L678-L678) takes a whole-selection snapshot (`hard_picker_original`) and resets list, info and animated cursor state. [`hard_list_begin`](../../../ports/runtime/frontend_campaign.inc.c#L673-L673) rejects locked cells and snapshots just the current selection (`hard_list_before`). [`hard_list_preview`](../../../ports/runtime/frontend_campaign.inc.c#L672-L672) immediately changes the active pick-list index for visual feedback; this is not a final commit.

[`hard_list_move`](../../../ports/runtime/frontend_campaign.inc.c#L674-L674) converts the flat index to `row`/`col`; `dx` and `dy` are signed direction steps. Vertical movement wraps and searches at most `rows` cells. Horizontal movement searches at most four columns around `hard_list_anchor`, preferring the remembered row. Both paths only preview an available cell.

[`hard_list_accept`](../../../ports/runtime/frontend_campaign.inc.c#L676-L676) rejects empty required slots. The loop checks other deployed slots, skips the active slot and absent tag rows, and attempts a swap for duplicates. It rejects swapping a locked slot or moving an empty choice into a required slot. The list closes only after validation. [`hard_list_cancel`](../../../ports/runtime/frontend_campaign.inc.c#L677-L677) restores the per-list snapshot; [`hard_picker_cancel`](../../../ports/runtime/frontend_campaign.inc.c#L681-L681) restores all eight pre-editor choices. These are intentionally different cancellation scopes.

[`hard_picker_accept`](../../../ports/runtime/frontend_campaign.inc.c#L682-L682) validates every active editable required slot, closes the picker, returns to phase 4 and updates the Hard Campaign saved-pick fields in memory. It is not itself proof of a disk write; follow the progress/save call paths before claiming persistence.

## Regression cases

Use Normal Mission 5 (Jake/Rachel/Max), Hard Mission 1, a mission with a fixed primary/partner, and a dual-front mission. For each, verify holes, required slots, wrap direction, duplicate swaps, B from list, B from overview, Start confirm, R info and X skills. Keep mission fixtures separate from natural progression evidence.

## Dialogue skip

Press Start during an eligible briefing to stop at Terms or protected text; confirm deployment separately. In battle, Start requests skip only while eligible text is active. Keep regular event callbacks and waits executing, and verify protected final-mission choices and linked-front handoffs in retail comparisons.
