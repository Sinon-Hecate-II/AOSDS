# Design Room — Display and wallpapers

[Contributor guide index](README.md)

Page 8 kind 18 opens the Display menu. This is the in-game wallpaper selection, not the launcher's screen-layout preference. It previews unlocked wallpaper choices and saves immediately on confirmation through `display_select`; backing out of preview is not a rollback of a previously saved choice. `wallpaper_read` loads the local retail asset; the shared frontend renderer consumes `wall_layers` and `wallpaper_selection` for menus. Gallery browsing must not modify this preference. Review the current implementation for exact visibility/unlock rules before editing them.

| Identifier | Meaning |
|---|---|
| `wallpaper_selection` | Currently selected wallpaper. |
| `wallpaper_phase_offset`, `wallpaper_origin`, `frame` | Presentation phase/origin/counter. |
| `wall_layers[3]` | Decoded background layers, not the persistent preference. |
| `FrontBg.tiles/map/palette`, `ts/ps`, `width/height/bpp` | Resource buffers, validated sizes and tile/pixel-format metadata. |

Trace `display_open`, `display_keys`, `display_click`, `display_draw`, `port_front_wallpaper_store/load` and the shared `wallpaper` helper. Test locked wallpaper selection, confirm, preview exit, restart, Sound Room/Gallery return and both display modes.

## Annotated code blocks

These source links identify the complete relevant block. Read the statements in order; the annotations explain the key locals, branches and invariants.

- [`wallpaper_read` — lines 19–46](../../ports/runtime/frontend_display.inc.c#L19-L46): `id` is the wallpaper catalogue index; `path` addresses the local resource. `used` is compressed bytes consumed, `written` is decoded length. Align `offset` to four bytes for successive blocks; validate remaining bytes before copying the palette.
- [`display_select` — lines 82–97](../../ports/runtime/frontend_display.inc.c#L82-L97): `id` must be available. `candidate` is a temporary decoded background. Save must succeed before copying candidate to `wall_layers[2]`, updating `wallpaper_selection` and resetting phase/origin.

## Source files and line references

- [`ports/runtime/frontend_display.inc.c`](../../ports/runtime/frontend_display.inc.c) — [function/state reference](source/ports__runtime__frontend_display.inc.c.md)
- [`ports/runtime/frontend.c`](../../ports/runtime/frontend.c) — [function/state reference](source/ports__runtime__frontend.c.md)
- [`ports/runtime/retail_save.c`](../../ports/runtime/retail_save.c) — [function/state reference](source/ports__runtime__retail_save.c.md)

## Tests and fixtures

These are validation entry points, not recorded test results. Some standalone sources need explicit compilation or inclusion in a test target; check CMake first.

- [`ports/tests/menu_checks.c`](../../ports/tests/menu_checks.c)
- [`ports/tests/intro_wallpaper_checks.c`](../../ports/tests/intro_wallpaper_checks.c)
