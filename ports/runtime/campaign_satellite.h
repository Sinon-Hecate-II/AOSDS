#ifndef PORT_CAMPAIGN_SATELLITE_H
#define PORT_CAMPAIGN_SATELLITE_H

#include "types.h"

enum {
    PORT_CRYSTAL_CALAMITY = 0x0f2,
    PORT_SATELLITE_MISSILES = 9,
    PORT_SATELLITE_CHARGE_FRAMES = 36000,
};

void port_campaign_satellite_reset(void);
void port_campaign_satellite_tick(void);
int port_campaign_satellite_busy(void);
int port_campaign_satellite_can_launch(unsigned x, unsigned y);
void port_campaign_satellite_launch(unsigned x, unsigned y);
int port_campaign_satellite_destroyed(void);
int port_campaign_satellite_nearly_charged(void);
int port_campaign_satellite_charged(void);
void port_campaign_satellite_fire(void);
void port_campaign_satellite_charge(void);

void port_campaign_satellite_restore(unsigned missiles_left, unsigned charge);
unsigned port_campaign_satellite_missiles_left(void);
unsigned port_campaign_satellite_charge_frames(void);

#endif
