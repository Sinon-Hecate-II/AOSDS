#include "compose.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr, "Compose failure at line %d\n", __LINE__); return 1; } } while (0)

static PortComposeWork work;
static uint32_t pixels[256 * 192];

int main(void) {
  uint8_t red[32], green[32], blue[64], palette[512] = {0}, map[2048] = {0};
  PortBackground backgrounds[4] = {{0}};
  PortSprite sprites[2] = {{0}};
  memset(red, 0x11, sizeof(red));
  memset(green, 0x22, sizeof(green));
  memset(blue, 3, sizeof(blue));
  palette[2] = 31; palette[4] = 0xe0; palette[5] = 3;
  palette[6] = 0; palette[7] = 0x7c;
  backgrounds[0] = (PortBackground){red, map, palette, 32, 2048, 512, 0, 0, 1, 1, 4, 32, 32};
  backgrounds[1] = (PortBackground){green, map, palette, 32, 2048, 512, 0, 0, 1, 1, 4, 32, 32};
  CHECK(port_compose(backgrounds, NULL, 0, 0, pixels, &work) == 0);
  CHECK(pixels[0] == 0xffff0000u);
  backgrounds[1].priority = 0;
  CHECK(port_compose(backgrounds, NULL, 0, 0, pixels, &work) == 0);
  CHECK(pixels[0] == 0xff00ff00u);
  backgrounds[1].enabled = 0;
  sprites[0] = (PortSprite){blue, palette, 64, 512, 0, 0, 8, 8, 1, 8, 0, 0, 0, 1};
  CHECK(port_compose(backgrounds, sprites, 1, 0, pixels, &work) == 0);
  CHECK(pixels[0] == 0xff0000ffu && pixels[8] == 0xffff0000u);
  sprites[0].priority = 2;
  sprites[1] = (PortSprite){green, palette, 32, 512, 0, 0, 8, 8, 1, 4, 0, 0, 0, 0};
  CHECK(port_compose(backgrounds, sprites, 2, 0, pixels, &work) == 0);
  CHECK(pixels[0] == 0xffff0000u); /* Earlier OBJ wins, then lies behind BG. */
  blue[0] = 0;
  CHECK(port_compose(backgrounds, sprites, 2, 0, pixels, &work) == 0);
  CHECK(pixels[0] == 0xff00ff00u && pixels[1] == 0xffff0000u);
  sprites[0].priority = 0; sprites[0].x = -7; sprites[0].y = -7;
  CHECK(port_compose(backgrounds, sprites, 1, 0, pixels, &work) == 0);
  CHECK(pixels[0] == 0xff0000ffu && pixels[1] == 0xffff0000u);
  backgrounds[0].enabled = 0;
  sprites[0] = (PortSprite){red, palette, 32, 512, 0, 0, 8, 8, 1, 4, 0, 1, 1, 0};
  red[0] = 0x02;
  CHECK(port_compose(backgrounds, sprites, 1, 0x123456, pixels, &work) == 0);
  CHECK(pixels[7 * 256 + 7] == 0xff00ff00u && pixels[7 * 256 + 6] == 0xff123456u);
  sprites[0].tile_size = 31;
  CHECK(port_compose(backgrounds, sprites, 1, 0, pixels, &work) != 0);
  CHECK(port_compose(backgrounds, sprites, 129, 0, pixels, &work) != 0);
  puts("PASS: BG priorities, OBJ ordering, transparency, 4/8-bit sprites, flips and clipping");
  return 0;
}
