#!/usr/bin/env python3
"""Compare native background pixels with the repository's graphics extractor."""
import argparse
import ctypes
from pathlib import Path
import struct
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import gfx


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('library', type=Path)
    args = parser.parse_args()
    lib = ctypes.CDLL(str(args.library.resolve()))
    render = lib.port_text_bg
    render.argtypes = [ctypes.c_void_p, ctypes.c_size_t] * 3 + [ctypes.c_int] * 3 + [ctypes.c_uint] * 2 + [ctypes.c_void_p]
    render.restype = ctypes.c_int
    frames = 0
    with tempfile.TemporaryDirectory() as tmp:
        for path in sorted((ROOT / 'extract/files/ohashi').glob('res_wall_*')):
            name = path.relative_to(ROOT / 'extract/files').as_posix()
            spec = gfx.res_spec(name)
            png = Path(tmp) / (path.name + '.png')
            gfx.unpack_res(path.read_bytes(), png, source=name, spec=spec)
            rows, colours = gfx.read_png(png)
            for index, picture in enumerate(spec['pictures']):
                packed = (ROOT / 'build/native-assets' / (path.name + f'_{index}.awbg')).read_bytes()
                _, bpp, width, height, ts, ms, ps = struct.unpack_from('<4s6I', packed)
                tiles = packed[28:28 + ts]
                tilemap = packed[28 + ts:28 + ts + ms]
                palette = packed[28 + ts + ms:]
                if len(palette) != ps:
                    raise ValueError('Bad scene palette size')
                pixels = (ctypes.c_uint32 * (256 * 192))()
                for sx, sy in [(0, 0), (251, 183), (256, 256), (511, 511)]:
                    if render(tiles, ts, tilemap, ms, palette, ps, bpp, width, height, sx, sy, pixels):
                        raise ValueError('Native renderer rejected scene')
                    for y in range(192):
                        row = rows[picture['y'] + (y + sy) % picture['height']]
                        for x in range(256):
                            colour_index = row[picture['x'] + (x + sx) % picture['width']]
                            r, g, b = colours[colour_index]
                            expected = (0xff000000 | r << 16 | g << 8 | b) if colour_index else 0
                            if pixels[y * 256 + x] != expected:
                                raise ValueError(f'{path.name} layer {index}, scroll {sx},{sy}, pixel {x},{y}')
                    frames += 1
    print(f'PASS: {frames} native frames match original extractor ({frames * 256 * 192:,} pixels)')


if __name__ == '__main__':
    main()
