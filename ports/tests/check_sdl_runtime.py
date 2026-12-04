#!/usr/bin/env python3
"""Verify local SDL2 texture upload/readback using an existing runtime library."""
import ctypes as c
import ctypes.util
import json
import os
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


def main():
    os.environ.setdefault('SDL_VIDEODRIVER', 'dummy')
    name = c.util.find_library('SDL2-2.0') or c.util.find_library('SDL2') or 'SDL2.dll'
    sdl = c.CDLL(name)

    def bind(name, result, arguments):
        function = getattr(sdl, name); function.restype = result; function.argtypes = arguments
        return function

    init = bind('SDL_Init', c.c_int, [c.c_uint])
    error = bind('SDL_GetError', c.c_char_p, [])
    create_window = bind('SDL_CreateWindow', c.c_void_p, [c.c_char_p, c.c_int, c.c_int, c.c_int, c.c_int, c.c_uint])
    create_renderer = bind('SDL_CreateRenderer', c.c_void_p, [c.c_void_p, c.c_int, c.c_uint])
    create_texture = bind('SDL_CreateTexture', c.c_void_p, [c.c_void_p, c.c_uint, c.c_int, c.c_int, c.c_int])
    update = bind('SDL_UpdateTexture', c.c_int, [c.c_void_p, c.c_void_p, c.c_void_p, c.c_int])
    draw = bind('SDL_RenderCopy', c.c_int, [c.c_void_p, c.c_void_p, c.c_void_p, c.c_void_p])
    read = bind('SDL_RenderReadPixels', c.c_int, [c.c_void_p, c.c_void_p, c.c_uint, c.c_void_p, c.c_int])
    present = bind('SDL_RenderPresent', None, [c.c_void_p])
    format_name = bind('SDL_GetPixelFormatName', c.c_char_p, [c.c_uint])
    destroy_texture = bind('SDL_DestroyTexture', None, [c.c_void_p])
    destroy_renderer = bind('SDL_DestroyRenderer', None, [c.c_void_p])
    destroy_window = bind('SDL_DestroyWindow', None, [c.c_void_p])
    quit_sdl = bind('SDL_Quit', None, [])
    # Verify this public format ID with the loaded runtime before use.
    argb8888 = 0x16362004
    if format_name(argb8888) != b'SDL_PIXELFORMAT_ARGB8888':
        raise RuntimeError('Unexpected SDL2 pixel format ABI')
    window = renderer = texture = None

    def check(status):
        if status:
            raise RuntimeError(error().decode())

    try:
        check(init(0x20))
        window = create_window(b'AWDS native renderer test', 0, 0, 256, 192, 8)
        if not window: check(-1)
        renderer = create_renderer(window, -1, 1)
        if not renderer: check(-1)
        texture = create_texture(renderer, argb8888, 1, 256, 192)
        if not texture: check(-1)
        expected = (ROOT / 'build/native-assets/rendering-check.argb').read_bytes()
        source = c.create_string_buffer(expected)
        output = c.create_string_buffer(len(expected))
        check(update(texture, None, source, 256 * 4))
        check(draw(renderer, texture, None, None))
        check(read(renderer, None, argb8888, output, 256 * 4))
        if output.raw != expected:
            raise ValueError('SDL readback differs from native framebuffer')
        present(renderer)
        report = {'status': 'pass', 'pixels': 49152, 'driver': os.environ['SDL_VIDEODRIVER'],
                  'scope': 'SDL2 runtime texture/readback check, not the C viewer or Windows execution'}
        (ROOT / 'build/native/sdl_checks.json').write_text(json.dumps(report, indent=2) + '\n')
        print('PASS: SDL2 runtime uploaded, rendered and read back 49,152 exact framebuffer pixels')
    finally:
        if texture: destroy_texture(texture)
        if renderer: destroy_renderer(renderer)
        if window: destroy_window(window)
        quit_sdl()


if __name__ == '__main__':
    main()
