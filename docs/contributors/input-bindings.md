# Keyboard and controller bindings

[Contributor index](README.md) · [Launcher](launcher.md) · [Display/input](display-input.md)

## Using the launcher

Open **Options → Input bindings**. Click a keyboard or controller assignment, then press the intended physical key or one mapped controller button/stick direction/trigger. Escape cancels capture (and remains the game quit key); M remains mute. Controller capture requires a neutral state before accepting one input; chords/diagonals are not accepted. Selecting an already assigned primary input exchanges the two assignments. Restore defaults resets both columns; Controller On/Off enables/disables controller input in-game. Back to options retains the draft; **Save changes** writes it to `launcher.ini` and applies it to the next launch. Cancel discards changes. The keyboard and mouse still work without SDL controller support.

| DS action | Keyboard default | Mapped controller default (Xbox labels) |
| --- | --- | --- |
| A | Z / Space | A |
| B | X | B |
| X | C / Page Down | X |
| Y | Y / Page Up | Y |
| D-pad | Arrow keys | D-pad or left stick |
| L / R | Q / E | LB / RB |
| Start / Select | Enter / P | Start / Back |
| Swap screens (single screen only) | Tab | Right-stick click (R3) |

Alternate keys/stick directions remain active only while the corresponding primary is unchanged and the alternate isn't explicitly assigned to another action. Controller face buttons use SDL's Xbox-style labels (A/Cross etc.), not the physical Nintendo lettering. Defaults and remapping remain host-side; no save migration is required.

## Compatibility and limitations

The existing SDL2 runtime exposes the GameController API. Its normalized controller mappings support Windows XInput devices, many mapped DirectInput and HID controllers, including PlayStation and Switch-style devices, and compatible virtual controllers presented by Steam Input. Device detection depends on the installed SDL2 build, OS, driver and connection method. USB/Bluetooth connections are handled by the OS/SDL, not a new launcher pairing service. Only the first available mapped controller is opened; it is released when unplugged and another mapped device can be acquired. Unmapped joysticks require a valid SDL mapping (e.g. `SDL_GAMECONTROLLERCONFIG`); raw arbitrary axes/buttons are not yet supported. See [SDL2 mapping documentation](https://wiki.libsdl.org/SDL2/SDL_GameControllerAddMapping). No extra third-party library is bundled. Keyboard input remains available when controller initialization fails. Physical Windows devices and live launcher GUI rendering require separate verification.

## Architecture and invariants

| Identifier | Purpose |
| --- | --- |
| `InputBindings.key[INPUT_COUNT]` | Physical SDL scancode per DS/host action. |
| `InputBindings.pad[INPUT_COUNT]` | Standardized button ID or digital axis direction. |
| `controller_enabled` | Host-only setting, independent of DS save data. |
| `INPUT_SWAP` | Host-only action, excluded from the twelve DS key bits. |
| `saved_input`, `draft_input` | Committed launcher preferences and editable copy. |
| `capture_id`, `capture_neutral` | Binding control currently listening and controller neutral-state gate. |
| `AWDS_INPUT_BINDINGS` | Versioned comma-separated launch environment string, parsed atomically; malformed input falls back to defaults. |
| `pad`, `ready`, `last` | SDL controller handle, post-connect neutral gate and last digital state for axis hysteresis. |
| `pad_swap_held`, `pad_focused` | Track rising edge and focus for the controller's screen swap; ignored during intro or dual-screen mode. |

- [`input_bindings.h`](../../ports/common/input_bindings.h): validates and serializes assignments, swaps conflicts, merges keyboard/controller input and maps actions 0–11 to the original DS bits. Stick/trigger directions activate at 16384 (50% of axis range), release below 12288 (37.5%). No gameplay code should consume SDL enums directly.
- [`controller_input.c`](../../ports/windows/controller_input.c): dynamically loads SDL symbols, initializes only the controller subsystem, polls one mapped device, closes it on detach and requires a release after connection. Launcher polls while the bindings page is open; the game uses its existing SDL event loop. No new dependency on SDL headers or static SDL libraries.
- [`launcher.c`](../../ports/windows/launcher.c): Win32 Set-1 scan code translation, two-column capture UI, `[Input] Bindings` INI storage, draft/discard handling and environment handoff to child process. Settings are separate from game saves. Physical keyboard layout labels come from Win32.
- [`sdl_runtime.c`](../../ports/windows/sdl_runtime.c): converts configured input to held DS bits, retains pointer hit-testing and host shortcuts, performs edge-triggered screen swap only outside intro/dual-screen mode. Do not pass the swap bit into game logic. Controller input is gated by game window focus.

## Verification

- `input_bindings_and_controller_mapping`: ROM-free defaults, round-trip, malformed settings, reserved inputs, conflict exchange, aliases, DS bit mapping, controller on/off, axis thresholds.
- `launcher_ui_geometry`: all new controls fit the existing options and binding pages and have unique IDs.
- `native_sdl_virtual_controller`: Linux full-build CTest; skips if SDL2 virtual joystick API is unavailable or a real joystick is attached. Tests virtual device buttons, axes, unplug/reconnect and neutral gating. This is not a Windows XInput or DirectInput test.
- Windows acceptance: build launcher/game, remap keyboard + controller inputs, save/reopen options, cancel a draft, launch single and dual screen, verify swap, mouse and controller controls, unplug/replug physical Xbox and PlayStation controllers. Check mapped DirectInput/Steam Input if available. Verify no change to retail saves and no double triggers.
