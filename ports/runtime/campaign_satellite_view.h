#ifndef PORT_CAMPAIGN_SATELLITE_VIEW_H
#define PORT_CAMPAIGN_SATELLITE_VIEW_H

#include "types.h"

void port_satellite_view_reset(void);
void port_satellite_view_show(void);
void port_satellite_view_charge(void);
void port_satellite_view_shot(int final_hit);
void port_satellite_view_laser(void);
void port_satellite_view_tick(void);
int port_satellite_view_busy(void);
int port_satellite_view_draw(u32 *pixels);

#endif
