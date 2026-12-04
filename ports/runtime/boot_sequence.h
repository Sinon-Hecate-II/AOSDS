#ifndef PORT_BOOT_SEQUENCE_H
#define PORT_BOOT_SEQUENCE_H
#include <stdint.h>
int port_boot_sequence_begin(void);
void port_boot_sequence_close(void);
int port_boot_sequence_step(void);
int port_boot_sequence_draw(uint32_t *pixels,int top);
void port_boot_sequence_input(unsigned confirm_pressed,unsigned touch_pressed);
int port_boot_sequence_active(void);
int port_boot_sequence_skipped(void);
unsigned port_boot_sequence_scene(void);
uint32_t port_boot_sequence_music(void);
const char *port_boot_sequence_error(void);
#endif
