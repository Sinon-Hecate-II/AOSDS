#!/usr/bin/env python3
"""Prepare a ROM-free rendering fixture from already extracted local assets."""
from pathlib import Path
import json
import sys
import struct

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import gfx


def main():
    main = gfx.Main()
    co = gfx.co_names().index('JAKE')
    table, _ = gfx.symbol('gCoGraphics')
    row = [main.word(table + (co * gfx.ROW_WORDS + k) * 4) for k in range(gfx.ROW_WORDS)]
    palette = main.bytes(row[gfx.ROW_PALETTES], 32)
    portrait = 'syogun/' + main.string(row[gfx.ROW_FULL_TOP[0]])
    out = ROOT / 'build/native-assets'
    out.mkdir(parents=True, exist_ok=True)
    (out / 'jake_palette.bin').write_bytes(palette)
    fixture = {'background': 'res_wall_john_0.awbg', 'portrait': portrait,
               'palette': 'jake_palette.bin', 'layout': 'co_full_top',
               'note': 'Native asset rendering diagnostic, not a game screen or boot'}
    (out / 'scene.json').write_text(json.dumps(fixture, indent=2) + '\n')
    raw, _ = gfx.describe((ROOT / 'extract/files' / portrait).read_bytes())
    pieces = gfx.layout_pieces('co_full_top', len(raw), 4)
    entries, offset = [], 0
    for x, y, width, height in pieces:
        entries.append(struct.pack('<5I', x, y, width, height, offset))
        offset += width * height // 2
    header = struct.pack('<4s6I', b'AWSP', 144, 192, 4, len(entries), len(palette), len(raw))
    (out / 'jake_portrait.awsp').write_bytes(header + b''.join(entries) + palette + raw)
    print('Prepared portrait/background fixture; rendering it requires no ROM')


if __name__ == '__main__':
    main()
