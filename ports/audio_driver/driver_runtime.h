#ifndef AWDS_DRIVER_RUNTIME_H
#define AWDS_DRIVER_RUNTIME_H
#include <stdint.h>
#include <stddef.h>
/* Game-facing adapter. Host serializes calls with audio device lock. */
int awds_driver_runtime_open(const char *pack);
void awds_driver_runtime_close(void);
void awds_driver_runtime_request(uint32_t id,int kind);
void awds_driver_runtime_mix(int16_t *stereo,size_t frames);
unsigned awds_driver_runtime_requests(void);
unsigned awds_driver_runtime_missing(void);
int awds_driver_runtime_effect_active(void);
unsigned awds_driver_runtime_group_active(unsigned group);
#endif
