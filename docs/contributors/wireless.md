# Wireless — currently incomplete

[Contributor guide index](README.md)

Page 6 kind 7 opens page 7 via `MainMenu_StartPageFlip`; original `MainMenu_BuildPage7` creates six entries with kinds 19–24. `confirm` has no page-7 implementation, so the fallback sets a notice and `PORT_FRONT_NOTICE`; `cancel` returns to page 6. This is menu visibility, not working networking or local DS communication. Do not advertise wireless multiplayer as available.

| Identifier | Meaning |
|---|---|
| `data_021599d0->page` | Page 7 while the Wireless submenu is open. |
| `page.entries[].kind` | Original action ID; there is no native handler for these IDs. |
| `notice_title`, `notice_page` | Placeholder message title and return page. |
| `screen` | `PORT_FRONT_NOTICE` for the fallback. |

Future work needs protocol/transport architecture, original behaviour evidence, save safety and deterministic multiplayer validation. Do not route these choices to local Versus as a silent substitute.

## Annotated code blocks

These source links identify the complete relevant block. Read the statements in order; the annotations explain the key locals, branches and invariants.

- [`MainMenu_BuildPage7` — lines 5–32](../../src/game/main/menus/main_menu_build_page7.c#L5-L32): `page` points to the current original-format page, `entries` to its six slots. Each `kind` is only an action ID. Building these entries does not supply a network transport.

## Source files and line references

- [`ports/runtime/frontend.c`](../../ports/runtime/frontend.c) — [function/state reference](source/ports__runtime__frontend.c.md)
- [`src/game/main/menus/main_menu_build_page7.c`](../../src/game/main/menus/main_menu_build_page7.c) — [function/state reference](source/src__game__main__menus__main_menu_build_page7.c.md)
- [`include/game/main_menu.h`](../../include/game/main_menu.h) — [function/state reference](source/include__game__main_menu.h.md)

## Tests and fixtures

These are validation entry points, not recorded test results. Some standalone sources need explicit compilation or inclusion in a test target; check CMake first.

- [`ports/tests/single_menu_checks.c`](../../ports/tests/single_menu_checks.c)
