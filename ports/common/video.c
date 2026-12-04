#include "video.h"

int port_lz77(const uint8_t *src, size_t length, uint8_t *dst,
              size_t capacity, size_t *written, size_t *consumed) {
  size_t input = 4, output = 0, size;
  if (!src || !dst || !written || !consumed) return -1;
  *written = *consumed = 0;
  if (length < 4 || src[0] != 0x10) return -1;
  size = src[1] | ((size_t)src[2] << 8) | ((size_t)src[3] << 16);
  if (size > capacity) return -1;
  while (output < size) {
    unsigned flags, bit;
    if (input >= length) return -1;
    flags = src[input++];
    for (bit = 0x80; bit && output < size; bit >>= 1) {
      if (flags & bit) {
        size_t count, distance;
        if (length - input < 2) return -1;
        count = (src[input] >> 4) + 3;
        distance = (((size_t)src[input] & 15) << 8) + src[input + 1] + 1;
        input += 2;
        if (distance > output || count > size - output) return -1;
        while (count--) {
          dst[output] = dst[output - distance];
          ++output;
        }
      } else {
        if (input >= length) return -1;
        dst[output++] = src[input++];
      }
    }
  }
  *written = output;
  *consumed = input;
  return 0;
}

int port_wallpaper_offsets(const uint8_t *src, size_t length, uint8_t *scratch,
                           size_t capacity, size_t *map, size_t *palette) {
  size_t written, consumed, at;
  if (!map || !palette) return -1;
  *map = *palette = 0;
  if (port_lz77(src, length, scratch, capacity, &written, &consumed) || !written || written % 64) return -1;
  if (consumed > SIZE_MAX - 3) return -1;
  at = (consumed + 3) & ~(size_t)3;
  if (at >= length || port_lz77(src + at, length - at, scratch, capacity, &written, &consumed) || written != 4096) return -1;
  if (consumed > SIZE_MAX - 3) return -1;
  consumed = (consumed + 3) & ~(size_t)3;
  if (consumed > length - at || length - at - consumed < 512) return -1;
  *map = at;
  *palette = at + consumed;
  return 0;
}

static unsigned read16(const uint8_t *p) {
  return p[0] | ((unsigned)p[1] << 8);
}

int port_text_bg(const uint8_t *tiles, size_t tile_size,
                 const uint8_t *map, size_t map_size,
                 const uint8_t *palette, size_t palette_size,
                 int bpp, int width_tiles, int height_tiles,
                 unsigned scroll_x, unsigned scroll_y, uint32_t *pixels) {
  unsigned x, y;
  size_t bytes_per_tile;
  if (!tiles || !map || !palette || !pixels || (bpp != 4 && bpp != 8) ||
      (width_tiles != 32 && width_tiles != 64) ||
      (height_tiles != 32 && height_tiles != 64) ||
      map_size < (size_t)width_tiles * (size_t)height_tiles * 2) return -1;
  bytes_per_tile = bpp == 4 ? 32 : 64;
  for (y = 0; y < PORT_SCREEN_HEIGHT; ++y) {
    for (x = 0; x < PORT_SCREEN_WIDTH; ++x) {
      unsigned sx = (x + scroll_x) % ((unsigned)width_tiles * 8);
      unsigned sy = (y + scroll_y) % ((unsigned)height_tiles * 8);
      unsigned tx = sx / 8, ty = sy / 8;
      size_t block = (ty / 32) * ((unsigned)width_tiles / 32) + tx / 32;
      size_t cell = block * 1024 + (ty % 32) * 32 + tx % 32;
      unsigned entry = read16(map + cell * 2);
      unsigned px = sx & 7, py = sy & 7, index, colour;
      size_t offset;
      if (entry & 0x400) px = 7 - px;
      if (entry & 0x800) py = 7 - py;
      offset = (entry & 1023) * bytes_per_tile;
      if (offset + bytes_per_tile > tile_size) return -1;
      if (bpp == 4) {
        index = (tiles[offset + py * 4 + px / 2] >> ((px & 1) * 4)) & 15;
      } else {
        index = tiles[offset + py * 8 + px];
      }
      if (!index) {
        pixels[y * PORT_SCREEN_WIDTH + x] = 0;
        continue;
      }
      if (bpp == 4) index += (entry >> 12) * 16;
      if ((size_t)index * 2 + 2 > palette_size) return -1;
      colour = read16(palette + index * 2);
      {
        unsigned r = colour & 31, g = (colour >> 5) & 31, b = (colour >> 10) & 31;
        r = (r << 3) | (r >> 2);
        g = (g << 3) | (g >> 2);
        b = (b << 3) | (b >> 2);
        pixels[y * PORT_SCREEN_WIDTH + x] = 0xff000000u | (r << 16) | (g << 8) | b;
      }
    }
  }
  return 0;
}
