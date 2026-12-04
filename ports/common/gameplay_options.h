#ifndef AWDS_GAMEPLAY_OPTIONS_H
#define AWDS_GAMEPLAY_OPTIONS_H
#include <stdlib.h>
#include <string.h>
/* Opt-in host rule; never encoded in cartridge or native battle saves. */
#define AWDS_FREE_TRANSPORT_ENV "AWDS_FREE_TRANSPORT"
static inline int port_free_transport_enabled(void)
{
 const char *value=getenv(AWDS_FREE_TRANSPORT_ENV);
 return value && !strcmp(value,"1");
}
#endif
