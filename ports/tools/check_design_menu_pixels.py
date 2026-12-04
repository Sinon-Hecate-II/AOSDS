#!/usr/bin/env python3
"""Compare the opaque settled root menu against a 1x retail capture.

Select File (the first row) in both captures. Different map RNG seeds are
allowed: the transparent frame corners and the map itself are excluded.
"""
import argparse
from PIL import Image


def rgb555(rgb):
    return tuple((v * 31 + 127) // 255 for v in rgb)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('native_lower')
    parser.add_argument('retail_stacked')
    args = parser.parse_args()
    native = Image.open(args.native_lower).convert('RGB')
    retail = Image.open(args.retail_stacked).convert('RGB')
    if native.size != (256, 192) or retail.size != (256, 384):
        parser.error('expected unscaled native lower and stacked retail screens')
    points = [(x, y) for y in range(20, 92) for x in range(20, 60)]
    points += [(x, 92) for x in range(21, 59)]
    bad = [(x, y) for x, y in points if
           rgb555(native.getpixel((x, y))) != rgb555(retail.getpixel((x, y+192)))]
    print(f'{len(points)-len(bad)}/{len(points)} opaque menu pixels match in RGB555')
    if bad:
        print('First differences:', bad[:20])
    return int(bool(bad))


if __name__ == '__main__':
    raise SystemExit(main())
