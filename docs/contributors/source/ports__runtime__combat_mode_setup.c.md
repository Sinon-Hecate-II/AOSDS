# `ports/runtime/combat_mode_setup.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/combat_mode_setup.c) · 94 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `void port_cm_reset(PortCombatSetup *s)` | [6–9](../../../ports/runtime/combat_mode_setup.c#L6-L9) | `memset` |
| `int port_cm_co_available(unsigned mask, unsigned slot)` | [10–12](../../../ports/runtime/combat_mode_setup.c#L10-L12) | — |
| `int port_cm_select(PortCombatSetup *s, unsigned mask, unsigned slot)` | [13–17](../../../ports/runtime/combat_mode_setup.c#L13-L17) | `port_cm_co_available` |
| `void port_cm_move(PortCombatSetup *s, unsigned mask, enum PortCombatDirection dir)` | [20–39](../../../ports/runtime/combat_mode_setup.c#L20-L39) | `port_cm_co_available`, `port_cm_select` |
| `int port_cm_can_buy(const PortCombatSetup *s, unsigned kind)` | [40–42](../../../ports/runtime/combat_mode_setup.c#L40-L42) | — |
| `int port_cm_buy(PortCombatSetup *s, unsigned kind)` | [43–48](../../../ports/runtime/combat_mode_setup.c#L43-L48) | `port_cm_can_buy` |
| `int port_cm_refund(PortCombatSetup *s)` | [49–58](../../../ports/runtime/combat_mode_setup.c#L49-L58) | — |
| `int port_cm_ready(const PortCombatSetup *s)` | [59–69](../../../ports/runtime/combat_mode_setup.c#L59-L69) | — |
| `int port_cm_map_decode(PortCombatMap *out,const uint8_t *data,size_t size)` | [70–79](../../../ports/runtime/combat_mode_setup.c#L70-L79) | — |
| `int port_cm_checkpoint_encode(uint8_t raw[24],const PortCombatSetup *s,unsigned stage,unsigned difficulty,uint32_t dead)` | [81–86](../../../ports/runtime/combat_mode_setup.c#L81-L86) | `port_cm_ready`, `memset` |
| `int port_cm_checkpoint_decode(PortCombatSetup *s,unsigned *stage,unsigned *difficulty,uint32_t *dead,const uint8_t raw[24])` | [87–94](../../../ports/runtime/combat_mode_setup.c#L87-L94) | `port_cm_reset`, `port_cm_ready` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `const unsigned port_cm_prices[4]` | [4](../../../ports/runtime/combat_mode_setup.c#L4) | `const unsigned port_cm_prices[4] = {1000, 3000, 5000, 6000};` |
| `const uint8_t port_cm_unit_tiles[4]` | [5](../../../ports/runtime/combat_mode_setup.c#L5) | `const uint8_t port_cm_unit_tiles[4] = {1, 3, 4, 5};` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `port_cm_move` ([20–39](../../../ports/runtime/combat_mode_setup.c#L20-L39)): `int col` ([22](../../../ports/runtime/combat_mode_setup.c#L22)); `int step` ([31](../../../ports/runtime/combat_mode_setup.c#L31)); `unsigned slot` ([34](../../../ports/runtime/combat_mode_setup.c#L34))
- `port_cm_refund` ([49–58](../../../ports/runtime/combat_mode_setup.c#L49-L58)): `unsigned tile` ([51](../../../ports/runtime/combat_mode_setup.c#L51))
- `port_cm_ready` ([59–69](../../../ports/runtime/combat_mode_setup.c#L59-L69)): `unsigned spent` ([61](../../../ports/runtime/combat_mode_setup.c#L61)); `unsigned kind` ([63](../../../ports/runtime/combat_mode_setup.c#L63))
- `port_cm_map_decode` ([70–79](../../../ports/runtime/combat_mode_setup.c#L70-L79)): `unsigned w` ([72](../../../ports/runtime/combat_mode_setup.c#L72)); `PortCombatMap tmp` ([74](../../../ports/runtime/combat_mode_setup.c#L74))
- `port_cm_checkpoint_encode` ([81–86](../../../ports/runtime/combat_mode_setup.c#L81-L86)): `uint32_t mask` ([83](../../../ports/runtime/combat_mode_setup.c#L83))
- `port_cm_checkpoint_decode` ([87–94](../../../ports/runtime/combat_mode_setup.c#L87-L94)): `PortCombatSetup t` ([89](../../../ports/runtime/combat_mode_setup.c#L89)); `uint32_t lost` ([89](../../../ports/runtime/combat_mode_setup.c#L89)); `unsigned tile` ([90](../../../ports/runtime/combat_mode_setup.c#L90))
