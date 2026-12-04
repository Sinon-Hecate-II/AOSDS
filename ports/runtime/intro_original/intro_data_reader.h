#ifndef PORT_INTRO_DATA_READER_H
#define PORT_INTRO_DATA_READER_H
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
typedef struct PortIntroDataTarget {
    uint32_t address;
    size_t size;
    void *destination;
    int require_nul;
} PortIntroDataTarget;
/* AWI1: sorted non-overlapping records. Targets must be sorted by address.
 * On any failure, clear the targets so partially loaded data is never used. */
int port_intro_data_read(FILE *file, const PortIntroDataTarget *targets, size_t count);
/* Decode the original 32-bit DS layout into native fields. Expected addresses
 * come only from checked-in relocation metadata, never from untrusted data. */
int port_intro_decode_command(const unsigned char raw[8], uint32_t expected,
                              uintptr_t callback, uint16_t *type, int16_t *arg,
                              uintptr_t *value);
int port_intro_decode_layer(const unsigned char raw[20], uint32_t expected,
                            uint8_t *mode, uint8_t *bg, uintptr_t *char_base,
                            uintptr_t *screen_base, uint8_t *screen_size);
#endif
