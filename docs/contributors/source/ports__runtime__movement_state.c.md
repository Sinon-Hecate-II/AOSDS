# `ports/runtime/movement_state.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/movement_state.c) · 20 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `void port_movement_prepare(void)` | [12](../../../ports/runtime/movement_state.c#L12) | `memset` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static MoveSearch search` | [7](../../../ports/runtime/movement_state.c#L7) | `static MoveSearch search;` |
| `MoveSearch *data_027c0758` | [8](../../../ports/runtime/movement_state.c#L8) | `MoveSearch *data_027c0758=&search;` |
| `MoveSearchNode *data_027c0754` | [9](../../../ports/runtime/movement_state.c#L9) | `MoveSearchNode *data_027c0754,*data_027c075c;` |
| `s8 data_027c074c` | [10](../../../ports/runtime/movement_state.c#L10) | `s8 data_027c074c;` |
| `int data_027c0750` | [11](../../../ports/runtime/movement_state.c#L11) | `int data_027c0750;` |
| `extern u16 Ov000_gPlayerTileOwnerBits[5]` | [15](../../../ports/runtime/movement_state.c#L15) | `extern u16 Ov000_gPlayerTileOwnerBits[5];` |
| `u16 Ov000_gPlayerTileOwnerBits[]` | [17](../../../ports/runtime/movement_state.c#L17) | `u16 Ov000_gPlayerTileOwnerBits[]={` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

No local declaration candidates matched.
