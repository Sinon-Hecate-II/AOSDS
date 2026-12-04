# ROM assets, rendering and SDAT audio

[Contributor guide index](README.md)

The launcher extracts from a matching user-owned AWRE ROM locally. It prepares versioned data, including map/UI/presentation packs and a sound pack. The build may also generate code from reconstructed source tables; consult CMake for the exact dependencies. Source distribution should not include the ROM, extracted game art, sound data or user saves. Follow `ports/tools/setup_launcher_game.py` and `setup_native_assets.py` for orchestration; `prepare_native_*` and runtime `prepare_*.py` tools generate tables/pack data. Generated files under `build/gen` are inputs for native compilation; do not hand-edit them as a permanent source fix.

`read_file` uses `AWDS_FILES` or `extract/files`, bounds file sizes, and allocates a buffer. `load` checks exact expected size or decompresses with `port_lz77`; malformed/missing inputs must fail. `FrontBg` stores tile/map/palette buffers and format metadata. `sprite` and `port_text_bg` compose original graphics; RGB555 conversion happens in `colour`. Respect transparent indices, 4/8bpp formats, palettes, tile layout and clipping.

### Audio path
`port_front_music` selects sequence IDs from frontend state; battle/unit audio emits effect requests through native audio hooks. SDL `audio_play` routes requests into the KH Days-derived real-time SDAT driver, and `driver_mix` produces PCM for SDL's callback. `audio_device`, `use_driver`, `muted`, `audio_output`, `effect_output` in the SDL host track driver/device state and diagnostic output. `port_sdl_sound_channels` locks the audio device while reading channel state. `prepare_driver_data.py` creates local SDAT pack data. Preserve callback concurrency and driver locking. Use the real-time SDAT backend only.

For contributors: do not add extracted Nintendo resources to a patch or share test ROMs/saves. Use the original assets at runtime, document offsets and format assumptions, and verify screenshot crops at original DS colour precision when appropriate. Audio request resolution is not proof of audible or timing parity. See [native driver](../native-audio-driver.md), [setup](../setup.md), [publication](../publication.md) and [licensing](../release-licensing.md).

## Annotated code blocks

These source links identify the complete relevant block. Read the statements in order; the annotations explain the key locals, branches and invariants.

- [`load` — lines 189–199](../../ports/runtime/frontend.c#L189-L199): `data` is allocated input, `size` the input byte count, `written/used` are decompressor output/input consumption. Require exact expected output capacity. Free data on both success and failure.
- [`colour` — lines 200–203](../../ports/runtime/frontend.c#L200-L203): `v` is little-endian RGB555, `r/g/b` extract five-bit channels. The host scales each to 8 bits by `*255/31` and supplies alpha 0xff. Compare DS pixels at five-bit precision.
- [`driver_mix` — lines 83–89](../../ports/windows/sdl_runtime.c#L83-L89): The SDL audio callback writes PCM into the supplied stream. Its arguments describe the output buffer and byte size; do not perform file extraction or UI work inside the callback.

## Source files and line references

- [`ports/common/assets.c`](../../ports/common/assets.c) — [function/state reference](source/ports__common__assets.c.md)
- [`ports/common/compose.c`](../../ports/common/compose.c) — [function/state reference](source/ports__common__compose.c.md)
- [`ports/common/video.c`](../../ports/common/video.c) — [function/state reference](source/ports__common__video.c.md)
- [`ports/runtime/native_audio.h`](../../ports/runtime/native_audio.h) — [function/state reference](source/ports__runtime__native_audio.h.md)
- [`ports/runtime/unit_audio.c`](../../ports/runtime/unit_audio.c) — [function/state reference](source/ports__runtime__unit_audio.c.md)
- [`ports/audio_driver/driver_runtime.c`](../../ports/audio_driver/driver_runtime.c) — [function/state reference](source/ports__audio_driver__driver_runtime.c.md)
- [`ports/audio_driver/driver_stream.c`](../../ports/audio_driver/driver_stream.c) — [function/state reference](source/ports__audio_driver__driver_stream.c.md)
- [`ports/windows/sdl_runtime.c`](../../ports/windows/sdl_runtime.c) — [function/state reference](source/ports__windows__sdl_runtime.c.md)

## Tests and fixtures

These are validation entry points, not recorded test results. Some standalone sources need explicit compilation or inclusion in a test target; check CMake first.

- [`ports/tests/compose_checks.c`](../../ports/tests/compose_checks.c)
- [`ports/tests/render_check.c`](../../ports/tests/render_check.c)
- [`ports/audio_driver/runtime_checks.c`](../../ports/audio_driver/runtime_checks.c)
- [`ports/audio_driver/check_driver.py`](../../ports/audio_driver/check_driver.py)
