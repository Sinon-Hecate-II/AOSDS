# `ports/runtime/cpu_turn.inc.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/cpu_turn.inc.c) · 93 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `int port_cpu_production_choice(void)` | [8–39](../../../ports/runtime/cpu_turn.inc.c#L8-L39) | `Unit_IsVisibleToCurrentPlayer`, `Unit_GetValuePerHp` |
| `static int cpu_distance(unsigned x,unsigned y)` | [40–54](../../../ports/runtime/cpu_turn.inc.c#L40-L54) | `Unit_IsVisibleToCurrentPlayer`, `abs`, `MAP_TILE_OWNER`, `MAP_TILE_TERRAIN` |
| `void port_cpu_step(void)` | [55–93](../../../ports/runtime/cpu_turn.inc.c#L55-L93) | `PortRetailAi_CaptureViewPending`, `port_match_finished`, `port_cutscene_active`, `port_power_present_active`, `port_menu_active`, `port_battle_motion_active`, `port_battle_selection_active`, `port_cpu_prepare_profile`, `port_cpu_choose_power`, `port_power_activate`, `port_battle_select`, `port_battle_support_available`, `port_battle_support_action`, `port_cpu_build_threats`, `port_cpu_plan_attack`, `port_battle_queue_action`, `cpu_distance`, `ActingUnit_CanMoveTo` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

No conventional file-scope declaration matched.

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `port_cpu_production_choice` ([8–39](../../../ports/runtime/cpu_turn.inc.c#L8-L39)): `unsigned counts[UNIT_TYPE_COUNT]` ([9](../../../ports/runtime/cpu_turn.inc.c#L9)); `int best` ([9](../../../ports/runtime/cpu_turn.inc.c#L9)); `MapUnit *u` ([11](../../../ports/runtime/cpu_turn.inc.c#L11)); `unsigned owner` ([11](../../../ports/runtime/cpu_turn.inc.c#L11)); `unsigned type` ([20](../../../ports/runtime/cpu_turn.inc.c#L20)); `int score` ([20](../../../ports/runtime/cpu_turn.inc.c#L20))
- `cpu_distance` ([40–54](../../../ports/runtime/cpu_turn.inc.c#L40-L54)): `unsigned slot` ([42](../../../ports/runtime/cpu_turn.inc.c#L42)); `int best` ([42](../../../ports/runtime/cpu_turn.inc.c#L42)); `MapUnit *v` ([43](../../../ports/runtime/cpu_turn.inc.c#L43)); `int d` ([43](../../../ports/runtime/cpu_turn.inc.c#L43)); `unsigned tile` ([50](../../../ports/runtime/cpu_turn.inc.c#L50)); `int d` ([50](../../../ports/runtime/cpu_turn.inc.c#L50))
- `port_cpu_step` ([55–93](../../../ports/runtime/cpu_turn.inc.c#L55-L93)): `static unsigned pace` ([57](../../../ports/runtime/cpu_turn.inc.c#L57)); `unsigned slot` ([57](../../../ports/runtime/cpu_turn.inc.c#L57)); `int power` ([61](../../../ports/runtime/cpu_turn.inc.c#L61)); `MapUnit *u` ([62](../../../ports/runtime/cpu_turn.inc.c#L62)); `int best` ([62](../../../ports/runtime/cpu_turn.inc.c#L62)); `unsigned bx` ([62](../../../ports/runtime/cpu_turn.inc.c#L62)); `int plan[5]` ([67](../../../ports/runtime/cpu_turn.inc.c#L67)); `int score` ([76](../../../ports/runtime/cpu_turn.inc.c#L76)); `int power` ([85](../../../ports/runtime/cpu_turn.inc.c#L85)); `int choice` ([87](../../../ports/runtime/cpu_turn.inc.c#L87))
