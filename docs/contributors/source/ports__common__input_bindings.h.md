# `ports/common/input_bindings.h`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/common/input_bindings.h) · 99 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static inline InputBindings input_defaults(void)` | [19–22](../../../ports/common/input_bindings.h#L19-L22) | — |
| `static inline int input_key_valid(int k)` | [24](../../../ports/common/input_bindings.h#L24) | — |
| `static inline int input_pad_valid(int p)` | [25](../../../ports/common/input_bindings.h#L25) | — |
| `static inline int input_equal(const InputBindings *a,const InputBindings *b)` | [26–28](../../../ports/common/input_bindings.h#L26-L28) | `memcmp` |
| `static inline int input_rebind(InputBindings *b,int action,int pad,int value)` | [31–36](../../../ports/common/input_bindings.h#L31-L36) | `input_pad_valid`, `input_key_valid` |
| `static inline void input_format(char out[AWDS_INPUT_TEXT_SIZE],const InputBindings *b)` | [37–40](../../../ports/common/input_bindings.h#L37-L40) | `snprintf` |
| `static inline int input_parse(const char *s,InputBindings *out)` | [43–58](../../../ports/common/input_bindings.h#L43-L58) | `strlen`, `input_defaults`, `strtol`, `input_key_valid`, `input_pad_valid` |
| `static inline int input_key_down(const uint8_t *keys,int count,int k)` | [59](../../../ports/common/input_bindings.h#L59) | — |
| `static inline int input_keyboard_action(const InputBindings *b,const uint8_t *keys,int count,int a)` | [62–68](../../../ports/common/input_bindings.h#L62-L68) | `input_key_down` |
| `static inline int input_pad_action(const InputBindings *b,uint32_t state,int a)` | [69–79](../../../ports/common/input_bindings.h#L69-L79) | `UINT32_C` |
| `static inline uint16_t input_ds_bits(const InputBindings *b,const uint8_t *keys,int count,uint32_t state)` | [80–84](../../../ports/common/input_bindings.h#L80-L84) | `input_keyboard_action`, `input_pad_action` |
| `static inline uint32_t input_axis_bits(uint32_t old,int axis,int value)` | [86–94](../../../ports/common/input_bindings.h#L86-L94) | `UINT32_C` |
| `static inline const char *input_pad_name(int p)` | [95–98](../../../ports/common/input_bindings.h#L95-L98) | — |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

No conventional file-scope declaration matched.

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `input_rebind` ([31–36](../../../ports/common/input_bindings.h#L31-L36)): `int *v` ([33](../../../ports/common/input_bindings.h#L33))
- `input_format` ([37–40](../../../ports/common/input_bindings.h#L37-L40)): `int n` ([38](../../../ports/common/input_bindings.h#L38))
- `input_parse` ([43–58](../../../ports/common/input_bindings.h#L43-L58)): `InputBindings tmp` ([45](../../../ports/common/input_bindings.h#L45)); `char *end` ([48](../../../ports/common/input_bindings.h#L48)); `long v` ([48](../../../ports/common/input_bindings.h#L48))
- `input_keyboard_action` ([62–68](../../../ports/common/input_bindings.h#L62-L68)): `int alt` ([64](../../../ports/common/input_bindings.h#L64))
- `input_pad_action` ([69–79](../../../ports/common/input_bindings.h#L69-L79)): `int alt` ([74](../../../ports/common/input_bindings.h#L74))
- `input_ds_bits` ([80–84](../../../ports/common/input_bindings.h#L80-L84)): `uint16_t bits` ([81](../../../ports/common/input_bindings.h#L81))
- `input_axis_bits` ([86–94](../../../ports/common/input_bindings.h#L86-L94)): `int pos` ([87](../../../ports/common/input_bindings.h#L87)); `int neg` ([88](../../../ports/common/input_bindings.h#L88)); `uint32_t p` ([89](../../../ports/common/input_bindings.h#L89)); `uint32_t r` ([90](../../../ports/common/input_bindings.h#L90))
