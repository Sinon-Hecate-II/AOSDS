# `ports/runtime/unit_audio.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/unit_audio.c) · 53 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `unsigned port_unit_show_step(unsigned type,unsigned visual)` | [11–14](../../../ports/runtime/unit_audio.c#L11-L14) | — |
| `void port_unit_audio_effect(u32 id)` | [15](../../../ports/runtime/unit_audio.c#L15) | `Sound_PlaySe` |
| `u32 port_unit_audio_sound(unsigned type,unsigned event)` | [16](../../../ports/runtime/unit_audio.c#L16) | — |
| `void port_unit_audio_tick(void)` | [18](../../../ports/runtime/unit_audio.c#L18) | `port_unit_audio_effect` |
| `void port_unit_audio_stop(void)` | [19](../../../ports/runtime/unit_audio.c#L19) | `port_audio_loop` |
| `void port_unit_audio_battle_move(MapUnit *unit)` | [20–31](../../../ports/runtime/unit_audio.c#L20-L31) | `port_unit_audio_stop`, `port_unit_audio_sound`, `MAP_TILE_TERRAIN`, `port_audio_loop` |
| `u32 port_unit_audio_map_sound(unsigned type,unsigned flags,unsigned terrain,unsigned tileset)` | [33–44](../../../ports/runtime/unit_audio.c#L33-L44) | — |
| `void port_unit_audio_map_step(MapUnit *unit,unsigned x,unsigned y)` | [45–48](../../../ports/runtime/unit_audio.c#L45-L48) | `port_unit_audio_map_sound`, `MAP_TILE_TERRAIN`, `port_unit_audio_effect` |
| `void port_unit_audio_move(MapUnit *unit)` | [49–53](../../../ports/runtime/unit_audio.c#L49-L53) | `port_unit_audio_stop`, `port_unit_audio_map_step`, `port_unit_audio_map_sound`, `port_audio_loop` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static u32 step_sound` | [17](../../../ports/runtime/unit_audio.c#L17) | `static u32 step_sound=0xffff;static unsigned cue_frame,cue_index;` |
| `static unsigned cue_frame` | [17](../../../ports/runtime/unit_audio.c#L17) | `static unsigned cue_frame,cue_index;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `port_unit_audio_battle_move` ([20–31](../../../ports/runtime/unit_audio.c#L20-L31)): `unsigned id` ([21](../../../ports/runtime/unit_audio.c#L21)); `unsigned t` ([26](../../../ports/runtime/unit_audio.c#L26))
- `port_unit_audio_map_step` ([45–48](../../../ports/runtime/unit_audio.c#L45-L48)): `unsigned id` ([46](../../../ports/runtime/unit_audio.c#L46))
- `port_unit_audio_move` ([49–53](../../../ports/runtime/unit_audio.c#L49-L53)): `unsigned id` ([50](../../../ports/runtime/unit_audio.c#L50))
