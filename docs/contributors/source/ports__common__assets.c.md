# `ports/common/assets.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/common/assets.c) · 89 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static uint32_t read32(const uint8_t *p)` | [6–8](../../../ports/common/assets.c#L6-L8) | — |
| `static uint8_t *read_asset(const char *path, size_t *size)` | [10–26](../../../ports/common/assets.c#L10-L26) | `fopen`, `fseek`, `ftell`, `fclose`, `malloc`, `fread`, `free` |
| `int port_load_layer(const char *path, PortLayerAsset *asset)` | [28–49](../../../ports/common/assets.c#L28-L49) | `memset`, `read_asset`, `read32`, `memcmp`, `free` |
| `int port_load_sprites(const char *path, int origin_x, int origin_y, PortSpriteAsset *asset)` | [51–82](../../../ports/common/assets.c#L51-L82) | `memset`, `read_asset`, `read32`, `memcmp`, `free` |
| `void port_free_layer(PortLayerAsset *asset)` | [84–86](../../../ports/common/assets.c#L84-L86) | `free`, `memset` |
| `void port_free_sprites(PortSpriteAsset *asset)` | [87–89](../../../ports/common/assets.c#L87-L89) | `free`, `memset` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

No conventional file-scope declaration matched.

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `read_asset` ([10–26](../../../ports/common/assets.c#L10-L26)): `FILE *file` ([11](../../../ports/common/assets.c#L11)); `long length` ([12](../../../ports/common/assets.c#L12)); `uint8_t *data` ([13](../../../ports/common/assets.c#L13))
- `port_load_layer` ([28–49](../../../ports/common/assets.c#L28-L49)): `size_t size` ([29](../../../ports/common/assets.c#L29)); `unsigned bpp` ([30](../../../ports/common/assets.c#L30)); `uint8_t *data` ([31](../../../ports/common/assets.c#L31))
- `port_load_sprites` ([51–82](../../../ports/common/assets.c#L51-L82)): `size_t size` ([52](../../../ports/common/assets.c#L52)); `uint8_t *data` ([53](../../../ports/common/assets.c#L53)); `unsigned bpp` ([54](../../../ports/common/assets.c#L54)); `const uint8_t *entry` ([67](../../../ports/common/assets.c#L67)); `unsigned x` ([68](../../../ports/common/assets.c#L68)); `size_t offset` ([69](../../../ports/common/assets.c#L69))
