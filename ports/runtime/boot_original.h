#ifndef PORT_BOOT_ORIGINAL_H
#define PORT_BOOT_ORIGINAL_H
#include <stdint.h>
int port_boot_original_matrix_checks(void);
int port_boot_original_begin(void);
void port_boot_original_close(void);
int port_boot_original_tick(void);
int port_boot_original_draw(uint32_t *top);
unsigned port_boot_original_scene(void);
unsigned port_boot_original_frame(void);
const char *port_boot_original_error(void);
#endif
