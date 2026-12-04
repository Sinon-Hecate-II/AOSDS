#ifndef PORT_DAY_BANNER_H
#define PORT_DAY_BANNER_H
#include <stdint.h>
/* Live presentation enables this clock; headless gameplay may opt in explicitly. */
void port_day_banner_enable(int);
void port_day_banner_reset(void);
void port_day_banner_start(void);
int port_day_banner_active(void);
int port_day_banner_input(unsigned);
int port_day_banner_draw(uint32_t*);
unsigned port_day_banner_stage(void);
#endif
