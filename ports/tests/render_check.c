#include "assets.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
  PortLayerAsset layer = {0};
  PortSpriteAsset sprites = {0};
  PortBackground backgrounds[4] = {{0}};
  PortComposeWork *work = NULL;
  uint32_t *pixels = NULL;
  FILE *file = NULL;
  int status = 1;
  unsigned i;
  if (argc != 4) { fprintf(stderr, "Usage: awds_render_check BG.awbg SPRITES.awsp OUT.ppm\n"); return 1; }
  if (port_load_layer(argv[1], &layer) || port_load_sprites(argv[2], 96, 0, &sprites)) goto done;
  work = malloc(sizeof(*work)); pixels = malloc(256 * 192 * sizeof(*pixels));
  if (!work || !pixels) goto done;
  backgrounds[0] = layer.background;
  if (port_compose(backgrounds, sprites.sprites, sprites.count, 0, pixels, work)) goto done;
  file = fopen(argv[3], "wb");
  if (!file) goto done;
  if (fprintf(file, "P6\n256 192\n255\n") < 0) goto done;
  for (i = 0; i < 256 * 192; ++i) {
    unsigned char rgb[3] = {(unsigned char)(pixels[i] >> 16), (unsigned char)(pixels[i] >> 8), (unsigned char)pixels[i]};
    if (fwrite(rgb, 1, 3, file) != 3) goto done;
  }
  if (fclose(file)) { file = NULL; goto done; }
  file = NULL;
  puts("PASS: native C asset loaders and compositor rendered original assets");
  status = 0;
done:
  if (file) fclose(file);
  if (status) fprintf(stderr, "Asset load or render failed\n");
  free(work); free(pixels);
  port_free_layer(&layer); port_free_sprites(&sprites);
  return status;
}
