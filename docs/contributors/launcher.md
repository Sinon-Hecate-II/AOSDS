# Windows launcher and Mods placeholder

[Contributor guide index](README.md)

The Win32 launcher is separate from the game runtime. It owns setup, options, screen-layout preferences, artwork, update scheduling, save import and launching the game. The sidebar's Mods tab currently only renders a development notice; no loading, install or mod execution is enabled. Do not add a fake mod registry or alter save compatibility for the placeholder.

### Code landmarks
`launcher.c` contains window/message handling, navigation, paint and setup orchestration. `launcher_ui_layout.h` defines shared geometry and Mods notice. `PAGE_MODS`/`NAV_MODS` select the panel; active state and unsaved-options handling use the existing navigation logic. `launcher_setup_progress.h` parses setup progress; `launcher_save_import.h` handles import path rules; `screen_layout.h` contains screen geometry; `launcher_artwork.c` decodes the embedded logo resource; `launcher_update_schedule.h` and `ports/tools/launcher_update.py` implement update workflow. `launcher_changelog.h` holds the visible checkpoint version and assembles the embedded full changelog, distinct from `AWDS_RELEASE_VERSION` used for updater tags.

Keep setup validation, failure handling, path quoting, extraction progress and existing saves intact. Keep the supplied logo metadata-free; do not commit generated workers. Test portable helpers on Linux and live Win32 GUI on Windows; a Linux build of the game does not verify launcher compilation or rendering. See [launcher UI](../launcher-interface.md), [updates](../launcher-updates.md) and [release guide](../release-guide.md).

## Source files and line references

- [`ports/windows/launcher.c`](../../ports/windows/launcher.c) — [function/state reference](source/ports__windows__launcher.c.md)
- [`ports/windows/launcher_ui_layout.h`](../../ports/windows/launcher_ui_layout.h) — [function/state reference](source/ports__windows__launcher_ui_layout.h.md)
- [`ports/windows/launcher_changelog.h`](../../ports/windows/launcher_changelog.h) — [function/state reference](source/ports__windows__launcher_changelog.h.md)
- [`ports/windows/launcher_setup_progress.h`](../../ports/windows/launcher_setup_progress.h) — [function/state reference](source/ports__windows__launcher_setup_progress.h.md)
- [`ports/windows/launcher_save_import.h`](../../ports/windows/launcher_save_import.h) — [function/state reference](source/ports__windows__launcher_save_import.h.md)
- [`ports/windows/launcher_artwork.c`](../../ports/windows/launcher_artwork.c) — [function/state reference](source/ports__windows__launcher_artwork.c.md)
- [`ports/windows/launcher_update_schedule.h`](../../ports/windows/launcher_update_schedule.h) — [function/state reference](source/ports__windows__launcher_update_schedule.h.md)

## Tests and fixtures

These are validation entry points, not recorded test results. Some standalone sources need explicit compilation or inclusion in a test target; check CMake first.

- [`ports/tests/launcher_ui_checks.c`](../../ports/tests/launcher_ui_checks.c)
- [`ports/tests/launcher_setup_progress_checks.c`](../../ports/tests/launcher_setup_progress_checks.c)
- [`ports/tests/launcher_update_schedule_checks.c`](../../ports/tests/launcher_update_schedule_checks.c)
- [`ports/tests/test_launcher_update.py`](../../ports/tests/test_launcher_update.py)

## Input options

See [Keyboard and controller bindings](input-bindings.md) for the options page, saved/draft state, capture controls and SDL device detection.

## Home layout

`paint_home` renders the embedded logo banner, Quick Actions, game information, update status and full-width setup progress; `launcher_controls` contains the corresponding five Home action hitboxes. The sidebar destinations are unchanged. See [launcher interface](../launcher-interface.md).

## Scrollable changelog

`CHANGELOG_HISTORY` is a read-only multiline Win32 EDIT control in `PAGE_CHANGELOG`, positioned using the same scaled layout table as the buttons. Native word wrapping and `WS_VSCROLL` provide the scroll range and thumb. `show_page` focuses the viewer and resets the caret/scroll position when opening the page. `launcher_history_text` joins the generated lines with CRLF, returning a heap-owned string and its length excluding the terminator; `create_control` sets the text limit, verifies the whole string loaded and frees the temporary buffer. The read-only control uses the existing card brush through `WM_CTLCOLORSTATIC`.

The full history is embedded from `CHANGELOG.md` via [`generate_launcher_changelog.py`](../../ports/tools/generate_launcher_changelog.py). Regenerate after changing release notes; the contributor checker rejects stale output. No separate runtime Markdown file, ROM or network request is needed. All entries retain source order, including legacy release candidates. Mouse wheel, scrollbar, Page Up/Down, Ctrl+Home/End and text selection/copy use native edit navigation. See [launcher interface](../launcher-interface.md#changelog).
