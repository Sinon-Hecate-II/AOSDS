# `ports/runtime/frontend_opening.inc.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/frontend_opening.inc.c) · 28 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static void cursor_band_step(void)` | [3–8](../../../ports/runtime/frontend_opening.inc.c#L3-L8) | — |
| `static void cursor_band_draw(u32 *pixels)` | [9–16](../../../ports/runtime/frontend_opening.inc.c#L9-L16) | `menu_row_y` |
| `static int opening_draw(u32 *pixels)` | [17–28](../../../ports/runtime/frontend_opening.inc.c#L17-L28) | `MainMenu_DrawPicture192x144`, `Math_Ease`, `port_unit_audio_effect`, `MainMenu_DrawPage` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

No conventional file-scope declaration matched.

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `cursor_band_step` ([3–8](../../../ports/runtime/frontend_opening.inc.c#L3-L8)): `static const unsigned frames[]` ([4](../../../ports/runtime/frontend_opening.inc.c#L4))
- `cursor_band_draw` ([9–16](../../../ports/runtime/frontend_opening.inc.c#L9-L16)): `unsigned dx` ([10](../../../ports/runtime/frontend_opening.inc.c#L10)); `int row` ([10](../../../ports/runtime/frontend_opening.inc.c#L10)); `unsigned bank` ([11](../../../ports/runtime/frontend_opening.inc.c#L11)); `u32 col` ([12](../../../ports/runtime/frontend_opening.inc.c#L12)); `unsigned sx` ([13](../../../ports/runtime/frontend_opening.inc.c#L13)); `int py` ([13](../../../ports/runtime/frontend_opening.inc.c#L13))
- `opening_draw` ([17–28](../../../ports/runtime/frontend_opening.inc.c#L17-L28)): `static const int cosine[]` ([18](../../../ports/runtime/frontend_opening.inc.c#L18)); `unsigned at` ([20](../../../ports/runtime/frontend_opening.inc.c#L20)); `unsigned turn` ([24](../../../ports/runtime/frontend_opening.inc.c#L24))
