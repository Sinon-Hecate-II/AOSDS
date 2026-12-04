# `ports/runtime/boot_sequence.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/boot_sequence.c) · 33 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `void port_boot_sequence_close(void)` | [13](../../../ports/runtime/boot_sequence.c#L13) | `port_boot_logos_close`, `port_boot_picture_close`, `port_boot_quad_close`, `port_boot_original_close` |
| `int port_boot_sequence_begin(void)` | [14](../../../ports/runtime/boot_sequence.c#L14) | `port_boot_sequence_close`, `port_boot_logos_begin`, `port_boot_picture_begin`, `port_boot_quad_begin`, `port_boot_original_begin`, `port_boot_display_draw` |
| `int port_boot_sequence_skipped(void)` | [15](../../../ports/runtime/boot_sequence.c#L15) | — |
| `int port_boot_sequence_active(void)` | [16](../../../ports/runtime/boot_sequence.c#L16) | — |
| `unsigned port_boot_sequence_scene(void)` | [17](../../../ports/runtime/boot_sequence.c#L17) | `port_boot_logos_scene`, `port_boot_original_scene` |
| `uint32_t port_boot_sequence_music(void)` | [18](../../../ports/runtime/boot_sequence.c#L18) | — |
| `const char *port_boot_sequence_error(void)` | [19](../../../ports/runtime/boot_sequence.c#L19) | `port_boot_original_error` |
| `static void exit_white(void)` | [20](../../../ports/runtime/boot_sequence.c#L20) | — |
| `void port_boot_sequence_input(unsigned confirm,unsigned touch)` | [21–22](../../../ports/runtime/boot_sequence.c#L21-L22) | `port_boot_logos_skip`, `port_boot_picture_skip`, `port_boot_quad_skip`, `port_unit_audio_effect` |
| `int port_boot_sequence_step(void)` | [23–32](../../../ports/runtime/boot_sequence.c#L23-L32) | `exit_white`, `port_boot_original_tick`, `port_boot_original_draw`, `port_boot_picture_draw`, `port_boot_display_draw`, `port_boot_logos_tick`, `port_boot_logos_scene`, `port_boot_picture_tick`, `port_boot_picture_active`, `port_boot_quad_tick`, `port_boot_quad_active` |
| `int port_boot_sequence_draw(uint32_t *out,int top)` | [33](../../../ports/runtime/boot_sequence.c#L33) | `memcpy` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static unsigned mode` | [9](../../../ports/runtime/boot_sequence.c#L9) | `static unsigned mode,white_frames;` |
| `static int active` | [10](../../../ports/runtime/boot_sequence.c#L10) | `static int active,skipped;` |
| `static uint32_t top_pixels[256*192]` | [11](../../../ports/runtime/boot_sequence.c#L11) | `static uint32_t top_pixels[256*192],bottom_pixels[256*192];` |
| `static const char *failure` | [12](../../../ports/runtime/boot_sequence.c#L12) | `static const char *failure;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `exit_white` ([20](../../../ports/runtime/boot_sequence.c#L20)): `unsigned i` ([20](../../../ports/runtime/boot_sequence.c#L20))
- `port_boot_sequence_input` ([21–22](../../../ports/runtime/boot_sequence.c#L21-L22)): `int skip_result` ([21](../../../ports/runtime/boot_sequence.c#L21))
- `port_boot_sequence_step` ([23–32](../../../ports/runtime/boot_sequence.c#L23-L32)): `int result` ([26](../../../ports/runtime/boot_sequence.c#L26))
