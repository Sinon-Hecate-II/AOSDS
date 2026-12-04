#ifndef PORT_CAMPAIGN_EXPERIENCE_H
#define PORT_CAMPAIGN_EXPERIENCE_H

#include <stdint.h>

void port_campaign_experience_reset(void);
void port_campaign_experience_prepare(void);
int port_campaign_experience_commit(unsigned won);
void port_campaign_experience_draw(uint32_t *pixels, int upper);

#endif
