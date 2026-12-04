#ifndef PORT_WEATHER_VIEW_H
#define PORT_WEATHER_VIEW_H
#include <stdint.h>
int port_weather_init(void);
void port_weather_draw(uint32_t *,unsigned,int,int);
unsigned port_weather_pixels(void);
void port_weather_draw_birds(uint32_t *,unsigned,int,int);
unsigned port_weather_bird_pixels(void);
#endif
