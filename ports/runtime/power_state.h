#ifndef PORT_POWER_STATE_H
#define PORT_POWER_STATE_H
#include "game/map_unit.h"
#include "game/combatant.h"
void port_power_charge_battle(MapUnit *,MapUnit *,Combatant *,Combatant *);
int port_power_supported(unsigned,unsigned);
int port_power_can_activate(unsigned);
int port_power_activate(unsigned);
void port_power_start_turn(void);
void port_power_reset(void);
int port_power_can_tag(void);
void port_power_refresh_units(void);
void port_power_present_enable(int);
int port_power_present_active(void);
int port_power_swap_active(void);
int port_power_swap_start(unsigned end_turn,unsigned tag_handoff);
int port_power_present_draw(u32 *);
void port_power_present_input(unsigned);
void port_power_present_start(void);
void port_power_present_reset(void);
void port_power_present_capture_upper(const u32 *pixels);
void port_power_present_capture_map(const u32 *);
int port_power_tag_continuity_check(void);
void port_power_present_dual(int);
int port_power_present_draw_upper(u32 *);
void port_power_draw_banner(u32 *,unsigned,int,int);
void port_power_draw_hud(u32 *);
void port_power_draw_upper_hud(u32 *,unsigned,int,int,int);
void port_power_draw_army_icon(u32 *,unsigned,unsigned,int,int);
void port_power_draw_upper_number(u32 *,unsigned,int,int);
uint32_t port_power_tag_pixel(uint32_t bg3,uint32_t bg2,uint32_t obj,uint32_t bg1,unsigned alpha,unsigned bottom);
#endif
