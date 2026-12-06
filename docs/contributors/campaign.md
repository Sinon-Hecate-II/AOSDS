# Campaign — Normal and Hard

[Detailed code walkthrough](walkthroughs/campaign-selection.md)

[Contributor guide index](README.md)

Campaign slots/difficulty are selected before the world-map, story dialogue and deployment flow. `campaign_slots_refresh` scans profiles and suspended battles; `campaign_slot_confirm` loads profile progress, sets `hardMode` for new games, honours the ending header before suspend and returns a Continue action if a suspended battle exists. Normal and Hard use different roster rules: the 4×5 Normal grid honours mission assignments, while the 4×7 Hard grid uses unlocked COs. Do not broaden Normal selections simply because a CO is unlocked elsewhere.

| Identifier | Meaning |
|---|---|
| `campaign_occupied`, `campaign_slot_mask` | Bitsets for occupied and eligible profiles. |
| `campaign_slot`, `campaign_suspends[]` | Selected profile and per-profile suspended map IDs. |
| `campaign_continue`, `campaign_new_hard`, `campaign_hard` | Resume intent, requested difficulty and active difficulty. |
| `campaign_phase`, `campaign_age`, `campaign_page`, `campaign_pages`, `campaign_line` | Campaign screen phase, age and dialogue paging. |
| `campaign_mission`, `campaign_unlocked`, `campaign_unlock_all` | Mission catalog index, progress boundary, explicit preview/unlock override. |
| `campaign_x/y`, `campaign_from_x/y`, `campaign_to_x/y`, `campaign_scroll_frame` | World-map camera and interpolated motion. |
| `campaign_choices[8]`, `hard_picker_original[8]` | Four pairs of slot **indices into the current pick list** (not CO IDs), and their cancellation snapshot. Fixed mission COs are resolved by `campaign_header_co`. |
| `campaign_pick_slot`, `hard_list_slot`, `hard_list_anchor`, `hard_list_before` | Active deployment slot, list focus and prior choice state. |
| `normal_co_order`, `hard_co_order`, `hard_picks` | Fixed normal cells, extracted hard order and available hard roster. |
| `picker_cursor_x/y`, `picker_cursor_ready` | Animated cursor position/initialisation. |
| `picker_codes`, `picker_terrain`, `picker_units`, `picker_map_key`, `picker_w/h` | Cached selected mission map preview codes, terrain/units and cache identity/dimensions. |
| `campaign_picker_info_page`, `campaign_picker_info_slot` | R-button information page and selected commander. |

### Trace the important blocks
`campaign_mission_available` checks map existence, lab prerequisites, progress and optional debug preview. `campaign_cycle_mission` bounds its search so it cannot loop indefinitely. `campaign_reset_choices` restores mission-specific assignments; `picker_rows` and `picker_list_co` control the different grid sizes/order. `picker_locked` and `hard_slot_available` gate selection; `hard_list_preview/accept/cancel` must preserve the pre-edit selection correctly. `campaign_picker_keys` interprets overview/list/skill/info input; `campaign_picker_pointer` supplies matching hitboxes. `picker_load_preview` reads the difficulty-specific data; `hard_picker_minimap` renders the HQ-centred view without requiring a live battle. `port_front_hard_picker_draw` is the shared selector entry point despite its historical name. `campaign_keys` advances map/briefing/dialogue or requests launch. `campaign_battle.c` performs deployment and battle integration, not menu rendering.

The ending/recap/rank fragments handle post-clear dialogue, staff credits, totals and rewards. Review `campaign_rank_timeline.h` and `port_campaign_progress_awards` before changing timing or unlocks. Never treat a synthetic mission preview as proof that natural progression and save persistence work. Test Normal Mission 5 (Jake/Rachel/Max), Hard Mission 1, later locked partners, optional labs, two fronts, natural clear and resume; verify later mission restrictions and full natural progression separately.

## Annotated code blocks

These source links identify the complete relevant block. Read the statements in order; the annotations explain the key locals, branches and invariants.

