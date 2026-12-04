#!/usr/bin/env python3
"""Write ignored native lookup test vectors directly from original ROM pointers."""
from pathlib import Path
import struct
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import text


def main():
    ov = text.Ov000()
    banks, _ = text.rom_banks(ov)
    vectors = []
    for bank in banks:
        table_address = ov.symbols[bank['table']][0]
        for index in range(len(bank['entries'])):
            pointer = ov.word(table_address + index * 4)
            if not pointer:
                data = b''
                size = 0xffffffff
            else:
                data = b'' if ov.in_bss(pointer) else ov.cstring(pointer)
                size = len(data)
            vectors.append(struct.pack('<2I', bank['first_id'] + index, size) + data)
    out = ROOT / 'build/native/text_checks.bin'
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_bytes(b'AWTC' + struct.pack('<I', len(vectors)) + b''.join(vectors))
    print(f'Prepared {len(vectors)} original text lookup vectors')


if __name__ == '__main__':
    main()
