#ifndef PORT_VIDEO_H
#define PORT_VIDEO_H
#include <stddef.h>
#include <stdint.h>
#define PORT_SCREEN_WIDTH 256
#define PORT_SCREEN_HEIGHT 192
/* Pixels use integer 0xAARRGGBB, independent of host byte order. */
int port_lz77(const uint8_t *src, size_t length, uint8_t *dst,
              size_t capacity, size_t *written, size_t *consumed);
/* Two padded LZ77 streams followed by a 256-colour palette. */
int port_wallpaper_offsets(const uint8_t *src, size_t length, uint8_t *scratch,
                           size_t capacity, size_t *map, size_t *palette);
int port_text_bg(const uint8_t *tiles, size_t tile_size,
                 const uint8_t *map, size_t map_size,
                 const uint8_t *palette, size_t palette_size,
                 int bpp, int width_tiles, int height_tiles,
                 unsigned scroll_x, unsigned scroll_y, uint32_t *pixels);
#endif
