#!/usr/bin/env python3
"""Run original map tools with a checked, isolated GCC 32-bit layout probe."""
import argparse
import json
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import dsindex
import maps


def main():
    out = ROOT / 'build/native/map-probe'
    out.mkdir(parents=True, exist_ok=True)
    source, obj = out / 'probe.c', out / 'probe.o'
    source.write_text('#include "game/map_header.h"\nMapHeader *probe_header;\n'
                      'PredeployedUnit *probe_unit;\nMapSlotFlags *probe_flags;\nTextRef *probe_text;\n')
    subprocess.run(['gcc', '-m32', '-std=c17', '-ffreestanding', '-gdwarf-2', '-g',
                    '-iquote', str(ROOT / 'include'), '-c', str(source), '-o', str(obj)], check=True)
    dwarf = subprocess.check_output(['objdump', '--dwarf=info', str(obj)], text=True)
    dwarf = re.sub(r'(DW_AT_name\s*:\s*)\(indirect string, offset: [^)]*\): ', r'\1', dwarf)
    records = {rec['name']: rec for rec in dsindex.dwarf_types(dwarf)}
    required = {'MapHeader': 160, 'PredeployedUnit': 13, 'MapSlotFlags': 2, 'TextRef': 4}
    layouts = {name: records[name] for name in required}
    for name, size in required.items():
        if layouts[name]['size'] != size:
            raise ValueError(f'{name} size differs from DS contract')
    # GCC represents anonymous members once; the original parser expects their
    # children beside the anonymous member, as the original compiler emits them.
    union = layouts['TextRef']
    union['fields'] = [child for field in union['fields']
                       for child in (field.get('members', []) if not field['name'] else [field])]
    offsets = {field['name']: field['offset'] for field in layouts['MapHeader']['fields']}
    for name, offset in {'name': 0x14, 'mapCase': 0x26, 'mapData': 0x44,
                         'hardMapData': 0x48, 'units': 0x4c, 'hardUnits': 0x50}.items():
        if offsets[name] != offset:
            raise ValueError(f'Unexpected MapHeader.{name} offset')
    (out / 'layouts.json').write_text(json.dumps(layouts, indent=2) + '\n')
    # Do not overwrite the matching compiler's build/dsindex.json. Only this
    # invocation of the existing map tool receives these four checked layouts.
    maps.layouts = lambda: layouts
    args = argparse.Namespace(out=str(maps.EXTRACTED), assets=str(maps.ASSETS), write_glue=False)
    if maps.cmd_unpack(args):
        raise RuntimeError('Original map unpack failed')
    args = argparse.Namespace(out=str(maps.GEN), assets=str(maps.ASSETS), maps=str(maps.EXTRACTED))
    if maps.cmd_pack(args):
        raise RuntimeError('Original map pack failed')
    print('Map data generated with isolated 32-bit layout evidence; no DS ABI claim beyond checked fields')


if __name__ == '__main__':
    main()
