#include "compose.h"
#include <string.h>

static unsigned read16(const uint8_t *p) {
  return p[0] | ((unsigned)p[1] << 8);
}

static uint32_t colour555(unsigned value) {
  unsigned r = value & 31, g = (value >> 5) & 31, b = (value >> 10) & 31;
  return 0xff000000u | (((r << 3) | (r >> 2)) << 16) |
         (((g << 3) | (g >> 2)) << 8) | ((b << 3) | (b >> 2));
}

static int sprite_pixels(const PortSprite *sprite, PortComposeWork *work) {
  int y, x;
  size_t tile_bytes;
  if (!sprite->tiles || !sprite->palette ||
      (sprite->bpp != 4 && sprite->bpp != 8) ||
      sprite->priority < 0 || sprite->priority > 3 ||
      sprite->width < 8 || sprite->width > 64 || sprite->width % 8 ||
      sprite->height < 8 || sprite->height > 64 || sprite->height % 8 ||
      sprite->tile_row_stride < sprite->width / 8 || sprite->tile_row_stride > 32 ||
      sprite->palette_bank < 0 || sprite->palette_bank > 15 ||
      sprite->x < -512 || sprite->x > 511 || sprite->y < -256 || sprite->y > 255) return -1;
  tile_bytes = sprite->bpp == 4 ? 32 : 64;
  for (y = 0; y < sprite->height; ++y) {
    int dy = sprite->y + y;
    int sy = sprite->flip_y ? sprite->height - y - 1 : y;
    if (dy < 0 || dy >= PORT_SCREEN_HEIGHT) continue;
    for (x = 0; x < sprite->width; ++x) {
      int dx = sprite->x + x;
      int sx = sprite->flip_x ? sprite->width - x - 1 : x;
      size_t cell, offset, position;
      unsigned index;
      if (dx < 0 || dx >= PORT_SCREEN_WIDTH) continue;
      position = (size_t)dy * PORT_SCREEN_WIDTH + (unsigned)dx;
      if (work->objects[position]) continue;
      cell = (size_t)(sy / 8) * (unsigned)sprite->tile_row_stride + (unsigned)sx / 8;
      offset = cell * tile_bytes;
      if (offset + tile_bytes > sprite->tile_size) return -1;
      if (sprite->bpp == 4) {
        index = (sprite->tiles[offset + (sy & 7) * 4 + (sx & 7) / 2] >> ((sx & 1) * 4)) & 15;
      } else {
        index = sprite->tiles[offset + (sy & 7) * 8 + (sx & 7)];
      }
      if (!index) continue;
      if (sprite->bpp == 4) index += (unsigned)sprite->palette_bank * 16;
      if ((size_t)index * 2 + 2 > sprite->palette_size) return -1;
      work->objects[position] = colour555(read16(sprite->palette + index * 2));
      work->object_priority[position] = (uint8_t)sprite->priority;
    }
  }
  return 0;
}

int port_compose(const PortBackground backgrounds[4], const PortSprite *sprites,
                 size_t sprite_count, uint32_t backdrop, uint32_t *pixels,
                 PortComposeWork *work) {
  int priority, layer;
  size_t i;
  if (!backgrounds || !pixels || !work || sprite_count > PORT_MAX_SPRITES ||
      (sprite_count && !sprites)) return -1;
  memset(work->objects, 0, sizeof(work->objects));
  memset(work->object_priority, 0, sizeof(work->object_priority));
  for (i = 0; i < sprite_count; ++i) {
    if (sprite_pixels(&sprites[i], work)) return -1;
  }
  for (i = 0; i < PORT_SCREEN_WIDTH * PORT_SCREEN_HEIGHT; ++i) pixels[i] = backdrop | 0xff000000u;
  for (layer = 0; layer < 4; ++layer) {
    if (backgrounds[layer].enabled && (backgrounds[layer].priority < 0 || backgrounds[layer].priority > 3)) return -1;
  }
  for (priority = 3; priority >= 0; --priority) {
    for (layer = 3; layer >= 0; --layer) {
      const PortBackground *bg = &backgrounds[layer];
      if (!bg->enabled || bg->priority != priority) continue;
      if (port_text_bg(bg->tiles, bg->tile_size, bg->map, bg->map_size,
                       bg->palette, bg->palette_size, bg->bpp,
                       bg->width_tiles, bg->height_tiles,
                       bg->scroll_x, bg->scroll_y, work->layer)) return -1;
      for (i = 0; i < PORT_SCREEN_WIDTH * PORT_SCREEN_HEIGHT; ++i) {
        if (work->layer[i]) pixels[i] = work->layer[i];
      }
    }
    for (i = 0; i < PORT_SCREEN_WIDTH * PORT_SCREEN_HEIGHT; ++i) {
      if (work->objects[i] && work->object_priority[i] == priority) pixels[i] = work->objects[i];
    }
  }
  return 0;
}
