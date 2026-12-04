# `ports/runtime/two_front.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/two_front.c) · 147 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `void port_two_front_reset(void)` | [30](../../../ports/runtime/two_front.c#L30) | — |
| `int port_two_front_active(void)` | [31](../../../ports/runtime/two_front.c#L31) | — |
| `int port_two_front_other_open(void)` | [32](../../../ports/runtime/two_front.c#L32) | — |
| `int port_two_front_auto_co(void)` | [34–45](../../../ports/runtime/two_front.c#L34-L45) | `port_two_front_current`, `port_campaign_linked`, `port_two_front_other_open` |
| `int port_two_front_toggle_auto_co(void)` | [47–65](../../../ports/runtime/two_front.c#L47-L65) | `port_two_front_auto_co`, `Player_ResetUnitsAiState` |
| `int port_two_front_can_act(void)` | [67](../../../ports/runtime/two_front.c#L67) | `Map_IsThisMapsTurn` |
| `unsigned port_two_front_current(void)` | [68](../../../ports/runtime/two_front.c#L68) | — |
| `int port_two_front_busy(void)` | [69–77](../../../ports/runtime/two_front.c#L69-L77) | `port_battle_selection_active`, `port_battle_motion_active`, `port_menu_active`, `port_camera_busy`, `port_cutscene_active`, `port_power_present_active`, `port_day_banner_active`, `port_campaign_busy`, `PortRetailAi_CaptureViewPending`, `PortRetailAi_DailyPending` |
| `static void select_front(unsigned front)` | [78–81](../../../ports/runtime/two_front.c#L78-L81) | `Screen_SetCurrentBoth`, `CurrentPlayer_SyncState`, `port_corner_panel_reset` |
| `int port_two_front_focus(unsigned front)` | [82–88](../../../ports/runtime/two_front.c#L82-L88) | `port_two_front_busy`, `port_match_finished`, `select_front`, `Map_IsThisMapsTurn` |
| `void port_two_front_after_advance(void)` | [89–95](../../../ports/runtime/two_front.c#L89-L95) | `Map_IsThisMapsTurn`, `select_front` |
| `int port_two_front_begin(void)` | [96–107](../../../ports/runtime/two_front.c#L96-L107) | `port_two_front_reset`, `select_front`, `CurrentPlayer_SyncState`, `port_match_start`, `port_turn_start_battle` |
| `int port_two_front_restore(unsigned front)` | [108–119](../../../ports/runtime/two_front.c#L108-L119) | `select_front`, `port_match_start` |
| `int port_two_front_resolve(void)` | [121–147](../../../ports/runtime/two_front.c#L121-L147) | `port_two_front_busy`, `port_match_front_finished`, `port_two_front_current`, `select_front`, `PortRetailAi_Reset`, `TwoMaps_MergeOtherFront`, `port_turn_resume_front` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static int enabled` | [27](../../../ports/runtime/two_front.c#L27) | `static int enabled,merged;` |
| `static Unk_021694c0 scene` | [28](../../../ports/runtime/two_front.c#L28) | `static Unk_021694c0 scene;` |
| `Unk_021694c0 *data_021694c0` | [29](../../../ports/runtime/two_front.c#L29) | `Unk_021694c0 *data_021694c0=&scene;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `port_two_front_auto_co` ([34–45](../../../ports/runtime/two_front.c#L34-L45)): `unsigned map` ([37](../../../ports/runtime/two_front.c#L37))
- `port_two_front_toggle_auto_co` ([47–65](../../../ports/runtime/two_front.c#L47-L65)): `int automatic` ([50](../../../ports/runtime/two_front.c#L50)); `Unk_02080440_48 *other` ([52](../../../ports/runtime/two_front.c#L52)); `unsigned controller` ([53](../../../ports/runtime/two_front.c#L53))
- `port_two_front_focus` ([82–88](../../../ports/runtime/two_front.c#L82-L88)): `unsigned old` ([83](../../../ports/runtime/two_front.c#L83))
- `port_two_front_begin` ([96–107](../../../ports/runtime/two_front.c#L96-L107)): `unsigned old` ([97](../../../ports/runtime/two_front.c#L97))
