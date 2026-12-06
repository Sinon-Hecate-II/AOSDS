# Windows player guide

This describes the self-contained Windows package. If you have a source ZIP instead, start with [building from source](setup.md).

## First launch

- Use a Windows x64 machine and a writable installation folder. Extract the ZIP before opening any executable.
- Keep `awds_launcher.exe`, `awds_battle_live.exe`, `SDL2.dll` and any other supplied runtime DLLs together.
- Open the launcher and select **Set up game**. When prompted, choose your own exact AWRE US/Australia `.nds` cartridge backup. Other region dumps, revisions or modified ROMs are not supported by the exact-image extractor. The expected hash is recorded in [`config/AWRE/rom.sha1`](../config/AWRE/rom.sha1).
- Let the first-run worker finish. It creates `awds-data-v15` locally, including real-time SDAT sound data. The embedded launcher starts the game automatically on successful setup; otherwise select **Play**.
- On subsequent launches, the local cache is reused. If the required cache is absent, select the ROM again; keep existing caches and saves. You do not need to select the ROM each time if setup has succeeded.

The embedded worker is intended to run offline, without end-user development tools installed. Final clean-machine testing remains outstanding. Do not share your ROM, generated cache or save files.

## Display and controls

In **Options**, select the display mode and choose **Edit screen layout** to arrange the displays. Choose **Back to options**, then **Save changes** to apply display and save-format preferences. Dual screen is the default; stacked, side-by-side and bottom-focus presets are available for layout configuration. Single-screen mode uses one 256×192 display. It starts on the bottom screen; press **Tab** to view the top screen and again to return. The combined single-screen Versus map selector disables screen swapping until you leave it; the lower CO setup is shared with dual-screen mode. Mouse/touch gestures are disabled when viewing the top screen. In linked Versus DS Battles, War Room and Campaign, the active battlefield is always shown on the lower view. Tab previews the upper view without issuing orders to the hidden map; return with Tab to play. When the turn advances to the other battlefield, the display automatically follows it. Linked battles require the retail AI build and the original map data, but not a dual-screen layout. The startup intro automatically shows the upper-screen animation and transitions into a combined one-screen title with the original logo flash.

| Key | Function |
| --- | --- |
| Arrow keys | Move cursor / select |
| Z / Space | A (confirm) |
| X | B (back) |
| C / Page Down | X |
| Y / Page Up | Y |
| Q / E | L / R |
| Enter / P | Start / Select |
| Tab | Swap screens |
| M | Toggle mute |

In Normal and Hard Campaign, press **Start (Enter by default)** during an eligible mission briefing or battlefield dialogue to skip the remaining eligible conversation. Protected story choices and tutorial text still require their usual input. The briefing stops at Terms before CO deployment; Start does not automatically launch the mission from the briefing. A continues to reveal and advance text normally.

Use **Options → Input bindings** to remap keyboard and controller actions, enable/disable controller input, or restore defaults. SDL-mapped controllers support D-pad, stick, buttons and triggers; see [bindings](contributors/input-bindings.md). Save changes to apply at the next launch.

For direct execution from the game folder:

```sh
./awds_battle_live.exe -ds
./awds_battle_live.exe -s
```

Run `./awds_battle_live.exe --help` for supported command-line options.

## Launcher branding

The built-in AOSDS logo and tactical background are available offline; no artwork configuration or image download is required.

## Retail saves

Back up your original save and any existing native progress before importing. Open **Options → Import retail save** and select a `.sav` or `.dsv` file. Check the selected save mode and confirmation carefully. The launcher checks whether the actual destination exists: a new import explicitly says no destination save exists, and only an existing file triggers a replacement warning. A game started in retail mode may have created a valid fresh save automatically. The launcher can replace `awds-retail.sav` in retail mode or `awds-imported.save` in native mode. The confirmation shows the source, full destination path and selected save format. On successful import, the selected save format is activated immediately (other unsaved options remain unchanged). If you select the existing active retail save, the launcher validates it without rewriting it. Failed imports display the diagnostic from `awds-import.log` when available.

Retail and native suspended games are not interchangeable in every case. If a specific import is rejected, retain the original save and inspect the diagnostic.

## Troubleshooting

| Problem | What to try |
| --- | --- |
| ROM rejected | Check the exact AWRE revision and file integrity; do not bypass validation. |
| Setup fails | Read `awds-setup.log` beside the launcher. Check write access and available disk space. |
| Game fails to start | Keep the supplied DLLs beside the game; inspect `awds-launch.log` and `awds-debug.log`. |
| No audio | Press M to check mute state; check that setup finished. If needed, use **Options → Prepare from ROM…** to generate fresh data. Back up local saves first. |
| Save import fails | Inspect `awds-import.log`; retain the original save. |

To check startup data from a terminal in the game folder:

```sh
./awds_battle_live.exe --check-data
```

A successful check validates native UI, startup and presentation data; it does not test every map, sound or gameplay mode. For bug reports, provide the release version, Windows version, steps and relevant redacted error text. Never upload your ROM, generated game data, personal save or unreviewed logs.

## Updates

Configured launchers check the official GitHub release feed at most once per 24 hours automatically. Use **Options → Check for updates** to refresh manually. Updates replace the launcher and game together without changing your locally generated assets or saves. See [launcher updates](launcher-updates.md) for offline and recovery behaviour. This feature still requires Windows end-to-end verification before public activation.
