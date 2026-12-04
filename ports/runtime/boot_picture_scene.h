#ifndef PORT_BOOT_PICTURE_SCENE_H
#define PORT_BOOT_PICTURE_SCENE_H
#include <stdint.h>
/* Isolated third OV004 scene. Not enabled as a substitute for full boot. */
int port_boot_picture_begin(void);
void port_boot_picture_close(void);
void port_boot_picture_tick(void);
int port_boot_picture_draw(uint32_t *pixels,int upper);
unsigned port_boot_picture_frame(void);
int port_boot_picture_active(void);
int port_boot_picture_skip(unsigned confirm_pressed,unsigned touch_pressed);
#endif
