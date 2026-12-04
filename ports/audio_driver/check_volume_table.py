#!/usr/bin/env python3
"""Check AWRE's game-level player volume table against the runtime formula."""
import argparse
import math
import struct
from pathlib import Path


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('rom', type=Path)
    args = parser.parse_args()
    rom = args.rom.read_bytes()
    assert rom[12:16] == b'AWRE', 'Expected AWRE'
    offset, _, base, size = struct.unpack_from('<4I', rom, 0x20)
    table = 0x02151534 - base
    assert 0 <= table <= size - 256
    original = struct.unpack_from('<128h', rom, offset + table)
    expected = [-723] + [math.floor(200 * math.log10(i / 127) + 0.5) for i in range(1, 128)]
    assert list(original) == expected, 'Volume table mismatch'
    print('PASS: all 128 original ARM9 player-volume entries match the runtime formula')


if __name__ == '__main__':
    main()
