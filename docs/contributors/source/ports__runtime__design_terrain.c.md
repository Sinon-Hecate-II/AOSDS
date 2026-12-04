# `ports/runtime/design_terrain.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/design_terrain.c) · 59 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `void Ov006_TurnToSea(int x, int y)` | [15–18](../../../ports/runtime/design_terrain.c#L15-L18) | `Ov006_SetMapCell` |
| `void port_design_refit_map(void)` | [20–34](../../../ports/runtime/design_terrain.c#L20-L34) | `MAP_TILE_AT`, `Ov006_GetShoalGraphic`, `Ov006_TurnToSea`, `func_ov006_0235cc6c` |
| `void port_design_refit_draft(u16 *cells, const u8 *terrain, unsigned width, unsigned height)` | [36–59](../../../ports/runtime/design_terrain.c#L36-L59) | `memcpy`, `Map_BuildRowStarts`, `port_design_refit_map` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `unsigned width` | [37](../../../ports/runtime/design_terrain.c#L37) | `unsigned width, unsigned height)` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `port_design_refit_draft` ([36–59](../../../ports/runtime/design_terrain.c#L36-L59)): `MapTiles tiles` ([41](../../../ports/runtime/design_terrain.c#L41)); `u8 storage[sizeof(MapTiles) + 40 * sizeof(u16)]` ([42](../../../ports/runtime/design_terrain.c#L42)); `Unk_02080440_1c4 header` ([44](../../../ports/runtime/design_terrain.c#L44)); `Unk_02080440_1c4 *saved_header` ([45](../../../ports/runtime/design_terrain.c#L45)); `MapTiles *saved_tiles` ([46](../../../ports/runtime/design_terrain.c#L46)); `size_t count` ([47](../../../ports/runtime/design_terrain.c#L47))
