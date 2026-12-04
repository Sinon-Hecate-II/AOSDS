#ifndef PORT_SDL_RUNTIME_H
#define PORT_SDL_RUNTIME_H
#include <stdint.h>
#include "pointer_input.h"
int port_sdl_open(const char *title);
void port_sdl_title(const char *title);
int port_sdl_poll(uint16_t *buttons);
int port_sdl_take_pointer(PortPointerEvent *event);
int port_sdl_present(const uint32_t *pixels);
unsigned port_sdl_intro_steps(int music_backed);
void port_sdl_close(void);
const char *port_sdl_error(void);
void port_sdl_music(uint32_t);
uint16_t port_sdl_sound_channels(uint8_t levels[16]);
void port_sdl_effect(uint32_t);
unsigned port_sdl_audio_output(void);
unsigned port_sdl_effect_output(void);
int port_sdl_using_driver(void);
int port_sdl_check_sound_pack(void);
unsigned port_sdl_driver_missing(void);
int port_sdl_display_mode(int dual);
int port_sdl_dual(void);
/* Intro automatically shows the upper display; manual Tab is available afterwards. */
void port_sdl_intro_view(int active);
int port_sdl_showing_upper(void);
const uint32_t *port_sdl_visible_pixels(const uint32_t *bottom);
void port_sdl_upper(const uint32_t *);
int port_sdl_bottom_point(int *,int *);
#endif
