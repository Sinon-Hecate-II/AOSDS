# Advanced Orbital Strike DS (AOSDS)

Advanced Orbital Strike DS is an unofficial native port of Advance Wars: Dual Strike, based on the original reconstructed game code. Retail title-screen graphics and game content remain original.

## Public names and compatibility

| Surface | Name |
| --- | --- |
| Launcher, game window, Windows product metadata | Advanced Orbital Strike DS |
| Suggested public repository slug | AOSDS |
| Windows release asset | `AOSDS-Windows-x64.zip` |
| Private candidate | `AOSDS-Windows-x64-CANDIDATE.zip` |
| Internal executable names | `awds_launcher.exe`, `awds_battle_live.exe` |
| Build options and runtime identifiers | `AWDS_*` |
| Settings, saves and extracted cache | Existing filenames and `awds-data-v15` |

The updater defaults to `Sinon-Hecate-II/AOSDS` and can be overridden via `AWDS_UPDATE_REPO`. Keep the release asset name consistent with the packaging script and updater. The default stable release tag follows the visible development version.

## Artwork

The supplied project logo is bundled as a metadata-free transparent PNG at [`ports/windows/assets/aosds-logo.png`](../ports/windows/assets/aosds-logo.png). It is embedded into the launcher executable and drawn in the existing logo area over the built-in background. No external image download or saved artwork URL is needed. The retail game title screen remains unchanged.

The Windows game executable has its own application icon, embedded from [`aosds-game-icon.ico`](../ports/windows/assets/aosds-game-icon.ico) by [`game_icon.rc.in`](../ports/windows/game_icon.rc.in). The metadata-free [`aosds-game-icon.png`](../ports/windows/assets/aosds-game-icon.png) is the source artwork. The ICO has square, transparent 16, 24, 32, 48, 64, 128 and 256 pixel variants. It is compiled into `awds_battle_live.exe` only; no external icon file is needed at runtime. Verify the game icon in Windows Explorer after building.

## Clean builds and verification

Back up any user data inside the build directory before removing it. Use a fresh build directory when rebuilding the launcher and embedded setup worker. See [Windows setup](setup.md), [release guide](release-guide.md) and [updater](launcher-updates.md). Version resources are generated from the checkpoint version in `ports/windows/launcher_changelog.h`; the default updater release tag is derived from the same checkpoint. Verify the Windows file Properties → Details product name and visible launcher/game titles on a Windows build. Verify existing settings, saves and v15 cache remain usable; a valid v15 cache does not require re-extraction.
