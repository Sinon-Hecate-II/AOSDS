# `ports/runtime/frontend_campaign_rank.inc.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/frontend_campaign_rank.inc.c) · 136 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static int ending_rank_layer(unsigned layer,const char *path,unsigned tiles,unsigned map,unsigned pal,unsigned pal_size)` | [10–19](../../../ports/runtime/frontend_campaign_rank.inc.c#L10-L19) | `memset`, `read_file`, `port_lz77`, `memcpy`, `free` |
| `static int ending_rank_objects(void)` | [20–31](../../../ports/runtime/frontend_campaign_rank.inc.c#L20-L31) | `read_file`, `port_lz77`, `memcpy`, `free` |
| `static int ending_begin_rank(void)` | [32–54](../../../ports/runtime/frontend_campaign_rank.inc.c#L32-L54) | `GameFlag_IsSet`, `snprintf`, `recap_load_art`, `ending_rank_objects`, `ending_rank_layer`, `port_diagnostic`, `campaign_rank_pick`, `ARRAY_COUNT` |
| `static int ending_rank_shift(u32 *p,unsigned layer,int dx,int dy,unsigned alpha)` | [57–68](../../../ports/runtime/frontend_campaign_rank.inc.c#L57-L68) | `port_text_bg` |
| `static void ending_rank_stamp_draw(u32 *p,int x,int y,unsigned scale)` | [69–79](../../../ports/runtime/frontend_campaign_rank.inc.c#L69-L79) | `colour` |
| `static int ending_rank_draw(u32 *p,int top)` | [80–136](../../../ports/runtime/frontend_campaign_rank.inc.c#L80-L136) | `campaign_fill`, `ending_draw_layer`, `campaign_rank_age`, `Math_Ease`, `ending_rank_shift`, `sprite`, `port_ui_text`, `Text_Get`, `memcpy`, `snprintf`, `campaign_cells`, `clipped_name`, `ending_rank_stamp_draw`, `Sound_PlaySe` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static u8 ending_rank_stamp[256]` | [3](../../../ports/runtime/frontend_campaign_rank.inc.c#L3) | `static u8 ending_rank_stamp[256],ending_rank_stamp_pal[32];` |
| `static u8 ending_rank_tp[768]` | [4](../../../ports/runtime/frontend_campaign_rank.inc.c#L4) | `static u8 ending_rank_tp[768],ending_rank_tp_pal[32];` |
| `static u8 ending_rank_blink[32]` | [5](../../../ports/runtime/frontend_campaign_rank.inc.c#L5) | `static u8 ending_rank_blink[32];` |
| `static u8 ending_rank_cos[3]` | [6](../../../ports/runtime/frontend_campaign_rank.inc.c#L6) | `static u8 ending_rank_cos[3];` |
| `static unsigned ending_rank_average` | [7](../../../ports/runtime/frontend_campaign_rank.inc.c#L7) | `static unsigned ending_rank_average,ending_rank_wall_flag;` |
| `static int ending_rank_save_failed` | [8](../../../ports/runtime/frontend_campaign_rank.inc.c#L8) | `static int ending_rank_save_failed;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `ending_rank_layer` ([10–19](../../../ports/runtime/frontend_campaign_rank.inc.c#L10-L19)): `u8 *raw` ([11](../../../ports/runtime/frontend_campaign_rank.inc.c#L11)); `size_t len` ([11](../../../ports/runtime/frontend_campaign_rank.inc.c#L11)); `CampaignPictureLayer *bg` ([12](../../../ports/runtime/frontend_campaign_rank.inc.c#L12)); `int ok` ([14](../../../ports/runtime/frontend_campaign_rank.inc.c#L14))
- `ending_rank_objects` ([20–31](../../../ports/runtime/frontend_campaign_rank.inc.c#L20-L31)): `u8 *raw` ([21](../../../ports/runtime/frontend_campaign_rank.inc.c#L21)); `size_t len` ([21](../../../ports/runtime/frontend_campaign_rank.inc.c#L21)); `int ok` ([23](../../../ports/runtime/frontend_campaign_rank.inc.c#L23))
- `ending_begin_rank` ([32–54](../../../ports/runtime/frontend_campaign_rank.inc.c#L32-L54)): `static const unsigned offsets[3][3]` ([33](../../../ports/runtime/frontend_campaign_rank.inc.c#L33)); `static const unsigned palettes_at[3]` ([34](../../../ports/runtime/frontend_campaign_rank.inc.c#L34)); `unsigned wall` ([35](../../../ports/runtime/frontend_campaign_rank.inc.c#L35)); `char path[64]` ([36](../../../ports/runtime/frontend_campaign_rank.inc.c#L36)); `unsigned total` ([44](../../../ports/runtime/frontend_campaign_rank.inc.c#L44)); `u8 available[CO_COUNT]` ([47](../../../ports/runtime/frontend_campaign_rank.inc.c#L47))
- `ending_rank_shift` ([57–68](../../../ports/runtime/frontend_campaign_rank.inc.c#L57-L68)): `const CampaignPictureLayer *art` ([58](../../../ports/runtime/frontend_campaign_rank.inc.c#L58)); `int sx` ([61](../../../ports/runtime/frontend_campaign_rank.inc.c#L61)); `u32 src` ([62](../../../ports/runtime/frontend_campaign_rank.inc.c#L62)); `unsigned i` ([63](../../../ports/runtime/frontend_campaign_rank.inc.c#L63)); `u32 dst` ([65](../../../ports/runtime/frontend_campaign_rank.inc.c#L65))
- `ending_rank_stamp_draw` ([69–79](../../../ports/runtime/frontend_campaign_rank.inc.c#L69-L79)): `unsigned w` ([70](../../../ports/runtime/frontend_campaign_rank.inc.c#L70)); `unsigned sx` ([73](../../../ports/runtime/frontend_campaign_rank.inc.c#L73)); `unsigned at` ([74](../../../ports/runtime/frontend_campaign_rank.inc.c#L74)); `unsigned ink` ([75](../../../ports/runtime/frontend_campaign_rank.inc.c#L75)); `int px` ([76](../../../ports/runtime/frontend_campaign_rank.inc.c#L76))
- `ending_rank_draw` ([80–136](../../../ports/runtime/frontend_campaign_rank.inc.c#L80-L136)): `unsigned f` ([83](../../../ports/runtime/frontend_campaign_rank.inc.c#L83)); `unsigned age` ([85](../../../ports/runtime/frontend_campaign_rank.inc.c#L85)); `int dy` ([86](../../../ports/runtime/frontend_campaign_rank.inc.c#L86)); `unsigned alpha` ([87](../../../ports/runtime/frontend_campaign_rank.inc.c#L87)); `unsigned slide` ([90](../../../ports/runtime/frontend_campaign_rank.inc.c#L90)); `int dx` ([91](../../../ports/runtime/frontend_campaign_rank.inc.c#L91)); `unsigned rank` ([93](../../../ports/runtime/frontend_campaign_rank.inc.c#L93)); `u8 rank_palette[32]` ([100](../../../ports/runtime/frontend_campaign_rank.inc.c#L100)); `unsigned co` ([103](../../../ports/runtime/frontend_campaign_rank.inc.c#L103)); `int y` ([104](../../../ports/runtime/frontend_campaign_rank.inc.c#L104)); `unsigned w` ([106](../../../ports/runtime/frontend_campaign_rank.inc.c#L106)); `char score[12]` ([109](../../../ports/runtime/frontend_campaign_rank.inc.c#L109)); `unsigned width` ([113](../../../ports/runtime/frontend_campaign_rank.inc.c#L113)); `extern u8 Ov000_gGlyphWidths[]` ([113](../../../ports/runtime/frontend_campaign_rank.inc.c#L113)); `unsigned scale` ([119](../../../ports/runtime/frontend_campaign_rank.inc.c#L119)); `int x` ([119](../../../ports/runtime/frontend_campaign_rank.inc.c#L119)); `static const int shake[8][2]` ([121](../../../ports/runtime/frontend_campaign_rank.inc.c#L121)); `unsigned light` ([127](../../../ports/runtime/frontend_campaign_rank.inc.c#L127)); +2 more candidates in source
