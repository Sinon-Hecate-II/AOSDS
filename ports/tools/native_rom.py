"""Read address-based data from the exact, verified AWRE image."""
import struct


def arm9_regions(rom):
    offset, _, base, size = struct.unpack_from("<4I", rom, 0x20)
    arm9 = rom[offset:offset + size]
    start, end, source, _, _, packed = struct.unpack_from("<6I", arm9, 0xB00)
    if packed or not base <= source <= start <= end <= base + size:
        raise ValueError("Unexpected AWRE ARM9 layout")
    regions = [(base, arm9[:source - base])]
    at = source - base
    for address, count, _ in struct.iter_unpack("<3I", arm9[start - base:end - base]):
        regions.append((address, arm9[at:at + count]))
        at += count
    return regions


def read_region(regions, address, length):
    for base, data in regions:
        start = address - base
        if 0 <= start <= len(data) - length:
            return data[start:start + length]
    raise ValueError(f"ARM9 data at {address:#x} is outside the supported regions")
