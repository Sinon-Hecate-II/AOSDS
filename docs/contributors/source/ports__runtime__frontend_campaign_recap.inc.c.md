# `ports/runtime/frontend_campaign_recap.inc.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/frontend_campaign_recap.inc.c) · 121 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static int recap_load_art(void)` | [15–29](../../../ports/runtime/frontend_campaign_recap.inc.c#L15-L29) | `ending_load_layer`, `load`, `read_file`, `port_lz77`, `memcpy`, `free` |
| `static int recap_load_map(void)` | [30–41](../../../ports/runtime/frontend_campaign_recap.inc.c#L30-L41) | `port_campaign_recap_tiles`, `load` |
| `static void ending_begin_recap(void)` | [42–54](../../../ports/runtime/frontend_campaign_recap.inc.c#L42-L54) | `port_retail_save_enabled`, `ARRAY_COUNT`, `ending_begin_credits`, `recap_load_art`, `port_diagnostic`, `port_audio_music_fade`, `recap_load_map` |
| `static unsigned recap_page_end(void)` | [55](../../../ports/runtime/frontend_campaign_recap.inc.c#L55) | — |
| `static void ending_advance_recap(void)` | [56–60](../../../ports/runtime/frontend_campaign_recap.inc.c#L56-L60) | `recap_page_end`, `recap_load_map`, `port_audio_music_fade` |
| `static void recap_digits(u32 *p,unsigned value,int x,int y,unsigned pal)` | [61–65](../../../ports/runtime/frontend_campaign_recap.inc.c#L61-L65) | `sprite` |
| `static void recap_title(u32 *p,int slide)` | [66–76](../../../ports/runtime/frontend_campaign_recap.inc.c#L66-L76) | `entry_digit_width`, `entry_cells`, `Text_Get`, `ARRAY_COUNT` |
| `static void recap_blend(u32 *p,unsigned alpha)` | [77–83](../../../ports/runtime/frontend_campaign_recap.inc.c#L77-L83) | — |
| `static int recap_draw(u32 *p,int top)` | [84–121](../../../ports/runtime/frontend_campaign_recap.inc.c#L84-L121) | `recap_page_end`, `ending_draw_layer`, `Math_Ease`, `memset`, `recap_title`, `sprite`, `recap_digits`, `recap_blend`, `port_map_recap_draw` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static MapRecord recap_records[28]` | [3](../../../ports/runtime/frontend_campaign_recap.inc.c#L3) | `static MapRecord recap_records[28];` |
| `static unsigned recap_count` | [4](../../../ports/runtime/frontend_campaign_recap.inc.c#L4) | `static unsigned recap_count,recap_index,recap_width,recap_height;` |
| `static u16 recap_codes[PORT_MAP_MAX_CELLS]` | [5](../../../ports/runtime/frontend_campaign_recap.inc.c#L5) | `static u16 recap_codes[PORT_MAP_MAX_CELLS];` |
| `static u8 recap_terrain[PORT_MAP_MAX_CELLS]` | [6](../../../ports/runtime/frontend_campaign_recap.inc.c#L6) | `static u8 recap_terrain[PORT_MAP_MAX_CELLS],recap_armies[5],recap_tile_table[1024];` |
| `static u8 recap_ranks[4][2048]` | [7](../../../ports/runtime/frontend_campaign_recap.inc.c#L7) | `static u8 recap_ranks[4][2048],recap_rank_pal[4][32],recap_time_art[512],recap_time_pal[32];` |
| `static u8 recap_points[2560]` | [8](../../../ports/runtime/frontend_campaign_recap.inc.c#L8) | `static u8 recap_points[2560],recap_points_pal[64];` |
| `static u32 recap_panel[256*192]` | [9](../../../ports/runtime/frontend_campaign_recap.inc.c#L9) | `static u32 recap_panel[256*192];` |
| `static int recap_map_ready` | [10](../../../ports/runtime/frontend_campaign_recap.inc.c#L10) | `static int recap_map_ready;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `recap_load_art` ([15–29](../../../ports/runtime/frontend_campaign_recap.inc.c#L15-L29)): `u8 *raw` ([16](../../../ports/runtime/frontend_campaign_recap.inc.c#L16)); `size_t n` ([16](../../../ports/runtime/frontend_campaign_recap.inc.c#L16)); `static const unsigned off[]` ([20](../../../ports/runtime/frontend_campaign_recap.inc.c#L20)); `int ok` ([20](../../../ports/runtime/frontend_campaign_recap.inc.c#L20))
- `recap_load_map` ([30–41](../../../ports/runtime/frontend_campaign_recap.inc.c#L30-L41)): `unsigned mission` ([31](../../../ports/runtime/frontend_campaign_recap.inc.c#L31)); `unsigned co` ([36](../../../ports/runtime/frontend_campaign_recap.inc.c#L36)); `unsigned army` ([37](../../../ports/runtime/frontend_campaign_recap.inc.c#L37))
- `ending_begin_recap` ([42–54](../../../ports/runtime/frontend_campaign_recap.inc.c#L42-L54)): `MapRecord r` ([46](../../../ports/runtime/frontend_campaign_recap.inc.c#L46))
- `recap_digits` ([61–65](../../../ports/runtime/frontend_campaign_recap.inc.c#L61-L65)): `unsigned divisor` ([62](../../../ports/runtime/frontend_campaign_recap.inc.c#L62))
- `recap_title` ([66–76](../../../ports/runtime/frontend_campaign_recap.inc.c#L66-L76)): `unsigned number` ([67](../../../ports/runtime/frontend_campaign_recap.inc.c#L67)); `int x` ([67](../../../ports/runtime/frontend_campaign_recap.inc.c#L67)); `const u8 *name` ([71](../../../ports/runtime/frontend_campaign_recap.inc.c#L71)); `unsigned indices[64]` ([72](../../../ports/runtime/frontend_campaign_recap.inc.c#L72)); `unsigned j` ([73](../../../ports/runtime/frontend_campaign_recap.inc.c#L73)); `unsigned j` ([75](../../../ports/runtime/frontend_campaign_recap.inc.c#L75))
- `recap_blend` ([77–83](../../../ports/runtime/frontend_campaign_recap.inc.c#L77-L83)): `u32 out` ([79](../../../ports/runtime/frontend_campaign_recap.inc.c#L79))
- `recap_draw` ([84–121](../../../ports/runtime/frontend_campaign_recap.inc.c#L84-L121)): `unsigned age` ([85](../../../ports/runtime/frontend_campaign_recap.inc.c#L85)); `int out` ([85](../../../ports/runtime/frontend_campaign_recap.inc.c#L85)); `int a` ([90](../../../ports/runtime/frontend_campaign_recap.inc.c#L90)); `unsigned alpha` ([92](../../../ports/runtime/frontend_campaign_recap.inc.c#L92)); `int slide` ([92](../../../ports/runtime/frontend_campaign_recap.inc.c#L92)); `unsigned score` ([97](../../../ports/runtime/frontend_campaign_recap.inc.c#L97)); `static const int dx[]` ([108](../../../ports/runtime/frontend_campaign_recap.inc.c#L108)); `unsigned t` ([109](../../../ports/runtime/frontend_campaign_recap.inc.c#L109)); `int x` ([110](../../../ports/runtime/frontend_campaign_recap.inc.c#L110)); `u32 c` ([114](../../../ports/runtime/frontend_campaign_recap.inc.c#L114)); `unsigned l` ([114](../../../ports/runtime/frontend_campaign_recap.inc.c#L114)); `unsigned q` ([114](../../../ports/runtime/frontend_campaign_recap.inc.c#L114)); `unsigned brightness` ([116](../../../ports/runtime/frontend_campaign_recap.inc.c#L116)); `u32 c` ([119](../../../ports/runtime/frontend_campaign_recap.inc.c#L119))
