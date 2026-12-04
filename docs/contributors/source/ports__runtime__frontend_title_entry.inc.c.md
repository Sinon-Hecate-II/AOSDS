# `ports/runtime/frontend_title_entry.inc.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/frontend_title_entry.inc.c) · 25 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static int title_entry_active(void)` | [3](../../../ports/runtime/frontend_title_entry.inc.c#L3) | `port_title_entry_active` |
| `static void title_entry_begin(int skipped)` | [4](../../../ports/runtime/frontend_title_entry.inc.c#L4) | — |
| `static void title_entry_advance(unsigned steps)` | [6](../../../ports/runtime/frontend_title_entry.inc.c#L6) | `port_unit_audio_effect` |
| `static void title_entry_logo_at(u32 *pixels,int offset)` | [7–21](../../../ports/runtime/frontend_title_entry.inc.c#L7-L21) | `Math_Ease`, `colour` |
| `static void title_entry_white(u32 *pixels)` | [22](../../../ports/runtime/frontend_title_entry.inc.c#L22) | `port_title_entry_white` |
| `static void title_idle_black(u32 *pixels)` | [25](../../../ports/runtime/frontend_title_entry.inc.c#L25) | `port_title_idle_black` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

No conventional file-scope declaration matched.

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `title_entry_advance` ([6](../../../ports/runtime/frontend_title_entry.inc.c#L6)): `unsigned before` ([6](../../../ports/runtime/frontend_title_entry.inc.c#L6))
- `title_entry_logo_at` ([7–21](../../../ports/runtime/frontend_title_entry.inc.c#L7-L21)): `unsigned x` ([8](../../../ports/runtime/frontend_title_entry.inc.c#L8)); `unsigned f` ([10](../../../ports/runtime/frontend_title_entry.inc.c#L10)); `int pass` ([10](../../../ports/runtime/frontend_title_entry.inc.c#L10)); `int z` ([13](../../../ports/runtime/frontend_title_entry.inc.c#L13)); `int u` ([15](../../../ports/runtime/frontend_title_entry.inc.c#L15)); `u32 b` ([16](../../../ports/runtime/frontend_title_entry.inc.c#L16)); `unsigned r` ([16](../../../ports/runtime/frontend_title_entry.inc.c#L16)); `unsigned ink` ([20](../../../ports/runtime/frontend_title_entry.inc.c#L20))
- `title_entry_white` ([22](../../../ports/runtime/frontend_title_entry.inc.c#L22)): `unsigned i` ([22](../../../ports/runtime/frontend_title_entry.inc.c#L22)); `unsigned c` ([22](../../../ports/runtime/frontend_title_entry.inc.c#L22))
- `title_idle_black` ([25](../../../ports/runtime/frontend_title_entry.inc.c#L25)): `unsigned i` ([25](../../../ports/runtime/frontend_title_entry.inc.c#L25)); `unsigned c` ([25](../../../ports/runtime/frontend_title_entry.inc.c#L25))
