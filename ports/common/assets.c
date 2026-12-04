#include "assets.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint32_t read32(const uint8_t *p) {
  return p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static uint8_t *read_asset(const char *path, size_t *size) {
  FILE *file;
  long length;
  uint8_t *data;
  if (!path || !(file = fopen(path, "rb"))) return NULL;
  if (fseek(file, 0, SEEK_END) || (length = ftell(file)) < 28 || length > 2097152 || fseek(file, 0, SEEK_SET)) {
    fclose(file); return NULL;
  }
  data = malloc((size_t)length);
  if (!data) { fclose(file); return NULL; }
  if (fread(data, 1, (size_t)length, file) != (size_t)length) {
    free(data); fclose(file); return NULL;
  }
  fclose(file);
  *size = (size_t)length;
  return data;
}

int port_load_layer(const char *path, PortLayerAsset *asset) {
  size_t size, ts, ms, ps;
  unsigned bpp, width, height;
  uint8_t *data;
  if (!asset) return -1;
  memset(asset, 0, sizeof(*asset));
  data = read_asset(path, &size);
  if (!data) return -1;
  bpp = read32(data + 4); width = read32(data + 8); height = read32(data + 12);
  ts = read32(data + 16); ms = read32(data + 20); ps = read32(data + 24);
  if (memcmp(data, "AWBG", 4) || (bpp != 4 && bpp != 8) ||
      (width != 32 && width != 64) || (height != 32 && height != 64) ||
      ts > 1048576 || ms > 8192 || ps > 8192 ||
      ts % (bpp == 4 ? 32 : 64) || ms != (size_t)width * height * 2 ||
      ps < 32 || ps % 2 || 28 + ts + ms + ps != size) {
    free(data); return -1;
  }
  asset->storage = data;
  asset->background = (PortBackground){data + 28, data + 28 + ts, data + 28 + ts + ms,
                                       ts, ms, ps, 0, 0, 1, 3, (int)bpp, (int)width, (int)height};
  return 0;
}

int port_load_sprites(const char *path, int origin_x, int origin_y, PortSpriteAsset *asset) {
  size_t size, count, ps, ts, header, i;
  uint8_t *data;
  unsigned bpp;
  if (!asset || origin_x < -256 || origin_x > 255 || origin_y < -192 || origin_y > 191) return -1;
  memset(asset, 0, sizeof(*asset));
  data = read_asset(path, &size);
  if (!data) return -1;
  bpp = read32(data + 12); count = read32(data + 16);
  ps = read32(data + 20); ts = read32(data + 24);
  header = 28 + count * 20;
  if (memcmp(data, "AWSP", 4) || (bpp != 4 && bpp != 8) || count > PORT_MAX_SPRITES ||
      ps < 32 || ps > 8192 || ps % 2 || ts > 1048576 || header + ps + ts != size) {
    free(data); return -1;
  }
  for (i = 0; i < count; ++i) {
    const uint8_t *entry = data + 28 + i * 20;
    unsigned x = read32(entry), y = read32(entry + 4), w = read32(entry + 8), h = read32(entry + 12);
    size_t offset = read32(entry + 16), bytes;
    if (x > 255 || y > 191 || w < 8 || w > 64 || w % 8 || h < 8 || h > 64 || h % 8) {
      free(data); return -1;
    }
    bytes = (size_t)w * h * bpp / 8;
    if (offset > ts || bytes > ts - offset) { free(data); return -1; }
    asset->sprites[i] = (PortSprite){data + header + ps + offset, data + header,
                                     bytes, ps, origin_x + (int)x, origin_y + (int)y,
                                     (int)w, (int)h, (int)w / 8, (int)bpp, 0, 0, 0, 0};
  }
  asset->storage = data;
  asset->count = count;
  return 0;
}

void port_free_layer(PortLayerAsset *asset) {
  if (asset) { free(asset->storage); memset(asset, 0, sizeof(*asset)); }
}
void port_free_sprites(PortSpriteAsset *asset) {
  if (asset) { free(asset->storage); memset(asset, 0, sizeof(*asset)); }
}
