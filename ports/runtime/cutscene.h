#ifndef PORT_CUTSCENE_H
#define PORT_CUTSCENE_H
#include <stdint.h>
#include "game/map_unit.h"
#include "game/combatant.h"
void port_cutscene_capture_map(const uint32_t *pixels);
void port_cutscene_enable(int enabled);
/* Host enables this after the field-map renderer is initialized. */
void port_cutscene_map_transitions(int enabled);
/* 0 inactive, 1 map zoom in, 2 battle, 3 map zoom out, 4 battle fade out. */
unsigned port_cutscene_phase(void);
int port_cutscene_enabled(void);
void port_cutscene_reset(void);
int port_cutscene_active(void);
int port_cutscene_begin(MapUnit *,MapUnit *,Combatant *,Combatant *);
int port_cutscene_draw(uint32_t *pixels);
void port_cutscene_input(unsigned pressed);
unsigned port_cutscene_frame(void);
/* Events: shake, fire, reaction, fixed cue, default destruction, own destruction. */
unsigned port_cutscene_script_cues(unsigned side,unsigned event);
unsigned port_cutscene_script_shakes(unsigned side);
unsigned port_cutscene_effects_active(void);
unsigned port_cutscene_destroyed(unsigned side);
unsigned port_cutscene_rail_pixels(void);
unsigned port_cutscene_flash_mask(unsigned);
unsigned port_cutscene_reply_ticks(void);
unsigned port_cutscene_projectile_pixels(void);
unsigned port_cutscene_incoming_pixels(void);
unsigned port_cutscene_reaction_started(void);
unsigned port_cutscene_reaction_mood(unsigned);
unsigned port_cutscene_reaction_kind(void);
unsigned port_cutscene_reaction_quote(unsigned);
unsigned port_cutscene_reaction_visible(void);
unsigned port_cutscene_reaction_start_mood(unsigned);
#endif
