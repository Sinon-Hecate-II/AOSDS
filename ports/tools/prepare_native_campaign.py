"""Copy the original campaign event records without retaining overlay code."""
from pathlib import Path
import re
import struct

from prepare_native_ui import ROOT
from native_rom import read_region
from native_lz77 import unpack

REGISTRY = Path("ports/runtime/campaign_event_symbols.inc")
RECORD_BYTES = {"MAPSCRIPT": 28, "EVENTTRIGGER": 8, "EVENTSCRIPTCOMMAND": 16}


def valid_campaign(path):
    try:
        data = path.read_bytes()
    except OSError:
        return False
    if len(data) != 164300 or data[:4] != b"AWC1":
        return False
    checksum = 14695981039346656037
    for byte in data[4:]:
        checksum = ((checksum ^ byte) * 1099511628211) & 0xffffffffffffffff
    return checksum == 0xe9c0e9e34c724cf4


def write_campaign(destination, overlay, config=ROOT):
    base, _, data = overlay
    registry = (config / REGISTRY).read_text(encoding="utf-8")
    records = bytearray(b"AWC1")
    for kind, address, count in re.findall(
            r"^(MAPSCRIPT|EVENTTRIGGER|EVENTSCRIPTCOMMAND)\(\w+, (0x[0-9a-f]+), (\d+)\)$",
            registry, re.M):
        start = int(address, 16) - base
        end = start + int(count) * RECORD_BYTES[kind]
        if start < 0 or end > len(data):
            raise ValueError("Campaign record is outside overlay 1")
        records.extend(data[start:end])
    if len(records) == 4:
        raise ValueError("Campaign event registry is empty")
    destination.parent.mkdir(parents=True, exist_ok=True)
    destination.write_bytes(records)
    if not valid_campaign(destination):
        raise ValueError("Unexpected AWRE campaign/Survival event data")


MAP_ADDRESS = 0x022B386C
TILE_BYTES = 0x159E8
DEPLOYMENT_ADDRESS = 0x022E6548
DEPLOYMENT_BYTES = 57165
HEADER_ADDRESS = 0x022DBD28
MAP_HEADERS = 257
CO_PICK_ADDRESS = 0x02167CD0
CO_PICK_BYTES = 0x88


def write_maps(destination, overlay, arm9, files):
    base, _, data = overlay
    region = [(base, data)]
    payload = (
        read_region(region, MAP_ADDRESS, TILE_BYTES)
        + read_region(region, DEPLOYMENT_ADDRESS, DEPLOYMENT_BYTES)
        + read_region(region, HEADER_ADDRESS, MAP_HEADERS * 0xA0)
        + read_region(region, HEADER_ADDRESS - 8, 8)
        + read_region(arm9, CO_PICK_ADDRESS, CO_PICK_BYTES)
        + unpack((files / "bmap/003").read_bytes())
    )
    destination.parent.mkdir(parents=True, exist_ok=True)
    destination.write_bytes(b"AWM2" + payload)


def write_credits(destination, overlay):
    base, _, data = overlay
    table = 0x0236A418 - base
    *pages, sentinel = struct.unpack_from("<29I", data, table)
    if sentinel:
        raise ValueError("Staff credit table has no terminator")
    output = bytearray(b"AWK1")
    for page in pages:
        *lines, frames = struct.unpack_from("<13I", data, page - base)
        page_data = bytearray()
        for kind, pointer in zip(lines[::2], lines[1::2], strict=True):
            if not kind:
                continue
            start = pointer - base
            if not 0 <= start < len(data):
                raise ValueError("Staff credit text is outside overlay 5")
            text = data[start:data.index(b"\0", start)]
            if len(text) >= 64:
                raise ValueError("Staff credit exceeds 63 characters")
            page_data.extend(bytes([kind]) + text.ljust(64, b"\0"))
        output.extend(struct.pack("<I", frames) + page_data.ljust(6 * 65, b"\0"))
    destination.parent.mkdir(parents=True, exist_ok=True)
    destination.write_bytes(output)


if __name__ == "__main__":
    import yaml

    overlay_dir = ROOT / "extract/arm9_overlays"
    overlays = yaml.safe_load((overlay_dir / "overlays.yaml").read_text())["overlays"]

    def load_overlay(index):
        metadata = overlays[index]
        return (metadata["base_address"], metadata["bss_size"],
                (overlay_dir / metadata["file_name"]).read_bytes())

    arm9_dir = ROOT / "extract/arm9"
    main = yaml.safe_load((arm9_dir / "arm9.yaml").read_text())
    write_maps(ROOT / "build/native/map_catalog.bin", load_overlay(0),
               [(main["base_address"], (arm9_dir / "arm9.bin").read_bytes())], ROOT / "extract/files")
    write_campaign(ROOT / "build/native/campaign_events.bin", load_overlay(1))
    write_credits(ROOT / "build/native/campaign_credits.bin", load_overlay(5))
