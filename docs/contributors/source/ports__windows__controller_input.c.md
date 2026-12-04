# `ports/windows/controller_input.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/windows/controller_input.c) · 73 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `int controller_open(int launcher)` | [30–49](../../../ports/windows/controller_input.c#L30-L49) | `OPEN`, `LOAD`, `main_ready`, `hint`, `init_sub`, `event_state`, `joy_event_state`, `controller_close` |
| `void controller_close(void)` | [50–55](../../../ports/windows/controller_input.c#L50-L55) | `close_pad`, `quit_sub`, `CLOSE` |
| `uint32_t controller_poll(void)` | [56–71](../../../ports/windows/controller_input.c#L56-L71) | `pump`, `update`, `attached`, `close_pad`, `num_joysticks`, `is_controller`, `open_pad`, `button`, `UINT32_C`, `input_axis_bits`, `axis` |
| `const char *controller_name(void)` | [72](../../../ports/windows/controller_input.c#L72) | `name` |
| `int controller_count(void)` | [73](../../../ports/windows/controller_input.c#L73) | — |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static HMODULE lib` | [6](../../../ports/windows/controller_input.c#L6) | `static HMODULE lib;` |
| `static void *lib` | [13](../../../ports/windows/controller_input.c#L13) | `static void *lib;` |
| `static void *pad` | [26](../../../ports/windows/controller_input.c#L26) | `static void *pad;` |
| `static int initialized` | [27](../../../ports/windows/controller_input.c#L27) | `static int initialized, launcher_mode, ready, count;` |
| `static uint32_t last` | [28](../../../ports/windows/controller_input.c#L28) | `static uint32_t last;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `controller_poll` ([56–71](../../../ports/windows/controller_input.c#L56-L71)): `uint32_t state` ([64](../../../ports/windows/controller_input.c#L64))
