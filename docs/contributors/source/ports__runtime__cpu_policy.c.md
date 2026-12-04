# `ports/runtime/cpu_policy.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/cpu_policy.c) · 91 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `void port_cpu_reset_profile(void)` | [19](../../../ports/runtime/cpu_policy.c#L19) | `memset` |
| `void port_cpu_prepare_profile(void)` | [20–29](../../../ports/runtime/cpu_policy.c#L20-L29) | `memcmp`, `AiProfile_Build`, `port_cpu_mods`, `port_cpu_template`, `AiTurn_FindUnitDomains`, `memcpy` |
| `void port_cpu_build_threats(void)` | [30–37](../../../ports/runtime/cpu_policy.c#L30-L37) | `memcpy`, `Ai_ClearThreatMaps`, `Ai_AddEnemyThreat` |
| `int port_cpu_tile_safe(unsigned x,unsigned y)` | [38–43](../../../ports/runtime/cpu_policy.c#L38-L43) | `Ai_UnitUsesThreatMaps` |
| `void AiUnit_PerformAction(s16 x,s16 y,u8 action,u8 target,u8 arg)` | [51](../../../ports/runtime/cpu_policy.c#L51) | `port_cpu_emit_action` |
| `int port_cpu_plan_attack(int out[5])` | [52–64](../../../ports/runtime/cpu_policy.c#L52-L64) | `memcpy`, `Rng_Next`, `Unit_GetUsableMovement`, `port_cpu_run_plan` |
| `void AiPlayer_PerformAction(int action)` | [72](../../../ports/runtime/cpu_policy.c#L72) | — |
| `void AiProfile_RerandomiseForPlayer(int player)` | [73–78](../../../ports/runtime/cpu_policy.c#L73-L78) | `AiProfile_RerollThreatLimits`, `port_cpu_mods`, `port_cpu_template` |
| `int port_cpu_choose_power(unsigned end)` | [79–88](../../../ports/runtime/cpu_policy.c#L79-L88) | `Rng_Next`, `port_cpu_lookup_power_hook`, `AiPlayer_TryUsePower` |
| `int port_cpu_finish_power(void)` | [91](../../../ports/runtime/cpu_policy.c#L91) | `AiTurn_RunPowerStep` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static AiProfile profile` | [8](../../../ports/runtime/cpu_policy.c#L8) | `static AiProfile profile;` |
| `AiProfile *gAiProfile` | [9](../../../ports/runtime/cpu_policy.c#L9) | `AiProfile *gAiProfile=&profile;` |
| `AiUnitProfile *gAiActiveUnitProfile` | [10](../../../ports/runtime/cpu_policy.c#L10) | `AiUnitProfile *gAiActiveUnitProfile;` |
| `static AiTurnState turn_state` | [11](../../../ports/runtime/cpu_policy.c#L11) | `static AiTurnState turn_state;` |
| `AiTurnState *gAiTurnState` | [12](../../../ports/runtime/cpu_policy.c#L12) | `AiTurnState *gAiTurnState=&turn_state;` |
| `static unsigned key[6]` | [13](../../../ports/runtime/cpu_policy.c#L13) | `static unsigned key[6],valid,power_checks;` |
| `static int power_action` | [71](../../../ports/runtime/cpu_policy.c#L71) | `static int power_action;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `port_cpu_prepare_profile` ([20–29](../../../ports/runtime/cpu_policy.c#L20-L29)): `unsigned player` ([21](../../../ports/runtime/cpu_policy.c#L21)); `Player *p` ([22](../../../ports/runtime/cpu_policy.c#L22)); `unsigned next[6]` ([23](../../../ports/runtime/cpu_policy.c#L23)); `unsigned set` ([25](../../../ports/runtime/cpu_policy.c#L25))
- `port_cpu_build_threats` ([30–37](../../../ports/runtime/cpu_policy.c#L30-L37)): `s8 saved[0x508]` ([31](../../../ports/runtime/cpu_policy.c#L31)); `unsigned saved_enemy` ([31](../../../ports/runtime/cpu_policy.c#L31))
- `port_cpu_tile_safe` ([38–43](../../../ports/runtime/cpu_policy.c#L38-L43)): `unsigned type` ([39](../../../ports/runtime/cpu_policy.c#L39)); `AiUnitProfile *p` ([41](../../../ports/runtime/cpu_policy.c#L41))
- `port_cpu_plan_attack` ([52–64](../../../ports/runtime/cpu_policy.c#L52-L64)): `MapUnit *u` ([53](../../../ports/runtime/cpu_policy.c#L53)); `unsigned at` ([53](../../../ports/runtime/cpu_policy.c#L53)); `unsigned occupied` ([54](../../../ports/runtime/cpu_policy.c#L54)); `s8 saved[0x508]` ([55](../../../ports/runtime/cpu_policy.c#L55)); `int fog` ([59](../../../ports/runtime/cpu_policy.c#L59)); `int found` ([60](../../../ports/runtime/cpu_policy.c#L60))
- `AiProfile_RerandomiseForPlayer` ([73–78](../../../ports/runtime/cpu_policy.c#L73-L78)): `unsigned map` ([74](../../../ports/runtime/cpu_policy.c#L74)); `unsigned set` ([75](../../../ports/runtime/cpu_policy.c#L75))
- `port_cpu_choose_power` ([79–88](../../../ports/runtime/cpu_policy.c#L79-L88)): `unsigned bit` ([80](../../../ports/runtime/cpu_policy.c#L80))
