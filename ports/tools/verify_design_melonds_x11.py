#!/usr/bin/env python3
"""Development-only Design Room retail replay for melonDS AppImage with Qt XCB.

Run under a dedicated Xvfb display at 1x DS resolution. The upstream emu.py
GDB client drives frame-relative key inputs; PIL captures the actual window.
No emulator, ROM, screenshot or runtime data is part of the source release.
"""
import argparse
import ctypes
import ctypes.util
import os
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('rom', type=Path)
    parser.add_argument('--tag', default='design-retail-x11')
    parser.add_argument('--frames', type=int, default=10000, help='maximum replay VBlanks')
    parser.add_argument('--scenario', type=Path, default=ROOT / 'tools/scenarios/design_room_entry.inp')
    parser.add_argument('--save', type=Path, help='copy a retail save into the isolated emulator directory')
    args = parser.parse_args()
    if not os.environ.get('DISPLAY'):
        parser.error('run with xvfb-run -a -s "-screen 0 800x700x24"')
    if not os.environ.get('MELONDS'):
        parser.error('set MELONDS to the extracted melonDS AppRun executable')
    from PIL import ImageGrab
    sys.path.insert(0, str(ROOT / 'tools'))
    import emu

    original_launch = emu.launch

    def launch_x11(*pos, **kw):
        # Existing launch() isolates HOME/config/save; use the X11 display
        # instead of the Qt VNC plugin missing from the 1.1 AppImage.
        kw['platform'] = None
        return original_launch(*pos, **kw)

    def screen_bounds():
        tree = subprocess.check_output(['xwininfo', '-root', '-tree'], text=True)
        # Qt also creates a hidden 1x1 window whose name contains melonDS.
        for window in re.findall(r'(0x[0-9a-f]+) "[^"\n]*melonDS[^"\n]*"', tree):
            info = subprocess.check_output(['xwininfo', '-id', window], text=True)
            def field(name):
                return int(re.search(r'^\s*' + re.escape(name) + r':\s*(-?\d+)', info, re.M).group(1))
            x, y = field('Absolute upper-left X'), field('Absolute upper-left Y')
            w, h = field('Width'), field('Height')
            if w == 256 and 384 <= h <= 440 and 'Map State: IsViewable' in info:
                return x, y+h-384
        raise ValueError('visible stacked 1x melonDS screen not found')

    def grab_x11(_port):
        x, y = screen_bounds()
        return ImageGrab.grab(bbox=(x, y, x+256, y+384),
                              xdisplay=os.environ['DISPLAY']).convert('RGB')

    # Script actions are encoded as reserved shot names so the existing GDB
    # frame scheduler advances while the actual Qt touch button is held.
    original_shot = emu.Target.shot
    x11 = ctypes.CDLL(ctypes.util.find_library('X11'))
    xtst = ctypes.CDLL(ctypes.util.find_library('Xtst'))
    x11.XOpenDisplay.argtypes = [ctypes.c_char_p]
    x11.XOpenDisplay.restype = ctypes.c_void_p
    x11.XCloseDisplay.argtypes = [ctypes.c_void_p]
    x11.XSync.argtypes = [ctypes.c_void_p, ctypes.c_int]
    xtst.XTestFakeMotionEvent.argtypes = [ctypes.c_void_p, ctypes.c_int, ctypes.c_int, ctypes.c_int, ctypes.c_ulong]
    xtst.XTestFakeButtonEvent.argtypes = [ctypes.c_void_p, ctypes.c_uint, ctypes.c_int, ctypes.c_ulong]
    display = x11.XOpenDisplay(None)
    if not display:
        parser.error('unable to open X11 display for touch replay')
    def shot(self, name):
        match = re.fullmatch(r'touch-(\d+)-(\d+)', name)
        if match or name == 'release-touch':
            if match:
                tx, ty = map(int, match.groups())
                if not (0 <= tx < 256 and 0 <= ty < 192):
                    raise ValueError('touch outside DS lower screen')
                x, y = screen_bounds()
                xtst.XTestFakeMotionEvent(display, -1, x+tx, y+192+ty, 0)
            xtst.XTestFakeButtonEvent(display, 1, bool(match), 0)
            x11.XSync(display, 0)
            return name
        return original_shot(self, name)
    emu.Target.shot = shot

    emu.launch = launch_x11
    emu.vnc_frame = grab_x11
    emu.crop_screens = lambda image: image
    sys.argv = [sys.argv[0], 'run', '--frames', str(args.frames), '--tag', args.tag,
                str(args.scenario.resolve()), str(args.rom.resolve())]
    if args.save:
        sys.argv[2:2] = ['--save', str(args.save.resolve())]
    try:
        return emu.main()
    finally:
        xtst.XTestFakeButtonEvent(display, 1, 0, 0)
        x11.XSync(display, 0)
        x11.XCloseDisplay(display)


if __name__ == '__main__':
    sys.exit(main())
