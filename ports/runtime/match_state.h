#ifndef PORT_MATCH_STATE_H
#define PORT_MATCH_STATE_H
#include <stdint.h>
void port_match_reset(void);
void port_match_result_enable(int);
int port_match_start(void);
int port_match_enabled(void);
void port_match_check(void);
int port_match_yield(void);
int port_match_end_day(void);
void port_match_capture(unsigned,unsigned,unsigned,unsigned);
void port_match_set_property(unsigned,unsigned,unsigned,unsigned);
int port_match_finished(void);
int port_match_front_finished(unsigned front);
unsigned port_match_winner(void);
int port_match_input(unsigned);
void port_match_draw(uint32_t *);
void port_match_draw_upper(uint32_t *);
#endif
