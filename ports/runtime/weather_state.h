#ifndef PORT_WEATHER_STATE_H
#define PORT_WEATHER_STATE_H
/* Native setup order: Clear, Snow, Rain, Sand, Random. */
void port_weather_configure(unsigned setting);
void port_weather_reset(void);
void port_weather_prepare_next(void);
void port_weather_apply_next(void);
void port_weather_restore_versus(void);
void port_weather_power(int weather);
#endif
