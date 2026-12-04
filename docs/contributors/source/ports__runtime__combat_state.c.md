# `ports/runtime/combat_state.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/combat_state.c) · 174 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `void OS_Terminate(void)` | [15](../../../ports/runtime/combat_state.c#L15) | `port_task_fault` |
| `void port_combat_finish_visibility(void)` | [20–23](../../../ports/runtime/combat_state.c#L20-L23) | `Map_RebuildUnitTiles` |
| `void PortNative_UnitDestroyed(MapUnit *unit)` | [32–37](../../../ports/runtime/combat_state.c#L32-L37) | `PortTile_UnitDestroyedEffect`, `Unit_Remove` |
| `int port_combat_can_attack_from(unsigned attacker,unsigned defender,unsigned x,unsigned y)` | [41–64](../../../ports/runtime/combat_state.c#L41-L64) | `port_cutscene_active`, `port_match_finished`, `ActingUnit_CanMoveTo`, `abs`, `DamageChart_GetColumn`, `UnitType_GetChartDamage`, `GetUnitMaxRange` |
| `int port_combat_forecast_from(unsigned attacker,unsigned defender,unsigned x,unsigned y,PortCombatForecast *out)` | [66–85](../../../ports/runtime/combat_state.c#L66-L85) | `Combatant_Init`, `Combatant_PickWeapon`, `Combatant_CalcDamage`, `Combat_StrikeAndCounter`, `Combat_ClampHp`, `CounterFirst`, `port_combat_can_attack_from`, `abs`, `PortTask_IsHalted` |
| `int port_combat_attack_from(unsigned attacker,unsigned defender,unsigned x,unsigned y)` | [86–125](../../../ports/runtime/combat_state.c#L86-L125) | `port_combat_can_attack_from`, `memcpy`, `Combat_SimulateBattle`, `port_battle_path_clear`, `ActingUnit_CommitMove`, `Unit_SubtractMoveFuel`, `port_cutscene_begin`, `port_cutscene_active`, `port_unit_audio_effect`, `port_unit_audio_sound`, `port_power_charge_battle`, `Combat_ApplyResult`, `Map_RebuildUnitTiles`, `port_match_check` |
| `int port_combat_attack(unsigned attacker,unsigned defender)` | [127–130](../../../ports/runtime/combat_state.c#L127-L130) | `port_combat_attack_from` |
| `int port_combat_attack_recorded(unsigned attacker,unsigned defender,unsigned x,unsigned y)` | [134–174](../../../ports/runtime/combat_state.c#L134-L174) | `ActingUnit_ResetCaptureIfMoved`, `port_cutscene_active`, `port_match_finished`, `memcpy`, `Combat_SimulateBattle`, `port_cutscene_begin`, `port_unit_audio_effect`, `port_unit_audio_sound`, `port_power_charge_battle`, `Combat_ApplyResult`, `Map_RebuildUnitTiles`, `port_match_check` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static int visibility_held` | [17](../../../ports/runtime/combat_state.c#L17) | `static int visibility_held;` |
| `static u8 prior_units[0x508]` | [18](../../../ports/runtime/combat_state.c#L18) | `static u8 prior_units[0x508];` |
| `static s8 prior_sight[0x508]` | [19](../../../ports/runtime/combat_state.c#L19) | `static s8 prior_sight[0x508],prior_observer[0x508];` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `port_combat_can_attack_from` ([41–64](../../../ports/runtime/combat_state.c#L41-L64)): `MapUnit *a` ([42](../../../ports/runtime/combat_state.c#L42)); `int distance` ([42](../../../ports/runtime/combat_state.c#L42)); `UnitStats *stats` ([57](../../../ports/runtime/combat_state.c#L57)); `int column` ([58](../../../ports/runtime/combat_state.c#L58)); `int secondary` ([59](../../../ports/runtime/combat_state.c#L59)); `int primary` ([60](../../../ports/runtime/combat_state.c#L60))
- `port_combat_forecast_from` ([66–85](../../../ports/runtime/combat_state.c#L66-L85)): `Combatant ca` ([67](../../../ports/runtime/combat_state.c#L67)); `MapUnit *unit` ([67](../../../ports/runtime/combat_state.c#L67)); `u8 old_x` ([67](../../../ports/runtime/combat_state.c#L67)); `int distance` ([67](../../../ports/runtime/combat_state.c#L67))
- `port_combat_attack_from` ([86–125](../../../ports/runtime/combat_state.c#L86-L125)): `MapUnit *a` ([87](../../../ports/runtime/combat_state.c#L87)); `s16 position[2]` ([87](../../../ports/runtime/combat_state.c#L87)); `int cost` ([87](../../../ports/runtime/combat_state.c#L87)); `unsigned occupied` ([101](../../../ports/runtime/combat_state.c#L101))
- `port_combat_attack_recorded` ([134–174](../../../ports/runtime/combat_state.c#L134-L174)): `MapUnit *a` ([135](../../../ports/runtime/combat_state.c#L135)); `s16 pos[2]` ([135](../../../ports/runtime/combat_state.c#L135)); `int fog` ([135](../../../ports/runtime/combat_state.c#L135))
