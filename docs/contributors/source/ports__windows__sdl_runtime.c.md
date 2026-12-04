# `ports/windows/sdl_runtime.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/windows/sdl_runtime.c) · 275 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `unsigned port_sdl_intro_steps(int music_backed)` | [50](../../../ports/windows/sdl_runtime.c#L50) | `port_intro_clock_steps`, `sdl_fn_GetPerformanceCounter`, `sdl_fn_GetPerformanceFrequency` |
| `int port_sdl_display_mode(int dual)` | [59](../../../ports/windows/sdl_runtime.c#L59) | — |
| `int port_sdl_dual(void)` | [60](../../../ports/windows/sdl_runtime.c#L60) | — |
| `void port_sdl_intro_view(int active)` | [61–64](../../../ports/windows/sdl_runtime.c#L61-L64) | — |
| `int port_sdl_showing_upper(void)` | [65](../../../ports/windows/sdl_runtime.c#L65) | — |
| `const uint32_t *port_sdl_visible_pixels(const uint32_t *bottom)` | [66](../../../ports/windows/sdl_runtime.c#L66) | `port_sdl_showing_upper` |
| `void port_sdl_upper(const uint32_t *pixels)` | [67](../../../ports/windows/sdl_runtime.c#L67) | `memcpy` |
| `int port_sdl_bottom_point(int *x,int *y)` | [68–71](../../../ports/windows/sdl_runtime.c#L68-L71) | `port_sdl_showing_upper`, `screen_layout_touch` |
| `static void driver_mix(void *unused,uint8_t *stream,int bytes)` | [83–89](../../../ports/windows/sdl_runtime.c#L83-L89) | `memset`, `awds_driver_runtime_mix`, `awds_driver_runtime_effect_active` |
| `static void audio_play(uint32_t id,int kind)` | [90–93](../../../ports/windows/sdl_runtime.c#L90-L93) | `sdl_fn_LockAudioDevice`, `awds_driver_runtime_request`, `sdl_fn_UnlockAudioDevice` |
| `void port_sdl_music(uint32_t id)` | [94](../../../ports/windows/sdl_runtime.c#L94) | `audio_play` |
| `uint16_t port_sdl_sound_channels(uint8_t levels[16])` | [95](../../../ports/windows/sdl_runtime.c#L95) | `memset`, `sdl_fn_LockAudioDevice`, `awds_driver_channels`, `sdl_fn_UnlockAudioDevice` |
| `void port_sdl_effect(uint32_t id)` | [96](../../../ports/windows/sdl_runtime.c#L96) | `audio_play` |
| `int port_sdl_using_driver(void)` | [97](../../../ports/windows/sdl_runtime.c#L97) | — |
| `unsigned port_sdl_driver_missing(void)` | [98–100](../../../ports/windows/sdl_runtime.c#L98-L100) | `sdl_fn_LockAudioDevice`, `awds_driver_runtime_missing`, `sdl_fn_UnlockAudioDevice` |
| `static const char *audio_pack_path(void)` | [101–104](../../../ports/windows/sdl_runtime.c#L101-L104) | `getenv` |
| `int port_sdl_check_sound_pack(void)` | [105–109](../../../ports/windows/sdl_runtime.c#L105-L109) | `audio_pack_path`, `awds_driver_open`, `fprintf`, `awds_driver_close` |
| `unsigned port_sdl_effect_output(void)` | [110](../../../ports/windows/sdl_runtime.c#L110) | `sdl_fn_LockAudioDevice`, `sdl_fn_UnlockAudioDevice` |
| `unsigned port_sdl_audio_output(void)` | [111–113](../../../ports/windows/sdl_runtime.c#L111-L113) | `sdl_fn_LockAudioDevice`, `sdl_fn_UnlockAudioDevice` |
| `static void queue_pointer(PortPointerPhase phase,int x,int y)` | [118–133](../../../ports/windows/sdl_runtime.c#L118-L133) | `port_sdl_bottom_point` |
| `const char *port_sdl_error(void)` | [144](../../../ports/windows/sdl_runtime.c#L144) | — |
| `void port_sdl_close(void)` | [145–157](../../../ports/windows/sdl_runtime.c#L145-L157) | `controller_close`, `port_audio_set_sink`, `sdl_fn_CloseAudioDevice`, `fprintf`, `awds_driver_runtime_requests`, `awds_driver_runtime_missing`, `awds_driver_runtime_close`, `sdl_fn_DestroyTexture`, `sdl_fn_DestroyRenderer`, `sdl_fn_DestroyWindow`, `sdl_fn_Quit`, `CLOSE` |
| `int port_sdl_open(const char *title)` | [158–209](../../../ports/windows/sdl_runtime.c#L158-L209) | `input_defaults`, `input_parse`, `getenv`, `screen_layout_preset`, `screen_layout_parse`, `screen_layout_bounds`, `OPEN`, `LOAD`, `sdl_fn_SetMainReady`, `sdl_fn_Init`, `controller_open`, `fprintf`, `sdl_fn_CreateWindow`, `sdl_fn_CreateRenderer`, `sdl_fn_RenderSetLogicalSize`, `sdl_fn_SetHint`, `sdl_fn_CreateTexture`, `audio_pack_path` |
| `void port_sdl_title(const char *title)` | [210](../../../ports/windows/sdl_runtime.c#L210) | `sdl_fn_SetWindowTitle` |
| `int port_sdl_poll(uint16_t *buttons)` | [211–258](../../../ports/windows/sdl_runtime.c#L211-L258) | `sdl_fn_PollEvent`, `queue_pointer`, `sdl_fn_GetKeyboardState`, `input_key_down`, `sdl_fn_LockAudioDevice`, `sdl_fn_UnlockAudioDevice`, `controller_poll`, `sdl_fn_GetKeyboardFocus`, `input_pad_action`, `input_ds_bits` |
| `int port_sdl_take_pointer(PortPointerEvent *event)` | [259–264](../../../ports/windows/sdl_runtime.c#L259-L264) | — |
| `int port_sdl_present(const uint32_t *pixels)` | [265–275](../../../ports/windows/sdl_runtime.c#L265-L275) | `memcpy`, `port_sdl_visible_pixels`, `sdl_fn_UpdateTexture`, `sdl_fn_RenderClear`, `sdl_fn_RenderCopy`, `sdl_fn_RenderPresent`, `port_frame_pacer_wait`, `sdl_fn_GetPerformanceCounter`, `sdl_fn_Delay` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static int use_driver` | [15](../../../ports/windows/sdl_runtime.c#L15) | `static int use_driver;` |
| `static HMODULE library` | [18](../../../ports/windows/sdl_runtime.c#L18) | `static HMODULE library;` |
| `static void *library` | [25](../../../ports/windows/sdl_runtime.c#L25) | `static void *library;` |
| `static PortFramePacer frame_pacer` | [48](../../../ports/windows/sdl_runtime.c#L48) | `static PortFramePacer frame_pacer;` |
| `static PortIntroClock intro_clock` | [49](../../../ports/windows/sdl_runtime.c#L49) | `static PortIntroClock intro_clock;` |
| `static void *window` | [51](../../../ports/windows/sdl_runtime.c#L51) | `static void *window,*renderer,*texture;` |
| `static int dual_screen` | [52](../../../ports/windows/sdl_runtime.c#L52) | `static int dual_screen=1, single_upper, intro_view;` |
| `static InputBindings bindings` | [53](../../../ports/windows/sdl_runtime.c#L53) | `static InputBindings bindings;` |
| `static int pad_swap_held` | [54](../../../ports/windows/sdl_runtime.c#L54) | `static int pad_swap_held, pad_focused;` |
| `static ScreenLayout screen_layout` | [56](../../../ports/windows/sdl_runtime.c#L56) | `static ScreenLayout screen_layout;` |
| `static ScreenRect screen_bounds` | [57](../../../ports/windows/sdl_runtime.c#L57) | `static ScreenRect screen_bounds;` |
| `static uint32_t upper_pixels[256*192]` | [58](../../../ports/windows/sdl_runtime.c#L58) | `static uint32_t upper_pixels[256*192],display_pixels[256*384];` |
| `static uint32_t audio_device` | [82](../../../ports/windows/sdl_runtime.c#L82) | `static uint32_t audio_device;static unsigned audio_output,effect_output;static int muted,m_key;` |
| `static unsigned audio_output` | [82](../../../ports/windows/sdl_runtime.c#L82) | `static unsigned audio_output,effect_output;static int muted,m_key;` |
| `static int muted` | [82](../../../ports/windows/sdl_runtime.c#L82) | `static int muted,m_key;` |
| `static PortPointerEvent pointer_events[128]` | [114](../../../ports/windows/sdl_runtime.c#L114) | `static PortPointerEvent pointer_events[128];` |
| `static unsigned pointer_read` | [115](../../../ports/windows/sdl_runtime.c#L115) | `static unsigned pointer_read,pointer_count;` |
| `static int pointer_held` | [116](../../../ports/windows/sdl_runtime.c#L116) | `static int pointer_held;` |
| `static const char *failure` | [136](../../../ports/windows/sdl_runtime.c#L136) | `static const char *failure="SDL2 runtime is unavailable";` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `driver_mix` ([83–89](../../../ports/windows/sdl_runtime.c#L83-L89)): `int effects` ([86](../../../ports/windows/sdl_runtime.c#L86))
- `port_sdl_sound_channels` ([95](../../../ports/windows/sdl_runtime.c#L95)): `uint16_t mask` ([95](../../../ports/windows/sdl_runtime.c#L95))
- `port_sdl_driver_missing` ([98–100](../../../ports/windows/sdl_runtime.c#L98-L100)): `unsigned n` ([99](../../../ports/windows/sdl_runtime.c#L99))
- `audio_pack_path` ([101–104](../../../ports/windows/sdl_runtime.c#L101-L104)): `const char *pack` ([102](../../../ports/windows/sdl_runtime.c#L102))
- `port_sdl_check_sound_pack` ([105–109](../../../ports/windows/sdl_runtime.c#L105-L109)): `const char *pack` ([106](../../../ports/windows/sdl_runtime.c#L106))
- `port_sdl_effect_output` ([110](../../../ports/windows/sdl_runtime.c#L110)): `unsigned count` ([110](../../../ports/windows/sdl_runtime.c#L110))
- `port_sdl_audio_output` ([111–113](../../../ports/windows/sdl_runtime.c#L111-L113)): `unsigned count` ([112](../../../ports/windows/sdl_runtime.c#L112))
- `queue_pointer` ([118–133](../../../ports/windows/sdl_runtime.c#L118-L133)): `unsigned capacity` ([125](../../../ports/windows/sdl_runtime.c#L125))
- `port_sdl_open` ([158–209](../../../ports/windows/sdl_runtime.c#L158-L209)): `int scale` ([183](../../../ports/windows/sdl_runtime.c#L183)); `AudioSpec wanted` ([192](../../../ports/windows/sdl_runtime.c#L192)); `const char *pack` ([194](../../../ports/windows/sdl_runtime.c#L194))
- `port_sdl_poll` ([211–258](../../../ports/windows/sdl_runtime.c#L211-L258)): `uint64_t align[8]` ([212](../../../ports/windows/sdl_runtime.c#L212)); `uint32_t type` ([212](../../../ports/windows/sdl_runtime.c#L212)); `uint32_t type` ([213](../../../ports/windows/sdl_runtime.c#L213)); `uint8_t button` ([213](../../../ports/windows/sdl_runtime.c#L213)); `int32_t x` ([213](../../../ports/windows/sdl_runtime.c#L213)); `uint32_t type` ([214](../../../ports/windows/sdl_runtime.c#L214)); `int32_t x` ([214](../../../ports/windows/sdl_runtime.c#L214)); `uint32_t type` ([215](../../../ports/windows/sdl_runtime.c#L215)); `uint8_t event` ([215](../../../ports/windows/sdl_runtime.c#L215)); `uint32_t type` ([216](../../../ports/windows/sdl_runtime.c#L216)); `uint8_t state` ([216](../../../ports/windows/sdl_runtime.c#L216)); `int32_t scancode` ([216](../../../ports/windows/sdl_runtime.c#L216)); `const uint8_t *keys` ([218](../../../ports/windows/sdl_runtime.c#L218)); `int swapped` ([219](../../../ports/windows/sdl_runtime.c#L219)); `int key_count` ([243](../../../ports/windows/sdl_runtime.c#L243)); `int mute` ([246](../../../ports/windows/sdl_runtime.c#L246)); `uint32_t pad` ([248](../../../ports/windows/sdl_runtime.c#L248)); `int focused` ([249](../../../ports/windows/sdl_runtime.c#L249)); +1 more candidates in source
- `port_sdl_present` ([265–275](../../../ports/windows/sdl_runtime.c#L265-L275)): `ScreenRect top_source` ([269](../../../ports/windows/sdl_runtime.c#L269)); `uint32_t wait` ([273](../../../ports/windows/sdl_runtime.c#L273))
