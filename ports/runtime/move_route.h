#ifndef PORT_MOVE_ROUTE_H
#define PORT_MOVE_ROUTE_H
#include <stdint.h>
#include "combat_state.h"
#define PORT_ROUTE_CAPACITY 256
unsigned port_battle_route(unsigned x,unsigned y,const unsigned **xs,const unsigned **ys);
int port_battle_queue_action(int attack);
int port_battle_motion_active(void);
int port_battle_motion_facing(unsigned slot);
int port_battle_motion_position(unsigned slot,float *x,float *y);
int port_battle_destination_can_fire(void);
int port_battle_destination_fire_blocked(void);
int port_battle_forecast(PortCombatForecast *);
void port_battle_target_fire(void);
int port_feedback_init(void);
void port_feedback_prepare(void);
uint32_t port_feedback_ground(int x,int y,uint32_t colour);
void port_feedback_cursor(uint32_t *pixels,unsigned frame);
int port_battle_motion_direction(unsigned);
unsigned port_battle_motion_clock(void);
void port_battle_preview_cancel(void);
int port_battle_preview_active(void);
#endif
