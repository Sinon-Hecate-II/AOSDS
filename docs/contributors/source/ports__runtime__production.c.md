# `ports/runtime/production.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/production.c) · 53 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static int groups(unsigned x,unsigned y)` | [23–36](../../../ports/runtime/production.c#L23-L36) | `MAP_TILE_OWNER`, `MAP_TILE_TERRAIN`, `DeployCity` |
| `int port_production_available(unsigned x,unsigned y)` | [37–40](../../../ports/runtime/production.c#L37-L40) | `groups` |
| `int port_production_open(unsigned x,unsigned y)` | [42–47](../../../ports/runtime/production.c#L42-L47) | `port_cutscene_active`, `port_match_finished`, `groups`, `BuildMenu_FillList` |
| `int port_production_buy(unsigned index)` | [48–53](../../../ports/runtime/production.c#L48-L53) | `port_cutscene_active`, `port_match_finished`, `groups`, `CurrentPlayer_BuyUnit` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `BuildMenuEntry gBuildMenuEntries[32]` | [11](../../../ports/runtime/production.c#L11) | `BuildMenuEntry gBuildMenuEntries[32];` |
| `int gBuildMenuCount` | [12](../../../ports/runtime/production.c#L12) | `int gBuildMenuCount;` |
| `extern s8 data_ov000_022b3834[28]` | [14](../../../ports/runtime/production.c#L14) | `extern s8 data_ov000_022b3834[28];` |
| `s8 data_ov000_022b3834[]` | [16](../../../ports/runtime/production.c#L16) | `s8 data_ov000_022b3834[]={` |
| `static unsigned site_x` | [20](../../../ports/runtime/production.c#L20) | `static unsigned site_x,site_y;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `groups` ([23–36](../../../ports/runtime/production.c#L23-L36)): `unsigned at` ([24](../../../ports/runtime/production.c#L24))
- `port_production_open` ([42–47](../../../ports/runtime/production.c#L42-L47)): `int allowed` ([43](../../../ports/runtime/production.c#L43))
