#!/usr/bin/env python3
"""Write runtime font and text data from the verified AWRE overlay."""
import re
from pathlib import Path
import struct

ROOT = Path(__file__).resolve().parents[2]
SYMBOLS = Path("config/AWRE/arm9/overlays/ov000/symbols.txt")


def read_overlay(rom, overlay_id):
    start, size = struct.unpack_from("<2I", rom, 0x50)
    fat = struct.unpack_from("<I", rom, 0x48)[0]
    for info in struct.iter_unpack("<8I", rom[start:start + size]):
        identifier, address, length, bss, _, _, file_id, flags = info
        if identifier == overlay_id:
            begin, end = struct.unpack_from("<2I", rom, fat + file_id * 8)
            if flags or end - begin != length:
                raise ValueError("Unexpected AWRE overlay format")
            return address, bss, rom[begin:end]
    raise ValueError(f"Missing AWRE overlay {overlay_id}")


def write_ui(destination, overlay, config=ROOT):
    base, bss, data = overlay
    symbols = {
        name: (int(address, 16), int(size))
        for name, size, address in re.findall(
            r"^(\w+) kind:data\(byte\[(\d+)\]\) addr:(0x[0-9a-f]+)",
            (config / SYMBOLS).read_text(encoding="utf-8"), re.M)
    }
    sizes = {address: size for address, size in symbols.values()}

    def region(address, size):
        offset = address - base
        if offset < 0 or offset + size > len(data):
            raise ValueError("UI data reference is outside the overlay")
        return data[offset:offset + size]

    def words(address, count):
        return struct.unpack("<" + "I" * count, region(address, count * 4))

    width_symbol, glyph_symbol, bank_symbol = (
        symbols[name] for name in ("Ov000_gGlyphWidths", "Ov000_gGlyphPixels", "gTextBanks")
    )
    widths = region(*width_symbol)
    glyphs = bytearray()
    for width, pointer in zip(widths, words(glyph_symbol[0], 256), strict=True):
        if width > 8:
            raise ValueError("Glyph width exceeds the original 8-pixel tile")
        pixels = region(pointer, ((width + 1) // 2) * 16) if width else b""
        glyphs.extend(pixels.ljust(64, b"\0"))

    banks = []
    entries = []
    strings = bytearray(b"\0")
    offsets = {}
    for first_id, table in struct.iter_unpack("<2I", region(*bank_symbol)):
        if not table:
            break
        count = sizes[table] // 4
        banks.append(struct.pack("<3I", first_id, len(entries), count))
        for pointer in words(table, count):
            if not pointer:
                entries.append(0xffffffff)
            elif base + len(data) <= pointer < base + len(data) + bss:
                entries.append(0)
            else:
                if pointer not in offsets:
                    offset = pointer - base
                    if not 0 <= offset < len(data):
                        raise ValueError("String address is outside the overlay")
                    end = data.index(b"\0", offset)
                    offsets[pointer] = len(strings)
                    strings.extend(data[offset:end + 1])
                entries.append(offsets[pointer])

    destination.parent.mkdir(parents=True, exist_ok=True)
    header = struct.pack("<4s3I", b"AWU1", len(banks), len(entries), len(strings))
    destination.write_bytes(header + widths + glyphs + b"".join(banks)
                            + struct.pack("<" + "I" * len(entries), *entries) + strings)


if __name__ == "__main__":
    import yaml

    overlay_dir = ROOT / "extract/arm9_overlays"
    metadata = yaml.safe_load((overlay_dir / "overlays.yaml").read_text())["overlays"][0]
    write_ui(ROOT / "build/native/ui_data.bin",
             (metadata["base_address"], metadata["bss_size"],
              (overlay_dir / metadata["file_name"]).read_bytes()))
