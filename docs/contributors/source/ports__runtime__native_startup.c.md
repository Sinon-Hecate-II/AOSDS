# `ports/runtime/native_startup.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/native_startup.c) · 87 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `void port_missing_CursorBandTask_Update(Task *task)` | [7](../../../ports/runtime/native_startup.c#L7) | `port_task_fault` |
| `void port_missing_GameMode_StartNext(Task *task)` | [8](../../../ports/runtime/native_startup.c#L8) | `port_task_fault` |
| `void port_missing_MainMenu_DrawFrame(Task *task)` | [9](../../../ports/runtime/native_startup.c#L9) | `port_task_fault` |
| `void port_missing_MainMenu_OpenUpdate(Task *task)` | [10](../../../ports/runtime/native_startup.c#L10) | `port_task_fault` |
| `void port_missing_MainMenu_PageFlipUpdate(Task *task)` | [11](../../../ports/runtime/native_startup.c#L11) | `port_task_fault` |
| `void port_missing_MainMenu_Setup(Task *task)` | [12](../../../ports/runtime/native_startup.c#L12) | `port_task_fault` |
| `void port_missing_MedalCountTask_Update(Task *task)` | [13](../../../ports/runtime/native_startup.c#L13) | `port_task_fault` |
| `void port_missing_Overlay_SwapSlot4ForSlots0And1(Task *task)` | [14](../../../ports/runtime/native_startup.c#L14) | `port_task_fault` |
| `void port_missing_Overlay_SwapSlots0And1ForSlot4(Task *task)` | [15](../../../ports/runtime/native_startup.c#L15) | `port_task_fault` |
| `void port_missing_ScreenWipe_EaseUpUpdate(Task *task)` | [16](../../../ports/runtime/native_startup.c#L16) | `port_task_fault` |
| `void port_missing_SongFadeOut_End(Task *task)` | [17](../../../ports/runtime/native_startup.c#L17) | `port_task_fault` |
| `void port_missing_SongFadeOut_Step(Task *task)` | [18](../../../ports/runtime/native_startup.c#L18) | `port_task_fault` |
| `void port_missing_WindowWipe_StartHide(Task *task)` | [19](../../../ports/runtime/native_startup.c#L19) | `port_task_fault` |
| `void port_missing_func_02005a0c(Task *task)` | [20](../../../ports/runtime/native_startup.c#L20) | `port_task_fault` |
| `void port_missing_func_0202eccc(Task *task)` | [21](../../../ports/runtime/native_startup.c#L21) | `port_task_fault` |
| `void port_missing_func_0202ef24(Task *task)` | [22](../../../ports/runtime/native_startup.c#L22) | `port_task_fault` |
| `BOOL port_missing_func_020b983c(void)` | [23](../../../ports/runtime/native_startup.c#L23) | `port_task_fault` |
| `void port_missing_func_ov004_022ade10(Task *task)` | [24](../../../ports/runtime/native_startup.c#L24) | `port_task_fault` |
| `static uintptr_t boot_reference(u32 address)` | [42–52](../../../ports/runtime/native_startup.c#L42-L52) | — |
| `static int decode_script(FILE *file, TaskScriptCmd *out, unsigned count, u64 *checksum)` | [54–65](../../../ports/runtime/native_startup.c#L54-L65) | `fread`, `UINT64_C`, `boot_reference` |
| `int port_native_startup_load(void)` | [67–87](../../../ports/runtime/native_startup.c#L67-L87) | `port_native_data_open`, `UINT64_C`, `fread`, `memcmp`, `fgetc`, `ferror`, `fclose`, `fprintf` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

No conventional file-scope declaration matched.

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `decode_script` ([54–65](../../../ports/runtime/native_startup.c#L54-L65)): `PortDsTaskScriptCmd cmd` ([57](../../../ports/runtime/native_startup.c#L57)); `const u8 *bytes` ([59](../../../ports/runtime/native_startup.c#L59))
- `port_native_startup_load` ([67–87](../../../ports/runtime/native_startup.c#L67-L87)): `static int loaded` ([69](../../../ports/runtime/native_startup.c#L69)); `FILE *file` ([71](../../../ports/runtime/native_startup.c#L71)); `char magic[4]` ([73](../../../ports/runtime/native_startup.c#L73)); `u64 checksum` ([74](../../../ports/runtime/native_startup.c#L74)); `int ok` ([75](../../../ports/runtime/native_startup.c#L75))
