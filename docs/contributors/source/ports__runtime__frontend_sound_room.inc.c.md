# `ports/runtime/frontend_sound_room.inc.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/frontend_sound_room.inc.c) · 76 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `void port_front_sound_channels(uint16_t mask,const uint8_t levels[16])` | [15](../../../ports/runtime/frontend_sound_room.inc.c#L15) | `memcpy` |
| `static void extra_co_portrait_at_flip(u32 *p,unsigned co,unsigned picture,unsigned palette,int x,int y,int flip)` | [19–25](../../../ports/runtime/frontend_sound_room.inc.c#L19-L25) | `snprintf`, `read_file`, `port_lz77`, `free`, `campaign_cells` |
| `static void extra_co_portrait_at(u32 *p,unsigned co,unsigned picture,unsigned palette,int x,int y)` | [26](../../../ports/runtime/frontend_sound_room.inc.c#L26) | `extra_co_portrait_at_flip` |
| `static void extra_co_portrait(u32 *p,unsigned co,unsigned picture,unsigned palette,int y)` | [27](../../../ports/runtime/frontend_sound_room.inc.c#L27) | `extra_co_portrait_at` |
| `static void extra_help(u32 *p,const char *s)` | [28](../../../ports/runtime/frontend_sound_room.inc.c#L28) | `shop_box`, `strlen`, `port_ui_text` |
| `static void extra_bar(u32 *p,int x,int y,int w,int h)` | [29](../../../ports/runtime/frontend_sound_room.inc.c#L29) | `shop_box` |
| `static void sound_pick(unsigned index)` | [30–34](../../../ports/runtime/frontend_sound_room.inc.c#L30-L34) | `Rng_Next` |
| `static unsigned sound_rows(void)` | [35](../../../ports/runtime/frontend_sound_room.inc.c#L35) | — |
| `static u32 sound_room_music(void)` | [36](../../../ports/runtime/frontend_sound_room.inc.c#L36) | — |
| `static void sound_se(u32 id)` | [37](../../../ports/runtime/frontend_sound_room.inc.c#L37) | `Sound_PlaySe` |
| `static int sound_open(void)` | [38–42](../../../ports/runtime/frontend_sound_room.inc.c#L38-L42) | `GameFlag_IsSet`, `load`, `sound_pick`, `memset` |
| `static void sound_leave(void)` | [43](../../../ports/runtime/frontend_sound_room.inc.c#L43) | `build_page` |
| `static void sound_request(u32 id)` | [44](../../../ports/runtime/frontend_sound_room.inc.c#L44) | `port_audio_music_fade` |
| `static void sound_back(void)` | [45](../../../ports/runtime/frontend_sound_room.inc.c#L45) | `sound_se`, `sound_leave`, `sound_request` |
| `static void sound_tick(void)` | [46–49](../../../ports/runtime/frontend_sound_room.inc.c#L46-L49) | `sound_leave` |
| `static void sound_page(int next)` | [50](../../../ports/runtime/frontend_sound_room.inc.c#L50) | `sound_pick`, `sound_se` |
| `static void sound_play(void)` | [51](../../../ports/runtime/frontend_sound_room.inc.c#L51) | `sound_se`, `sound_request` |
| `static void sound_keys(unsigned pressed,unsigned repeat)` | [52–58](../../../ports/runtime/frontend_sound_room.inc.c#L52-L58) | `sound_back`, `sound_play`, `sound_request`, `sound_page`, `sound_rows`, `sound_pick`, `sound_se` |
| `static void sound_click(int x,int y)` | [59](../../../ports/runtime/frontend_sound_room.inc.c#L59) | `sound_back`, `sound_play`, `sound_request`, `sound_page`, `sound_rows`, `sound_se`, `sound_pick` |
| `static void sound_name(u32 *p,int x,int y,unsigned index)` | [60](../../../ports/runtime/frontend_sound_room.inc.c#L60) | `selector_map_name`, `Text_Get` |
| `static void sound_draw_meter(u32 *p)` | [63](../../../ports/runtime/frontend_sound_room.inc.c#L63) | `sprite` |
| `static void sound_disc(u32 *p,int cx,int cy,unsigned scale)` | [64](../../../ports/runtime/frontend_sound_room.inc.c#L64) | `colour` |
| `static void sound_draw_speakers(u32 *p,int y)` | [65](../../../ports/runtime/frontend_sound_room.inc.c#L65) | `sprite`, `sound_disc` |
| `static int sound_draw(u32 *p,int upper)` | [66–73](../../../ports/runtime/frontend_sound_room.inc.c#L66-L73) | `sound_tick`, `wallpaper`, `sound_draw_meter`, `mode_heading`, `extra_co_portrait_at`, `sprite`, `sound_name`, `sound_draw_speakers`, `port_text_bg`, `sound_rows`, `corner`, `selector_icon`, `back_button` |
| `unsigned port_front_sound_selection(void)` | [74](../../../ports/runtime/frontend_sound_room.inc.c#L74) | — |
| `unsigned port_front_sound_co(void)` | [76](../../../ports/runtime/frontend_sound_room.inc.c#L76) | — |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static const u8 sound_sequences[]` | [2](../../../ports/runtime/frontend_sound_room.inc.c#L2) | `static const u8 sound_sequences[]={5,24,15,12,0,2,1,18,14,10,37,16,17,30,40,3,4,13,34,19,11,8,9,36,39,27,38,61,62,63,64,65,41,66,7,51,6,43,25,22,26,23,53,…` |
| `static const u8 sound_cos[]` | [3](../../../ports/runtime/frontend_sound_room.inc.c#L3) | `static const u8 sound_cos[]={20,21,1,16,2,3,5,4,6,17,22,9,10,18,23,7,8,19,24,26,13,27,15,12,14,25,11,128,129,131,130,132,133,133,133,133,133,133,133,132,1…` |
| `static const u8 sound_groups[6][20]` | [7](../../../ports/runtime/frontend_sound_room.inc.c#L7) | `static const u8 sound_groups[6][20]={` |
| `static unsigned sound_selected` | [12](../../../ports/runtime/frontend_sound_room.inc.c#L12) | `static unsigned sound_selected,sound_co,sound_display_co,sound_slide,sound_page_row;` |
| `static u32 sound_requested` | [13](../../../ports/runtime/frontend_sound_room.inc.c#L13) | `static u32 sound_requested=UINT32_MAX,sound_pending=UINT32_MAX;` |
| `static unsigned sound_change` | [14](../../../ports/runtime/frontend_sound_room.inc.c#L14) | `static unsigned sound_change,sound_exit;static u8 sound_levels[16];static u16 sound_mask;` |
| `static u8 sound_levels[16]` | [14](../../../ports/runtime/frontend_sound_room.inc.c#L14) | `static u8 sound_levels[16];static u16 sound_mask;` |
| `static u16 sound_mask` | [14](../../../ports/runtime/frontend_sound_room.inc.c#L14) | `static u16 sound_mask;` |
| `static u8 sound_layer[2048]` | [16](../../../ports/runtime/frontend_sound_room.inc.c#L16) | `static u8 sound_layer[2048],sound_speaker[1024],sound_speaker_pal[32],sound_buttons[1024],sound_title_bar[3072],sound_bar_pal[32],sound_meter_tiles[512],s…` |
| `static int sound_ready` | [16](../../../ports/runtime/frontend_sound_room.inc.c#L16) | `static int sound_ready;` |
| `static u8 extra_co_body[16384]` | [18](../../../ports/runtime/frontend_sound_room.inc.c#L18) | `static u8 extra_co_body[16384];static unsigned extra_co_body_key,extra_co_body_size;` |
| `static unsigned extra_co_body_key` | [18](../../../ports/runtime/frontend_sound_room.inc.c#L18) | `static unsigned extra_co_body_key,extra_co_body_size;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `extra_co_portrait_at_flip` ([19–25](../../../ports/runtime/frontend_sound_room.inc.c#L19-L25)): `unsigned key` ([21](../../../ports/runtime/frontend_sound_room.inc.c#L21)); `char path[64]` ([22](../../../ports/runtime/frontend_sound_room.inc.c#L22)); `u8 *data` ([22](../../../ports/runtime/frontend_sound_room.inc.c#L22)); `size_t n` ([22](../../../ports/runtime/frontend_sound_room.inc.c#L22))
- `extra_help` ([28](../../../ports/runtime/frontend_sound_room.inc.c#L28)): `unsigned n` ([28](../../../ports/runtime/frontend_sound_room.inc.c#L28))
- `sound_pick` ([30–34](../../../ports/runtime/frontend_sound_room.inc.c#L30-L34)): `unsigned co` ([31](../../../ports/runtime/frontend_sound_room.inc.c#L31)); `const u8 *group` ([32](../../../ports/runtime/frontend_sound_room.inc.c#L32))
- `sound_rows` ([35](../../../ports/runtime/frontend_sound_room.inc.c#L35)): `unsigned left` ([35](../../../ports/runtime/frontend_sound_room.inc.c#L35))
- `sound_page` ([50](../../../ports/runtime/frontend_sound_room.inc.c#L50)): `unsigned page` ([50](../../../ports/runtime/frontend_sound_room.inc.c#L50))
- `sound_play` ([51](../../../ports/runtime/frontend_sound_room.inc.c#L51)): `u32 id` ([51](../../../ports/runtime/frontend_sound_room.inc.c#L51))
- `sound_keys` ([52–58](../../../ports/runtime/frontend_sound_room.inc.c#L52-L58)): `unsigned base` ([56](../../../ports/runtime/frontend_sound_room.inc.c#L56))
- `sound_click` ([59](../../../ports/runtime/frontend_sound_room.inc.c#L59)): `unsigned row` ([59](../../../ports/runtime/frontend_sound_room.inc.c#L59))
- `sound_draw_meter` ([63](../../../ports/runtime/frontend_sound_room.inc.c#L63)): `unsigned height` ([63](../../../ports/runtime/frontend_sound_room.inc.c#L63)); `unsigned tile` ([63](../../../ports/runtime/frontend_sound_room.inc.c#L63))
- `sound_disc` ([64](../../../ports/runtime/frontend_sound_room.inc.c#L64)): `unsigned sz` ([64](../../../ports/runtime/frontend_sound_room.inc.c#L64)); `unsigned sx` ([64](../../../ports/runtime/frontend_sound_room.inc.c#L64)); `unsigned ink` ([64](../../../ports/runtime/frontend_sound_room.inc.c#L64)); `int px` ([64](../../../ports/runtime/frontend_sound_room.inc.c#L64))
- `sound_draw_speakers` ([65](../../../ports/runtime/frontend_sound_room.inc.c#L65)): `unsigned count` ([65](../../../ports/runtime/frontend_sound_room.inc.c#L65)); `static const u8 pulse[16]` ([65](../../../ports/runtime/frontend_sound_room.inc.c#L65)); `unsigned scale` ([65](../../../ports/runtime/frontend_sound_room.inc.c#L65))
- `sound_draw` ([66–73](../../../ports/runtime/frontend_sound_room.inc.c#L66-L73)): `unsigned co` ([67](../../../ports/runtime/frontend_sound_room.inc.c#L67)); `int off` ([67](../../../ports/runtime/frontend_sound_room.inc.c#L67)); `unsigned picture` ([67](../../../ports/runtime/frontend_sound_room.inc.c#L67)); `unsigned base` ([70](../../../ports/runtime/frontend_sound_room.inc.c#L70)); `int y` ([71](../../../ports/runtime/frontend_sound_room.inc.c#L71))
