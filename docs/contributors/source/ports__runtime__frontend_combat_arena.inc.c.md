# `ports/runtime/frontend_combat_arena.inc.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/frontend_combat_arena.inc.c) · 101 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static int ca_load_graphics(void)` | [9–19](../../../ports/runtime/frontend_combat_arena.inc.c#L9-L19) | `load`, `read_file`, `cm_unpack`, `memcpy`, `free` |
| `static int ca_begin(void)` | [20–25](../../../ports/runtime/frontend_combat_arena.inc.c#L20-L25) | `port_native_data_open`, `fread`, `fgetc`, `fclose`, `cm_arena_rules_decode`, `ca_load_graphics`, `cm_arena_init` |
| `static void ca_pixel(u32 *p,int x,int y,u32 c)` | [26](../../../ports/runtime/frontend_combat_arena.inc.c#L26) | — |
| `static void ca_texture(u32 *p,int x,int y,unsigned w,unsigned h,const u8 *d,size_t n,unsigned tile,const u8 *pal,int flip)` | [27–29](../../../ports/runtime/frontend_combat_arena.inc.c#L27-L29) | `ca_pixel`, `colour` |
| `static void ca_metatile(u32 *p,int x,int y,unsigned code,const u8 *map,int override,int transparent)` | [30–33](../../../ports/runtime/frontend_combat_arena.inc.c#L30-L33) | `ca_pixel`, `colour` |
| `static void ca_scroll(int *sx,int *sy)` | [34](../../../ports/runtime/frontend_combat_arena.inc.c#L34) | — |
| `static void ca_unit_draw(u32 *p,const CmArenaUnit *u,int x,int y)` | [35–40](../../../ports/runtime/frontend_combat_arena.inc.c#L35-L40) | `ca_texture`, `port_ui_text` |
| `static void ca_map_draw(u32 *p)` | [41–57](../../../ports/runtime/frontend_combat_arena.inc.c#L41-L57) | `ca_scroll`, `ca_metatile`, `ca_texture`, `ca_unit_draw`, `ca_pixel`, `cm_arena_power_ready`, `sprite`, `selector_window`, `selector_map_name` |
| `static void ca_draw_portrait(u32 *p,unsigned co,int x,int flip)` | [58](../../../ports/runtime/frontend_combat_arena.inc.c#L58) | `snprintf`, `read_file`, `port_lz77`, `campaign_cells`, `free` |
| `static void ca_draw_hud(u32 *p,const CmArena *a,unsigned tick)` | [64–75](../../../ports/runtime/frontend_combat_arena.inc.c#L64-L75) | `memcpy`, `sprite`, `cm_arena_gauge_cells`, `cm_arena_gauge_fill`, `cm_arena_gauge_bob` |
| `static int ca_draw(u32 *p,int upper)` | [76–85](../../../ports/runtime/frontend_combat_arena.inc.c#L76-L85) | `ca_map_draw`, `wallpaper`, `ca_pixel`, `colour`, `ca_draw_portrait`, `sprite`, `ca_draw_hud`, `snprintf`, `port_ui_text` |
| `static int ca_save_result(void)` | [86–92](../../../ports/runtime/frontend_combat_arena.inc.c#L86-L92) | `port_combat_checkpoint_commit`, `port_cm_checkpoint_encode` |
| `static void ca_keys(unsigned pressed,unsigned repeat,unsigned held)` | [93–100](../../../ports/runtime/frontend_combat_arena.inc.c#L93-L100) | `ca_save_result`, `port_diagnostic`, `cm_leave`, `cm_finish`, `Sound_PlaySe`, `cm_arena_select`, `cm_arena_place`, `cm_arena_step` |
| `static void ca_click(int x,int y)` | [101](../../../ports/runtime/frontend_combat_arena.inc.c#L101) | `cm_arena_place`, `cm_arena_activate_power`, `ca_scroll`, `cm_arena_aim` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static CmArena cm_arena` | [3](../../../ports/runtime/frontend_combat_arena.inc.c#L3) | `static CmArena cm_arena;` |
| `static u8 ca_bg[32768]` | [4](../../../ports/runtime/frontend_combat_arena.inc.c#L4) | `static u8 ca_bg[32768],ca_lower[4096],ca_upper[4096],ca_bgpal[512],ca_tex[3456],ca_texpal[352],ca_units[23040],ca_unitpal[160];` |
| `static u8 ca_control[3072]` | [5](../../../ports/runtime/frontend_combat_arena.inc.c#L5) | `static u8 ca_control[3072],ca_controlpal[32],ca_panel[640],ca_panelpal[32],ca_panelmap[384],ca_roster[4480],ca_rosterpal[160];` |
| `static u8 ca_items[640]` | [6](../../../ports/runtime/frontend_combat_arena.inc.c#L6) | `static u8 ca_items[640],ca_itempal[32];` |
| `static u8 ca_hud_obj[5504]` | [7](../../../ports/runtime/frontend_combat_arena.inc.c#L7) | `static u8 ca_hud_obj[5504],ca_hud_pal[32],ca_hud_cycle[32];` |
| `static int ca_loaded` | [8](../../../ports/runtime/frontend_combat_arena.inc.c#L8) | `static int ca_loaded;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `ca_load_graphics` ([9–19](../../../ports/runtime/frontend_combat_arena.inc.c#L9-L19)): `u8 *p` ([10](../../../ports/runtime/frontend_combat_arena.inc.c#L10)); `size_t n` ([10](../../../ports/runtime/frontend_combat_arena.inc.c#L10)); `int bad` ([12](../../../ports/runtime/frontend_combat_arena.inc.c#L12))
- `ca_begin` ([20–25](../../../ports/runtime/frontend_combat_arena.inc.c#L20-L25)): `u8 data[CM_ARENA_PACK_SIZE]` ([21](../../../ports/runtime/frontend_combat_arena.inc.c#L21)); `CmArenaRules rules` ([21](../../../ports/runtime/frontend_combat_arena.inc.c#L21)); `FILE *f` ([21](../../../ports/runtime/frontend_combat_arena.inc.c#L21)); `size_t n` ([21](../../../ports/runtime/frontend_combat_arena.inc.c#L21)); `int end` ([21](../../../ports/runtime/frontend_combat_arena.inc.c#L21))
- `ca_texture` ([27–29](../../../ports/runtime/frontend_combat_arena.inc.c#L27-L29)): `size_t off` ([28](../../../ports/runtime/frontend_combat_arena.inc.c#L28)); `unsigned px` ([28](../../../ports/runtime/frontend_combat_arena.inc.c#L28))
- `ca_metatile` ([30–33](../../../ports/runtime/frontend_combat_arena.inc.c#L30-L33)): `unsigned at` ([31](../../../ports/runtime/frontend_combat_arena.inc.c#L31)); `unsigned o` ([31](../../../ports/runtime/frontend_combat_arena.inc.c#L31)); `unsigned xx` ([32](../../../ports/runtime/frontend_combat_arena.inc.c#L32))
- `ca_scroll` ([34](../../../ports/runtime/frontend_combat_arena.inc.c#L34)): `CmArena *a` ([34](../../../ports/runtime/frontend_combat_arena.inc.c#L34)); `CmArenaUnit *u` ([34](../../../ports/runtime/frontend_combat_arena.inc.c#L34)); `int x` ([34](../../../ports/runtime/frontend_combat_arena.inc.c#L34)); `int maxx` ([34](../../../ports/runtime/frontend_combat_arena.inc.c#L34))
- `ca_unit_draw` ([35–40](../../../ports/runtime/frontend_combat_arena.inc.c#L35-L40)): `unsigned base` ([36](../../../ports/runtime/frontend_combat_arena.inc.c#L36))
- `ca_map_draw` ([41–57](../../../ports/runtime/frontend_combat_arena.inc.c#L41-L57)): `CmArena *a` ([42](../../../ports/runtime/frontend_combat_arena.inc.c#L42)); `int sx` ([42](../../../ports/runtime/frontend_combat_arena.inc.c#L42)); `unsigned c` ([43](../../../ports/runtime/frontend_combat_arena.inc.c#L43)); `int dx` ([43](../../../ports/runtime/frontend_combat_arena.inc.c#L43)); `unsigned c` ([45](../../../ports/runtime/frontend_combat_arena.inc.c#L45)); `int dx` ([45](../../../ports/runtime/frontend_combat_arena.inc.c#L45)); `unsigned tile` ([45](../../../ports/runtime/frontend_combat_arena.inc.c#L45)); `int show` ([45](../../../ports/runtime/frontend_combat_arena.inc.c#L45)); `int x` ([50](../../../ports/runtime/frontend_combat_arena.inc.c#L50)); `CmArenaItem *it` ([51](../../../ports/runtime/frontend_combat_arena.inc.c#L51)); `CmArenaStrike *st` ([53](../../../ports/runtime/frontend_combat_arena.inc.c#L53)); `int x` ([53](../../../ports/runtime/frontend_combat_arena.inc.c#L53))
- `ca_draw_portrait` ([58](../../../ports/runtime/frontend_combat_arena.inc.c#L58)): `char path[64]` ([58](../../../ports/runtime/frontend_combat_arena.inc.c#L58)); `u8 *raw` ([58](../../../ports/runtime/frontend_combat_arena.inc.c#L58)); `size_t len` ([58](../../../ports/runtime/frontend_combat_arena.inc.c#L58))
- `ca_draw_hud` ([64–75](../../../ports/runtime/frontend_combat_arena.inc.c#L64-L75)): `u8 pal[32]` ([65](../../../ports/runtime/frontend_combat_arena.inc.c#L65)); `const CmArenaPower *pw` ([66](../../../ports/runtime/frontend_combat_arena.inc.c#L66)); `unsigned limit` ([66](../../../ports/runtime/frontend_combat_arena.inc.c#L66)); `int x` ([66](../../../ports/runtime/frontend_combat_arena.inc.c#L66)); `unsigned cells` ([68](../../../ports/runtime/frontend_combat_arena.inc.c#L68)); `unsigned fill` ([70](../../../ports/runtime/frontend_combat_arena.inc.c#L70)); `unsigned i` ([73](../../../ports/runtime/frontend_combat_arena.inc.c#L73))
- `ca_draw` ([76–85](../../../ports/runtime/frontend_combat_arena.inc.c#L76-L85)): `CmArena *a` ([77](../../../ports/runtime/frontend_combat_arena.inc.c#L77)); `unsigned co` ([77](../../../ports/runtime/frontend_combat_arena.inc.c#L77)); `unsigned off` ([80](../../../ports/runtime/frontend_combat_arena.inc.c#L80)); `unsigned sx` ([80](../../../ports/runtime/frontend_combat_arena.inc.c#L80)); `unsigned count` ([82](../../../ports/runtime/frontend_combat_arena.inc.c#L82)); `unsigned k` ([82](../../../ports/runtime/frontend_combat_arena.inc.c#L82)); `unsigned base` ([82](../../../ports/runtime/frontend_combat_arena.inc.c#L82)); `int x` ([82](../../../ports/runtime/frontend_combat_arena.inc.c#L82)); `int dead` ([82](../../../ports/runtime/frontend_combat_arena.inc.c#L82)); `unsigned frame` ([82](../../../ports/runtime/frontend_combat_arena.inc.c#L82)); `unsigned at` ([82](../../../ports/runtime/frontend_combat_arena.inc.c#L82)); `char time[16]` ([84](../../../ports/runtime/frontend_combat_arena.inc.c#L84)); `unsigned seconds` ([84](../../../ports/runtime/frontend_combat_arena.inc.c#L84))
- `ca_save_result` ([86–92](../../../ports/runtime/frontend_combat_arena.inc.c#L86-L92)): `CmArena *a` ([87](../../../ports/runtime/frontend_combat_arena.inc.c#L87)); `uint32_t lost` ([88](../../../ports/runtime/frontend_combat_arena.inc.c#L88)); `u8 raw[24]` ([90](../../../ports/runtime/frontend_combat_arena.inc.c#L90))
- `ca_keys` ([93–100](../../../ports/runtime/frontend_combat_arena.inc.c#L93-L100)): `CmArena *a` ([93](../../../ports/runtime/frontend_combat_arena.inc.c#L93)); `unsigned in` ([99](../../../ports/runtime/frontend_combat_arena.inc.c#L99)); `unsigned pickups` ([99](../../../ports/runtime/frontend_combat_arena.inc.c#L99))
- `ca_click` ([101](../../../ports/runtime/frontend_combat_arena.inc.c#L101)): `int sx` ([101](../../../ports/runtime/frontend_combat_arena.inc.c#L101))
