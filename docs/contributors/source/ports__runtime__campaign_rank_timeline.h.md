# `ports/runtime/campaign_rank_timeline.h`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/campaign_rank_timeline.h) · 30 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static inline unsigned campaign_rank_age(unsigned frame, unsigned start, unsigned duration)` | [8–11](../../../ports/runtime/campaign_rank_timeline.h#L8-L11) | — |
| `static inline void campaign_rank_pick(uint8_t out[3], const uint8_t *order, size_t order_size, const uint8_t *scores, const uint8_t *available, size_t co_…` | [14–29](../../../ports/runtime/campaign_rank_timeline.h#L14-L29) | — |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `size_t order_size` | [15](../../../ports/runtime/campaign_rank_timeline.h#L15) | `size_t order_size, const uint8_t *scores, const uint8_t *available,` |
| `size_t co_count` | [16](../../../ports/runtime/campaign_rank_timeline.h#L16) | `size_t co_count, int suppress)` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `campaign_rank_pick` ([14–29](../../../ports/runtime/campaign_rank_timeline.h#L14-L29)): `unsigned co` ([21](../../../ports/runtime/campaign_rank_timeline.h#L21))
