#include "native_data.h"
#include "types.h"
#include <stdlib.h>
#include <string.h>

enum { GLYPHS = 256, GLYPH_BYTES = 64, TEXT_BANKS = 48, MAX_ENTRIES = 16384,
       MAX_STRING_BYTES = 2 * 1024 * 1024 };

u8 Ov000_gGlyphWidths[GLYPHS];
u8 *Ov000_gGlyphPixels[GLYPHS];
static u8 glyph_pixels[GLYPHS][GLYPH_BYTES];
static struct {
    u32 first_id, first_entry, count;
} banks[TEXT_BANKS];
static const char *entries[MAX_ENTRIES];
static char *strings;

static int read_u32(FILE *file, u32 *word)
{
    u8 bytes[4];
    if (fread(bytes, 1, sizeof(bytes), file) != sizeof(bytes)) return 0;
    *word = bytes[0] | (u32)bytes[1] << 8 | (u32)bytes[2] << 16 | (u32)bytes[3] << 24;
    return 1;
}

static int read_ui(FILE *file)
{
    char magic[4];
    u32 bank_count, entry_count, string_bytes;
    u8 widths[GLYPHS];
    u32 offsets[MAX_ENTRIES];
    if (fread(magic, 1, sizeof(magic), file) != sizeof(magic) ||
        memcmp(magic, "AWU1", sizeof(magic)) ||
        !read_u32(file, &bank_count) || bank_count != TEXT_BANKS ||
        !read_u32(file, &entry_count) || entry_count > MAX_ENTRIES ||
        !read_u32(file, &string_bytes) || !string_bytes || string_bytes > MAX_STRING_BYTES ||
        fread(widths, 1, sizeof(widths), file) != sizeof(widths) ||
        fread(glyph_pixels, 1, sizeof(glyph_pixels), file) != sizeof(glyph_pixels)) return 0;

    for (unsigned i = 0; i < GLYPHS; ++i)
        if (widths[i] > 8) return 0;
    for (unsigned i = 0; i < TEXT_BANKS; ++i) {
        if (!read_u32(file, &banks[i].first_id) ||
            !read_u32(file, &banks[i].first_entry) ||
            !read_u32(file, &banks[i].count) ||
            banks[i].first_entry > entry_count ||
            banks[i].count > entry_count - banks[i].first_entry ||
            (i && banks[i].first_id >= banks[i - 1].first_id)) return 0;
    }
    for (u32 i = 0; i < entry_count; ++i)
        if (!read_u32(file, &offsets[i]) ||
            (offsets[i] != UINT32_MAX && offsets[i] >= string_bytes)) return 0;

    char *buffer = malloc(string_bytes);
    if (!buffer) return 0;
    // The trailing NUL terminates any valid offset into the blob.
    if (fread(buffer, 1, string_bytes, file) != string_bytes ||
        buffer[0] || buffer[string_bytes - 1] || fgetc(file) != EOF || ferror(file)) {
        free(buffer);
        return 0;
    }
    for (u32 i = 0; i < entry_count; ++i)
        entries[i] = offsets[i] == UINT32_MAX ? NULL : buffer + offsets[i];
    memcpy(Ov000_gGlyphWidths, widths, sizeof(widths));
    for (unsigned i = 0; i < GLYPHS; ++i)
        Ov000_gGlyphPixels[i] = glyph_pixels[i];
    strings = buffer;
    return 1;
}

int port_native_ui_load(void)
{
    if (strings) return 1;
    FILE *file = port_native_data_open("ui_data.bin");
    if (!file) return 0;
    int ok = read_ui(file);
    fclose(file);
    if (!ok) fprintf(stderr, "Native data: ui_data.bin has invalid font/text records.\n");
    return ok;
}

const void *Text_Get(u32 text_id)
{
    if (!port_native_ui_load()) return NULL;
    u32 index = text_id & 0xffffff;
    for (unsigned i = 0; i < TEXT_BANKS; ++i) {
        if (text_id >= banks[i].first_id)
            return index < banks[i].count ? entries[banks[i].first_entry + index] : NULL;
    }
    return NULL;
}
