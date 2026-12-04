# `ports/runtime/co_state.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/co_state.c) · 93 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `void port_co_unavailable(void)` | [19](../../../ports/runtime/co_state.c#L19) | `port_task_fault` |
| `void port_co_refresh(void)` | [23](../../../ports/runtime/co_state.c#L23) | `MovementCost` |
| `int port_co_set_pair(unsigned player,unsigned co,unsigned partner)` | [24–38](../../../ports/runtime/co_state.c#L24-L38) | `port_cutscene_active`, `port_battle_selection_active`, `memset`, `port_co_refresh`, `PortTask_IsHalted` |
| `int port_co_select(unsigned player,unsigned co)` | [40](../../../ports/runtime/co_state.c#L40) | `port_co_set_pair` |
| `int port_co_can_swap(void)` | [41–44](../../../ports/runtime/co_state.c#L41-L44) | `port_match_finished`, `port_power_present_active`, `port_two_front_active`, `port_two_front_other_open`, `port_cutscene_active`, `port_battle_selection_active` |
| `static int swap_commanders(int human)` | [46–69](../../../ports/runtime/co_state.c#L46-L69) | `Player_EndPower`, `Player_SwapCos`, `Player_RefreshUnits`, `port_co_can_swap`, `port_power_swap_start`, `port_power_activate`, `port_turn_end` |
| `int port_co_swap(void)` | [70](../../../ports/runtime/co_state.c#L70) | `swap_commanders` |
| `int port_co_swap_ai(void)` | [71](../../../ports/runtime/co_state.c#L71) | `swap_commanders` |
| `unsigned port_battle_music(void)` | [75–93](../../../ports/runtime/co_state.c#L75-L93) | `Player_GetCoThemeSong`, `Player_IsAlliedNations`, `port_campaign_music` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `BattleSaveSkillSet data_022a72c8[ARMY_SLOT_COUNT][PLAYER_CO_COUNT]` | [20](../../../ports/runtime/co_state.c#L20) | `BattleSaveSkillSet data_022a72c8[ARMY_SLOT_COUNT][PLAYER_CO_COUNT];` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `port_co_set_pair` ([24–38](../../../ports/runtime/co_state.c#L24-L38)): `Player *p` ([25](../../../ports/runtime/co_state.c#L25)); `unsigned base_co` ([26](../../../ports/runtime/co_state.c#L26)); `unsigned i` ([35](../../../ports/runtime/co_state.c#L35))
- `port_co_can_swap` ([41–44](../../../ports/runtime/co_state.c#L41-L44)): `unsigned player` ([42](../../../ports/runtime/co_state.c#L42))
- `swap_commanders` ([46–69](../../../ports/runtime/co_state.c#L46-L69)): `unsigned slot` ([51](../../../ports/runtime/co_state.c#L51)); `Player *player` ([52](../../../ports/runtime/co_state.c#L52)); `int handoff` ([54](../../../ports/runtime/co_state.c#L54))
- `port_battle_music` ([75–93](../../../ports/runtime/co_state.c#L75-L93)): `unsigned slot` ([79](../../../ports/runtime/co_state.c#L79)); `const Player *player` ([80](../../../ports/runtime/co_state.c#L80))
