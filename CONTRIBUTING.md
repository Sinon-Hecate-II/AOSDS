# Contributing to Advanced Orbital Strike DS

The goal is a native port of the existing game, retaining original behaviour and assets sourced locally from the player's cartridge backup. Prefer existing reconstructed routines and portable adapters over new approximations. Windows x64 is the current target; keep future platform compatibility in mind.

AI-assisted contributors should follow the repository-wide [AGENTS.md](AGENTS.md) instructions and review agent-generated changes against the same testing and publication standards as any other contribution.

## Getting started

1. Follow the [Windows build instructions](docs/setup.md). Compilation does not require a ROM.
2. Read the [contributor code guides](docs/contributors/README.md) for the mode or subsystem you plan to change, then make a focused branch.
3. Run the appropriate tests and document the results.
4. Review the staged diff for generated data, personal information and unrelated changes before opening a pull request.

| Directory | Purpose |
| --- | --- |
| `src/`, `include/` | Reconstructed game source and headers |
| `ports/common/`, `ports/compat/` | Portable services and native compatibility layer |
| `ports/runtime/` | Native runtime integration |
| `ports/windows/` | Windows launcher, game entry point and SDL2 host |
| `ports/tools/` | Local extraction, conversion and verification tools |
| `ports/tests/` | Regression checks |
| `config/AWRE/` | Exact-ROM verification and configuration metadata |

## Testing

A ROM-free CMake check on Linux with GCC, CMake and Ninja:

```sh
cmake -S . -B build/core -G Ninja -DAWDS_BUILD_SDL=OFF -DAWDS_BUILD_BATTLE=OFF -DAWDS_BUILD_LAUNCHER=OFF -DAWDS_BUILD_ROM_TESTS=OFF
cmake --build build/core
ctest --test-dir build/core --output-on-failure
```

A quick host-only check with GCC is `make -f ports/Makefile test`. For battle or UI changes, use the Windows build and local integration tests with your own matching AWRE dump. Report actual tested modes and any untested cases; do not describe a successful compilation as gameplay parity.

The [test-selection guide](docs/contributors/test-selection.md) maps CTest targets to their subsystems and distinguishes registered tests from standalone fixtures. The GitHub contributor-check workflow runs the ROM-free build and documentation validation; it does not certify retail parity.

## Changes and reports

Update the relevant contributor guide when you change a state field, menu route or subsystem contract. Regenerate the line-linked code reference with `python3 ports/tools/generate_contributor_reference.py`. Validate the links with `python3 ports/tools/check_contributor_docs.py`. Keep guides focused on current behaviour. Put release changes in CHANGELOG.md and retain raw historical test evidence privately; update current verification coverage without inventing results.

Identify the original function or behaviour for matching-code changes. Keep portable logic separate from platform services where possible. For issues, include the version/commit, operating system, reproducible steps, expected and actual behaviour, and relevant redacted diagnostics. For pull requests, explain scope, testing and any added dependencies or licence changes.

Never commit ROMs, extracted assets, rendered game audio, personal saves, private logs or local third-party binaries. Retain component attribution and licence notices. See [credits and notices](NOTICE.md) and [repository contents](docs/publication.md).
