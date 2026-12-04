# `ports/runtime/native_data.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/native_data.c) · 32 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `FILE *port_native_data_open(const char *filename)` | [6–23](../../../ports/runtime/native_data.c#L6-L23) | `getenv`, `snprintf`, `fopen`, `fprintf`, `strerror` |
| `uint64_t port_native_checksum(const void *data, size_t bytes)` | [25–32](../../../ports/runtime/native_data.c#L25-L32) | `UINT64_C` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

No conventional file-scope declaration matched.

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `port_native_data_open` ([6–23](../../../ports/runtime/native_data.c#L6-L23)): `const char *override` ([8](../../../ports/runtime/native_data.c#L8)); `const char *roots[]` ([9](../../../ports/runtime/native_data.c#L9)); `char path[1024]` ([10](../../../ports/runtime/native_data.c#L10)); `const char *root` ([12](../../../ports/runtime/native_data.c#L12)); `int size` ([13](../../../ports/runtime/native_data.c#L13)); `FILE *file` ([15](../../../ports/runtime/native_data.c#L15))
- `port_native_checksum` ([25–32](../../../ports/runtime/native_data.c#L25-L32)): `const unsigned char *input` ([27](../../../ports/runtime/native_data.c#L27)); `uint64_t checksum` ([28](../../../ports/runtime/native_data.c#L28))
