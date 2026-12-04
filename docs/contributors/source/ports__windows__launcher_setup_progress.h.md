# `ports/windows/launcher_setup_progress.h`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/windows/launcher_setup_progress.h) · 55 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static inline void setup_progress_reset(SetupProgress *p)` | [16–19](../../../ports/windows/launcher_setup_progress.h#L16-L19) | `memset` |
| `static inline int setup_progress_record(SetupProgress *p)` | [20–36](../../../ports/windows/launcher_setup_progress.h#L20-L36) | `strncmp`, `strlen`, `strcmp`, `memcpy` |
| `static inline int setup_progress_feed(SetupProgress *p,const char *bytes,size_t count)` | [37–54](../../../ports/windows/launcher_setup_progress.h#L37-L54) | `setup_progress_record` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

No conventional file-scope declaration matched.

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `setup_progress_record` ([20–36](../../../ports/windows/launcher_setup_progress.h#L20-L36)): `const char prefix[]` ([22](../../../ports/windows/launcher_setup_progress.h#L22)); `const char *s` ([23](../../../ports/windows/launcher_setup_progress.h#L23)); `int n` ([27](../../../ports/windows/launcher_setup_progress.h#L27)); `size_t len` ([32](../../../ports/windows/launcher_setup_progress.h#L32))
- `setup_progress_feed` ([37–54](../../../ports/windows/launcher_setup_progress.h#L37-L54)): `int changed` ([39](../../../ports/windows/launcher_setup_progress.h#L39)); `char c` ([41](../../../ports/windows/launcher_setup_progress.h#L41))
