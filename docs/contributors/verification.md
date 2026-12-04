# Contributor verification workflow

[Back to index](README.md)

## Build and test

See [test selection](test-selection.md) for registered CTest names, additional build flags, and the ROM-free CI scope.

Use [setup instructions](../setup.md) for supported Windows builds. A ROM-free baseline on Linux is:

```sh
cmake -S . -B build/core -G Ninja -DAWDS_BUILD_SDL=OFF -DAWDS_BUILD_BATTLE=OFF -DAWDS_BUILD_LAUNCHER=OFF -DAWDS_BUILD_ROM_TESTS=OFF
cmake --build build/core
ctest --test-dir build/core --output-on-failure
```

For the full native integration build, use locally prepared matching ROM assets, `AWDS_BUILD_BATTLE=ON`, `AWDS_RETAIL_AI_INTEGRATION=ON` and the supported compiler flags in [setup](../setup.md). `AWDS_EXTENDED_CHECKS` enables additional integration targets. Inspect `ctest --test-dir build/release -N` before choosing a test. Test names and source targets in `CMakeLists.txt` are authoritative; standalone capture/test C files aren't automatically registered. Do not run test writes against the original save. Linux native builds are development checks, not Windows release certification.

## Retail comparisons

1. Use your own matching AWRE ROM in melonDS. Copy a save into a disposable directory; never change the user's original save.
2. Record difficulty, mission/map, profile/unlock state, CO/skill choices, button inputs and frame phase. Reach the exact retail screen by playing or explicitly identify a synthetic fixture.
3. Capture the actual retail and native buffers at 256×192 each; match timing and palette phase. For single-screen menus, compare only the corresponding retail lower screen; the original game has no single-screen host mode.
4. Compare geometry, graphics, text, input, transitions and persistence. Keep screenshots for private verification; do not commit retail game captures.
5. Record exact test commands, result, known baseline failures, untested cases and differences. A successful compile is not proof of retail parity.

## Pull request checklist

- Explain expected retail behaviour and the observed bug; reference original functions and relevant adapter.
- Keep changes scoped and add regression tests where possible. Preserve unrelated menu/battle/save state.
- For save changes, check other profiles/modes, reload and original retail compatibility.
- For visual changes, compare correct display, state and animation phase.
- Update the corresponding guide if function/variable semantics change, regenerate source references, and update changelog and launcher checkpoint version when publishing a checkpoint. Keep semantic updater version independent.
- Review the diff and exclude ROMs, extracted assets, personal saves, generated build directories, private logs and third-party binaries. See [publication](../publication.md).

## Verification gaps

Campaign and DS Battle are the active retail accuracy priorities; see the [campaign coverage matrix](../campaign-verification.md). The maintainer accepts CPU AI, audio, save compatibility and other established systems for current development scope: avoid changing them without a reproduced defect. Exact campaign portrait/cursor timing, Hard equipped-slot comparison, later mission/tag restrictions and complete linked-front DS Battle parity still need targeted verification. Earlier automated save-map/save-resume and unit-deletion assertions are not reclassified as fixed without a fresh result. Clean Windows package and live launcher verification remain release checks, distinct from successful maintainer gameplay testing.
