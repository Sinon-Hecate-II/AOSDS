#!/usr/bin/env python3
"""Extract standalone Combat rules from the verified local AWRE ROM."""
from pathlib import Path
import argparse
import struct
from prepare_native_ui import read_overlay
ROOT = Path(__file__).resolve().parents[2]


def write_combat(destination, overlay):
    base, _, data = overlay
    def region(addr, size):
        off = addr - base
        if off < 0 or off + size > len(data):
            raise ValueError('Combat table outside overlay 3')
        return data[off:off+size]
    # Store only data records; never ship the overlay executable or ROM.
    speed = region(0x02364cfc, 6*23)
    stats = region(0x02364d88, 6*20)
    result = bytearray(b'AWDSCM02' + speed + stats + region(0x02364cdc, 32))
    for i in range(6):
        preset = region(0x02364e50+i*20, 20)
        if preset[:3] != f'{i:03x}'.encode() or preset[16]&7 != 2:
            raise ValueError('Unexpected solo Combat preset')
        address = struct.unpack_from('<I', preset, 4)[0]
        spawns = []
        for j in range(31):
            record = region(address+6*j, 6)
            if not record[0]: break
            if record[0] > 5: raise ValueError('Unsupported Combat spawn kind')
            spawns.append(record)
        else: raise ValueError('Unterminated Combat spawn list')
        result.extend(bytes((preset[18], preset[17], preset[16] >> 4, preset[13], len(spawns))))
        result.extend(b''.join(spawns).ljust(31*6, b'\0'))
    destination.parent.mkdir(parents=True, exist_ok=True)
    destination.write_bytes(result)

if __name__ == '__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('rom', type=Path)
    args=parser.parse_args()
    from extract_rom import extract
    # setup_native_assets has already verified and extracted this ROM.
    write_combat(ROOT/'build/native/combat_arena.bin', read_overlay(args.rom.read_bytes(),3))
