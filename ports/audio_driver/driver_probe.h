#ifndef AWDS_DRIVER_PROBE_H
#define AWDS_DRIVER_PROBE_H
#include <stdint.h>
#include <stddef.h>
/* Single instance. Call from one thread only. No ROM-derived
 * bytes are compiled into the executable; prepare_driver_data.py makes a
 * local, verified AWRE input pack. */
enum { AWDS_DRIVER_RATE = 32728 };
int awds_driver_open(const char *path);
void awds_driver_close(void);
int awds_driver_start(unsigned slot, uint32_t id);
void awds_driver_stop(unsigned slot);
void awds_driver_gain(unsigned slot,unsigned gain);
int awds_driver_slot_info(uint32_t id,unsigned *group,unsigned *priority);
int awds_driver_active(unsigned slot);
uint16_t awds_driver_channels(uint8_t levels[16]);
void awds_driver_mix(int16_t *stereo, size_t frames);
size_t awds_driver_memory(void);
unsigned awds_driver_count(void);
uint32_t awds_driver_id(unsigned index);
#endif
