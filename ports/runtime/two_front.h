#ifndef PORT_TWO_FRONT_H
#define PORT_TWO_FRONT_H
/* Native lifecycle adapter. Physical screen contexts stay registered; changing
 * the current map index places the selected world under bottom-screen input. */
void port_two_front_reset(void);
int port_two_front_active(void);
int port_two_front_other_open(void);
int port_two_front_can_act(void);
int port_two_front_auto_co(void);
int port_two_front_toggle_auto_co(void);
int port_two_front_begin(void);
int port_two_front_restore(unsigned front);
unsigned port_two_front_current(void);
int port_two_front_focus(unsigned front);
void port_two_front_after_advance(void);
int port_two_front_resolve(void);
int port_two_front_busy(void);
#endif
