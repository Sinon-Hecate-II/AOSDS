# Windows x64 source build

Use MSYS2 **MINGW64**, not MSYS or UCRT64. Install dependencies:

```sh
pacman -S --needed mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake mingw-w64-x86_64-ninja mingw-w64-x86_64-SDL2 mingw-w64-x86_64-python mingw-w64-x86_64-pyinstaller mingw-w64-x86_64-python-yaml
```

Verify `python -m PyInstaller --version` and `python -c "import yaml"`. A ROM is not required for compilation. The embedded worker prepares original assets and real-time SDAT audio locally.

## Configure and build

Use a clean build directory after changes to CMake or embedded worker resources. Back up any saves, local cache and `launcher.ini` inside the old build folder before removing it; a fresh directory is safer.

```sh
cmake -S . -B build/release -G Ninja \
  -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_FLAGS="-mno-ms-bitfields" \
  -DAWDS_BUILD_SDL=OFF -DAWDS_BUILD_BATTLE=ON \
  -DAWDS_BUILD_LAUNCHER=ON -DAWDS_EMBED_AUDIO_WORKER=ON \
  -DAWDS_RETAIL_AI_INTEGRATION=ON -DAWDS_EXTENDED_CHECKS=OFF
cmake --build build/release --target awds_battle_live awds_launcher --parallel
cp /mingw64/bin/SDL2.dll build/release/
cd build/release
./awds_launcher.exe
```

Keep both executables and their dependent DLLs together. Supply your own matching AWRE ROM on first launch. The launcher creates `awds-data-v15`; valid caches are reused. If setup fails, inspect `awds-setup.log`; if it reaches completion but launch fails, inspect `awds-launch.log`, `awds-debug.log` and run `./awds_battle_live.exe --check-data`. If necessary rebuild in a fresh directory before retrying extraction. Preserve saves and existing caches; rename an incomplete cache rather than deleting it without a backup.

See the [player guide](player-guide.md), [developer verification](contributors/verification.md) and [release guide](release-guide.md). See [dependency inventory](release-licensing.md) for release packaging.
