"""Report pixel agreement for two unscaled Design Room screens."""

import argparse
from pathlib import Path

from PIL import Image
from check_design_toolbar_pixels import melonds_rgb

WIDTH, HEIGHT = 256, 192


def count_matching_pixels(native_path: Path, retail: Image.Image, left: int, top: int) -> int:
    native = Image.open(native_path).convert("RGB")
    if native.size != (WIDTH, HEIGHT):
        raise ValueError(f"{native_path} must be an unscaled {WIDTH}×{HEIGHT} capture")
    retail_screen = retail.crop((left, top, left + WIDTH, top + HEIGHT))
    return sum(
        native_rgb == retail_rgb or melonds_rgb(native_rgb) == retail_rgb
        for native_rgb, retail_rgb in zip(native.getdata(), retail_screen.getdata())
    )


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("native_upper", type=Path)
    parser.add_argument("native_lower", type=Path)
    parser.add_argument("retail_frame", type=Path)
    parser.add_argument("--retail-origin", type=int, nargs=2, metavar=("X", "Y"), default=(0, 0))
    args = parser.parse_args()
    retail = Image.open(args.retail_frame).convert("RGB")
    left, top = args.retail_origin
    if left < 0 or top < 0 or left + WIDTH > retail.width or top + 2 * HEIGHT > retail.height:
        parser.error("retail frame must contain two vertically stacked 256×192 screens")

    results = {
        "Upper": count_matching_pixels(args.native_upper, retail, left, top),
        "Lower": count_matching_pixels(args.native_lower, retail, left, top + HEIGHT),
    }
    total = WIDTH * HEIGHT
    for screen, matches in results.items():
        print(f"{screen}: {matches:,}/{total:,} pixels match ({matches / total:.2%})")
    return int(any(matches != total for matches in results.values()))


if __name__ == "__main__":
    raise SystemExit(main())
