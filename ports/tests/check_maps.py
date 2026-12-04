#!/usr/bin/env python3
"""Check original generated map C against overlay bytes, without game execution."""
import ctypes
import json
from pathlib import Path
import re
import subprocess
import sys
import yaml

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import maps


def run(*args):
    subprocess.run(list(args), cwd=ROOT, check=True)


def main():
    rom = maps.Rom()
    table = rom.symbol('Ov000_gMapHeaders')
    out = ROOT / 'build/native'
    legend = maps.load_legend(ROOT / maps.ASSETS / maps.LEGEND)
    cache = {}

    def document(relative):
        if relative not in cache:
            cache[relative] = yaml.safe_load((ROOT / maps.EXTRACTED / relative).read_text())
        return cache[relative]

    expected_tiles = bytearray()
    tile_count = 0
    for relative, key, _ in maps.glue(ROOT / maps.ASSETS / 'tiles.txt'):
        identifier = int(relative.split('/')[-1][:3], 16)
        pointer = rom.word(table + identifier * 160 + (0x48 if key == 'hardTiles' else 0x44))
        raw, consumed = maps.lz_unpack(rom.data, pointer - rom.base)
        restored = maps.tile_bytes(document(relative)[key], legend, relative)
        if raw != restored:
            raise ValueError('Map YAML tiles differ from original bytes')
        packed = maps.pad4(maps.lz_pack(restored))
        original = rom.read(pointer, (consumed + 3) & ~3)
        if packed != original:
            raise ValueError('Recompressed map differs from original bytes')
        expected_tiles.extend(original)
        tile_count += 1
    run('gcc', '-std=c17', '-shared', '-fPIC', '-iquote', 'ports/compat', '-iquote', 'include',
        '-Ibuild/gen', 'src/game/ov000/map/map_tiles.c', '-o', str(out / 'libawds_map_tiles.so'))
    lib = ctypes.CDLL(str(out / 'libawds_map_tiles.so'))
    actual_tiles = (ctypes.c_ubyte * len(expected_tiles)).in_dll(lib, 'Ov000_gMapTiles')
    if bytes(actual_tiles) != expected_tiles:
        raise ValueError('Native compiled map tile storage differs from original')

    # Unit rows contain no pointers. Compile original code freestanding with
    # 32-bit pointers so its included DS header layout checks remain active.
    obj = out / 'map_units_ds_layout.o'
    data = out / 'map_units_ds_layout.data'
    run('gcc', '-m32', '-std=c17', '-ffreestanding', '-iquote', 'include', '-Ibuild/gen',
        '-c', 'src/game/ov000/map/map_units.c', '-o', str(obj))
    run('objcopy', '-O', 'binary', '--only-section=.data', str(obj), str(data))
    symbols = {}
    listing = subprocess.check_output(['nm', '-S', '--defined-only', str(obj)], text=True)
    for line in listing.splitlines():
        match = re.fullmatch(r'([0-9a-f]+) ([0-9a-f]+) [Dd] (\w+)', line)
        if match:
            symbols[match[3]] = int(match[1], 16), int(match[2], 16)
    compiled = data.read_bytes()
    unit_count = 0
    for relative, key, _ in maps.glue(ROOT / maps.ASSETS / 'units.txt'):
        identifier = int(relative.split('/')[-1][:3], 16)
        pointer = rom.word(table + identifier * 160 + (0x50 if key == 'hardUnits' else 0x4c))
        end = pointer
        while rom.read(end, 1) != b'\xff':
            end += 13
            if end - pointer > len(rom.data):
                raise ValueError('Unit list has no end record')
        end += 13
        offset, size = symbols[maps.unit_list_name(relative, key)]
        if size != end - pointer or compiled[offset:offset + size] != rom.read(pointer, size):
            raise ValueError('Compiled unit records differ from original bytes')
        unit_count += 1
    report = {'native_map_tile_blocks': tile_count, 'map_tile_bytes': len(expected_tiles),
              'ds_layout_unit_lists': unit_count, 'status': 'pass',
              'scope': 'Native byte storage and DS-layout data checks, not map gameplay'}
    (out / 'map_checks.json').write_text(json.dumps(report, indent=2) + '\n')
    print(f'PASS: {tile_count} native map tile blocks and {unit_count} DS-layout unit lists match ROM bytes')


if __name__ == '__main__':
    main()
