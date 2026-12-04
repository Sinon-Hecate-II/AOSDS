# `ports/common/compose.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/common/compose.c) · 89 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static unsigned read16(const uint8_t *p)` | [4–6](../../../ports/common/compose.c#L4-L6) | — |
| `static uint32_t colour555(unsigned value)` | [8–12](../../../ports/common/compose.c#L8-L12) | — |
| `static int sprite_pixels(const PortSprite *sprite, PortComposeWork *work)` | [14–54](../../../ports/common/compose.c#L14-L54) | `colour555`, `read16` |
| `int port_compose(const PortBackground backgrounds[4], const PortSprite *sprites, size_t sprite_count, uint32_t backdrop, uint32_t *pixels, PortComposeWork…` | [56–89](../../../ports/common/compose.c#L56-L89) | `memset`, `sprite_pixels`, `port_text_bg` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `size_t sprite_count` | [57](../../../ports/common/compose.c#L57) | `size_t sprite_count, uint32_t backdrop, uint32_t *pixels,` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `colour555` ([8–12](../../../ports/common/compose.c#L8-L12)): `unsigned r` ([9](../../../ports/common/compose.c#L9))
- `sprite_pixels` ([14–54](../../../ports/common/compose.c#L14-L54)): `int y` ([15](../../../ports/common/compose.c#L15)); `size_t tile_bytes` ([16](../../../ports/common/compose.c#L16)); `int dy` ([27](../../../ports/common/compose.c#L27)); `int sy` ([28](../../../ports/common/compose.c#L28)); `int dx` ([31](../../../ports/common/compose.c#L31)); `int sx` ([32](../../../ports/common/compose.c#L32)); `size_t cell` ([33](../../../ports/common/compose.c#L33)); `unsigned index` ([34](../../../ports/common/compose.c#L34))
- `port_compose` ([56–89](../../../ports/common/compose.c#L56-L89)): `int priority` ([59](../../../ports/common/compose.c#L59)); `size_t i` ([60](../../../ports/common/compose.c#L60)); `const PortBackground *bg` ([74](../../../ports/common/compose.c#L74))
