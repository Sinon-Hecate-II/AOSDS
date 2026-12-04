# `ports/audio_driver/driver_runtime.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/audio_driver/driver_runtime.c) · 93 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `int awds_driver_runtime_open(const char *pack)` | [15–20](../../../ports/audio_driver/driver_runtime.c#L15-L20) | `awds_driver_runtime_close`, `awds_driver_open` |
| `void awds_driver_runtime_close(void)` | [21–25](../../../ports/audio_driver/driver_runtime.c#L21-L25) | `awds_driver_close`, `memset` |
| `static int older_or_lower(unsigned a,unsigned b)` | [26–28](../../../ports/audio_driver/driver_runtime.c#L26-L28) | — |
| `static void evict(unsigned slot)` | [29–33](../../../ports/audio_driver/driver_runtime.c#L29-L33) | `awds_driver_stop` |
| `static int start(unsigned slot,uint32_t id,unsigned volume)` | [36–52](../../../ports/audio_driver/driver_runtime.c#L36-L52) | `awds_driver_slot_info`, `awds_driver_active`, `older_or_lower`, `evict`, `awds_driver_start`, `awds_driver_gain` |
| `static uint32_t frames_for(unsigned frames)` | [53](../../../ports/audio_driver/driver_runtime.c#L53) | — |
| `void awds_driver_runtime_request(uint32_t id,int kind)` | [54–71](../../../ports/audio_driver/driver_runtime.c#L54-L71) | `frames_for`, `awds_driver_gain`, `awds_driver_stop`, `start`, `awds_driver_slot_info`, `awds_driver_active`, `older_or_lower` |
| `void awds_driver_runtime_mix(int16_t *pcm,size_t frames)` | [72–80](../../../ports/audio_driver/driver_runtime.c#L72-L80) | `memset`, `awds_driver_active`, `start`, `awds_driver_gain`, `awds_driver_stop`, `awds_driver_mix` |
| `unsigned awds_driver_runtime_requests(void)` | [81](../../../ports/audio_driver/driver_runtime.c#L81) | — |
| `unsigned awds_driver_runtime_missing(void)` | [82](../../../ports/audio_driver/driver_runtime.c#L82) | — |
| `int awds_driver_runtime_effect_active(void)` | [84–87](../../../ports/audio_driver/driver_runtime.c#L84-L87) | `awds_driver_active` |
| `unsigned awds_driver_runtime_group_active(unsigned group)` | [89–93](../../../ports/audio_driver/driver_runtime.c#L89-L93) | `awds_driver_active` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static uint32_t engine_id` | [9](../../../ports/audio_driver/driver_runtime.c#L9) | `static uint32_t engine_id;` |
| `static unsigned gain` | [10](../../../ports/audio_driver/driver_runtime.c#L10) | `static unsigned gain,sub_gain,serial,requests,missing;` |
| `static unsigned stamp[8]` | [11](../../../ports/audio_driver/driver_runtime.c#L11) | `static unsigned stamp[8],priority[8],group_for_slot[8];` |
| `static uint32_t fade_total` | [12](../../../ports/audio_driver/driver_runtime.c#L12) | `static uint32_t fade_total,fade_left,sub_total,sub_left;` |
| `static unsigned fade_from` | [13](../../../ports/audio_driver/driver_runtime.c#L13) | `static unsigned fade_from,fade_to;` |
| `static int running` | [14](../../../ports/audio_driver/driver_runtime.c#L14) | `static int running;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `start` ([36–52](../../../ports/audio_driver/driver_runtime.c#L36-L52)): `unsigned group` ([37](../../../ports/audio_driver/driver_runtime.c#L37)); `unsigned count` ([39](../../../ports/audio_driver/driver_runtime.c#L39))
- `awds_driver_runtime_request` ([54–71](../../../ports/audio_driver/driver_runtime.c#L54-L71)): `unsigned from` ([57](../../../ports/audio_driver/driver_runtime.c#L57)); `unsigned group` ([64](../../../ports/audio_driver/driver_runtime.c#L64)); `unsigned first` ([66](../../../ports/audio_driver/driver_runtime.c#L66))
- `awds_driver_runtime_mix` ([72–80](../../../ports/audio_driver/driver_runtime.c#L72-L80)): `size_t n` ([74](../../../ports/audio_driver/driver_runtime.c#L74))
- `awds_driver_runtime_group_active` ([89–93](../../../ports/audio_driver/driver_runtime.c#L89-L93)): `unsigned count` ([90](../../../ports/audio_driver/driver_runtime.c#L90))
