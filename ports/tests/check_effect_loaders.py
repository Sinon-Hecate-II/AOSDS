#!/usr/bin/env python3
"""Exercise the actual generated effect loader with synthetic DS command records.

No ROM or retail data is needed. Callback addresses are metadata; stubs are
never executed. The test verifies loading, relocation and useful diagnostics.
"""
import argparse
import re
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
GEN = ROOT / 'build/gen/native-retail-ai/tile_effect_callbacks.c'


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('compiler', nargs='?', default='cc')
    parser.add_argument('--tilefx', type=Path, help='Optional local ROM-generated tilefx.bin; never bundled')
    args = parser.parse_args()
    subprocess.run([sys.executable, str(ROOT / 'ports/runtime/prepare_tile_effects.py')], check=True)
    text = GEN.read_text()
    decl = re.findall(r'^(?:_Alignas\(4\) (?:char|u8)|TaskScriptCmd) PortTile_\w+\[\d+\];$', text, re.M)
    loader = text[text.index('#include "native_battle_art.h"'):]
    callbacks = sorted(set(re.findall(r'\(uintptr_t\)&(\w+)', loader)))
    rows = re.findall(r'if\(!effect_decode\(raw\+(\d+),0x([0-9a-f]+)u,[^,]+,&(\w+)\[(\d+)\]\)\)', loader)
    size = int(re.search(r'static u8 raw\[(\d+)\]', loader)[1])
    assert len(rows) == 30 and len(decl) > 40
    raw = bytearray(size)
    ends = {name: max(int(i) for _, _, n, i in rows if n == name) for _, _, name, _ in rows}
    for offset, ptr, name, index in rows:
        offset, ptr, index = int(offset), int(ptr, 16), int(index)
        op = 26 if ptr == 0x02169e38 else 2 if ptr else 61 if index == ends[name] else 14
        struct.pack_into('<hhI', raw, offset, op, 0, ptr)
    # Original handlers use the current task's script identity, not a pointer operand.
    for offset, ptr, name, index in rows:
        if name == 'PortTile_gScreenShakeScript' and index == '0':
            assert int(ptr,16) == 0
            struct.pack_into('<hhI', raw, int(offset), 23, 0, 0)
        if name == 'PortTile_data_02157480' and index == '0':
            assert int(ptr,16) == 0
            struct.pack_into('<hhI', raw, int(offset), 17, 0, 0)
    with tempfile.TemporaryDirectory() as tmp:
        p = Path(tmp)
        (p/'native_battle_art.h').write_text('''#pragma once
#include <stdint.h>
#include <stddef.h>
typedef uint8_t u8; typedef uint32_t u32; typedef int16_t s16;
typedef struct {s16 op,arg; uintptr_t value;} TaskScriptCmd;
int port_battle_art_read(const char*,const char*,void*,size_t);
''')
        (p/'check.c').write_text('#include "native_battle_art.h"\n#include <stdio.h>\n' + '\n'.join('static void '+n+'(void){}' for n in callbacks) + '\n' + '\n'.join(decl) + '\n' + loader + '''
int port_battle_art_read(const char *n,const char *m,void *dst,size_t size){FILE *f=fopen("raw.bin","rb");if(!f)return 0;int ok=fread(dst,1,size,f)==size;fclose(f);return ok;}
int main(void){if(!port_native_tilefx_load())return 1;
return !(PortTile_gTileEffectTaskScript[3].op==3 && PortTile_gTileEffectTaskScript[3].value==(uintptr_t)&PortTile_WaitCamera);}
''')
        subprocess.run([args.compiler, '-std=c17', str(p/'check.c'), '-o', str(p/'check.exe')], check=True)
        def check(data, expected=None):
            (p/'raw.bin').write_bytes(data)
            r = subprocess.run([str(p/'check.exe')], cwd=p, capture_output=True, text=True)
            if expected is None: assert r.returncode == 0, r.stderr
            else: assert r.returncode == 1 and expected in r.stderr, r.stderr
        check(raw)
        old = bytearray(raw)
        for offset, ptr, name, index in rows:
            if int(index)==ends[name]: struct.pack_into('<h',old,int(offset),0)
        check(old)
        bad=bytearray(raw);bad[int(rows[0][0])+4]^=1;check(bad,'expected relocation=0x020eec7c')
        bad=bytearray(raw);struct.pack_into('<h',bad,int(rows[6][0]),14);check(bad,'invalid final opcode 14')
        bad=bytearray(raw);bad[6212:6218]=b'abcdef';check(bad,'missing string terminator')
        for offset, ptr, name, index in rows:
            if name in ('PortTile_gScreenShakeScript', 'PortTile_data_02157480') and index == '0':
                bad=bytearray(raw);struct.pack_into('<I',bad,int(offset)+4,1)
                check(bad,'expected relocation=0x00000000')
        if args.tilefx:
            blob = args.tilefx.read_bytes()
            magic, length, checksum = struct.unpack_from('<4sIQ', blob)
            payload = blob[16:]
            assert magic == b'AWT1' and length == len(payload) == size
            h = 14695981039346656037
            for byte in payload:
                h = ((h ^ byte) * 1099511628211) & ((1 << 64) - 1)
            assert h == checksum
            check(payload)
            print(f'PASS: local tilefx.bin checksum, {len(rows)} commands and native relocation')
        print('PASS: self-script opcodes 17/23, zero operand validation')
        print('PASS: DS end opcodes 0/61, native camera relocation, bad pointer, bad final opcode, bad string')

if __name__ == '__main__': main()
