#ifndef PORT_HOST_FILES_H
#define PORT_HOST_FILES_H
#include <stddef.h>
void port_file_register(void *pointer, size_t size);
void port_file_clear_regions(void);
#endif
