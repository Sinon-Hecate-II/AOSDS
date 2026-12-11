# Display, intro and input

[Contributor guide index](README.md)

The game renders two 256×192 logical buffers independently. `sdl_runtime.c` composes them into a dual layout or displays one physical view. The single-screen default is lower; the configured screen-swap binding (Tab by default) is an edge-triggered host toggle and does not change DS input state or active game mode. `port_front_screen_swap_allowed` supplies the screen policy; `port_sdl_set_swap_allowed` forces the lower view when entering the combined Versus or War Room map selector and blocks both keyboard and controller swap edges until leaving it. For single-screen linked Versus, War Room and Campaign (including linked deployment), the host follows the current playable front and suppresses DS inputs while viewing the upper screen; it waits for button release when returning. The pure host policy in `ports/windows/linked_display.h` is covered by `native_linked_display_policy`; it does not alter turn order. Both configured swap bindings use `port_sdl_request_screen_swap`, which cancels pointer gestures. During the boot sequence `port_sdl_intro_view` temporarily selects upper content, then the adapted title is presented in the single lower view. Mouse/touch coordinate mapping must reject upper-only view and account for layout and window scale.

| Identifier | Meaning |
|---|---|
| `dual_screen`, `single_upper`, `intro_view` | SDL display configuration, manual upper toggle and automatic intro override. |
| `screen_layout`, `screen_bounds` | Logical layout and coordinate bounds for host hit-testing. |
| `upper_pixels`, `display_pixels` | Host copy of upper and combined framebuffer. |
| `pointer_events[128]`, `pointer_read`, `pointer_count`, `pointer_held` | Pointer event queue state. |
| `frame_pacer`, `intro_clock` | Timing and intro-step scheduling state. |
| `intro_enabled`, `boot_presented`, `intro_steps` | Frontend intro enable, presentation state and requested catch-up steps. |
| `title_entry_engaged`, `title_entry_skipped`, `title_entry_age` | Title intro state and age. |
| `logo`, `logo_palette`, `prompt_tiles`, `prompt_map`, `prompt_palette` | Original logo and Touch to Start resources. |

`port_sdl_poll` polls host events; `port_sdl_bottom_point` converts/rejects pointer locations; `port_sdl_present` chooses the framebuffer composition. `port_front_intro_steps` allows bounded time catch-up; original boot scenes use `boot_sequence.c` and `intro_original/`. `title_prompt_draw` composites the original prompt, while `title_draw` handles the single-screen composition and dual screen backgrounds. Preserve title flash and sound timing; keep main menu geometry identical between modes.

## Annotated code blocks

These source links identify the complete relevant block. Read the statements in order; the annotations explain the key locals, branches and invariants.

- [`port_sdl_bottom_point` — lines 74–77](../../ports/windows/sdl_runtime.c#L74-L77): `x/y` are mutable host pointer coordinates. The display-mode check rejects upper-only single-screen interaction; layout conversion must produce valid lower-screen coordinates before the game handles touch.
- [`port_sdl_poll` — lines 227–268](../../ports/windows/sdl_runtime.c#L227-L268): The SDL event path translates host input and tracks pointer events separately from DS button state. Screen-swap handling belongs here, not in original menu code.
- [`port_sdl_present` — lines 275–285](../../ports/windows/sdl_runtime.c#L275-L285): The input pointer identifies the lower buffer. Upper pixels are supplied separately; display mode and intro/manual upper state decide which buffer is presented. No rule logic belongs in this function.

## Source files and line references

- [`ports/windows/sdl_runtime.c`](../../ports/windows/sdl_runtime.c) — [function/state reference](source/ports__windows__sdl_runtime.c.md)
- [`ports/windows/screen_layout.h`](../../ports/windows/screen_layout.h) — [function/state reference](source/ports__windows__screen_layout.h.md)
- [`ports/windows/frame_pacing.h`](../../ports/windows/frame_pacing.h) — [function/state reference](source/ports__windows__frame_pacing.h.md)
- [`ports/windows/battle_main.c`](../../ports/windows/battle_main.c) — [function/state reference](source/ports__windows__battle_main.c.md)
- [`ports/runtime/host_input.c`](../../ports/runtime/host_input.c) — [function/state reference](source/ports__runtime__host_input.c.md)
- [`ports/runtime/pointer_input.h`](../../ports/runtime/pointer_input.h) — [function/state reference](source/ports__runtime__pointer_input.h.md)
- [`ports/runtime/boot_sequence.c`](../../ports/runtime/boot_sequence.c) — [function/state reference](source/ports__runtime__boot_sequence.c.md)
- [`ports/runtime/boot_display.c`](../../ports/runtime/boot_display.c) — [function/state reference](source/ports__runtime__boot_display.c.md)
- [`ports/runtime/boot_logos.c`](../../ports/runtime/boot_logos.c) — [function/state reference](source/ports__runtime__boot_logos.c.md)
- [`ports/runtime/intro_original/bridge.c`](../../ports/runtime/intro_original/bridge.c) — [function/state reference](source/ports__runtime__intro_original__bridge.c.md)

## Tests and fixtures

These are validation entry points, not recorded test results. Some standalone sources need explicit compilation or inclusion in a test target; check CMake first.

- [`ports/tests/single_menu_checks.c`](../../ports/tests/single_menu_checks.c)
- [`ports/tests/boot_sequence_checks.inc.c`](../../ports/tests/boot_sequence_checks.inc.c)
- [`ports/tests/boot_original_checks.inc.c`](../../ports/tests/boot_original_checks.inc.c)
- [`ports/tests/check_sdl_runtime.py`](../../ports/tests/check_sdl_runtime.py)

## Configurable host input

See [Keyboard and controller bindings](input-bindings.md). Both keyboard and mapped SDL controller inputs are translated into the same held DS key bits, without changing game-side input logic. The swap action is separately edge-triggered.
