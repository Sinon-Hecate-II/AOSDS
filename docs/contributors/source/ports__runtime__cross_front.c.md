# `ports/runtime/cross_front.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/cross_front.c) · 61 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static int cargo_tree(unsigned slot,unsigned owner,unsigned depth,u8 seen[MAP_UNIT_COUNT])` | [13–20](../../../ports/runtime/cross_front.c#L13-L20) | — |
| `int port_cross_front_can_transfer(unsigned slot,unsigned x,unsigned y)` | [21–38](../../../ports/runtime/cross_front.c#L21-L38) | `cargo_tree`, `Map_CanSendToOtherMapFrom`, `Unit_LacksOtherMapSlots`, `Unit_FindOtherMapTile` |
| `int port_cross_front_transfer(unsigned slot)` | [39–45](../../../ports/runtime/cross_front.c#L39-L45) | `port_cross_front_can_transfer`, `UnitAction_MoveToOtherMap`, `PortTask_IsHalted` |
| `int port_cross_front_set_ai(unsigned player,unsigned behaviour)` | [46–52](../../../ports/runtime/cross_front.c#L46-L52) | `Screen_SetCurrentBoth`, `Screen_SetCurrent`, `Screen_SetCurrentGfx` |
| `void MapUnit_ResetAiState(MapUnit *unit)` | [56–60](../../../ports/runtime/cross_front.c#L56-L60) | — |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `extern Unk_02080440_48 data_02183b08` | [7](../../../ports/runtime/cross_front.c#L7) | `extern Unk_02080440_48 data_02183b08;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `cargo_tree` ([13–20](../../../ports/runtime/cross_front.c#L13-L20)): `MapUnit *u` ([15](../../../ports/runtime/cross_front.c#L15))
- `port_cross_front_can_transfer` ([21–38](../../../ports/runtime/cross_front.c#L21-L38)): `u8 seen[MAP_UNIT_COUNT]` ([22](../../../ports/runtime/cross_front.c#L22)); `TilePoint pos` ([22](../../../ports/runtime/cross_front.c#L22)); `MapUnit *u` ([29](../../../ports/runtime/cross_front.c#L29)); `unsigned at` ([30](../../../ports/runtime/cross_front.c#L30)); `int allowed` ([35](../../../ports/runtime/cross_front.c#L35))
- `port_cross_front_transfer` ([39–45](../../../ports/runtime/cross_front.c#L39-L45)): `MapUnit *u` ([41](../../../ports/runtime/cross_front.c#L41))
- `port_cross_front_set_ai` ([46–52](../../../ports/runtime/cross_front.c#L46-L52)): `Unk_02080440 *game` ([48](../../../ports/runtime/cross_front.c#L48)); `Unk_027c0280 *gfx` ([48](../../../ports/runtime/cross_front.c#L48)); `int index` ([49](../../../ports/runtime/cross_front.c#L49))
