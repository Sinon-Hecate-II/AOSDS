# `ports/windows/screen_layout.h`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/windows/screen_layout.h) · 73 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static inline ScreenLayout screen_layout_preset(unsigned preset)` | [16–23](../../../ports/windows/screen_layout.h#L16-L23) | — |
| `static inline int screen_layout_valid(ScreenRect rect)` | [25–30](../../../ports/windows/screen_layout.h#L25-L30) | — |
| `static inline int screen_layout_parse(const char *text,ScreenLayout *layout)` | [32–42](../../../ports/windows/screen_layout.h#L32-L42) | `sscanf`, `screen_layout_valid` |
| `static inline void screen_layout_format(char *text,ScreenLayout layout)` | [44–49](../../../ports/windows/screen_layout.h#L44-L49) | `snprintf` |
| `static inline ScreenRect screen_layout_bounds(ScreenLayout layout)` | [52–59](../../../ports/windows/screen_layout.h#L52-L59) | — |
| `static inline int screen_layout_contains(ScreenRect rect,int x,int y)` | [61–64](../../../ports/windows/screen_layout.h#L61-L64) | — |
| `static inline int screen_layout_touch(ScreenRect rect,int *x,int *y)` | [66–72](../../../ports/windows/screen_layout.h#L66-L72) | `screen_layout_contains` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

No conventional file-scope declaration matched.

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `screen_layout_parse` ([32–42](../../../ports/windows/screen_layout.h#L32-L42)): `ScreenLayout value` ([34](../../../ports/windows/screen_layout.h#L34)); `char extra` ([35](../../../ports/windows/screen_layout.h#L35))
- `screen_layout_bounds` ([52–59](../../../ports/windows/screen_layout.h#L52-L59)): `ScreenRect a` ([54](../../../ports/windows/screen_layout.h#L54)); `int x` ([55](../../../ports/windows/screen_layout.h#L55)); `int right` ([56](../../../ports/windows/screen_layout.h#L56)); `int bottom` ([57](../../../ports/windows/screen_layout.h#L57))
