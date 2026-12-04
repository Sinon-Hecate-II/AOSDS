#ifndef PORT_NATIVE_MEMORY_H
#define PORT_NATIVE_MEMORY_H
#include <stddef.h>
void port_memory_reset(void);
void port_memory_blob(const void *pointer, size_t size);
#endif
