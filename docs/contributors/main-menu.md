# Title, Battle Menu and System Menu

[Detailed code walkthrough](walkthroughs/menu-dispatch.md)

[Contributor guide index](README.md)

The main menu is a retail page state machine. The first page (0) contains Campaign, War Room, Versus, Survival and Combat. Page 6 contains Battle Maps (shop), History, Wireless, Sound Room, Gallery and Design Room. Page 7 is Wireless; page 8 is Design Room. The host provides native drawing and dispatch while retaining reconstructed page builders and input routines.

| Page | Action kinds | Meaning |
|---|---|---|
| 0 | 0–4 | Battle Menu mode choices; `kind+1` is the destination page. |
| 1–4 | 11, 12 | Start / Continue for Campaign, War Room, Versus, Survival. |
| 5 | 11, 12, 28 | Combat Start / Continue / manual. |
| 6 | 5–10 | Shop, History, Wireless, Sound Room, Gallery, Design Room. |
| 7 | 19–24 | Wireless entries; native dispatch falls through to notice rather than implementing wireless. |
| 8 | 16–18 | CO editor, Map editor, Display. |
| 9 | 13–15 | Survival type. |
| 10 | 31–33 | Campaign save slots (separate slot builder). |
| 12 | 25–27 | Combat difficulty (native page construction). |
| 13 | 29–30 | Normal Battle / DS Battle. |

### Variables and line-level walkthrough
| Identifier | Meaning |
|---|---|
| `MainMenuEntry.kind` | Label/help/action ID, not the row index. |
| `MainMenuEntry.palette`, `hidden` | Artwork palette and whether selection is disabled. |
| `page.title`, `page.palette`, `page.entryCount`, `page.entries` | Current page presentation, theme, row count and entries. |
| `data_0229c71c`, `page_pointer` | Original double-pointer interface to the native `page`. |
| `data_021599d0->page`, `prevPage`, `nextPage`, `slide`, `flipFrames` | Current/old/target page and 16-frame transition state. |
| `cursors[14]` | Retained native selection for each page. |
| `gMenuCursor->selectedId` | Current button index; not an action kind. |
| `help_id` | Text ID used for contextual upper-screen help. |
| `wallpaper_origin`, `frame`, `opening`, `band_scroll`, `band_timer`, `band_step`, `band_picture` | Presentation ages/scroll state for opening and wallpaper, separate from menu actions. |
| `block_confirm` | Gates accidental confirmation on entry/return. |
| `dual_layout` | Host mode flag; main-menu lower coordinates must not depend on this. Some deeper screens still branch on it. |

- `build_page`: calls original page builder, updates Continue visibility from save/checkpoint state, then calls `bind_buttons`.
- `bind_buttons`: clears stale callbacks, sets active buttons from hidden flags, restores valid cursor and updates help.
- `confirm`: reads `kind` from the selected entry, dispatches mode-specific open/launch, or starts a page flip. `cancel` navigates back to the appropriate parent; page 0/6 returns to title.
- `MainMenu_StartPageFlip`: stores the current cursor and sets previous/next page and animation counters. `port_front_draw` processes visual transition; input is gated while opening/flipping.
- `menu_row_y`: row positions are centred using `96 - (entryCount+1)*12 + 16 + row*24`; use the same geometry for touch.
- `menu_palette_tick` updates palette entries based on page palette and `frame/4`; preserve original resource offsets unless verified.
- `port_front_input` updates DS keypad state, dispatches by `screen`, otherwise calls `MainMenu_HandleKeys`. `port_front_click` and `port_front_pointer` provide touch paths. `port_front_draw_top` renders help/medals, not a second interactive menu.

### Title and single-screen behaviour
`title_draw` uses the extracted title art and `title_prompt_draw` for Touch to Start. The opening sequence and single-screen adaptation are documented separately in [display and input](display-input.md). Both display modes use the same bottom-screen menu layout. Test both modes with identical frame ages and only compare retail's lower screen for the single-screen view.

## Annotated code blocks

These source links identify the complete relevant block. Read the statements in order; the annotations explain the key locals, branches and invariants.

- [`build_page` — lines 403–433](../../ports/runtime/frontend.c#L403-L433): `number` is a retail page ID. The switch invokes page builders; page 12 explicitly defines Combat difficulty rows. The later `hidden` writes gate Continue on mode-specific saves. `bind_buttons()` updates callbacks only after the page is complete.
- [`confirm` — lines 441–477](../../ports/runtime/frontend.c#L441-L477): `p` is the active page; `kind` comes from `page.entries[button->id]`. Do not switch on `button->id` for cross-page actions. The early returns keep each mode from falling through to the notice screen.
- [`menu_row_y` — line 122](../../ports/runtime/frontend.c#L122-L122): `row` is zero-based. The arithmetic centres a group of 24-pixel-spaced controls around the 96-pixel lower-screen centre; change render and touch geometry together.
- [`bind_buttons` — lines 486–493](../../ports/runtime/frontend.c#L486-L493): `cursor` comes from the remembered page index; `i` enumerates entries. Hidden rows are not active. The `while` finds the next visible row before selecting it and refreshing help.

## Source files and line references

- [`ports/runtime/frontend.c`](../../ports/runtime/frontend.c) — [function/state reference](source/ports__runtime__frontend.c.md)
- [`ports/runtime/frontend.h`](../../ports/runtime/frontend.h) — [function/state reference](source/ports__runtime__frontend.h.md)
- [`ports/runtime/frontend_opening.inc.c`](../../ports/runtime/frontend_opening.inc.c) — [function/state reference](source/ports__runtime__frontend_opening.inc.c.md)
- [`ports/runtime/frontend_title_entry.inc.c`](../../ports/runtime/frontend_title_entry.inc.c) — [function/state reference](source/ports__runtime__frontend_title_entry.inc.c.md)
- [`ports/runtime/frontend_medals.inc.c`](../../ports/runtime/frontend_medals.inc.c) — [function/state reference](source/ports__runtime__frontend_medals.inc.c.md)
- [`include/game/main_menu.h`](../../include/game/main_menu.h) — [function/state reference](source/include__game__main_menu.h.md)
- [`src/game/main/menus/main_menu_build_page0.c`](../../src/game/main/menus/main_menu_build_page0.c) — [function/state reference](source/src__game__main__menus__main_menu_build_page0.c.md)
- [`src/game/main/menus/main_menu_build_page6.c`](../../src/game/main/menus/main_menu_build_page6.c) — [function/state reference](source/src__game__main__menus__main_menu_build_page6.c.md)
- [`src/game/main/menus/main_menu_handle_keys.c`](../../src/game/main/menus/main_menu_handle_keys.c) — [function/state reference](source/src__game__main__menus__main_menu_handle_keys.c.md)
- [`src/game/main/menus/main_menu_draw_page.c`](../../src/game/main/menus/main_menu_draw_page.c) — [function/state reference](source/src__game__main__menus__main_menu_draw_page.c.md)

## Tests and fixtures

These are validation entry points, not recorded test results. Some standalone sources need explicit compilation or inclusion in a test target; check CMake first.

- [`ports/tests/single_menu_checks.c`](../../ports/tests/single_menu_checks.c)
- [`ports/tests/menu_checks.c`](../../ports/tests/menu_checks.c)
- [`ports/tests/menu_opening_checks.inc.c`](../../ports/tests/menu_opening_checks.inc.c)
