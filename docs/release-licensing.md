# Dependencies and attribution

This inventory describes the components used by the native Windows build and embedded setup worker. Record the exact versions and notices from the toolchain used for the package.

| Component | Licence / reference | Purpose |
|---|---|---|
| Upstream decompilation and port contributions | Inherited CC0-1.0 | Reconstructed game code and native adapters. |
| KH Days sound core | MIT; [sound core](../third_party/khdays-sound/README.md) | Real-time SDAT sequence playback and mixing. |
| SDL2 | [zlib](https://www.libsdl.org/license.php) | Native display, audio output and controller input. |
| Python | [PSF and bundled component licences](https://docs.python.org/3/license.html) | Local ROM asset preparation and launcher worker. |
| PyInstaller | [GPL with bootloader exception and component terms](https://pyinstaller.org/en/stable/license.html) | Packages the setup worker. |
| PyYAML / LibYAML | [MIT](https://github.com/yaml/pyyaml) | Extraction configuration parsing. |
| MinGW runtime and other DLLs | [MSYS2 package recipes](https://github.com/msys2/MINGW-packages) | Native toolchain/runtime dependencies. |

Use [the dependency collector](licence-evidence.md) to inventory the final executables, worker and DLLs. Keep original component copyright and licence texts with the package, along with any applicable source materials. See [NOTICE](../NOTICE.md) and [third-party notices](../third_party/licences/README.md).
