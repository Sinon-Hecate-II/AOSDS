#ifndef PORT_UNIT_AUDIO_H
#define PORT_UNIT_AUDIO_H
#include "game/map_unit.h"
void port_unit_audio_effect(u32);
unsigned port_unit_show_step(unsigned type,unsigned visual_mode);
void port_unit_audio_move(MapUnit *);
void port_unit_audio_battle_move(MapUnit *);
void port_unit_audio_map_step(MapUnit *,unsigned,unsigned);
u32 port_unit_audio_map_sound(unsigned,unsigned,unsigned,unsigned);
void port_unit_audio_stop(void);
void port_unit_audio_tick(void);
u32 port_unit_audio_sound(unsigned,unsigned);
#endif
