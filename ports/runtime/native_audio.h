#ifndef PORT_NATIVE_AUDIO_H
#define PORT_NATIVE_AUDIO_H
#include <stdint.h>

enum { PORT_MUSIC_CO_SELECT = 0x21 };
/* Sink kinds: 0 effect/engine, 1 music, 2 reserved sub-SE, 3 sub-SE fade
 * (value is frame count). SDAT effect ids retain archive in high bits. */
/* Music gain 0..127; from=-1 preserves the current level. */
void port_audio_music_fade(int from,int to,unsigned frames);
void port_audio_set_sink(void (*sink)(uint32_t, int));
void port_audio_loop(uint32_t);
/* Independent retail sub-SE channel; UINT32_MAX stops this channel only. */
void port_audio_sub(uint32_t);
void port_audio_sub_stop(uint32_t fade_frames);
#endif
