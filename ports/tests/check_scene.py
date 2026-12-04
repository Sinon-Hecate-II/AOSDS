#!/usr/bin/env python3
"""Render original tiles through native sprite composition; compare extracted pixels."""
import ctypes as c
import json
from pathlib import Path
import struct
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import gfx


class Background(c.Structure):
    _fields_ = [(n, c.c_void_p) for n in ('tiles', 'map', 'palette')] + [(n, c.c_size_t) for n in ('tile_size', 'map_size', 'palette_size')] + [(n, c.c_uint) for n in ('scroll_x', 'scroll_y')] + [(n, c.c_int) for n in ('enabled', 'priority', 'bpp', 'width_tiles', 'height_tiles')]


class Sprite(c.Structure):
    _fields_ = [(n, c.c_void_p) for n in ('tiles', 'palette')] + [(n, c.c_size_t) for n in ('tile_size', 'palette_size')] + [(n, c.c_int) for n in ('x', 'y', 'width', 'height', 'tile_row_stride', 'bpp', 'palette_bank', 'flip_x', 'flip_y', 'priority')]


class Workspace(c.Structure):
    _fields_ = [('layer', c.c_uint32 * 49152), ('objects', c.c_uint32 * 49152), ('object_priority', c.c_uint8 * 49152)]


def main():
    out = ROOT / 'build/native'
    libpath = out / 'libawds_scene.so'
    subprocess.run(['gcc', '-std=c17', '-shared', '-fPIC', '-DAWDS_NATIVE=1',
                    '-iquote', 'ports/compat', '-iquote', 'include', '-Iports/common',
                    'ports/common/video.c', 'ports/common/compose.c',
                    'src/game/main/text/font_draw_glyph.c', 'src/game/main/text/text_get_print_width.c',
                    'ports/runtime/native_data.c', 'ports/runtime/native_ui_data.c', '-o', str(libpath)], cwd=ROOT, check=True)
    lib = c.CDLL(str(libpath))
    if not lib.port_native_ui_load():
        raise RuntimeError('Prepare local native UI data first')
    lib.port_compose.argtypes = [c.POINTER(Background), c.POINTER(Sprite), c.c_size_t, c.c_uint32, c.c_void_p, c.POINTER(Workspace)]
    lib.port_compose.restype = c.c_int
    lib.Font_DrawGlyph.argtypes = [c.c_int, c.c_void_p, c.c_int, c.c_int]
    lib.Font_DrawGlyph.restype = c.c_int
    keep = []

    def buffer(data):
        value = c.create_string_buffer(data)
        keep.append(value)
        return c.addressof(value)

    assets = ROOT / 'build/native-assets'
    fixture = json.loads((assets / 'scene.json').read_text())
    data = (assets / fixture['background']).read_bytes()
    _, bpp, tw, th, ts, ms, ps = struct.unpack_from('<4s6I', data)
    tiles, tilemap, bgpal = data[28:28 + ts], data[28 + ts:28 + ts + ms], data[28 + ts + ms:]
    backgrounds = (Background * 4)()
    backgrounds[0] = Background(buffer(tiles), buffer(tilemap), buffer(bgpal), ts, ms, ps, 0, 0, 1, 3, bpp, tw, th)
    raw, _ = gfx.describe((ROOT / 'extract/files' / fixture['portrait']).read_bytes())
    palette = (assets / fixture['palette']).read_bytes()
    pieces = gfx.layout_pieces(fixture['layout'], len(raw), 4)
    width, height, rows = gfx.tiles_to_pixels(raw, pieces, 4)
    colours = gfx.bgr555_to_rgb(palette)
    pixels = (c.c_uint32 * 49152)()
    base = (c.c_uint32 * 49152)()
    work = Workspace()
    if lib.port_compose(backgrounds, None, 0, 0, base, c.byref(work)):
        raise ValueError('Background render failed')
    frames = []
    for flip in (0, 1):
        for origin_x, origin_y in ((96, 0), (-12, -17)):
            sprites = (Sprite * len(pieces))()
            offset = 0
            for index, (x, y, w, h) in enumerate(pieces):
                size = w * h // 2
                px = width - x - w if flip else x
                sprites[index] = Sprite(buffer(raw[offset:offset + size]), buffer(palette), size, 32,
                                        origin_x + px, origin_y + y, w, h, w // 8, 4, 0, flip, 0, 0)
                offset += size
            if lib.port_compose(backgrounds, sprites, len(pieces), 0, pixels, c.byref(work)):
                raise ValueError('Sprite composition failed')
            expected = list(base)
            for y in range(height):
                for x in range(width):
                    dx, dy = origin_x + x, origin_y + y
                    colour = rows[y][width - 1 - x if flip else x]
                    if colour and 0 <= dx < 256 and 0 <= dy < 192:
                        r, g, b = colours[colour]
                        expected[dy * 256 + dx] = 0xff000000 | r << 16 | g << 8 | b
            if list(pixels) != expected:
                raise ValueError('Native portrait pixels differ from original extractor')
            frames.append(bytes(pixels))
    (assets / 'composition-check.argb').write_bytes(frames[0])
    ppm = ROOT / 'build/native/render-check.ppm'
    if ppm.exists():
        native = ppm.read_bytes()
        header = b'P6\n256 192\n255\n'
        expected_rgb = bytes(channel for value in struct.unpack('<49152I', frames[0])
                             for channel in ((value >> 16) & 255, (value >> 8) & 255, value & 255))
        if native != header + expected_rgb:
            raise ValueError('C asset loaders differ from the reference composition')
    # Draw a clearly labelled diagnostic with the original glyph routine.
    frame = (c.c_uint32 * 49152).from_buffer_copy(frames[0])
    widths = (c.c_uint8 * 256).in_dll(lib, 'Ov000_gGlyphWidths')
    for line, message in enumerate(('Native asset test', 'Original font')):
        x0, y0 = 8, 151 + line * 17
        for ch in message.encode('ascii'):
            glyph = (c.c_uint16 * 64)()
            advance = lib.Font_DrawGlyph(ch, glyph, 0, 0)
            glyph_bytes = bytes(glyph)
            for y in range(16):
                for x in range(widths[ch]):
                    index = (glyph_bytes[y * 4 + x // 2] >> ((x & 1) * 4)) & 15
                    if index and x0 + x < 256 and y0 + y < 192:
                        frame[(y0 + y) * 256 + x0 + x] = 0xffffffff if index == 10 else 0xff101018
            x0 += advance + 1
    (assets / 'rendering-check.argb').write_bytes(bytes(frame))
    # Use the repository PNG writer; this image has at most 256 background +
    # 16 portrait colours, so reduce exact RGB colours to an indexed palette.
    rgb = [((value >> 16) & 255, (value >> 8) & 255, value & 255) for value in frame]
    unique = list(dict.fromkeys(rgb))
    if len(unique) <= 256:
        lookup = {colour: index for index, colour in enumerate(unique)}
        indexed = [bytes(lookup[colour] for colour in rgb[y * 256:(y + 1) * 256]) for y in range(192)]
        gfx.write_png(assets / 'rendering-check.png', indexed, unique, transparent0=False)
    else:
        from PIL import Image
        image = Image.new('RGB', (256, 192)); image.putdata(rgb)
        image.save(assets / 'rendering-check.png')
    (out / 'scene_checks.json').write_text(json.dumps({'frames': 4, 'pixels': 196608, 'status': 'pass'}) + '\n')
    print('PASS: 4 native portrait/background compositions match original pixels, including flips and clipping')


if __name__ == '__main__':
    main()
