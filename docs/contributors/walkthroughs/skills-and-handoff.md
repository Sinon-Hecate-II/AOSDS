# Force Rank: editing, persistent sets and runtime bitsets

[Contributor index](../README.md) · [Walkthrough index](README.md)

Companion to [Force Rank](../force-rank.md), [Versus](../versus.md) and [Campaign](../campaign.md).

## Storage is mode-specific

[Public skill API](../../../ports/runtime/campaign_skills.h) defines the special set IDs. Versus 0–3 corresponds to a–d; Campaign uses set 4 and War Room set 5. These are storage selectors, not slot numbers. Four equipped slots contain skill IDs. A runtime skill bitset is yet another representation.

[`port_campaign_skill_rank`](../../../ports/runtime/campaign_skills.c#L28-L34) rejects no CO, out-of-range IDs and a locked Force Rank feature. [`port_campaign_skill_slots`](../../../ports/runtime/campaign_skills.c#L36-L39) clamps rank to `FORCE_RANK_SLOT_COUNT`. The selector's visible rank graphic is independent of the feature gating; don't replace the displayed rank with this gated value indiscriminately.

[`port_skill_read_for`](../../../ports/runtime/campaign_skills.c#L48-L76) zeros the output first. `saved` points to the campaign profile, War Room record or Versus set array. `picker` is temporary state used to fill the rank-dependent columns via original logic. For each stored nonzero ID, reject invalid IDs and duplicates, obtain the table column, verify membership in that column, then append at `count`. Stop at the rank's allowed slot count. A zero in the stored sequence terminates reading; it is not a skill.

## Interactive editing

[`force_rank_open_for`](../../../ports/runtime/frontend_force_rank.inc.c#L32-L47) obtains rank, refuses zero and resets the entire `force_rank` structure. It fills columns, skips empty initial columns, records `force_rank_set` and `force_rank_origin`, loads palette data, and reads saved choices.

[`force_rank_toggle`](../../../ports/runtime/frontend_force_rank.inc.c#L59-L75) gets the grid's selected skill. For a duplicate, it clears the existing slot, moves `selectedSlot` there and returns. Otherwise the selected slot receives the skill, with sound and focus advance/retreat according to whether the skill is nonzero. Do not sort the on-screen slots during editing: the retail write/read path defines the reopening order.

[`force_rank_input`](../../../ports/runtime/frontend_force_rank.inc.c#L77-L118) uses `pressed` for B/A/X/L/R and `repeat` for directional navigation. `column`, `row`, and `count` describe the active grid. `force_rank.row` remembers the preferred row across column changes; empty columns are skipped and the row is clamped. L/R wraps slot focus, A toggles and X clears. B attempts persistence and only returns success if the write succeeds. `force_rank_save_failed` records write failure. This return value is not a battle-launch code.

[`force_rank_slot_cursor`](../../../ports/runtime/frontend_force_rank.inc.c#L23-L30) sums the sizes of sprites 102–136 to locate sprite 137. `palette` is a temporary 32-byte copy; bytes 24–25 are palette entry 12, updated from the original cycle using `(frame >> 2) & 15`. The shared palette is not mutated by this draw. Test matching animation phases when comparing the cursor.

## Write and apply

[`port_skill_write_for`](../../../ports/runtime/campaign_skills.c#L78-L92) compacts nonzero IDs into `compact`, insertion-sorts them ascending, then dispatches to the appropriate save function. The sorting mirrors the retail bitset enumeration when reopening. This function is not the full rank/eligibility validator; preserve read-side filtering and editor constraints.

[`port_versus_skill_set`](../../../ports/runtime/campaign_skills.c#L128-L133) masks CO flags and extracts two bits per player from `forceRankSetByPlayer`. The API expects player 1–4. Invalid input returns set zero. [`setup_begin_cos`](../../../ports/runtime/frontend_setup.inc.c#L45-L57) initialises each `setup_sets[p][slot]` using `p+1`, because the UI army index starts at zero. [`setup_step_set`](../../../ports/runtime/frontend_setup.inc.c#L61-L61) wraps selection modulo four, only on a CO row, not the controller row.

[`apply_skills`](../../../ports/runtime/campaign_skills.c#L94-L110) checks controller type: human always allowed, AI only if `allow_cpu`. Resolve the active CO ID using `row` and `CO_ID_MASK`. `saved_set` chooses persistent skill storage, but local `set` chooses the runtime destination row; on the second battlefield it uses `data_027c0284`. Convert skill ID to zero-based bit (`skill-1`), then set the word at `bit/32`, bit offset `bit%32`. OR preserves existing bits; resetting the shared array between fronts would lose the first front's skills.

[`port_versus_skill_apply`](../../../ports/runtime/campaign_skills.c#L135-L140) passes `allow_cpu=1`; campaign and War Room wrappers pass zero. This documents the current policy, not proof of every live CPU skill effect. Confirm both primary and tag partner and both DS Battle fronts; distinguish the equipped bitset test from effect/damage calculations.
