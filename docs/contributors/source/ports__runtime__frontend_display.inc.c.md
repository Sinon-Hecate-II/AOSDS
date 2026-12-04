# `ports/runtime/frontend_display.inc.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/frontend_display.inc.c) · 203 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static int wallpaper_read(unsigned id,FrontBg *background)` | [19–46](../../../ports/runtime/frontend_display.inc.c#L19-L46) | `ARRAY_COUNT`, `snprintf`, `read_file`, `port_lz77`, `memcpy`, `free` |
| `static int display_available(unsigned id)` | [48–55](../../../ports/runtime/frontend_display.inc.c#L48-L55) | `GameFlag_IsSet` |
| `static const char *display_name(unsigned id)` | [57–63](../../../ports/runtime/frontend_display.inc.c#L57-L63) | `Text_Get` |
| `static void display_open(void)` | [65–80](../../../ports/runtime/frontend_display.inc.c#L65-L80) | `display_available`, `load`, `port_task_fault` |
| `static void display_select(unsigned id)` | [82–97](../../../ports/runtime/frontend_display.inc.c#L82-L97) | `display_available`, `wallpaper_read`, `port_front_wallpaper_store` |
| `static void display_move(int horizontal,int direction)` | [99–127](../../../ports/runtime/frontend_display.inc.c#L99-L127) | `display_available`, `abs` |
| `static void display_keys(u16 pressed,u16 repeat)` | [129–144](../../../ports/runtime/frontend_display.inc.c#L129-L144) | `display_move`, `display_select` |
| `static void display_click(int x,int y)` | [146–164](../../../ports/runtime/frontend_display.inc.c#L146-L164) | `display_select` |
| `static int display_draw(u32 *pixels,int upper)` | [166–203](../../../ports/runtime/frontend_display.inc.c#L166-L203) | `bg_draw`, `colour`, `mode_heading`, `clipped_name`, `Text_Get`, `port_text_bg`, `display_available`, `selector_map_name`, `display_name`, `corner`, `selector_icon`, `sprite`, `back_button` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static u8 display_frame_map[2048]` | [13](../../../ports/runtime/frontend_display.inc.c#L13) | `static u8 display_frame_map[2048];` |
| `static int display_frame_loaded` | [14](../../../ports/runtime/frontend_display.inc.c#L14) | `static int display_frame_loaded,display_preview;` |
| `static unsigned display_scroll` | [15](../../../ports/runtime/frontend_display.inc.c#L15) | `static unsigned display_scroll;` |
| `static unsigned display_cursor` | [16](../../../ports/runtime/frontend_display.inc.c#L16) | `static unsigned display_cursor;` |
| `static int display_save_failed` | [17](../../../ports/runtime/frontend_display.inc.c#L17) | `static int display_save_failed;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `wallpaper_read` ([19–46](../../../ports/runtime/frontend_display.inc.c#L19-L46)): `char path[64]` ([22](../../../ports/runtime/frontend_display.inc.c#L22)); `u8 *data` ([24](../../../ports/runtime/frontend_display.inc.c#L24)); `size_t size` ([25](../../../ports/runtime/frontend_display.inc.c#L25)); `int ok` ([31](../../../ports/runtime/frontend_display.inc.c#L31)); `size_t offset` ([33](../../../ports/runtime/frontend_display.inc.c#L33))
- `display_available` ([48–55](../../../ports/runtime/frontend_display.inc.c#L48-L55)): `static const unsigned extra_flags[]` ([50](../../../ports/runtime/frontend_display.inc.c#L50))
- `display_name` ([57–63](../../../ports/runtime/frontend_display.inc.c#L57-L63)): `static const u32 extra_names[]` ([59](../../../ports/runtime/frontend_display.inc.c#L59))
- `display_select` ([82–97](../../../ports/runtime/frontend_display.inc.c#L82-L97)): `static FrontBg candidate` ([88](../../../ports/runtime/frontend_display.inc.c#L88))
- `display_move` ([99–127](../../../ports/runtime/frontend_display.inc.c#L99-L127)): `int column` ([101](../../../ports/runtime/frontend_display.inc.c#L101)); `int row` ([102](../../../ports/runtime/frontend_display.inc.c#L102)); `int next` ([105](../../../ports/runtime/frontend_display.inc.c#L105)); `int best` ([106](../../../ports/runtime/frontend_display.inc.c#L106)); `unsigned id` ([108](../../../ports/runtime/frontend_display.inc.c#L108)); `int next` ([119](../../../ports/runtime/frontend_display.inc.c#L119)); `unsigned id` ([120](../../../ports/runtime/frontend_display.inc.c#L120))
- `display_click` ([146–164](../../../ports/runtime/frontend_display.inc.c#L146-L164)): `const u8 *position` ([157](../../../ports/runtime/frontend_display.inc.c#L157))
- `display_draw` ([166–203](../../../ports/runtime/frontend_display.inc.c#L166-L203)): `const u8 *position` ([186](../../../ports/runtime/frontend_display.inc.c#L186)); `const u8 *selected` ([189](../../../ports/runtime/frontend_display.inc.c#L189)); `const u8 *current` ([194](../../../ports/runtime/frontend_display.inc.c#L194))
