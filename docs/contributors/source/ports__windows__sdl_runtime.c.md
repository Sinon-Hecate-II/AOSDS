# `ports/windows/sdl_runtime.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/windows/sdl_runtime.c) · 285 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `unsigned port_sdl_intro_steps(int music_backed)` | [50](../../../ports/windows/sdl_runtime.c#L50) | `port_intro_clock_steps`, `sdl_fn_GetPerformanceCounter`, `sdl_fn_GetPerformanceFrequency` |
| `int port_sdl_display_mode(int dual)` | [59](../../../ports/windows/sdl_runtime.c#L59) | — |
| `int port_sdl_dual(void)` | [60](../../../ports/windows/sdl_runtime.c#L60) | — |
| `void port_sdl_intro_view(int active)` | [61–64](../../../ports/windows/sdl_runtime.c#L61-L64) | — |
| `void port_sdl_set_swap_allowed(int allowed)` | [65–68](../../../ports/windows/sdl_runtime.c#L65-L68) | — |
| `static int can_swap_screen(void)` | [69](../../../ports/windows/sdl_runtime.c#L69) | — |
| `void port_sdl_show_bottom(void)` | [70](../../../ports/windows/sdl_runtime.c#L70) | — |
| `int port_sdl_showing_upper(void)` | [71](../../../ports/windows/sdl_runtime.c#L71) | — |
| `const uint32_t *port_sdl_visible_pixels(const uint32_t *bottom)` | [72](../../../ports/windows/sdl_runtime.c#L72) | `port_sdl_showing_upper` |
| `void port_sdl_upper(const uint32_t *pixels)` | [73](../../../ports/windows/sdl_runtime.c#L73) | `memcpy` |
| `int port_sdl_bottom_point(int *x,int *y)` | [74–77](../../../ports/windows/sdl_runtime.c#L74-L77) | `port_sdl_showing_upper`, `screen_layout_touch` |
| `static void driver_mix(void *unused,uint8_t *stream,int bytes)` | [89–95](../../../ports/windows/sdl_runtime.c#L89-L95) | `memset`, `awds_driver_runtime_mix`, `awds_driver_runtime_effect_active` |
| `static void audio_play(uint32_t id,int kind)` | [96–99](../../../ports/windows/sdl_runtime.c#L96-L99) | `sdl_fn_LockAudioDevice`, `awds_driver_runtime_request`, `sdl_fn_UnlockAudioDevice` |
| `void port_sdl_music(uint32_t id)` | [100](../../../ports/windows/sdl_runtime.c#L100) | `audio_play` |
| `uint16_t port_sdl_sound_channels(uint8_t levels[16])` | [101](../../../ports/windows/sdl_runtime.c#L101) | `memset`, `sdl_fn_LockAudioDevice`, `awds_driver_channels`, `sdl_fn_UnlockAudioDevice` |
| `void port_sdl_effect(uint32_t id)` | [102](../../../ports/windows/sdl_runtime.c#L102) | `audio_play` |
| `int port_sdl_using_driver(void)` | [103](../../../ports/windows/sdl_runtime.c#L103) | — |
| `unsigned port_sdl_driver_missing(void)` | [104–106](../../../ports/windows/sdl_runtime.c#L104-L106) | `sdl_fn_LockAudioDevice`, `awds_driver_runtime_missing`, `sdl_fn_UnlockAudioDevice` |
| `static const char *audio_pack_path(void)` | [107–110](../../../ports/windows/sdl_runtime.c#L107-L110) | `getenv` |
| `int port_sdl_check_sound_pack(void)` | [111–115](../../../ports/windows/sdl_runtime.c#L111-L115) | `audio_pack_path`, `awds_driver_open`, `fprintf`, `awds_driver_close` |
| `unsigned port_sdl_effect_output(void)` | [116](../../../ports/windows/sdl_runtime.c#L116) | `sdl_fn_LockAudioDevice`, `sdl_fn_UnlockAudioDevice` |
| `unsigned port_sdl_audio_output(void)` | [117–119](../../../ports/windows/sdl_runtime.c#L117-L119) | `sdl_fn_LockAudioDevice`, `sdl_fn_UnlockAudioDevice` |
| `static void queue_pointer(PortPointerPhase phase,int x,int y)` | [124–139](../../../ports/windows/sdl_runtime.c#L124-L139) | `port_sdl_bottom_point` |
| `int port_sdl_request_screen_swap(void)` | [140–149](../../../ports/windows/sdl_runtime.c#L140-L149) | `can_swap_screen`, `queue_pointer` |
| `const char *port_sdl_error(void)` | [160](../../../ports/windows/sdl_runtime.c#L160) | — |
| `void port_sdl_close(void)` | [161–173](../../../ports/windows/sdl_runtime.c#L161-L173) | `controller_close`, `port_audio_set_sink`, `sdl_fn_CloseAudioDevice`, `fprintf`, `awds_driver_runtime_requests`, `awds_driver_runtime_missing`, `awds_driver_runtime_close`, `sdl_fn_DestroyTexture`, `sdl_fn_DestroyRenderer`, `sdl_fn_DestroyWindow`, `sdl_fn_Quit`, `CLOSE` |
| `int port_sdl_open(const char *title)` | [174–225](../../../ports/windows/sdl_runtime.c#L174-L225) | `input_defaults`, `input_parse`, `getenv`, `screen_layout_preset`, `screen_layout_parse`, `screen_layout_bounds`, `OPEN`, `LOAD`, `sdl_fn_SetMainReady`, `sdl_fn_Init`, `controller_open`, `fprintf`, `sdl_fn_CreateWindow`, `sdl_fn_CreateRenderer`, `sdl_fn_RenderSetLogicalSize`, `sdl_fn_SetHint`, `sdl_fn_CreateTexture`, `audio_pack_path` |
| `void port_sdl_title(const char *title)` | [226](../../../ports/windows/sdl_runtime.c#L226) | `sdl_fn_SetWindowTitle` |
| `int port_sdl_poll(uint16_t *buttons)` | [227–268](../../../ports/windows/sdl_runtime.c#L227-L268) | `sdl_fn_PollEvent`, `port_sdl_request_screen_swap`, `queue_pointer`, `sdl_fn_GetKeyboardState`, `input_key_down`, `sdl_fn_LockAudioDevice`, `sdl_fn_UnlockAudioDevice`, `controller_poll`, `sdl_fn_GetKeyboardFocus`, `input_pad_action`, `input_ds_bits` |
| `int port_sdl_take_pointer(PortPointerEvent *event)` | [269–274](../../../ports/windows/sdl_runtime.c#L269-L274) | — |
| `int port_sdl_present(const uint32_t *pixels)` | [275–285](../../../ports/windows/sdl_runtime.c#L275-L285) | `memcpy`, `port_sdl_visible_pixels`, `sdl_fn_UpdateTexture`, `sdl_fn_RenderClear`, `sdl_fn_RenderCopy`, `sdl_fn_RenderPresent`, `port_frame_pacer_wait`, `sdl_fn_GetPerformanceCounter`, `sdl_fn_Delay` |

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
| `static int dual_screen` | [52](../../../ports/windows/sdl_runtime.c#L52) | `static int dual_screen=1, single_upper, intro_view, swap_allowed=1;` |
| `static InputBindings bindings` | [53](../../../ports/windows/sdl_runtime.c#L53) | `static InputBindings bindings;` |
| `static int pad_swap_held` | [54](../../../ports/windows/sdl_runtime.c#L54) | `static int pad_swap_held, pad_focused;` |
| `static ScreenLayout screen_layout` | [56](../../../ports/windows/sdl_runtime.c#L56) | `static ScreenLayout screen_layout;` |
| `static ScreenRect screen_bounds` | [57](../../../ports/windows/sdl_runtime.c#L57) | `static ScreenRect screen_bounds;` |
| `static uint32_t upper_pixels[256*192]` | [58](../../../ports/windows/sdl_runtime.c#L58) | `static uint32_t upper_pixels[256*192],display_pixels[256*384];` |
| `static uint32_t audio_device` | [88](../../../ports/windows/sdl_runtime.c#L88) | `static uint32_t audio_device;static unsigned audio_output,effect_output;static int muted,m_key;` |
| `static unsigned audio_output` | [88](../../../ports/windows/sdl_runtime.c#L88) | `static unsigned audio_output,effect_output;static int muted,m_key;` |
| `static int muted` | [88](../../../ports/windows/sdl_runtime.c#L88) | `static int muted,m_key;` |
| `static PortPointerEvent pointer_events[128]` | [120](../../../ports/windows/sdl_runtime.c#L120) | `static PortPointerEvent pointer_events[128];` |
| `static unsigned pointer_read` | [121](../../../ports/windows/sdl_runtime.c#L121) | `static unsigned pointer_read,pointer_count;` |
| `static int pointer_held` | [122](../../../ports/windows/sdl_runtime.c#L122) | `static int pointer_held;` |
| `static const char *failure` | [152](../../../ports/windows/sdl_runtime.c#L152) | `static const char *failure="SDL2 runtime is unavailable";` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `driver_mix` ([89–95](../../../ports/windows/sdl_runtime.c#L89-L95)): `int effects` ([92](../../../ports/windows/sdl_runtime.c#L92))
- `port_sdl_sound_channels` ([101](../../../ports/windows/sdl_runtime.c#L101)): `uint16_t mask` ([101](../../../ports/windows/sdl_runtime.c#L101))
- `port_sdl_driver_missing` ([104–106](../../../ports/windows/sdl_runtime.c#L104-L106)): `unsigned n` ([105](../../../ports/windows/sdl_runtime.c#L105))
- `audio_pack_path` ([107–110](../../../ports/windows/sdl_runtime.c#L107-L110)): `const char *pack` ([108](../../../ports/windows/sdl_runtime.c#L108))
- `port_sdl_check_sound_pack` ([111–115](../../../ports/windows/sdl_runtime.c#L111-L115)): `const char *pack` ([112](../../../ports/windows/sdl_runtime.c#L112))
- `port_sdl_effect_output` ([116](../../../ports/windows/sdl_runtime.c#L116)): `unsigned count` ([116](../../../ports/windows/sdl_runtime.c#L116))
- `port_sdl_audio_output` ([117–119](../../../ports/windows/sdl_runtime.c#L117-L119)): `unsigned count` ([118](../../../ports/windows/sdl_runtime.c#L118))
- `queue_pointer` ([124–139](../../../ports/windows/sdl_runtime.c#L124-L139)): `unsigned capacity` ([131](../../../ports/windows/sdl_runtime.c#L131))
- `port_sdl_open` ([174–225](../../../ports/windows/sdl_runtime.c#L174-L225)): `int scale` ([199](../../../ports/windows/sdl_runtime.c#L199)); `AudioSpec wanted` ([208](../../../ports/windows/sdl_runtime.c#L208)); `const char *pack` ([210](../../../ports/windows/sdl_runtime.c#L210))
- `port_sdl_poll` ([227–268](../../../ports/windows/sdl_runtime.c#L227-L268)): `uint64_t align[8]` ([228](../../../ports/windows/sdl_runtime.c#L228)); `uint32_t type` ([228](../../../ports/windows/sdl_runtime.c#L228)); `uint32_t type` ([229](../../../ports/windows/sdl_runtime.c#L229)); `uint8_t button` ([229](../../../ports/windows/sdl_runtime.c#L229)); `int32_t x` ([229](../../../ports/windows/sdl_runtime.c#L229)); `uint32_t type` ([230](../../../ports/windows/sdl_runtime.c#L230)); `int32_t x` ([230](../../../ports/windows/sdl_runtime.c#L230)); `uint32_t type` ([231](../../../ports/windows/sdl_runtime.c#L231)); `uint8_t event` ([231](../../../ports/windows/sdl_runtime.c#L231)); `uint32_t type` ([232](../../../ports/windows/sdl_runtime.c#L232)); `uint8_t state` ([232](../../../ports/windows/sdl_runtime.c#L232)); `int32_t scancode` ([232](../../../ports/windows/sdl_runtime.c#L232)); `const uint8_t *keys` ([234](../../../ports/windows/sdl_runtime.c#L234)); `int swapped` ([235](../../../ports/windows/sdl_runtime.c#L235)); `int key_count` ([255](../../../ports/windows/sdl_runtime.c#L255)); `int mute` ([258](../../../ports/windows/sdl_runtime.c#L258)); `uint32_t pad` ([260](../../../ports/windows/sdl_runtime.c#L260)); `int focused` ([261](../../../ports/windows/sdl_runtime.c#L261)); +1 more candidates in source
- `port_sdl_present` ([275–285](../../../ports/windows/sdl_runtime.c#L275-L285)): `ScreenRect top_source` ([279](../../../ports/windows/sdl_runtime.c#L279)); `uint32_t wait` ([283](../../../ports/windows/sdl_runtime.c#L283))
