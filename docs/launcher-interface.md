# Launcher interface

The Win32/GDI dashboard uses a 1200×760 logical client, scaled to the desktop work area. Sidebar destinations are Home, Play, Options, Mods and About. Home contains the project logo banner, Quick Actions, game information, update status and full-width preparation progress. All Home Quick Actions, including View Project on GitHub, use centred captions with left-side icons. The sidebar and banner have no decorative star. Play invokes the ROM setup/game launch operation. Options provides layout, save import, bindings and gameplay settings; navigation warns before discarding unsaved changes. Mods displays “This feature is currently in development.” It has no mod loader.

## Setup progress

`@@AWDS_PROGRESS@@` UTF-8 records are read using shared Win32 file access on 250 ms polls. Partial records are retained; malformed and regressive records are ignored. Progress measures preparation stages, not elapsed time. No cancellation is offered during extraction. A complete installation shows 100%; a failed worker offers a retry. Use `awds-setup.log` for diagnostics.

## Changelog

Home → View Changelog shows the complete embedded `CHANGELOG.md` in a read-only word-wrapped panel. Wheel, scrollbar, Page Up/Down and Ctrl+Home/End navigate; text can be selected and copied. Back remains outside the viewport. Regenerate embedded history with `python3 ports/tools/generate_launcher_changelog.py` after changing the changelog.

## Artwork

The launcher embeds the transparent project logo from [`ports/windows/assets/aosds-logo.png`](../ports/windows/assets/aosds-logo.png) as a Windows resource. CMake makes the resource depend on the PNG so edits trigger a rebuild. `launcher_artwork_load` decodes the resource using WIC into premultiplied BGRA, and `draw_art` alpha-blends it within the existing logo rectangle, preserving its aspect ratio. The blue tactical background and fallback text are drawn locally. No external artwork requests or artwork settings are used; older artwork preferences are ignored.

## Configurable controls

See [keyboard and controller bindings](contributors/input-bindings.md).

## Optional gameplay rule: Free transport

Options → Gameplay rules → Free transport defaults to Off (including installations with an existing launcher.ini and no Gameplay section). Save changes persists the choice to `[Gameplay] FreeTransport=0` or `1` in the launcher settings and passes `AWDS_FREE_TRANSPORT=0` or `1` to the game at the next launch. Launching the game directly with the variable unset keeps the retail rule. The rule applies to human-controlled units in the turn-based battle engine; Combat's separate arena and retail CPU AI are unchanged.

With the option On, a stationary Drop command preserves the transport's current acted state. Move+Drop still consumes the transport's normal movement/action. A transport that has already acted can be selected to open a Drop-only menu, but cannot move, fire, repair, supply or wait again. Each legal cargo drop can be done separately, including both slots of a two-cargo transport. Loading already uses only the passenger's action and can target an acted carrier; passengers retain normal readiness, capacity and terrain restrictions. A discharged passenger cannot act again that turn. Paralysed carriers do not gain a free drop. Selecting Off restores the retail rule.

The setting is not part of the retail or native save layout. A resumed battle uses the active launcher setting; changing the setting requires restarting the game. If sharing a retail save with melonDS, the original game always uses its own retail rules. This is an intentional non-retail gameplay option, not a retail accuracy fix.

## Verification

See [launcher contributor guide](contributors/launcher.md) for source and tests. Verify the exact Windows build at multiple DPI settings: first-run setup and progress, navigation/focus, layout editing, bindings, save import, changelog scrolling, embedded logo rendering, and updater recovery. Portable geometry tests do not establish live Win32 rendering.
