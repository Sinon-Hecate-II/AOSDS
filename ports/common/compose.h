#ifndef PORT_COMPOSE_H
#define PORT_COMPOSE_H
#include "video.h"
#define PORT_MAX_SPRITES 128

typedef struct PortBackground {
  const uint8_t *tiles, *map, *palette;
  size_t tile_size, map_size, palette_size;
  unsigned scroll_x, scroll_y;
  int enabled, priority, bpp, width_tiles, height_tiles;
} PortBackground;

/* Normalized tile-grid commands. The producer resolves DS mapping modes and
 * VRAM addresses. Lower array index wins between overlapping sprite pixels. */
typedef struct PortSprite {
  const uint8_t *tiles, *palette;
  size_t tile_size, palette_size;
  int x, y, width, height, tile_row_stride;
  int bpp, palette_bank, flip_x, flip_y, priority;
} PortSprite;

typedef struct PortComposeWork {
  uint32_t layer[PORT_SCREEN_WIDTH * PORT_SCREEN_HEIGHT];
  uint32_t objects[PORT_SCREEN_WIDTH * PORT_SCREEN_HEIGHT];
  uint8_t object_priority[PORT_SCREEN_WIDTH * PORT_SCREEN_HEIGHT];
} PortComposeWork;

int port_compose(const PortBackground backgrounds[4], const PortSprite *sprites,
                 size_t sprite_count, uint32_t backdrop, uint32_t *pixels,
                 PortComposeWork *work);
#endif
