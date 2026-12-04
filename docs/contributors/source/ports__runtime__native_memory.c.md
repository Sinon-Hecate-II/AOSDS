# `ports/runtime/native_memory.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/native_memory.c) · 48 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `void port_memory_reset(void)` | [11–15](../../../ports/runtime/native_memory.c#L11-L15) | `free` |
| `void port_memory_blob(const void *pointer, size_t size)` | [16–19](../../../ports/runtime/native_memory.c#L16-L19) | `port_task_fault` |
| `void *Mem_Alloc(u32 size)` | [20–29](../../../ports/runtime/native_memory.c#L20-L29) | `port_task_fault`, `malloc` |
| `void Mem_Free(void *pointer)` | [30–37](../../../ports/runtime/native_memory.c#L30-L37) | `free`, `port_task_fault` |
| `void Unpack_Lz77ByHalfwords(const void *source, void *destination)` | [38–48](../../../ports/runtime/native_memory.c#L38-L48) | `port_lz77`, `port_task_fault` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static Block blocks[128]` | [8](../../../ports/runtime/native_memory.c#L8) | `static Block blocks[128];` |
| `static size_t blob_count` | [10](../../../ports/runtime/native_memory.c#L10) | `static size_t blob_count;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `port_memory_reset` ([11–15](../../../ports/runtime/native_memory.c#L11-L15)): `unsigned i` ([12](../../../ports/runtime/native_memory.c#L12))
- `Mem_Alloc` ([20–29](../../../ports/runtime/native_memory.c#L20-L29)): `unsigned i` ([21](../../../ports/runtime/native_memory.c#L21))
- `Mem_Free` ([30–37](../../../ports/runtime/native_memory.c#L30-L37)): `unsigned i` ([31](../../../ports/runtime/native_memory.c#L31))
- `Unpack_Lz77ByHalfwords` ([38–48](../../../ports/runtime/native_memory.c#L38-L48)): `size_t i` ([39](../../../ports/runtime/native_memory.c#L39)); `uintptr_t address` ([40](../../../ports/runtime/native_memory.c#L40)); `uintptr_t first` ([42](../../../ports/runtime/native_memory.c#L42))
