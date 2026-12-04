#ifndef PORT_BOOT_ASSETS_H
#define PORT_BOOT_ASSETS_H
#include <stddef.h>
/* Exact-sized original /rikiishi resources; LZ77 output sizes are checked. */
int port_boot_read_resource(const char *name, unsigned char *out, size_t capacity, int packed);
#endif
