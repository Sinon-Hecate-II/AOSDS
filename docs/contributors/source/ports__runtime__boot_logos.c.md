# `ports/runtime/boot_logos.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/boot_logos.c) · 54 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static int picture(unsigned id,const char *tiles_name,size_t tile_size,const char *map_name,const char *palette_name,size_t palette_size)` | [16–22](../../../ports/runtime/boot_logos.c#L16-L22) | `port_boot_read_resource`, `port_text_bg` |
| `void port_boot_logos_close(void)` | [23](../../../ports/runtime/boot_logos.c#L23) | — |
| `int port_boot_logos_begin(void)` | [24–28](../../../ports/runtime/boot_logos.c#L24-L28) | `port_boot_logos_close`, `picture` |
| `unsigned port_boot_logos_scene(void)` | [29](../../../ports/runtime/boot_logos.c#L29) | — |
| `void port_boot_logos_tick(void)` | [30–37](../../../ports/runtime/boot_logos.c#L30-L37) | — |
| `int port_boot_logos_skip(unsigned confirm_pressed,unsigned touch_pressed)` | [38–42](../../../ports/runtime/boot_logos.c#L38-L42) | — |
| `int port_boot_logos_draw(uint32_t *pixels,int upper)` | [43–54](../../../ports/runtime/boot_logos.c#L43-L54) | `Math_Ease` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static uint32_t pictures[3][256*192]` | [12](../../../ports/runtime/boot_logos.c#L12) | `static uint32_t pictures[3][256*192];` |
| `static unsigned scene` | [13](../../../ports/runtime/boot_logos.c#L13) | `static unsigned scene, phase, frame;` |
| `static int ready` | [14](../../../ports/runtime/boot_logos.c#L14) | `static int ready;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `picture` ([16–22](../../../ports/runtime/boot_logos.c#L16-L22)): `unsigned char tiles[17408]` ([17](../../../ports/runtime/boot_logos.c#L17)); `unsigned i` ([17](../../../ports/runtime/boot_logos.c#L17))
- `port_boot_logos_tick` ([30–37](../../../ports/runtime/boot_logos.c#L30-L37)): `unsigned duration` ([31](../../../ports/runtime/boot_logos.c#L31))
- `port_boot_logos_draw` ([43–54](../../../ports/runtime/boot_logos.c#L43-L54)): `unsigned i` ([44](../../../ports/runtime/boot_logos.c#L44)); `int level` ([44](../../../ports/runtime/boot_logos.c#L44)); `uint32_t c` ([49](../../../ports/runtime/boot_logos.c#L49)); `unsigned r` ([49](../../../ports/runtime/boot_logos.c#L49))
