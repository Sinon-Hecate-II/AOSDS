# `ports/windows/frame_pacing.h`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/windows/frame_pacing.h) · 28 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static inline void port_frame_pacer_start(PortFramePacer *p,uint64_t now,uint64_t frequency)` | [5](../../../ports/windows/frame_pacing.h#L5) | — |
| `static inline uint32_t port_frame_pacer_wait(PortFramePacer *p,uint64_t now)` | [8–14](../../../ports/windows/frame_pacing.h#L8-L14) | — |
| `static inline unsigned port_intro_clock_steps(PortIntroClock *c,uint64_t now,uint64_t frequency,int active)` | [19–27](../../../ports/windows/frame_pacing.h#L19-L27) | — |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

No conventional file-scope declaration matched.

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `port_frame_pacer_wait` ([8–14](../../../ports/windows/frame_pacing.h#L8-L14)): `uint64_t left` ([9](../../../ports/windows/frame_pacing.h#L9))
- `port_intro_clock_steps` ([19–27](../../../ports/windows/frame_pacing.h#L19-L27)): `uint64_t elapsed` ([22](../../../ports/windows/frame_pacing.h#L22)); `uint64_t target` ([23](../../../ports/windows/frame_pacing.h#L23)); `uint64_t debt` ([24](../../../ports/windows/frame_pacing.h#L24)); `unsigned steps` ([25](../../../ports/windows/frame_pacing.h#L25))
