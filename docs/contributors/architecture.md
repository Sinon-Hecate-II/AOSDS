# Architecture and runtime lifecycle

[Contributor guide index](README.md)

The project is a native host for reconstructed game routines, not an emulator. `src/` and `include/` hold original-game reconstruction; `ports/compat/` bridges DS-specific types/services; `ports/runtime/` adapts original game state to host rendering, input and saves; `ports/windows/` hosts SDL and the Win32 launcher. `ports/common/` decodes and composites assets. Generated native tables are built by scripts rather than checked in as extracted ROM data.

### Execution flow
1. Launcher validates/prepares the local asset cache and passes display/save settings to the game.
2. `battle_main.c` initialises host services, game state and frontend. `port_front_init` loads the native UI, presentation and map catalogues; failure is reported rather than silently treated as a completed setup.
3. SDL polls keyboard/pointer, `port_front_input` or `port_front_pointer` handles the active mode, and the host interprets `PortFrontLaunch` values (not arbitrary booleans).
4. `port_front_draw` produces the lower framebuffer and `port_front_draw_top` produces upper. In battle, `present_frame` routes battle views instead. The host composes/presents the resulting pixels; the task runtime drives original routines.
5. Suspend, results, return-to-menu and teardown are separate operations. Keep frontend selection distinct from the live battle state.

### Key state
| Identifier | Purpose |
|---|---|
| `runtime` | Host `PortTaskRuntime` instance in `battle_main.c`. |
| `pixels`, `upper_pixels` | Two 256×192 framebuffer buffers; not game state. |
| `screen` | Current frontend screen (`PortFrontScreen`). |
| `launch_pending` | Deferred launch action consumed by input dispatch; clear after consumption. |
| `loaded`, `draw_failed` | Frontend resource and render status. |
| `frame` | Frontend presentation counter used by animation logic. |
| `gGameFlagsMid`, `gGameFlagsHigh`, `gPlayRecords` | Original-layout unlock/record state, shared with retail save adapter. |

The `frontend_*.inc.c` fragments are included into `frontend.c` and share its static symbols. Do not compile them as independent translation units. Trace includes before changing static state. `AWDS_NATIVE` and `AWDS_RETAIL_AI_INTEGRATION` affect reconstructed/runtime integration. Exact unknown original symbols (`data_...`, `func_...`, `unk_...`) must not be renamed or assigned invented meanings without evidence.

## Source files and line references

- [`ports/windows/battle_main.c`](../../ports/windows/battle_main.c) — [function/state reference](source/ports__windows__battle_main.c.md)
- [`ports/runtime/frontend.c`](../../ports/runtime/frontend.c) — [function/state reference](source/ports__runtime__frontend.c.md)
- [`ports/runtime/frontend.h`](../../ports/runtime/frontend.h) — [function/state reference](source/ports__runtime__frontend.h.md)
- [`ports/runtime/task_runtime.c`](../../ports/runtime/task_runtime.c) — [function/state reference](source/ports__runtime__task_runtime.c.md)
- [`ports/runtime/native_startup.c`](../../ports/runtime/native_startup.c) — [function/state reference](source/ports__runtime__native_startup.c.md)
- [`ports/runtime/native_memory.c`](../../ports/runtime/native_memory.c) — [function/state reference](source/ports__runtime__native_memory.c.md)
- [`ports/runtime/native_presentation.c`](../../ports/runtime/native_presentation.c) — [function/state reference](source/ports__runtime__native_presentation.c.md)
- [`ports/runtime/native_data.c`](../../ports/runtime/native_data.c) — [function/state reference](source/ports__runtime__native_data.c.md)

## Tests and fixtures

These are validation entry points, not recorded test results. Some standalone sources need explicit compilation or inclusion in a test target; check CMake first.

- [`ports/tests/core_checks.c`](../../ports/tests/core_checks.c)
- [`ports/tests/task_checks.c`](../../ports/tests/task_checks.c)
- [`ports/tests/check_release_startup.py`](../../ports/tests/check_release_startup.py)
