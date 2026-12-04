#ifndef PORT_BOOT_QUAD_SCENE_H
#define PORT_BOOT_QUAD_SCENE_H
#include <stdint.h>
int port_boot_quad_begin(void);
void port_boot_quad_close(void);
void port_boot_quad_tick(void);
int port_boot_quad_draw(uint32_t *pixels);
unsigned port_boot_quad_frame(void);
int port_boot_quad_active(void);
int port_boot_quad_skip(unsigned confirm_pressed,unsigned touch_pressed);
#endif
