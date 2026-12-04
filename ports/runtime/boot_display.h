#ifndef PORT_BOOT_DISPLAY_H
#define PORT_BOOT_DISPLAY_H
#include <stdint.h>
/* Intro routing differs from the battle arrangement: engine 0 is on top.
 * stage 0 logos, 1 picture timeline, 2 picture/quad timeline. */
int port_boot_display_draw(unsigned stage,uint32_t *top,uint32_t *bottom);
#endif
