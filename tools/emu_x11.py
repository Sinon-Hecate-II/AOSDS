#!/usr/bin/env python3
"""Run the retail replay helper on an isolated X11 display instead of Qt VNC.
Use xvfb-run -a and the emulator's unscaled 256x384 vertical layout.
Requires Pillow with X11 screenshot support and xwininfo.
"""
import re
import subprocess
from PIL import ImageGrab
import emu

_original_launch = emu.launch


def launch(*args, **kwargs):
    if str(kwargs.get('platform')).startswith('vnc:'):
        kwargs['platform'] = None
    return _original_launch(*args, **kwargs)


def capture(_port):
    windows = []
    for line in subprocess.check_output(['xwininfo', '-root', '-tree'], text=True).splitlines():
        match = re.search(r'(0x[0-9a-f]+).*?"[^\"]*melonDS[^\"]*".*?(\d+)x(\d+)\+', line, re.I)
        if match:
            windows.append((int(match[2]) * int(match[3]), match[1]))
    if not windows:
        raise OSError('melonDS window not found')
    info = subprocess.check_output(['xwininfo', '-id', max(windows)[1]], text=True)
    def get(label):
        return int(re.search(label + r':\s*(-?\d+)', info)[1])
    x, y, w, h = (get(k) for k in ('Absolute upper-left X', 'Absolute upper-left Y', 'Width', 'Height'))
    if w < 256 or h < 384:
        raise OSError('melonDS window is smaller than the original two-screen display')
    image = ImageGrab.grab(bbox=(x, y, x+w, y+h)).convert('RGB')
    return image.crop(((w-256)//2, h-384, (w-256)//2+256, h))


if __name__ == '__main__':
    emu.launch = launch
    emu.vnc_frame = capture
    emu.crop_screens = lambda image: image
    raise SystemExit(emu.main())
