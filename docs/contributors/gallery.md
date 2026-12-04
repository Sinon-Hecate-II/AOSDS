# Gallery

[Contributor guide index](README.md)

Unlocked by game flag 37. The Gallery is a read-only viewer; opening it must not change the active wallpaper, purchase flags or progress. `gallery_wallpapers` is the original wallpaper order; `gallery_pictures` stores tile/map/palette file IDs; `gallery_rank_flags` and `gallery_rank_offsets` control the rank scenes. `gallery_picture` loads the separate BG resources, while `gallery_rank` reads embedded offsets in original rank-wall resources. `gallery_load` selects the appropriate content; fade and panning state belong to presentation.

| Identifier | Meaning |
|---|---|
| `gallery_bg`, `gallery_candidate` | Current and pending decoded backgrounds. |
| `gallery_page`, `gallery_scroll` | Content index and panning offset. |
| `gallery_pending`, `gallery_fade` | Pending content and transition age. |
| `gallery_locked`, `gallery_info`, `gallery_touch_pan` | Locked state, information view and active drag. |
| `gallery_digits`, `gallery_digit_palette`, `gallery_digit_cells` | Original page-number graphics. |

Test locked and unlocked pages, rank and special content, touch panning, transition bounds, and confirm no mutation of save or active wallpaper.

## Annotated code blocks

These source links identify the complete relevant block. Read the statements in order; the annotations explain the key locals, branches and invariants.

- [`gallery_rank` — lines 23–29](../../ports/runtime/frontend_gallery.inc.c#L23-L29): `i` selects one of three rank backgrounds. `o` points to the source offsets; `size/n/used` describe validated packed data. Read the expected palette and free the temporary resource even on failure.
- [`gallery_step` — line 46](../../ports/runtime/frontend_gallery.inc.c#L46-L46): `right` determines wrap direction in a 41-page catalogue. `gallery_pending` changes before the fade swaps content; ignore additional page flips during the current fade.

## Source files and line references

- [`ports/runtime/frontend_gallery.inc.c`](../../ports/runtime/frontend_gallery.inc.c) — [function/state reference](source/ports__runtime__frontend_gallery.inc.c.md)
- [`ports/runtime/frontend_display.inc.c`](../../ports/runtime/frontend_display.inc.c) — [function/state reference](source/ports__runtime__frontend_display.inc.c.md)
- [`ports/runtime/retail_save.c`](../../ports/runtime/retail_save.c) — [function/state reference](source/ports__runtime__retail_save.c.md)

## Tests and fixtures

These are validation entry points, not recorded test results. Some standalone sources need explicit compilation or inclusion in a test target; check CMake first.

- [`ports/tools/verify_extra_rooms.py`](../../ports/tools/verify_extra_rooms.py)
