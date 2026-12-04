#ifndef PORT_FONT_H
#define PORT_FONT_H
#include "types.h"
#include "game/text_print.h"
extern u8 Ov000_gGlyphWidths[];
extern u8 *Ov000_gGlyphPixels[];
int Font_DrawGlyph(int c, u16 *dst, int x, int colour);
#endif
