"""Compare the settled terrain toolbar against a melonDS software-rendered frame."""

import argparse
from pathlib import Path
import sys

from PIL import Image

RUNTIME = Path(__file__).resolve().parents[1] / "runtime"
sys.path.insert(0, str(RUNTIME))
from prepare_co_info import unpack

BUTTON_SIZE = 32
TILE_SIZE = 8
TILE_BYTES = 32
BUTTON_BYTES = 16 * TILE_BYTES
BUTTON_COUNT = 8
SELECTED_TERRAIN_BUTTON = 6
HIGHLIGHT_FRAME_OFFSET = 7


def toolbar_coverage(tiles):
    """Yield screen positions where the selected retail sprite frame is opaque."""
    for button in range(BUTTON_COUNT):
        picture = button
        if button == SELECTED_TERRAIN_BUTTON:
            picture += HIGHLIGHT_FRAME_OFFSET
        for y in range(BUTTON_SIZE):
            for x in range(BUTTON_SIZE):
                tile = (y // TILE_SIZE) * 4 + x // TILE_SIZE
                offset = picture * BUTTON_BYTES + tile * TILE_BYTES
                offset += y % TILE_SIZE * 4 + x % TILE_SIZE // 2
                if (tiles[offset] >> (4 * (x % 2))) & 15:
                    yield button * BUTTON_SIZE + x, y


def melonds_rgb(native_rgb):
    """Map full-range native RGB back to 5 bits and expand as melonDS does."""
    channels = [(value * 31 + 127) // 255 for value in native_rgb]
    return tuple((value << 3) | (value >> 3) for value in channels)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("native_lower", type=Path, help="native 256×192 lower-screen capture")
    parser.add_argument("retail_frame", type=Path, help="unscaled melonDS screenshot")
    parser.add_argument("--retail-origin", type=int, nargs=2, metavar=("X", "Y"), default=(0, 0),
                        help="lower screen origin within the retail screenshot")
    root = Path(__file__).resolve().parents[2]
    parser.add_argument("--tiles", type=Path, default=root / "extract/files/mapedit/000")
    args = parser.parse_args()

    native = Image.open(args.native_lower).convert("RGB")
    retail = Image.open(args.retail_frame).convert("RGB")
    left, top = args.retail_origin
    if native.size != (256, 192):
        parser.error("native capture must be 256×192")
    if left < 0 or top < 0 or left + 256 > retail.width or top + 192 > retail.height:
        parser.error("retail capture must contain a full 256×192 lower screen")

    covered = list(toolbar_coverage(unpack(args.tiles.read_bytes())))
    mismatches = [
        (x, y) for x, y in covered
        if melonds_rgb(native.getpixel((x, y))) != retail.getpixel((left + x, top + y))
    ]
    if mismatches:
        print("First differing coordinates:", mismatches[:8])
    print(f"{len(covered) - len(mismatches)}/{len(covered)} opaque toolbar pixels matched")
    return int(bool(mismatches))


if __name__ == "__main__":
    sys.exit(main())
