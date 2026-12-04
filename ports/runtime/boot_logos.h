#ifndef PORT_BOOT_LOGOS_H
#define PORT_BOOT_LOGOS_H
#include <stdint.h>
/* Staged OV004 scenes 1–2 only. Not the complete startup intro.
 * A frontend must not start this in place of the ten-scene retail sequence. */
int port_boot_logos_begin(void);
void port_boot_logos_close(void);
void port_boot_logos_tick(void);
int port_boot_logos_draw(uint32_t *pixels, int upper);
int port_boot_logos_skip(unsigned confirm_pressed, unsigned touch_pressed);
unsigned port_boot_logos_scene(void); /* 0 idle, 1/2 active, 3 staged end */
#endif
