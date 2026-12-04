#ifndef PORT_ASSETS_H
#define PORT_ASSETS_H
#include "compose.h"

typedef struct PortLayerAsset {
  uint8_t *storage;
  PortBackground background;
} PortLayerAsset;

typedef struct PortSpriteAsset {
  uint8_t *storage;
  PortSprite sprites[PORT_MAX_SPRITES];
  size_t count;
} PortSpriteAsset;

int port_load_layer(const char *path, PortLayerAsset *asset);
int port_load_sprites(const char *path, int origin_x, int origin_y, PortSpriteAsset *asset);
void port_free_layer(PortLayerAsset *asset);
void port_free_sprites(PortSpriteAsset *asset);
#endif
