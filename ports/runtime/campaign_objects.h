#ifndef PORT_CAMPAIGN_OBJECTS_H
#define PORT_CAMPAIGN_OBJECTS_H

void port_campaign_objects_setup(void);
void port_campaign_objects_turn(void);
int port_campaign_object_target(unsigned from_x, unsigned from_y, unsigned x, unsigned y);
int port_campaign_find_pipe_target(unsigned from_x, unsigned from_y,
                                   unsigned *target_x, unsigned *target_y);
int port_campaign_object_attack(unsigned x, unsigned y);

enum { PORT_OBJECT_HUMAN_ATTACK = 1 };

#endif
