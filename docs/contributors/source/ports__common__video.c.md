# `ports/common/video.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/common/video.c) · 107 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `int port_lz77(const uint8_t *src, size_t length, uint8_t *dst, size_t capacity, size_t *written, size_t *consumed)` | [3–36](../../../ports/common/video.c#L3-L36) | — |
| `int port_wallpaper_offsets(const uint8_t *src, size_t length, uint8_t *scratch, size_t capacity, size_t *map, size_t *palette)` | [38–53](../../../ports/common/video.c#L38-L53) | `port_lz77` |
| `static unsigned read16(const uint8_t *p)` | [55–57](../../../ports/common/video.c#L55-L57) | — |
| `int port_text_bg(const uint8_t *tiles, size_t tile_size, const uint8_t *map, size_t map_size, const uint8_t *palette, size_t palette_size, int bpp, int wi…` | [59–107](../../../ports/common/video.c#L59-L107) | `read16` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `size_t capacity` | [4](../../../ports/common/video.c#L4) | `size_t capacity, size_t *written, size_t *consumed) {` |
| `size_t capacity` | [39](../../../ports/common/video.c#L39) | `size_t capacity, size_t *map, size_t *palette) {` |
| `const uint8_t *map` | [60](../../../ports/common/video.c#L60) | `const uint8_t *map, size_t map_size,` |
| `const uint8_t *palette` | [61](../../../ports/common/video.c#L61) | `const uint8_t *palette, size_t palette_size,` |
| `int bpp` | [62](../../../ports/common/video.c#L62) | `int bpp, int width_tiles, int height_tiles,` |
| `unsigned scroll_x` | [63](../../../ports/common/video.c#L63) | `unsigned scroll_x, unsigned scroll_y, uint32_t *pixels) {` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `port_lz77` ([3–36](../../../ports/common/video.c#L3-L36)): `size_t input` ([5](../../../ports/common/video.c#L5)); `unsigned flags` ([12](../../../ports/common/video.c#L12)); `size_t count` ([17](../../../ports/common/video.c#L17))
- `port_wallpaper_offsets` ([38–53](../../../ports/common/video.c#L38-L53)): `size_t written` ([40](../../../ports/common/video.c#L40))
- `port_text_bg` ([59–107](../../../ports/common/video.c#L59-L107)): `unsigned x` ([64](../../../ports/common/video.c#L64)); `size_t bytes_per_tile` ([65](../../../ports/common/video.c#L65)); `unsigned sx` ([73](../../../ports/common/video.c#L73)); `unsigned sy` ([74](../../../ports/common/video.c#L74)); `unsigned tx` ([75](../../../ports/common/video.c#L75)); `size_t block` ([76](../../../ports/common/video.c#L76)); `size_t cell` ([77](../../../ports/common/video.c#L77)); `unsigned entry` ([78](../../../ports/common/video.c#L78)); `unsigned px` ([79](../../../ports/common/video.c#L79)); `size_t offset` ([80](../../../ports/common/video.c#L80)); `unsigned r` ([98](../../../ports/common/video.c#L98))
