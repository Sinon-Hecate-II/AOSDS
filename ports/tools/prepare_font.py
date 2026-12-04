#!/usr/bin/env python3
"""Generate native font pointers from the user's extracted overlay data."""
from pathlib import Path
import json
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import text


def main():
    rom = text.Ov000()
    widths = rom.bytes(rom.symbols['Ov000_gGlyphWidths'][0], 256)
    pixels = rom.symbols['Ov000_gGlyphPixels'][0]
    source = ['/* Generated from local game data. Keep out of git. */', '#include "types.h"',
              'u8 Ov000_gGlyphWidths[256] = {' + ','.join(str(value) for value in widths) + '};']
    for glyph, width in enumerate(widths):
        if width > 8:
            raise ValueError('Font glyph does not fit the original row buffer')
        address = rom.word(pixels + glyph * 4)
        count = ((width + 1) // 2) * 16
        raw = rom.bytes(address, count) if count else b'\0'
        if len(raw) != max(count, 1):
            raise ValueError('Glyph pixel data outside overlay')
        source.append(f'static u8 native_glyph_{glyph}[{max(count, 1)}] = {{' + ','.join(str(value) for value in raw) + '};')
    source.append('u8 *Ov000_gGlyphPixels[256] = {' + ','.join(f'native_glyph_{glyph}' for glyph in range(256)) + '};')
    out = ROOT / 'build/gen/native'
    out.mkdir(parents=True, exist_ok=True)
    (out / 'font_data.c').write_text('\n'.join(source) + '\n')
    (out / 'font_info.json').write_text(json.dumps({'glyphs': 256, 'height': 16, 'max_width': max(widths)}) + '\n')
    print('Generated native pointers for 256 original font glyphs')


if __name__ == '__main__':
    main()
