#include "intro_data_reader.h"
#include <string.h>

static int read_u32(FILE *file, uint32_t *value)
{
    unsigned char b[4];
    if (fread(b, 1, sizeof(b), file) != sizeof(b)) return 0;
    *value = (uint32_t)b[0] | (uint32_t)b[1] << 8 |
             (uint32_t)b[2] << 16 | (uint32_t)b[3] << 24;
    return 1;
}

int port_intro_data_read(FILE *file, const PortIntroDataTarget *targets, size_t count)
{
    char magic[4];
    uint32_t records, end = 0;
    size_t next = 0;
    unsigned char scratch[512];
    if (!file || !targets || !count) return 0;
    for (size_t i = 0; i < count; ++i)
        if (!targets[i].destination || !targets[i].size ||
            (i && targets[i-1].address >= targets[i].address)) return 0;
    if (fread(magic, 1, 4, file) != 4 || memcmp(magic, "AWI1", 4) ||
        !read_u32(file, &records) || records < count || records > 4096) goto fail;
    for (uint32_t i = 0; i < records; ++i) {
        uint32_t address, size;
        if (!read_u32(file, &address) || !read_u32(file, &size) ||
            !size || size > 1024u*1024u || address < end || address > UINT32_MAX-size) goto fail;
        end = address + size;
        if (next < count && address > targets[next].address) goto fail;
        if (next < count && address == targets[next].address) {
            if (size != targets[next].size ||
                fread(targets[next].destination, 1, size, file) != size ||
                (targets[next].require_nul && !memchr(targets[next].destination, 0, size))) goto fail;
            ++next;
        } else {
            while (size) {
                size_t n = size < sizeof(scratch) ? size : sizeof(scratch);
                if (fread(scratch, 1, n, file) != n) goto fail;
                size -= (uint32_t)n;
            }
        }
    }
    if (next == count && fgetc(file) == EOF && !ferror(file)) return 1;
fail:
    for (size_t i = 0; i < count; ++i) memset(targets[i].destination, 0, targets[i].size);
    return 0;
}

static uint32_t load_le32(const unsigned char *b)
{
    return (uint32_t)b[0] | (uint32_t)b[1] << 8 |
           (uint32_t)b[2] << 16 | (uint32_t)b[3] << 24;
}

int port_intro_decode_command(const unsigned char raw[8], uint32_t expected,
                              uintptr_t callback, uint16_t *type, int16_t *arg,
                              uintptr_t *value)
{
    uint16_t op = (uint16_t)(raw[0] | raw[1] << 8);
    int16_t parameter = (int16_t)(raw[2] | raw[3] << 8);
    uint32_t word = load_le32(raw + 4);
    switch (op) {
    case 2: case 3: case 4:
        if (!expected || !callback || word != expected) return 0;
        break;
    case 0: case 1: case 14: case 16:
        if (expected || callback || (op == 14 && parameter < 0)) return 0;
        break;
    default: return 0;
    }
    *type = op;
    *arg = parameter;
    *value = expected ? callback : (uintptr_t)word;
    return 1;
}

int port_intro_decode_layer(const unsigned char raw[20], uint32_t expected,
                            uint8_t *mode, uint8_t *bg, uintptr_t *char_base,
                            uintptr_t *screen_base, uint8_t *screen_size)
{
    if (load_le32(raw + 12) != expected || raw[1] >= 4 || raw[16] >= 4)
        return 0;
    *mode = raw[0]; *bg = raw[1];
    *char_base = load_le32(raw + 4); *screen_base = load_le32(raw + 8);
    *screen_size = raw[16];
    return 1;
}
