#!/usr/bin/env python3
"""Exercise the actual SDL2 controller adapter with a virtual mapped gamepad.

The caller supplies the path to a shared library built from controller_input.c.
No physical controller, game ROM, Windows driver, or extracted assets are tested.
"""
import ctypes as c
import os
import sys

os.environ.setdefault('SDL_VIDEODRIVER', 'dummy')
try:
    sdl = c.CDLL('libSDL2-2.0.so.0')
except OSError:
    print('SKIP: SDL2 runtime unavailable')
    sys.exit(77)
if not hasattr(sdl, 'SDL_JoystickAttachVirtual'):
    print('SKIP: SDL2 virtual joystick API unavailable')
    sys.exit(77)
adapter = c.CDLL(sys.argv[1])


def bind(lib, name, result, args):
    fn = getattr(lib, name)
    fn.restype, fn.argtypes = result, args
    return fn


attach = bind(sdl, 'SDL_JoystickAttachVirtual', c.c_int, [c.c_int, c.c_int, c.c_int, c.c_int])
detach = bind(sdl, 'SDL_JoystickDetachVirtual', c.c_int, [c.c_int])
open_joy = bind(sdl, 'SDL_JoystickOpen', c.c_void_p, [c.c_int])
close_joy = bind(sdl, 'SDL_JoystickClose', None, [c.c_void_p])
button = bind(sdl, 'SDL_JoystickSetVirtualButton', c.c_int, [c.c_void_p, c.c_int, c.c_uint8])
axis = bind(sdl, 'SDL_JoystickSetVirtualAxis', c.c_int, [c.c_void_p, c.c_int, c.c_int16])
is_controller = bind(sdl, 'SDL_IsGameController', c.c_int, [c.c_int])
start = bind(adapter, 'controller_open', c.c_int, [c.c_int])
stop = bind(adapter, 'controller_close', None, [])
poll = bind(adapter, 'controller_poll', c.c_uint32, [])
name = bind(adapter, 'controller_name', c.c_char_p, [])
count = bind(adapter, 'controller_count', c.c_int, [])


def verify(launcher):
    assert start(launcher), 'SDL controller init failed'
    idx, joy = -1, None
    try:
        assert poll() == 0 or count() > 0
        if count():
            print('SKIP: real joystick attached; virtual test requires isolated device selection')
            sys.exit(77)
        idx = attach(1, 6, 21, 0)  # SDL_JOYSTICK_TYPE_GAMECONTROLLER
        assert idx >= 0 and is_controller(idx)
        joy = open_joy(idx)
        assert joy
        for a in (4, 5):
            assert axis(joy, a, -32768) == 0  # neutral raw triggers
        assert poll() == 0 and name()
        for k in (0, 1, 8, 11, 14):
            assert button(joy, k, 1) == 0 and poll() == 1 << k
            assert button(joy, k, 0) == 0 and poll() == 0
        assert axis(joy, 0, 25000) == 0 and poll() == 1 << 22
        assert axis(joy, 0, 0) == 0 and poll() == 0
        assert axis(joy, 4, 32767) == 0 and poll() == 1 << 29
        assert axis(joy, 4, -32768) == 0 and poll() == 0
        assert button(joy, 0, 1) == 0 and poll() == 1
        assert detach(idx) == 0
        idx = -1
        assert poll() == 0 and name() is None
        close_joy(joy)
        joy = None
        idx = attach(1, 6, 21, 0)
        assert idx >= 0
        joy = open_joy(idx)
        assert joy
        for a in (4, 5):
            assert axis(joy, a, -32768) == 0
        # A held button at reconnect must be released before it can confirm.
        assert button(joy, 0, 1) == 0 and poll() == 0
        assert button(joy, 0, 0) == 0 and poll() == 0
        assert button(joy, 0, 1) == 0 and poll() == 1
    finally:
        if joy:
            close_joy(joy)
        if idx >= 0:
            detach(idx)
        stop()


verify(1)
# SDL's virtual joystick update doesn't require a display; run both adapter modes.
verify(0)
print('PASS: SDL2 virtual controller, buttons/axes, detach and reconnect for both adapter modes')
