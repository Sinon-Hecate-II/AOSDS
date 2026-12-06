# Advanced Orbital Strike DS

[Windows releases](https://github.com/Sinon-Hecate-II/AOSDS/releases)

![License: CC0-1.0](https://img.shields.io/badge/port%20code-CC0--1.0-blue) ![Platform: Windows x64](https://img.shields.io/badge/platform-Windows%20x64-0078d4) ![Status: release candidate](https://img.shields.io/badge/status-release%20candidate-orange)

**Advanced Orbital Strike DS (AOSDS)** is an unofficial native port of **Advance Wars: Dual Strike** for Windows, based on the [Advance Wars: Dual Strike decompilation project](https://github.com/sturmds/advance-wars-dual-strike-decomp). The goal is to bring the original game's systems to modern platforms by reusing its reconstructed code, not by recreating the game from scratch or running it in a Nintendo DS emulator.

Windows x64 is the current development and playable target. PlayStation Vita is a future target, not an available build.

> **Bring your own game.** No Nintendo DS ROM or extracted retail assets are supplied. The launcher prepares the game locally using your own matching AWRE (US/Australia) cartridge backup. This is an independent fan project, not affiliated with Nintendo or Intelligent Systems.

## Features and current status

| Feature | Status |
| --- | --- |
| Native Windows gameplay | Working in maintainer testing |
| Campaign and Normal Battle | Working in maintainer testing; campaign parity review continues |
| War Room, Survival and Combat | Implemented; mode-specific verification in contributor guides |
| DS Battle | Single and dual screen; complete linked-front retail verification pending |
| System Menu and Design Room | Implemented; see mode-specific guides |
| Wireless and Mods | Interface placeholders; no multiplayer/mod loading |
| Keyboard and controller bindings | Configurable; mapped SDL2 devices supported |
| Launcher and ROM-based setup | ROM-based preparation supported |
| Retail save import | Supported; coverage varies by save scenario |
| Original music and sound effects | Real-time SDAT playback; audio enabled by default |
| Single and dual screen layouts | Available; dual screen by default |
| PlayStation Vita | Planned |

The port uses the KH Days-derived real-time SDAT driver. The `awds-data-v15` cache contains locally prepared ROM-derived sequence and instrument data. The current development scope accepts audio and CPU behaviour; the exact packaged Windows build still requires release verification. See [audio driver](docs/native-audio-driver.md).

This source snapshot is a release candidate. A clean-machine test of the final embedded launcher remains a [release verification](docs/release-guide.md) task.

## Playing on Windows

To use a packaged Windows build:

1. Extract the Windows x64 ZIP to a writable folder. Keep the launcher, game executable and supplied DLLs together.
2. Open `awds_launcher.exe` and select **Set up game**.
3. Select your own matching `.nds` cartridge backup when prompted.
4. Allow setup to prepare the local graphics, game data and audio. Once ready, select **Play** to continue if setup does not start the game automatically.

The generated `awds-data-v15` folder is reused on subsequent runs. If the required cache is absent, select the ROM to prepare it locally. Existing saves are preserved. The self-contained launcher is designed to work offline, without Python, MSYS2 or separate audio utilities installed by players.

| Key | Action |
| --- | --- |
| Arrow keys | Move / select |
| Z / Space | Confirm (A) |
| Enter | Start |
| Tab | Swap screens |
| X | Back |
| M | Toggle mute |

Use **Options** in the launcher to configure keyboard/controller bindings, choose your display mode, open the dedicated screen layout editor, import a retail save, or check for updates. The project logo is embedded in the launcher and available offline. See [launcher interface](docs/launcher-interface.md). The optional GitHub updater checks once per 24 hours and replaces the launcher and game together; the default feed is the AOSDS GitHub repository, and updates are enabled in fresh builds. See [launcher updates](docs/launcher-updates.md). See the [player guide](docs/player-guide.md) for setup, controls, save handling and troubleshooting.

## Building from source

Internal `awds_launcher.exe`, `awds_battle_live.exe`, `AWDS_*` build options, `launcher.ini`, `awds-data-v15` and save filenames remain compatibility identifiers. Use a clean build directory after changes to build configuration or embedded resources; see [project naming](docs/project-branding.md).

You do not need a ROM to compile the Windows release targets. For development, use the MSYS2 **MINGW64** environment with GCC, CMake, Ninja, SDL2, Python, PyInstaller and PyYAML.

Follow the [complete Windows build instructions](docs/setup.md), including package installation and exact commands.

## Contributing

Bug fixes, native platform integration, original-behaviour parity and regression tests are welcome. Please read [CONTRIBUTING.md](CONTRIBUTING.md) and the [developer documentation](docs/contributors/README.md) before submitting changes. AI coding agents should also follow [AGENTS.md](AGENTS.md). Do not attach a ROM, extracted game data, personal saves or copyrighted game media to issues or pull requests.

- [Documentation index](docs/README.md)
- [Release notes and changelog](CHANGELOG.md)
- [Maintainer release guide](docs/release-guide.md)
- [Repository and release contents](docs/publication.md)
- [Dependencies and attribution](docs/release-licensing.md)

## Licence and credits

The project's own contributions use [CC0 1.0 Universal](LICENSE) where applicable, consistent with the upstream decompilation. Third-party components retain their own licences: the KH Days sound core uses MIT, SDL2 uses zlib, and the embedded Python runtime and other dependencies have separate terms.

### Projects and tools

- [Advance Wars: Dual Strike decompilation (sturmds)](https://github.com/sturmds/advance-wars-dual-strike-decomp) — upstream reconstructed game code.
- [Kingdom Hearts 358/2 Days decompilation](https://github.com/Yokimitsuro/khdays-decomp) and [KH Days native port](https://github.com/Yokimitsuro/khdays-port) — reference projects; the native sound core is adapted from the latter.
- [melonDS](https://melonds.kuribo64.net/) — retail behaviour and visual verification.
- [SDL2](https://www.libsdl.org/) — native display, audio output and controller input.
- [MSYS2](https://www.msys2.org/), [GCC](https://gcc.gnu.org/), [CMake](https://cmake.org/) and [Ninja](https://ninja-build.org/) — Windows build toolchain.
- [Python](https://www.python.org/), [PyInstaller](https://pyinstaller.org/) and [PyYAML](https://pyyaml.org/) — local asset extraction and embedded setup worker.

Thanks to the contributors and maintainers of these projects. Advance Wars: Dual Strike was developed by Intelligent Systems and published by Nintendo. See [NOTICE.md](NOTICE.md) and [third-party notices](third_party/licences/README.md) for details.
