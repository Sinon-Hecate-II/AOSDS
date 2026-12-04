# `ports/runtime/frontend_campaign_slots.inc.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/frontend_campaign_slots.inc.c) · 196 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static void campaign_slots_refresh(void)` | [6–15](../../../ports/runtime/frontend_campaign_slots.inc.c#L6-L15) | `port_battle_save_map_for_profile`, `port_campaign_profile_state` |
| `static int campaign_slot_confirm(void)` | [17–44](../../../ports/runtime/frontend_campaign_slots.inc.c#L17-L44) | `port_campaign_active_profile`, `port_retail_save_enabled`, `port_play_counters_save`, `port_retail_progress_load`, `port_play_counters_load`, `port_campaign_progress_open`, `campaign_begin`, `port_task_fault`, `ending_begin`, `port_battle_save_select` |
| `static void campaign_slots_open(int resume,int hard)` | [46–61](../../../ports/runtime/frontend_campaign_slots.inc.c#L46-L61) | `port_campaign_active_profile`, `campaign_slot_confirm`, `MainMenu_StartPageFlip` |
| `static void campaign_slots_build(void)` | [66–73](../../../ports/runtime/frontend_campaign_slots.inc.c#L66-L73) | `MainMenu_BuildPage10` |
| `static void campaign_slots_back(void)` | [75–79](../../../ports/runtime/frontend_campaign_slots.inc.c#L75-L79) | `MainMenu_StartPageFlip` |
| `static int campaign_slots_keys(u16 pressed,u16 repeat)` | [81–92](../../../ports/runtime/frontend_campaign_slots.inc.c#L81-L92) | `campaign_slots_back`, `port_unit_audio_effect`, `campaign_slot_confirm` |
| `static int campaign_slots_click(int x,int y)` | [94–105](../../../ports/runtime/frontend_campaign_slots.inc.c#L94-L105) | `campaign_slots_back`, `menu_row_y`, `campaign_slot_confirm` |
| `static void campaign_slots_help(u32 *pixels)` | [107–130](../../../ports/runtime/frontend_campaign_slots.inc.c#L107-L130) | `Text_Get`, `port_retail_campaign_profile_ending`, `snprintf`, `clipped_name`, `port_campaign_active_profile`, `port_campaign_progress_mission` |
| `static int campaign_slots_draw(u32 *pixels,int upper)` | [132–159](../../../ports/runtime/frontend_campaign_slots.inc.c#L132-L159) | `wallpaper`, `mode_heading`, `front_draw_medals`, `campaign_slots_help`, `menu_palette_tick`, `MainMenu_DrawPage`, `menu_row_y`, `corner`, `sprite`, `back_button` |
| `static void campaign_difficulty_open(void)` | [161–165](../../../ports/runtime/frontend_campaign_slots.inc.c#L161-L165) | — |
| `static int campaign_difficulty_keys(u16 pressed)` | [167–176](../../../ports/runtime/frontend_campaign_slots.inc.c#L167-L176) | `campaign_slots_open` |
| `static int campaign_difficulty_click(int x,int y)` | [178–184](../../../ports/runtime/frontend_campaign_slots.inc.c#L178-L184) | `campaign_difficulty_keys` |
| `static int campaign_difficulty_draw(u32 *pixels,int upper)` | [186–196](../../../ports/runtime/frontend_campaign_slots.inc.c#L186-L196) | `wallpaper`, `mode_heading`, `selector_window`, `port_ui_text`, `Text_Get`, `sprite`, `back_button` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static unsigned campaign_occupied` | [1](../../../ports/runtime/frontend_campaign_slots.inc.c#L1) | `static unsigned campaign_occupied,campaign_slot,campaign_slot_mask;` |
| `static unsigned campaign_suspends[SAVE_PROFILE_COUNT]` | [2](../../../ports/runtime/frontend_campaign_slots.inc.c#L2) | `static unsigned campaign_suspends[SAVE_PROFILE_COUNT];` |
| `static int campaign_continue` | [3](../../../ports/runtime/frontend_campaign_slots.inc.c#L3) | `static int campaign_continue,campaign_new_hard,campaign_difficulty;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `campaign_slots_refresh` ([6–15](../../../ports/runtime/frontend_campaign_slots.inc.c#L6-L15)): `PortCampaignProfileState state` ([11](../../../ports/runtime/frontend_campaign_slots.inc.c#L11))
- `campaign_slots_open` ([46–61](../../../ports/runtime/frontend_campaign_slots.inc.c#L46-L61)): `unsigned all_slots` ([50](../../../ports/runtime/frontend_campaign_slots.inc.c#L50))
- `campaign_slots_keys` ([81–92](../../../ports/runtime/frontend_campaign_slots.inc.c#L81-L92)): `unsigned step` ([86](../../../ports/runtime/frontend_campaign_slots.inc.c#L86))
- `campaign_slots_click` ([94–105](../../../ports/runtime/frontend_campaign_slots.inc.c#L94-L105)): `int first_row` ([99](../../../ports/runtime/frontend_campaign_slots.inc.c#L99)); `unsigned slot` ([101](../../../ports/runtime/frontend_campaign_slots.inc.c#L101))
- `campaign_slots_help` ([107–130](../../../ports/runtime/frontend_campaign_slots.inc.c#L107-L130)): `const char *mission` ([112](../../../ports/runtime/frontend_campaign_slots.inc.c#L112)); `char message[96]` ([113](../../../ports/runtime/frontend_campaign_slots.inc.c#L113)); `unsigned map` ([120](../../../ports/runtime/frontend_campaign_slots.inc.c#L120)); `unsigned number` ([121](../../../ports/runtime/frontend_campaign_slots.inc.c#L121))
- `campaign_slots_draw` ([132–159](../../../ports/runtime/frontend_campaign_slots.inc.c#L132-L159)): `int row` ([150](../../../ports/runtime/frontend_campaign_slots.inc.c#L150))
