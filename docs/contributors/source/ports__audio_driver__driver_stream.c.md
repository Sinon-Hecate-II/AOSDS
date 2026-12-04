# `ports/audio_driver/driver_stream.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/audio_driver/driver_stream.c) · 49 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static uint32_t read32(const uint8_t *p)` | [17](../../../ports/audio_driver/driver_stream.c#L17) | — |
| `int awds_stream_validate(const uint8_t *p,uint32_t size)` | [18–24](../../../ports/audio_driver/driver_stream.c#L18-L24) | `memcmp`, `read32` |
| `static void decode_block(uint32_t n)` | [25–36](../../../ports/audio_driver/driver_stream.c#L25-L36) | `memcpy`, `khdays_sound_decode` |
| `int awds_stream_start(const uint8_t *data,uint32_t size,unsigned volume)` | [37–40](../../../ports/audio_driver/driver_stream.c#L37-L40) | `awds_stream_validate`, `decode_block` |
| `void awds_stream_stop(void)` | [41](../../../ports/audio_driver/driver_stream.c#L41) | — |
| `void awds_stream_gain(unsigned gain)` | [42](../../../ports/audio_driver/driver_stream.c#L42) | — |
| `int awds_stream_active(void)` | [43](../../../ports/audio_driver/driver_stream.c#L43) | — |
| `void awds_stream_sample(int16_t out[2])` | [44–49](../../../ports/audio_driver/driver_stream.c#L44-L49) | `decode_block` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static const uint8_t *stream` | [13](../../../ports/audio_driver/driver_stream.c#L13) | `static const uint8_t *stream;` |
| `static uint32_t block` | [14](../../../ports/audio_driver/driver_stream.c#L14) | `static uint32_t block,position,phase;` |
| `static unsigned stream_volume` | [15](../../../ports/audio_driver/driver_stream.c#L15) | `static unsigned stream_volume,stream_gain=127;` |
| `static int16_t samples[2][STAFF_SAMPLES]` | [16](../../../ports/audio_driver/driver_stream.c#L16) | `static int16_t samples[2][STAFF_SAMPLES];` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `decode_block` ([25–36](../../../ports/audio_driver/driver_stream.c#L25-L36)): `uint32_t bytes` ([26](../../../ports/audio_driver/driver_stream.c#L26)); `const uint8_t *p` ([27](../../../ports/audio_driver/driver_stream.c#L27)); `uint8_t buffer[STAFF_BLOCK_SIZE]` ([29](../../../ports/audio_driver/driver_stream.c#L29))
