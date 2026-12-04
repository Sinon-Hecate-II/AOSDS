# Sound Room

[Contributor guide index](README.md)

Unlocked via game flag 38. `sound_sequences` holds the original sequence order, and `sound_cos` maps each selection to a specific portrait or a group code. `sound_groups` contains a count followed by candidate CO IDs; group order is original overlay order, not army display order. A random/group portrait is chosen on selection, not each frame. Track request and actual audio channel status are distinct; channel levels are obtained through the host audio adapter.

| Identifier | Meaning |
|---|---|
| `sound_selected` | Selected track row/catalogue index. |
| `sound_co`, `sound_display_co`, `sound_slide` | Chosen portrait and animated display state. |
| `sound_page_row` | Preferred row within the eight-entry page when paging. The final entry (66) has a special sound request. |
| `sound_requested` | Sequence requested by the UI, distinct from portrait. |
| `sound_sequences`, `sound_cos`, `sound_groups` | Retail catalog, portrait/group mapping and group candidates. |

Follow `sound_open`, `sound_keys`, `sound_click`, `sound_draw` and `sound_room_music`. `port_front_music` dispatches the sound-room sequence; `port_sdl_music` submits it to the real-time driver. Test all 67 selections, locked entry, group portraits, transitions, mute and return to menu.

## Annotated code blocks

These source links identify the complete relevant block. Read the statements in order; the annotations explain the key locals, branches and invariants.

- [`sound_pick` — lines 30–34](../../ports/runtime/frontend_sound_room.inc.c#L30-L34): `index` chooses the retail sequence/portrait row. `co` may be a group selector; the group table resolves it when selected. Keep the random choice outside draw loops.
- [`sound_page` — line 50](../../ports/runtime/frontend_sound_room.inc.c#L50-L50): `page` wraps among nine pages; `index` adds the retained row. Clamp to 66 on the partial final page.
- [`sound_draw_meter` — line 63](../../ports/runtime/frontend_sound_room.inc.c#L63-L63): `ch` indexes 16 DS audio channels. `height` scales the channel level to ten steps and `tile` selects the meter graphic. These are display values, not mixer volume writes.

## Source files and line references

- [`ports/runtime/frontend_sound_room.inc.c`](../../ports/runtime/frontend_sound_room.inc.c) — [function/state reference](source/ports__runtime__frontend_sound_room.inc.c.md)
- [`ports/runtime/frontend.c`](../../ports/runtime/frontend.c) — [function/state reference](source/ports__runtime__frontend.c.md)
- [`ports/windows/sdl_runtime.c`](../../ports/windows/sdl_runtime.c) — [function/state reference](source/ports__windows__sdl_runtime.c.md)
- [`ports/audio_driver/driver_runtime.c`](../../ports/audio_driver/driver_runtime.c) — [function/state reference](source/ports__audio_driver__driver_runtime.c.md)

## Tests and fixtures

These are validation entry points, not recorded test results. Some standalone sources need explicit compilation or inclusion in a test target; check CMake first.

- [`ports/tools/verify_extra_rooms.py`](../../ports/tools/verify_extra_rooms.py)
- [`ports/audio_driver/runtime_checks.c`](../../ports/audio_driver/runtime_checks.c)
