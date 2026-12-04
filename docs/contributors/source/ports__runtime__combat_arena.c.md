# `ports/runtime/combat_arena.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/combat_arena.c) · 155 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static int abs_i(int v)` | [6](../../../ports/runtime/combat_arena.c#L6) | — |
| `static unsigned rng(CmArena *a)` | [7](../../../ports/runtime/combat_arena.c#L7) | — |
| `int cm_arena_rules_decode(CmArenaRules *r,const uint8_t *p,size_t n,unsigned stage)` | [8–14](../../../ports/runtime/combat_arena.c#L8-L14) | `memcmp`, `memcpy` |
| `static int powered(const CmArena *a,unsigned row,unsigned co)` | [16](../../../ports/runtime/combat_arena.c#L16) | — |
| `int cm_arena_power_ready(const CmArena *a,unsigned row)` | [17](../../../ports/runtime/combat_arena.c#L17) | — |
| `void cm_arena_add_charge(CmArena *a,unsigned row,unsigned amount)` | [18](../../../ports/runtime/combat_arena.c#L18) | — |
| `int cm_arena_activate_power(CmArena *a,unsigned row)` | [19](../../../ports/runtime/combat_arena.c#L19) | `cm_arena_power_ready` |
| `static void tick_powers(CmArena *a)` | [20](../../../ports/runtime/combat_arena.c#L20) | — |
| `static void area_damage(CmArena *a,unsigned row,int x,int y,int radius)` | [23–28](../../../ports/runtime/combat_arena.c#L23-L28) | `powered` |
| `int cm_arena_spawn_item(CmArena *a,int x,int y)` | [29–32](../../../ports/runtime/combat_arena.c#L29-L32) | `rng` |
| `static void update_pickups(CmArena *a)` | [33–44](../../../ports/runtime/combat_arena.c#L33-L44) | `abs_i`, `cm_arena_add_charge`, `area_damage` |
| `static void update_scatter(CmArena *a)` | [47–57](../../../ports/runtime/combat_arena.c#L47-L57) | `area_damage`, `rng` |
| `static int info(const CmArena *a,int x,int y)` | [58](../../../ports/runtime/combat_arena.c#L58) | — |
| `static int speed(const CmArena *a,unsigned k,int x,int y)` | [59](../../../ports/runtime/combat_arena.c#L59) | `info` |
| `static int path_tile(const CmArena *a,const CmArenaUnit *u,int x,int y)` | [62](../../../ports/runtime/combat_arena.c#L62) | `info` |
| `static int path_clear(const CmArena *a,const CmArenaUnit *u,int x,int y,int tx,int ty,int row_first)` | [63](../../../ports/runtime/combat_arena.c#L63) | `path_tile` |
| `int cm_arena_path_direction(const CmArena *a,const CmArenaUnit *u,const CmArenaUnit *v)` | [64](../../../ports/runtime/combat_arena.c#L64) | `abs_i`, `path_clear` |
| `static int open_pos(const CmArena *a,const CmArenaUnit *u,int x,int y,unsigned kind)` | [65–68](../../../ports/runtime/combat_arena.c#L65-L68) | `speed`, `abs_i` |
| `static int spawn(CmArena *a,unsigned slot,unsigned kind,unsigned team,int tx,int ty,unsigned face,unsigned awake,unsigned wake,unsigned group)` | [69–72](../../../ports/runtime/combat_arena.c#L69-L72) | `abs_i`, `open_pos` |
| `static void fill_enemies(CmArena *a)` | [75–84](../../../ports/runtime/combat_arena.c#L75-L84) | `spawn` |
| `int cm_arena_init(CmArena *a,const PortCombatMap *m,const uint8_t *terrain,const CmArenaRules *r,const PortCombatSetup *s)` | [85–94](../../../ports/runtime/combat_arena.c#L85-L94) | `port_cm_ready`, `memset`, `memcpy`, `fill_enemies` |
| `int cm_arena_select(CmArena *a,enum PortCombatDirection dir)` | [97–106](../../../ports/runtime/combat_arena.c#L97-L106) | — |
| `unsigned cm_arena_gauge_cells(unsigned limit)` | [109](../../../ports/runtime/combat_arena.c#L109) | — |
| `unsigned cm_arena_gauge_fill(unsigned limit,unsigned charge,unsigned cell)` | [110–114](../../../ports/runtime/combat_arena.c#L110-L114) | `cm_arena_gauge_cells` |
| `unsigned cm_arena_gauge_bob(unsigned frame,unsigned cell)` | [115](../../../ports/runtime/combat_arena.c#L115) | — |
| `int cm_arena_place(CmArena *a)` | [116–117](../../../ports/runtime/combat_arena.c#L116-L117) | `spawn` |
| `static void move(CmArena *a,CmArenaUnit *u,int dx,int dy)` | [118–120](../../../ports/runtime/combat_arena.c#L118-L120) | `speed`, `powered`, `open_pos` |
| `static void fire(CmArena *a,CmArenaUnit *u,int dx,int dy)` | [121–124](../../../ports/runtime/combat_arena.c#L121-L124) | `abs_i` |
| `void cm_arena_aim(CmArena *a,int x,int y)` | [125](../../../ports/runtime/combat_arena.c#L125) | `fire` |
| `static int property(unsigned t)` | [126](../../../ports/runtime/combat_arena.c#L126) | — |
| `static void claims(CmArena *a,CmArenaUnit *u)` | [127–138](../../../ports/runtime/combat_arena.c#L127-L138) | `property`, `powered` |
| `void cm_arena_step(CmArena *a,unsigned input)` | [139–155](../../../ports/runtime/combat_arena.c#L139-L155) | `tick_powers`, `cm_arena_activate_power`, `info`, `property`, `move`, `fire`, `cm_arena_path_direction`, `rng`, `abs_i`, `claims`, `powered`, `cm_arena_add_charge`, `cm_arena_spawn_item`, `update_pickups`, `update_scatter`, `fill_enemies` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

No conventional file-scope declaration matched.

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `rng` ([7](../../../ports/runtime/combat_arena.c#L7)): `unsigned x` ([7](../../../ports/runtime/combat_arena.c#L7))
- `cm_arena_rules_decode` ([8–14](../../../ports/runtime/combat_arena.c#L8-L14)): `CmArenaRules t` ([10](../../../ports/runtime/combat_arena.c#L10)); `const uint8_t *s` ([13](../../../ports/runtime/combat_arena.c#L13))
- `cm_arena_power_ready` ([17](../../../ports/runtime/combat_arena.c#L17)): `const CmArenaPower *p` ([17](../../../ports/runtime/combat_arena.c#L17))
- `cm_arena_add_charge` ([18](../../../ports/runtime/combat_arena.c#L18)): `CmArenaPower *p` ([18](../../../ports/runtime/combat_arena.c#L18)); `unsigned limit` ([18](../../../ports/runtime/combat_arena.c#L18))
- `cm_arena_activate_power` ([19](../../../ports/runtime/combat_arena.c#L19)): `CmArenaPower *p` ([19](../../../ports/runtime/combat_arena.c#L19))
- `tick_powers` ([20](../../../ports/runtime/combat_arena.c#L20)): `CmArenaPower *p` ([20](../../../ports/runtime/combat_arena.c#L20))
- `area_damage` ([23–28](../../../ports/runtime/combat_arena.c#L23-L28)): `CmArenaUnit *u` ([24](../../../ports/runtime/combat_arena.c#L24)); `int dx` ([24](../../../ports/runtime/combat_arena.c#L24))
- `cm_arena_spawn_item` ([29–32](../../../ports/runtime/combat_arena.c#L29-L32)): `unsigned i` ([30](../../../ports/runtime/combat_arena.c#L30)); `unsigned k` ([31](../../../ports/runtime/combat_arena.c#L31))
- `update_pickups` ([33–44](../../../ports/runtime/combat_arena.c#L33-L44)): `CmArenaUnit *u` ([35](../../../ports/runtime/combat_arena.c#L35)); `CmArenaItem *it` ([36](../../../ports/runtime/combat_arena.c#L36))
- `update_scatter` ([47–57](../../../ports/runtime/combat_arena.c#L47-L57)): `CmArenaStrike *s` ([48](../../../ports/runtime/combat_arena.c#L48)); `CmArenaPower *p` ([49](../../../ports/runtime/combat_arena.c#L49)); `unsigned i` ([51](../../../ports/runtime/combat_arena.c#L51)); `int x0` ([52](../../../ports/runtime/combat_arena.c#L52)); `CmArenaUnit *u` ([52](../../../ports/runtime/combat_arena.c#L52)); `int x` ([53](../../../ports/runtime/combat_arena.c#L53)); `unsigned rx` ([54](../../../ports/runtime/combat_arena.c#L54)); `int x` ([54](../../../ports/runtime/combat_arena.c#L54))
- `speed` ([59](../../../ports/runtime/combat_arena.c#L59)): `unsigned t` ([59](../../../ports/runtime/combat_arena.c#L59))
- `path_clear` ([63](../../../ports/runtime/combat_arena.c#L63)): `int sx` ([63](../../../ports/runtime/combat_arena.c#L63))
- `cm_arena_path_direction` ([64](../../../ports/runtime/combat_arena.c#L64)): `int x` ([64](../../../ports/runtime/combat_arena.c#L64)); `int dx` ([64](../../../ports/runtime/combat_arena.c#L64)); `int horizontal` ([64](../../../ports/runtime/combat_arena.c#L64))
- `open_pos` ([65–68](../../../ports/runtime/combat_arena.c#L65-L68)): `const CmArenaUnit *v` ([67](../../../ports/runtime/combat_arena.c#L67))
- `spawn` ([69–72](../../../ports/runtime/combat_arena.c#L69-L72)): `CmArenaUnit *u` ([70](../../../ports/runtime/combat_arena.c#L70)); `int x` ([70](../../../ports/runtime/combat_arena.c#L70))
- `fill_enemies` ([75–84](../../../ports/runtime/combat_arena.c#L75-L84)): `unsigned active` ([76](../../../ports/runtime/combat_arena.c#L76)); `unsigned i` ([78](../../../ports/runtime/combat_arena.c#L78)); `unsigned record` ([79](../../../ports/runtime/combat_arena.c#L79)); `CmArenaSpawn *s` ([79](../../../ports/runtime/combat_arena.c#L79))
- `cm_arena_init` ([85–94](../../../ports/runtime/combat_arena.c#L85-L94)): `unsigned hq` ([87](../../../ports/runtime/combat_arena.c#L87)); `unsigned co` ([90](../../../ports/runtime/combat_arena.c#L90))
- `cm_arena_select` ([97–106](../../../ports/runtime/combat_arena.c#L97-L106)): `int old` ([99](../../../ports/runtime/combat_arena.c#L99)); `int step` ([100](../../../ports/runtime/combat_arena.c#L100)); `int i` ([100](../../../ports/runtime/combat_arena.c#L100))
- `cm_arena_gauge_fill` ([110–114](../../../ports/runtime/combat_arena.c#L110-L114)): `unsigned cells` ([111](../../../ports/runtime/combat_arena.c#L111)); `unsigned top` ([112](../../../ports/runtime/combat_arena.c#L112))
- `cm_arena_gauge_bob` ([115](../../../ports/runtime/combat_arena.c#L115)): `static const uint8_t wave[32]` ([115](../../../ports/runtime/combat_arena.c#L115))
- `move` ([118–120](../../../ports/runtime/combat_arena.c#L118-L120)): `int s` ([118](../../../ports/runtime/combat_arena.c#L118))
- `fire` ([121–124](../../../ports/runtime/combat_arena.c#L121-L124)): `unsigned n` ([121](../../../ports/runtime/combat_arena.c#L121)); `int norm` ([122](../../../ports/runtime/combat_arena.c#L122))
- `claims` ([127–138](../../../ports/runtime/combat_arena.c#L127-L138)): `unsigned at` ([128](../../../ports/runtime/combat_arena.c#L128)); `CmArenaUnit *v` ([131](../../../ports/runtime/combat_arena.c#L131)); `unsigned needed` ([133](../../../ports/runtime/combat_arena.c#L133)); `unsigned base` ([135](../../../ports/runtime/combat_arena.c#L135)); `unsigned code` ([136](../../../ports/runtime/combat_arena.c#L136))
- `cm_arena_step` ([139–155](../../../ports/runtime/combat_arena.c#L139-L155)): `CmArenaUnit *p` ([139](../../../ports/runtime/combat_arena.c#L139)); `CmArenaUnit *u` ([140](../../../ports/runtime/combat_arena.c#L140)); `unsigned t` ([140](../../../ports/runtime/combat_arena.c#L140)); `CmArenaUnit *u` ([144](../../../ports/runtime/combat_arena.c#L144)); `int dx` ([144](../../../ports/runtime/combat_arena.c#L144)); `int dir` ([146](../../../ports/runtime/combat_arena.c#L146)); `int x` ([148](../../../ports/runtime/combat_arena.c#L148)); `unsigned reach` ([149](../../../ports/runtime/combat_arena.c#L149)); `unsigned mode` ([149](../../../ports/runtime/combat_arena.c#L149)); `int aim` ([149](../../../ports/runtime/combat_arena.c#L149)); `int spread` ([149](../../../ports/runtime/combat_arena.c#L149)); `CmArenaShot *s` ([153](../../../ports/runtime/combat_arena.c#L153)); `int steps` ([153](../../../ports/runtime/combat_arena.c#L153)); `int x` ([153](../../../ports/runtime/combat_arena.c#L153)); `int t` ([153](../../../ports/runtime/combat_arena.c#L153)); `CmArenaUnit *u` ([153](../../../ports/runtime/combat_arena.c#L153)); `int damage` ([153](../../../ports/runtime/combat_arena.c#L153)); `unsigned charge` ([153](../../../ports/runtime/combat_arena.c#L153))
