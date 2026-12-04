# `ports/runtime/native_presentation.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/native_presentation.c) · 91 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static int port_native_survival_load(void)` | [19–46](../../../ports/runtime/native_presentation.c#L19-L46) | `port_native_data_open`, `fread`, `memcmp`, `fgetc`, `ferror`, `fclose`, `port_native_checksum`, `UINT64_C`, `fprintf` |
| `int port_native_presentation_load(void)` | [48–91](../../../ports/runtime/native_presentation.c#L48-L91) | `port_native_data_open`, `fread`, `memcmp`, `fgetc`, `ferror`, `fclose`, `port_native_checksum`, `UINT64_C`, `fprintf`, `port_native_day_load`, `port_native_tilefx_load`, `port_native_capture_load`, `LOAD_STAGE`, `port_native_objectfx_load`, `port_native_blastfx_load`, `port_native_cargo_load` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

No conventional file-scope declaration matched.

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `port_native_survival_load` ([19–46](../../../ports/runtime/native_presentation.c#L19-L46)): `extern int gSurvivalModeBudgets[6]` ([21](../../../ports/runtime/native_presentation.c#L21)); `extern u16 gSurvivalMapsMode0[12]` ([22](../../../ports/runtime/native_presentation.c#L22)); `extern u16 gSurvivalMapsMode3[12]` ([23](../../../ports/runtime/native_presentation.c#L23)); `FILE *file` ([26](../../../ports/runtime/native_presentation.c#L26)); `u8 bytes[168]` ([28](../../../ports/runtime/native_presentation.c#L28)); `char magic[4]` ([29](../../../ports/runtime/native_presentation.c#L29)); `int ok` ([30](../../../ports/runtime/native_presentation.c#L30)); `const u8 *part` ([39](../../../ports/runtime/native_presentation.c#L39))
- `port_native_presentation_load` ([48–91](../../../ports/runtime/native_presentation.c#L48-L91)): `static int loaded` ([50](../../../ports/runtime/native_presentation.c#L50)); `FILE *file` ([52](../../../ports/runtime/native_presentation.c#L52)); `static u8 data[PRESENTATION_BYTES]` ([54](../../../ports/runtime/native_presentation.c#L54)); `char magic[4]` ([55](../../../ports/runtime/native_presentation.c#L55)); `int ok` ([56](../../../ports/runtime/native_presentation.c#L56)); `u64 checksum` ([61](../../../ports/runtime/native_presentation.c#L61)); `const u8 *part` ([66](../../../ports/runtime/native_presentation.c#L66))
