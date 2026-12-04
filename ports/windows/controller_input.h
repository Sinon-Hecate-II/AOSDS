#ifndef AWDS_CONTROLLER_INPUT_H
#define AWDS_CONTROLLER_INPUT_H
#include <stdint.h>
/* A single SDL-mapped controller, hotplugged. Open failure is non-fatal. */
int controller_open(int launcher);
void controller_close(void);
uint32_t controller_poll(void);
const char *controller_name(void);
int controller_count(void); /* all SDL joysticks, including unmapped devices */
#endif
