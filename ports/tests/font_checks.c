#include "font.h"
#include "native_data.h"
#include <stdio.h>
#include <string.h>

int main(void) {
  if (!port_native_ui_load()) return 1;
  unsigned glyph, shift, colour, checks = 0;
  for (glyph = 0; glyph < 256; ++glyph) {
    unsigned width = Ov000_gGlyphWidths[glyph];
    unsigned row_bytes = (width + 1) / 2;
    for (shift = 0; shift < 8; ++shift) {
      for (colour = 0; colour < 4; ++colour) {
        u16 output[64] = {0};
        unsigned x, y;
        if (Font_DrawGlyph((int)glyph, output, (int)shift, (int)colour) != (int)width) return 1;
        for (y = 0; y < 16; ++y) {
          for (x = 0; x < 16; ++x) {
            unsigned value = 0, actual;
            const u8 *bytes = (const u8 *)output;
            unsigned offset = (x / 8) * 64 + y * 4 + (x % 8) / 2;
            if (x >= shift && x - shift < row_bytes * 2) {
              unsigned sx = x - shift;
              value = (Ov000_gGlyphPixels[glyph][y * row_bytes + sx / 2] >> ((sx & 1) * 4)) & 15;
              if (value == 10) value += colour;
            }
            actual = (bytes[offset] >> ((x & 1) * 4)) & 15;
            if (actual != value) {
              fprintf(stderr, "Glyph %u shift %u colour %u pixel %u,%u differs\n", glyph, shift, colour, x, y);
              return 1;
            }
          }
        }
        ++checks;
      }
    }
  }
  {
    const u8 sample[] = {'T', 'e', 's', 't', 0};
    int expected = 3 + Ov000_gGlyphWidths['T'] + Ov000_gGlyphWidths['e'] + Ov000_gGlyphWidths['s'] + Ov000_gGlyphWidths['t'];
    if (Text_GetPrintWidth(sample) != expected) return 1;
  }
  printf("PASS: %u original glyph draws, all positions/colours, plus original print width\n", checks);
  return 0;
}
