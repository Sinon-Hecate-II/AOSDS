#ifndef AWDS_NATIVE_DATA_H
#define AWDS_NATIVE_DATA_H

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

FILE *port_native_data_open(const char *filename);
uint64_t port_native_checksum(const void *data, size_t bytes);
int port_native_commanders_load(void);
int port_native_ui_load(void);
int port_native_campaign_load(void);
int port_native_maps_load(void);
void *port_native_campaign_reference(uint32_t address, int script);

#endif
