# `ports/runtime/design_connected.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/design_connected.c) · 337 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static int pipe_inside(const PipeDraft *d,int x,int y)` | [12–13](../../../ports/runtime/design_connected.c#L12-L13) | — |
| `static unsigned pipe_cell(const PipeDraft *d,int x,int y)` | [14–15](../../../ports/runtime/design_connected.c#L14-L15) | `pipe_inside` |
| `static unsigned pipe_sides(unsigned c)` | [17–25](../../../ports/runtime/design_connected.c#L17-L25) | — |
| `static int pipe_link(const PipeDraft *d,int x,int y,int dir)` | [26–32](../../../ports/runtime/design_connected.c#L26-L32) | `pipe_cell`, `MAP_CELL_IS_PIPE`, `pipe_sides` |
| `static int pipe_connected(const PipeDraft *d,int x,int y)` | [33–40](../../../ports/runtime/design_connected.c#L33-L40) | `pipe_cell`, `pipe_sides`, `pipe_link` |
| `static int pipe_seam(const PipeDraft *d,int x,int y)` | [41–45](../../../ports/runtime/design_connected.c#L41-L45) | `pipe_cell` |
| `static int pipe_hold(const PipeDraft *d,int x,int y,int dir)` | [46–61](../../../ports/runtime/design_connected.c#L46-L61) | `pipe_link`, `pipe_inside`, `pipe_cell` |
| `static void pipe_store(u16 *cells,const PipeDraft *d,int x,int y,int c)` | [63–64](../../../ports/runtime/design_connected.c#L63-L64) | `pipe_inside` |
| `static int pipe_end(u16 *cells,const PipeDraft *d,int x,int y)` | [67–79](../../../ports/runtime/design_connected.c#L67-L79) | `pipe_cell`, `MAP_CELL_IS_PIPE`, `pipe_connected`, `pipe_store`, `pipe_fit`, `pipe_link` |
| `static void pipe_refit_around(u16 *cells,const PipeDraft *d,int x,int y)` | [82–95](../../../ports/runtime/design_connected.c#L82-L95) | `pipe_inside`, `pipe_link`, `pipe_cell`, `pipe_store`, `pipe_end`, `pipe_fit`, `MAP_CELL_IS_PIPE` |
| `static void pipe_refit_cross(u16 *cells,const PipeDraft *d,int x,int y)` | [96–100](../../../ports/runtime/design_connected.c#L96-L100) | `pipe_refit_around`, `pipe_inside` |
| `static unsigned draft_type(const u16 *cells,const u8 *types,unsigned w,unsigned h,int x,int y)` | [106–111](../../../ports/runtime/design_connected.c#L106-L111) | `MAP_TILE_TERRAIN` |
| `int port_design_is_river_mouth(unsigned c)` | [112–113](../../../ports/runtime/design_connected.c#L112-L113) | — |
| `static unsigned draft_code(const u16 *cells,unsigned w,unsigned h,int x,int y)` | [114–115](../../../ports/runtime/design_connected.c#L114-L115) | — |
| `static int land_at(const u16 *cells,const u8 *types,unsigned w,unsigned h,int x,int y)` | [116–121](../../../ports/runtime/design_connected.c#L116-L121) | `draft_type`, `draft_code`, `port_design_is_river_mouth` |
| `static int water_at(const u16 *cells,const u8 *types,unsigned w,unsigned h,int x,int y)` | [122–127](../../../ports/runtime/design_connected.c#L122-L127) | `draft_type`, `port_design_is_river_mouth`, `draft_code` |
| `static int river_at(const u16 *cells,const u8 *types,unsigned w,unsigned h,int x,int y,int include_bridge)` | [130–151](../../../ports/runtime/design_connected.c#L130-L151) | `draft_type`, `port_design_is_river_mouth`, `draft_code`, `water_at` |
| `static int adjacent_bridge(const u16 *cells,unsigned w,unsigned h,int x,int y)` | [152–159](../../../ports/runtime/design_connected.c#L152-L159) | `draft_code` |
| `static int river_piece(const u16 *cells,const u8 *types,unsigned w,unsigned h,int x,int y)` | [163–170](../../../ports/runtime/design_connected.c#L163-L170) | `river_at` |
| `static int river_shape(const u16 *cells,const u8 *types,unsigned w,unsigned h,int x,int y)` | [173–189](../../../ports/runtime/design_connected.c#L173-L189) | `land_at`, `river_piece`, `MAP_TILE_TERRAIN` |
| `int port_design_connected_cell(const u16 *cells,const u8 *types,unsigned w,unsigned h, unsigned x,unsigned y,unsigned terrain)` | [190–236](../../../ports/runtime/design_connected.c#L190-L236) | `MAP_TILE_TERRAIN`, `land_at`, `river_at`, `draft_type`, `pipe_fit`, `port_design_is_river_mouth`, `adjacent_bridge`, `river_shape` |
| `static int mouth_outlet_clear(const u16 *cells,const u8 *types,unsigned w,unsigned h,int x,int y,int dir)` | [239–247](../../../ports/runtime/design_connected.c#L239-L247) | `land_at` |
| `static int river_neighbor_count(const u16 *cells,const u8 *types,unsigned w,unsigned h,int x,int y)` | [248–255](../../../ports/runtime/design_connected.c#L248-L255) | `draft_type`, `port_design_is_river_mouth`, `draft_code` |
| `static void add_mouths(u16 *cells,const u8 *types,unsigned w,unsigned h,int x,int y)` | [259–271](../../../ports/runtime/design_connected.c#L259-L271) | `draft_code`, `draft_type`, `port_design_is_river_mouth`, `mouth_outlet_clear`, `MAP_TILE_TERRAIN` |
| `static int refresh_river_neighbor(u16 *cells,const u8 *types,unsigned w,unsigned h,int x,int y)` | [276–292](../../../ports/runtime/design_connected.c#L276-L292) | `draft_type`, `port_design_is_river_mouth`, `draft_code`, `river_piece`, `MAP_TILE_TERRAIN`, `add_mouths` |
| `static void reset_mouths(u16 *cells,const u8 *types,unsigned w,unsigned h,int x,int y)` | [293–310](../../../ports/runtime/design_connected.c#L293-L310) | `draft_code`, `port_design_is_river_mouth`, `land_at`, `river_neighbor_count`, `mouth_outlet_clear`, `draft_type`, `river_shape` |
| `void port_design_refit_connections(u16 *cells,const u8 *types,unsigned w,unsigned h,unsigned x,unsigned y)` | [311–337](../../../ports/runtime/design_connected.c#L311-L337) | `pipe_cell`, `pipe_refit_cross`, `pipe_inside`, `refresh_river_neighbor`, `draft_type`, `river_neighbor_count`, `add_mouths`, `reset_mouths` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `extern s16 data_ov006_0236cadc[512]` | [6](../../../ports/runtime/design_connected.c#L6) | `extern s16 data_ov006_0236cadc[512],data_ov006_0236cedc[512];` |
| `static const int pipe_dx[]` | [11](../../../ports/runtime/design_connected.c#L11) | `static const int pipe_dx[]={-1,1,0,0},pipe_dy[]={0,0,-1,1};` |
| `unsigned x` | [191](../../../ports/runtime/design_connected.c#L191) | `unsigned x,unsigned y,unsigned terrain)` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `pipe_link` ([26–32](../../../ports/runtime/design_connected.c#L26-L32)): `unsigned c` ([28](../../../ports/runtime/design_connected.c#L28))
- `pipe_connected` ([33–40](../../../ports/runtime/design_connected.c#L33-L40)): `unsigned c` ([35](../../../ports/runtime/design_connected.c#L35)); `unsigned mask` ([37](../../../ports/runtime/design_connected.c#L37))
- `pipe_seam` ([41–45](../../../ports/runtime/design_connected.c#L41-L45)): `unsigned c` ([43](../../../ports/runtime/design_connected.c#L43))
- `pipe_hold` ([46–61](../../../ports/runtime/design_connected.c#L46-L61)): `int link` ([48](../../../ports/runtime/design_connected.c#L48)); `unsigned c` ([50](../../../ports/runtime/design_connected.c#L50)); `int count` ([57](../../../ports/runtime/design_connected.c#L57))
- `pipe_end` ([67–79](../../../ports/runtime/design_connected.c#L67-L79)): `unsigned c` ([69](../../../ports/runtime/design_connected.c#L69)); `static const int ends[]` ([75](../../../ports/runtime/design_connected.c#L75)); `int n` ([76](../../../ports/runtime/design_connected.c#L76))
- `pipe_refit_around` ([82–95](../../../ports/runtime/design_connected.c#L82-L95)): `int nx` ([86](../../../ports/runtime/design_connected.c#L86)); `int link` ([88](../../../ports/runtime/design_connected.c#L88)); `unsigned c` ([88](../../../ports/runtime/design_connected.c#L88))
- `pipe_refit_cross` ([96–100](../../../ports/runtime/design_connected.c#L96-L100)): `int nx` ([99](../../../ports/runtime/design_connected.c#L99))
- `draft_type` ([106–111](../../../ports/runtime/design_connected.c#L106-L111)): `unsigned code` ([109](../../../ports/runtime/design_connected.c#L109))
- `land_at` ([116–121](../../../ports/runtime/design_connected.c#L116-L121)): `unsigned t` ([118](../../../ports/runtime/design_connected.c#L118))
- `water_at` ([122–127](../../../ports/runtime/design_connected.c#L122-L127)): `unsigned t` ([124](../../../ports/runtime/design_connected.c#L124))
- `river_at` ([130–151](../../../ports/runtime/design_connected.c#L130-L151)): `unsigned t` ([132](../../../ports/runtime/design_connected.c#L132)); `unsigned code` ([135](../../../ports/runtime/design_connected.c#L135)); `int count` ([135](../../../ports/runtime/design_connected.c#L135)); `int nx` ([137](../../../ports/runtime/design_connected.c#L137)); `unsigned nt` ([137](../../../ports/runtime/design_connected.c#L137)); `int start` ([141](../../../ports/runtime/design_connected.c#L141)); `int nx` ([143](../../../ports/runtime/design_connected.c#L143))
- `adjacent_bridge` ([152–159](../../../ports/runtime/design_connected.c#L152-L159)): `static const int order[]` ([154](../../../ports/runtime/design_connected.c#L154)); `int d` ([155](../../../ports/runtime/design_connected.c#L155)); `unsigned c` ([155](../../../ports/runtime/design_connected.c#L155))
- `river_piece` ([163–170](../../../ports/runtime/design_connected.c#L163-L170)): `unsigned mask` ([165](../../../ports/runtime/design_connected.c#L165))
- `river_shape` ([173–189](../../../ports/runtime/design_connected.c#L173-L189)): `unsigned lm` ([176](../../../ports/runtime/design_connected.c#L176)); `unsigned bit` ([179](../../../ports/runtime/design_connected.c#L179)); `int block` ([182](../../../ports/runtime/design_connected.c#L182)); `unsigned group` ([186](../../../ports/runtime/design_connected.c#L186))
- `port_design_connected_cell` ([190–236](../../../ports/runtime/design_connected.c#L190-L236)): `unsigned old` ([194](../../../ports/runtime/design_connected.c#L194)); `unsigned prev` ([196](../../../ports/runtime/design_connected.c#L196)); `const int dx[]` ([197](../../../ports/runtime/design_connected.c#L197)); `const unsigned bits[]` ([198](../../../ports/runtime/design_connected.c#L198)); `unsigned land` ([199](../../../ports/runtime/design_connected.c#L199)); `PipeDraft d` ([213](../../../ports/runtime/design_connected.c#L213)); `const unsigned lr` ([216](../../../ports/runtime/design_connected.c#L216))
- `mouth_outlet_clear` ([239–247](../../../ports/runtime/design_connected.c#L239-L247)): `int dx` ([241](../../../ports/runtime/design_connected.c#L241))
- `river_neighbor_count` ([248–255](../../../ports/runtime/design_connected.c#L248-L255)): `int count` ([250](../../../ports/runtime/design_connected.c#L250)); `int nx` ([251](../../../ports/runtime/design_connected.c#L251))
- `add_mouths` ([259–271](../../../ports/runtime/design_connected.c#L259-L271)): `unsigned c` ([261](../../../ports/runtime/design_connected.c#L261)); `static const unsigned codes[]` ([262](../../../ports/runtime/design_connected.c#L262)); `int start` ([263](../../../ports/runtime/design_connected.c#L263)); `int nx` ([264](../../../ports/runtime/design_connected.c#L264)); `unsigned t` ([265](../../../ports/runtime/design_connected.c#L265))
- `refresh_river_neighbor` ([276–292](../../../ports/runtime/design_connected.c#L276-L292)): `int piece` ([279](../../../ports/runtime/design_connected.c#L279)); `unsigned at` ([280](../../../ports/runtime/design_connected.c#L280))
- `reset_mouths` ([293–310](../../../ports/runtime/design_connected.c#L293-L310)): `static const int dx[]` ([295](../../../ports/runtime/design_connected.c#L295)); `int nx` ([296](../../../ports/runtime/design_connected.c#L296)); `unsigned c` ([296](../../../ports/runtime/design_connected.c#L296)); `int dir` ([298](../../../ports/runtime/design_connected.c#L298)); `unsigned mask` ([299](../../../ports/runtime/design_connected.c#L299)); `int score` ([302](../../../ports/runtime/design_connected.c#L302)); `int rx` ([305](../../../ports/runtime/design_connected.c#L305)); `int shape` ([306](../../../ports/runtime/design_connected.c#L306))
- `port_design_refit_connections` ([311–337](../../../ports/runtime/design_connected.c#L311-L337)): `PipeDraft d` ([314](../../../ports/runtime/design_connected.c#L314)); `unsigned centre` ([315](../../../ports/runtime/design_connected.c#L315)); `static const int order[]` ([320](../../../ports/runtime/design_connected.c#L320)); `unsigned queue[30*20]` ([321](../../../ports/runtime/design_connected.c#L321)); `u8 queued[30*20]` ([322](../../../ports/runtime/design_connected.c#L322)); `unsigned at` ([325](../../../ports/runtime/design_connected.c#L325)); `int cx` ([325](../../../ports/runtime/design_connected.c#L325)); `int dir` ([326](../../../ports/runtime/design_connected.c#L326)); `unsigned next` ([329](../../../ports/runtime/design_connected.c#L329))
