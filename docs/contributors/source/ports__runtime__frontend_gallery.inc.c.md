# `ports/runtime/frontend_gallery.inc.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/frontend_gallery.inc.c) · 96 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static int gallery_unpack(const char *path,u8 *dest,size_t cap,size_t *written)` | [11–15](../../../ports/runtime/frontend_gallery.inc.c#L11-L15) | `read_file`, `port_lz77`, `free` |
| `static int gallery_picture(FrontBg *bg,unsigned tile,unsigned map,unsigned pal,unsigned ps)` | [16–22](../../../ports/runtime/frontend_gallery.inc.c#L16-L22) | `memset`, `snprintf`, `gallery_unpack`, `read_file`, `free`, `memcpy` |
| `static int gallery_rank(FrontBg *bg,unsigned i)` | [23–29](../../../ports/runtime/frontend_gallery.inc.c#L23-L29) | `snprintf`, `read_file`, `memset`, `port_lz77`, `memcpy`, `free` |
| `static int gallery_load(unsigned page)` | [30–38](../../../ports/runtime/frontend_gallery.inc.c#L30-L38) | `wallpaper_read`, `gallery_picture`, `GameFlag_IsSet`, `gallery_rank` |
| `static int gallery_open(void)` | [39–43](../../../ports/runtime/frontend_gallery.inc.c#L39-L43) | `GameFlag_IsSet`, `load`, `gallery_load` |
| `static void gallery_sound(u32 id)` | [44](../../../ports/runtime/frontend_gallery.inc.c#L44) | `Sound_PlaySe` |
| `static void gallery_leave(void)` | [45](../../../ports/runtime/frontend_gallery.inc.c#L45) | `build_page` |
| `static void gallery_step(int right)` | [46](../../../ports/runtime/frontend_gallery.inc.c#L46) | `gallery_sound` |
| `static void gallery_pan(int right)` | [47](../../../ports/runtime/frontend_gallery.inc.c#L47) | — |
| `static void gallery_toggle_info(void)` | [48](../../../ports/runtime/frontend_gallery.inc.c#L48) | `gallery_sound` |
| `static void gallery_back(void)` | [49](../../../ports/runtime/frontend_gallery.inc.c#L49) | `gallery_sound`, `gallery_leave` |
| `static void gallery_keys(unsigned pressed,unsigned held)` | [50–56](../../../ports/runtime/frontend_gallery.inc.c#L50-L56) | `gallery_back`, `gallery_pan`, `gallery_toggle_info`, `gallery_step` |
| `static void gallery_click(int x,int y)` | [57–63](../../../ports/runtime/frontend_gallery.inc.c#L57-L63) | `gallery_back`, `gallery_pan`, `gallery_toggle_info`, `gallery_step` |
| `static void gallery_pointer(const PortPointerEvent *event)` | [64–68](../../../ports/runtime/frontend_gallery.inc.c#L64-L68) | `gallery_click` |
| `static void gallery_digit(u32 *p,unsigned digit,int x,int y)` | [69–76](../../../ports/runtime/frontend_gallery.inc.c#L69-L76) | `memcpy`, `campaign_cells` |
| `static int gallery_draw(u32 *p,int upper)` | [77–92](../../../ports/runtime/frontend_gallery.inc.c#L77-L92) | `gallery_load`, `port_diagnostic`, `memset`, `port_text_bg`, `mode_heading`, `gallery_digit`, `sprite`, `back_button` |
| `unsigned port_front_gallery_page(void)` | [93](../../../ports/runtime/frontend_gallery.inc.c#L93) | — |
| `unsigned port_front_gallery_scroll(void)` | [94](../../../ports/runtime/frontend_gallery.inc.c#L94) | — |
| `int port_front_gallery_info(void)` | [95](../../../ports/runtime/frontend_gallery.inc.c#L95) | — |
| `int port_front_gallery_locked(void)` | [96](../../../ports/runtime/frontend_gallery.inc.c#L96) | — |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static const u8 gallery_wallpapers[28]` | [3](../../../ports/runtime/frontend_gallery.inc.c#L3) | `static const u8 gallery_wallpapers[28]={0,20,21,2,3,5,1,16,22,17,6,4,23,18,9,10,24,19,8,7,12,14,25,11,26,13,27,15};` |
| `static const u8 gallery_pictures[10][3]` | [4](../../../ports/runtime/frontend_gallery.inc.c#L4) | `static const u8 gallery_pictures[10][3]={{0x1c,0x1d,0x1e},{0x1f,0x20,0x21},{0x22,0x23,0x26},{0x24,0x25,0x26},{0x27,0x28,0x29},{0x2a,0x2b,0x2c},{0x2d,0x2e,…` |
| `static const unsigned gallery_rank_flags[]` | [5](../../../ports/runtime/frontend_gallery.inc.c#L5) | `static const unsigned gallery_rank_flags[]={61,62,34};` |
| `static const unsigned gallery_rank_offsets[3][3]` | [6](../../../ports/runtime/frontend_gallery.inc.c#L6) | `static const unsigned gallery_rank_offsets[3][3]={{0x49cc,0x9a14,0xa0d0},{0x3a8c,0x7864,0x7edc},{0x3c40,0x84b0,0x8b68}};` |
| `static FrontBg gallery_bg` | [7](../../../ports/runtime/frontend_gallery.inc.c#L7) | `static FrontBg gallery_bg,gallery_candidate;` |
| `static u8 gallery_digits[3072]` | [8](../../../ports/runtime/frontend_gallery.inc.c#L8) | `static u8 gallery_digits[3072],gallery_digit_palette[32],gallery_digit_cells[236];` |
| `static unsigned gallery_page` | [9](../../../ports/runtime/frontend_gallery.inc.c#L9) | `static unsigned gallery_page,gallery_scroll,gallery_pending,gallery_fade;` |
| `static int gallery_locked` | [10](../../../ports/runtime/frontend_gallery.inc.c#L10) | `static int gallery_locked,gallery_info,gallery_touch_pan;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `gallery_unpack` ([11–15](../../../ports/runtime/frontend_gallery.inc.c#L11-L15)): `u8 *data` ([12](../../../ports/runtime/frontend_gallery.inc.c#L12)); `size_t size` ([12](../../../ports/runtime/frontend_gallery.inc.c#L12)); `int result` ([12](../../../ports/runtime/frontend_gallery.inc.c#L12))
- `gallery_picture` ([16–22](../../../ports/runtime/frontend_gallery.inc.c#L16-L22)): `char path[32]` ([17](../../../ports/runtime/frontend_gallery.inc.c#L17)); `size_t n` ([17](../../../ports/runtime/frontend_gallery.inc.c#L17)); `u8 *data` ([20](../../../ports/runtime/frontend_gallery.inc.c#L20)); `size_t size` ([20](../../../ports/runtime/frontend_gallery.inc.c#L20))
- `gallery_rank` ([23–29](../../../ports/runtime/frontend_gallery.inc.c#L23-L29)): `char path[64]` ([24](../../../ports/runtime/frontend_gallery.inc.c#L24)); `u8 *data` ([24](../../../ports/runtime/frontend_gallery.inc.c#L24)); `size_t size` ([24](../../../ports/runtime/frontend_gallery.inc.c#L24)); `const unsigned *o` ([24](../../../ports/runtime/frontend_gallery.inc.c#L24)); `int bad` ([27](../../../ports/runtime/frontend_gallery.inc.c#L27))
- `gallery_load` ([30–38](../../../ports/runtime/frontend_gallery.inc.c#L30-L38)): `int locked` ([31](../../../ports/runtime/frontend_gallery.inc.c#L31)); `FrontBg *bg` ([31](../../../ports/runtime/frontend_gallery.inc.c#L31)); `const u8 *p` ([34](../../../ports/runtime/frontend_gallery.inc.c#L34)); `unsigned i` ([35](../../../ports/runtime/frontend_gallery.inc.c#L35))
- `gallery_pan` ([47](../../../ports/runtime/frontend_gallery.inc.c#L47)): `unsigned max` ([47](../../../ports/runtime/frontend_gallery.inc.c#L47))
- `gallery_digit` ([69–76](../../../ports/runtime/frontend_gallery.inc.c#L69-L76)): `unsigned off` ([71](../../../ports/runtime/frontend_gallery.inc.c#L71)); `unsigned count` ([73](../../../ports/runtime/frontend_gallery.inc.c#L73)); `u8 first[8]` ([74](../../../ports/runtime/frontend_gallery.inc.c#L74))
- `gallery_draw` ([77–92](../../../ports/runtime/frontend_gallery.inc.c#L77-L92)): `unsigned sy` ([79](../../../ports/runtime/frontend_gallery.inc.c#L79)); `unsigned dark` ([82](../../../ports/runtime/frontend_gallery.inc.c#L82)); `unsigned f` ([82](../../../ports/runtime/frontend_gallery.inc.c#L82)); `u32 c` ([83](../../../ports/runtime/frontend_gallery.inc.c#L83)); `unsigned r` ([83](../../../ports/runtime/frontend_gallery.inc.c#L83)); `unsigned n` ([85](../../../ports/runtime/frontend_gallery.inc.c#L85))
