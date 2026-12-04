# `ports/runtime/task_runtime.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/task_runtime.c) · 171 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static void close_diagnostic(void)` | [42–45](../../../ports/runtime/task_runtime.c#L42-L45) | `fclose` |
| `int port_diagnostic_open(const char *path)` | [47–56](../../../ports/runtime/task_runtime.c#L47-L56) | `fopen`, `atexit`, `close_diagnostic` |
| `void port_diagnostic(const char *format, ...)` | [58–66](../../../ports/runtime/task_runtime.c#L58-L66) | `va_start`, `vfprintf`, `va_end`, `fputc`, `fflush` |
| `void port_task_fault(const char *callback)` | [68–75](../../../ports/runtime/task_runtime.c#L68-L75) | `port_diagnostic`, `longjmp` |
| `BOOL PortTask_IsHalted(void)` | [76](../../../ports/runtime/task_runtime.c#L76) | — |
| `BOOL PortTask_CanRun(Task *task)` | [77–86](../../../ports/runtime/task_runtime.c#L77-L86) | `port_task_fault` |
| `static BOOL unsupported(Task *task)` | [87–91](../../../ports/runtime/task_runtime.c#L87-L91) | `port_task_fault` |
| `static BOOL end_task(Task *task)` | [92](../../../ports/runtime/task_runtime.c#L92) | `Task_Destroy` |
| `static BOOL jump_label(Task *task)` | [95](../../../ports/runtime/task_runtime.c#L95) | `Task_JumpToLabel` |
| `static BOOL set_script(Task *task)` | [96](../../../ports/runtime/task_runtime.c#L96) | `Task_SetScript` |
| `void port_task_init(PortTaskRuntime *runtime)` | [98–132](../../../ports/runtime/task_runtime.c#L98-L132) | `memset`, `Task_InitSystem` |
| `int port_task_start(PortTaskRuntime *runtime, void (*entry)(void))` | [133–140](../../../ports/runtime/task_runtime.c#L133-L140) | `setjmp`, `entry` |
| `int port_task_frame(PortTaskRuntime *runtime)` | [141–155](../../../ports/runtime/task_runtime.c#L141-L155) | `setjmp`, `Task_RunList` |
| `void port_task_destroy_all(PortTaskRuntime *runtime)` | [156–162](../../../ports/runtime/task_runtime.c#L156-L162) | `Task_Destroy` |
| `void port_task_bind(unsigned opcode, TaskCommandFunc command)` | [163–166](../../../ports/runtime/task_runtime.c#L163-L166) | `port_task_fault` |
| `size_t port_task_active(const PortTaskRuntime *runtime)` | [167–171](../../../ports/runtime/task_runtime.c#L167-L171) | — |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `Unk_02080440 *data_027c027c` | [8](../../../ports/runtime/task_runtime.c#L8) | `Unk_02080440 *data_027c027c;` |
| `int data_027c0284` | [9](../../../ports/runtime/task_runtime.c#L9) | `int data_027c0284;` |
| `u32 gTaskSystemReady` | [10](../../../ports/runtime/task_runtime.c#L10) | `u32 gTaskSystemReady;` |
| `TaskCommandFunc gTaskCommands[62]` | [11](../../../ports/runtime/task_runtime.c#L11) | `TaskCommandFunc gTaskCommands[62];` |
| `static PortTaskRuntime *current` | [12](../../../ports/runtime/task_runtime.c#L12) | `static PortTaskRuntime *current;` |
| `static int fault_guard` | [14](../../../ports/runtime/task_runtime.c#L14) | `static int fault_guard;` |
| `static FILE *diagnostic_log` | [40](../../../ports/runtime/task_runtime.c#L40) | `static FILE *diagnostic_log;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `port_task_init` ([98–132](../../../ports/runtime/task_runtime.c#L98-L132)): `unsigned i` ([99](../../../ports/runtime/task_runtime.c#L99))
- `port_task_frame` ([141–155](../../../ports/runtime/task_runtime.c#L141-L155)): `static const unsigned order[]` ([142](../../../ports/runtime/task_runtime.c#L142)); `unsigned i` ([143](../../../ports/runtime/task_runtime.c#L143))
- `port_task_destroy_all` ([156–162](../../../ports/runtime/task_runtime.c#L156-L162)): `unsigned level` ([157](../../../ports/runtime/task_runtime.c#L157))
- `port_task_active` ([167–171](../../../ports/runtime/task_runtime.c#L167-L171)): `size_t i` ([168](../../../ports/runtime/task_runtime.c#L168))