- [`campaign_slot_confirm` — lines 17–44](../../ports/runtime/frontend_campaign_slots.inc.c#L17-L44): The mask check rejects a disabled profile. `campaign_slot` identifies the selected retail/native profile, and `campaign_continue` distinguishes a resume from resetting `data_02290118`. The `unk_04==0xff` ending marker is checked before suspend; do not reverse the branches.
- [`campaign_reset_choices` — lines 105–130](../../ports/runtime/frontend_campaign.inc.c#L105-L130): `count` is the number of Hard unlocked CO IDs appended to `hard_picks`; zero terminates the list. `slot` enumerates eight selection slots. `saved` is masked to a CO ID; `i` finds its index in `picks`. `campaign_choices[slot]` is an index, and the final loop skips already-taken choices.
- [`hard_list_move` — line 674](../../ports/runtime/frontend_campaign.inc.c#L674-L674): `row`, `col` and `rows` convert the flat grid index to coordinates. `anchor` is the preferred row for horizontal navigation. `dx/dy` are signed direction steps; loops are bounded and call `hard_slot_available` before previewing.
- [`hard_list_accept` — line 676](../../ports/runtime/frontend_campaign.inc.c#L676-L676): `co` resolves the previewed choice. Empty/duplicate constraints are checked before commit; `i` enumerates other active slots and `hard_list_before` is used for a permitted swap. Locked slots must not be swapped. The list closes only after acceptance.
- [`picker_load_preview` — line 761](../../ports/runtime/frontend_campaign.inc.c#L761-L761): Loads the selected mission and difficulty data into cached preview arrays. Check returned status before drawing; this path must work before battle initialisation.

## Source files and line references

- [`ports/runtime/frontend_campaign_slots.inc.c`](../../ports/runtime/frontend_campaign_slots.inc.c) — [function/state reference](source/ports__runtime__frontend_campaign_slots.inc.c.md)
- [`ports/runtime/frontend_campaign.inc.c`](../../ports/runtime/frontend_campaign.inc.c) — [function/state reference](source/ports__runtime__frontend_campaign.inc.c.md)
- [`ports/runtime/frontend_campaign_entry.inc.c`](../../ports/runtime/frontend_campaign_entry.inc.c) — [function/state reference](source/ports__runtime__frontend_campaign_entry.inc.c.md)
- [`ports/runtime/frontend_campaign_ending.inc.c`](../../ports/runtime/frontend_campaign_ending.inc.c) — [function/state reference](source/ports__runtime__frontend_campaign_ending.inc.c.md)
- [`ports/runtime/frontend_campaign_rank.inc.c`](../../ports/runtime/frontend_campaign_rank.inc.c) — [function/state reference](source/ports__runtime__frontend_campaign_rank.inc.c.md)
- [`ports/runtime/frontend_campaign_recap.inc.c`](../../ports/runtime/frontend_campaign_recap.inc.c) — [function/state reference](source/ports__runtime__frontend_campaign_recap.inc.c.md)
- [`ports/runtime/campaign_battle.c`](../../ports/runtime/campaign_battle.c) — [function/state reference](source/ports__runtime__campaign_battle.c.md)
- [`ports/runtime/campaign_finale.c`](../../ports/runtime/campaign_finale.c) — [function/state reference](source/ports__runtime__campaign_finale.c.md)
- [`ports/runtime/campaign_experience.c`](../../ports/runtime/campaign_experience.c) — [function/state reference](source/ports__runtime__campaign_experience.c.md)
- [`ports/runtime/campaign_rank_timeline.h`](../../ports/runtime/campaign_rank_timeline.h) — [function/state reference](source/ports__runtime__campaign_rank_timeline.h.md)

## Tests and fixtures

These are validation entry points, not recorded test results. Some standalone sources need explicit compilation or inclusion in a test target; check CMake first.

- [`ports/tests/normal_campaign_selector_capture.c`](../../ports/tests/normal_campaign_selector_capture.c)
- [`ports/tests/hard_campaign_selector_capture.c`](../../ports/tests/hard_campaign_selector_capture.c)
- [`ports/tests/campaign_skill_strip_checks.c`](../../ports/tests/campaign_skill_strip_checks.c)
- [`ports/tests/campaign_battle_checks.inc.c`](../../ports/tests/campaign_battle_checks.inc.c)
- [`ports/tests/campaign_rank_checks.c`](../../ports/tests/campaign_rank_checks.c)
- [`ports/tests/linked_campaign_checks.inc.c`](../../ports/tests/linked_campaign_checks.inc.c)

## Tutorial feature visibility

`MAP_STATE->unk_5c` is the original per-map power-meter enable flag. In Normal Campaign, the day-one turn triggers in missions 1–4 call [`func_02019b94`](../../src/game/main/func_02019b94.c), clearing that flag. Mission 5 leaves it enabled. The corresponding original renderer [`PowerMeter_IsShown`](../../src/game/main/power_meter/power_meter_is_shown.c) checks the flag (and additionally the other-screen callback on a secondary map). Native [`draw_power_panel`](../../ports/runtime/power_state.c) and [`port_power_draw_upper_hud`](../../ports/runtime/upper_hud_view.inc.c) now honour the map flag after drawing each portrait, before drawing stars or active-power icons. `coEffectsOn` is a different state; do not disable passive CO effects or hard-code mission indices in the HUD. The secondary-map callback and full linked-mission parity are outside this opening-mission check.

Run `ctest --test-dir build/release -R native_campaign_power_meter --output-on-failure` (substitute the configured native build directory). The fixture executes day-one scripts and compares the actual HUD pixels under both flag states. It also checks that portraits and funds are retained. See [campaign verification](../campaign-verification.md) for evidence scope.

## Full campaign opening audit

See the [per-mission audit](../campaign-verification.md) for the 56 Normal/Hard opening fixtures and separate scripted objective coverage. Start confirms the default CO deployment in the test helper; A opens the selection list. Do not equate fixture victories with a natural playthrough.

## Linked display and dialogue skip

Linked campaign capability is enabled in the live host independently of display layout; the runtime still requires retail AI integration and a supported secondary map. Hard linked deployment and active linked battles share the host preview/handoff policy with War Room and Versus. `native_linked_campaign_single_integration` exercises the Mission 9 opening and preview input isolation when the local retail assets are available.

Retail dialogue has a protected Start skip path: [`func_02024a40`](../../src/game/main/func_02024a40.c) and [`func_02024a6c`](../../src/game/main/func_02024a6c.c) translate Start to `0x400`; [`TextPrinter_Update`](../../src/game/main/text/text_printer_update.c) and [`TextBox_UpdateSkipInput`](../../src/game/main/script/text_box_update_skip_input.c) request skip only when [`func_02014b28`](../../src/game/main/text/func_02014b28.c) permits it. [`EventCmd_PrintText`](../../src/game/main/script/event_cmd_print_text.c) and its window-text counterpart suppress printing while `gEventSkipState == 1`, but text control code 20 resets the state to 2. The native campaign frontend and event interpreter implement these states through `campaign_dialogue_skip.h`. Start during a world-map mission briefing advances to the first protected line or the Terms screen; A still confirms Terms and deployment. This follows the permitting task started by [`CampaignMap_StartMissionScript`](../../src/game/main/menus/campaign_map_start_mission_script.c). Start during eligible battlefield dialogue releases the text hold, closes its native window and continues processing the original event commands in order. Only explicitly skip-sensitive callbacks, waits, key waits, helper starts and music cues are suppressed; regular calls, waits, objectives, flags and branches remain intact. Native picture and palette metadata are retained to restore correct context when a protected text interrupts skipping. The final mission choice maps the retail `data_02158344` task to the native choice-enabled state; both that state and text control 20 prevent a skip. Terms and Hint are conservatively protected, and Survival and War Room keep their existing input. The byte-token scanner follows `TextPrinter_ReadControlCode` rather than assuming two-byte glyphs; a delay operand of 20 is not itself a protected marker. The original `EventScript_Start` resets the skip byte at each new script; the native transport also clears it on event completion and campaign reset. Prologue, epilogue, credits and non-dialogue scenes are unchanged. Run `ctest -R campaign_dialogue_skip_policy --output-on-failure` for ROM-free policy checks; verify Normal, Hard, and linked mission events against melonDS with a local ROM before claiming visual or timing parity.
