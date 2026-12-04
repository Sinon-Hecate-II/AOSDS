#!/usr/bin/env python3
"""ROM-free extraction/reader regression using synthetic bytes, not retail art."""
import os
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'ports/tools'))
from prepare_native_battle_art import (LAND_NAMES, LAND_PALETTES, symbol_metadata,
                                       write_battle_art, write_blob)


def fixtures(path):
    main = (0x02100000, bytearray(0x80000))
    itcm = (0x01ff8000, bytearray(0x8000))
    dtcm = (0x027c0000, bytearray(0x4000))
    ov0 = (0x022b0000, 0, bytearray(0xb0000))
    ov2 = (0x02360000, 0, bytearray(0xc000))
    ov5 = (0x02360000, 0, bytearray(0x10000))
    ov6 = (0x02360000, 0, bytearray(0x10000))
    def put(region, address, data):
        start = address - region[0]
        assert 0 <= start <= len(region[-1]) - len(data)
        region[-1][start:start+len(data)] = data
    for _, addresses in LAND_NAMES:
        for address in addresses:
            put(main, address, b'abc\0')
    for i, address in enumerate(LAND_PALETTES):
        put(main, address, bytes([i+1])*96)
    meta = symbol_metadata(ROOT)
    # One populated factory OAM record, 26 empty unit rows.
    cell, image, palette = (meta['data_ov000_0234efa4'][1],
                            meta['data_ov000_0234ece4'][1],
                            meta['data_ov000_0234ed04'][1])
    put(ov0, cell, struct.pack('<4H', 1, 2, 3, 4))
    put(ov0, image, b'img\0');put(ov0, palette, b'pal\0')
    row = [0]*15;row[0]=cell;row[5]=image;row[10]=palette
    put(ov0, 0x0234f384+60, struct.pack('<15I', *row))
    move = struct.pack('<12IhHH2x', *([image]*12), 3, 42, 99)
    put(ov0, meta['gUnitShowEntries'][1], move*27)
    put(main, meta['gIconSize'][1]+335*2, b'\x01\x01')
    files=path/'files';(files/'icon').mkdir(parents=True);(files/'bmap').mkdir()
    for bank in range(6):
        (files/f'icon/res_icon{bank}_cg_E').write_bytes(bytes([0x5a])*32 if bank==5 else b'')
    # Literal LZ77: 8 bytes, one zero flag byte, eight literals.
    packed=b'\x10\x08\x00\x00\x00'+b'abcdefgh'
    put(ov0, meta['data_ov000_022cb4ac'][1], packed)
    put(main, meta['data_02166e08'][1], b'dmg\0')
    (files/'bmap/dmg').write_bytes(packed)
    put(ov2, 0x02369784, b'\x03\x04\x00'+bytes(9))
    for unit in range(27):
        put(ov2,0x0236b170+unit*80+76,struct.pack('<I',0x023600e4))
    put(ov2,0x023600e4,struct.pack('<6I',1,2,3,4,5,6))
    (files/'ohashi').mkdir()
    # Synthetic day-call resource with compressed tiles/maps.
    day=bytearray(0x1eac+len(packed));day[0:len(packed)]=packed;day[0x133c:0x133c+len(packed)]=packed
    # The second map's original compressed window is small, so use zero runs.
    def zero_map():
        # First literal zero, followed by 18-byte backreferences, final short run.
        tokens=[(0,b'\0')];remaining=2047
        while remaining:
            if remaining<3:tokens.append((0,b'\0'));remaining-=1
            else:
                n=min(18,remaining);tokens.append((1,bytes([(n-3)<<4,0])));remaining-=n
        return b'\x10\x00\x08\x00'+b''.join(bytes([sum(flag<<(7-j) for j,(flag,_) in enumerate(tokens[i:i+8]))])+b''.join(data for _,data in tokens[i:i+8]) for i in range(0,len(tokens),8))
    for at in (0xf30,0x1aa8):day[at:at+len(zero_map())]=zero_map()
    day[0x1eac:]=packed;(files/'ohashi/res_daycall').write_bytes(day)
    put(main,0x0216826c,struct.pack('<I',12345))
    put(ov6,meta['Ov006_gRoadCellByMask'][1]+2*127,struct.pack('<h',321))
    put(ov6,meta['Ov006_gCellsOpen'][1]+2*49,struct.pack('<h',-12))
    put(main,meta['gCameraPresets'][1],struct.pack('<i',-98765))
    put(ov0,meta['Ov000_gForceRankTable'][1]+12,struct.pack('<B3xII',3,0x7c000001,0x7b000001))
    put(main,meta['gAiProfileMods'][1],b'\x13')
    put(main,meta['gAiProfileTemplates'][1],struct.pack('<I',0x020995a4))
    put(main,meta['data_02161b8c'][1],b'\x02\x03')
    put(main,0x021687a8,bytes(range(27,0,-1)))
    write_battle_art(path, [main,itcm,dtcm], ov0,ov2,ov5,ov6,files,ROOT)
    for name in ('tilefx','capture','objectfx','blastfx'):
        rows=[line.split() for line in (ROOT/'ports/runtime'/f'{name}_data_layout.txt').read_text().splitlines()]
        assert (path/f'{name}.bin').read_bytes()[16:]==b''.join(main[1][int(a,16)-main[0]:int(a,16)-main[0]+int(n)] for _,a,n in rows)
    assert len((path/'cargo.bin').read_bytes())==32


HARNESS = r'''
#include "native_battle_art.h"
#include "native_cpu_data.h"
int port_native_day_load(void);
#include <string.h>
#include <stdio.h>
int main(int argc,char **argv){
 int ok=port_native_battle_art_load() && port_native_cpu_load() && port_native_day_load();
 if(argc>1)return ok?1:0;
 for(unsigned i=0;i<27;i++)if(art_gCoPickOrder_u8[i]!=27-i)return 1;
 if(!ok || gAiProfileMods[0].unk_00[0]!=19 || gAiProfileTemplates[0].unk_00!=0x020995a4 || data_02161b8c[0].modsId!=2 || data_02161b8c[0].templateIds[0]!=3 || strcmp(land_tiles[0],"/bmap/abc") || land_owner_palettes[3][0]!=4 ||
    strcmp(factory_pictures[1][0].image,"img") || factory_pictures[1][0].cells[3]!=4 ||
    strcmp(move_files[26][5],"img") || port_unit_map_steps[26]!=3 || port_unit_map_sounds[26]!=42 || port_unit_map_cargo_sounds[26]!=99 ||
    factory_icons[335].width!=8 || factory_icons[335].tiles[0]!=0x5a ||
    port_unit_sounds[26][5]!=6 || port_unit_cue_lengths[1]!=4 || art_data_0216826c_u32[0]!=12345 || port_direct_Ov006_gRoadCellByMask[127]!=321 ||
    Ov006_gCellsOpen[1][0]!=-12 || gCameraPresets[0].x!=-98765 ||
    Ov000_gForceRankTable[1].column!=3 || Ov000_gForceRankTable[1].name.id!=0x7c000001)return 1;
 return 0;
}
'''


def main():
    # Build the real loader and corner extraction bridge, discarding unrelated
    # original callbacks at link time. No local ROM or game assets are required.
    for name in ('prepare_land.py','prepare_factory.py','prepare_corner_panel.py','prepare_cutscene.py','prepare_day_banner.py'):
        subprocess.run([sys.executable,str(ROOT/'ports/runtime'/name)],cwd=ROOT,check=True)
    with tempfile.TemporaryDirectory() as temporary:
        path=Path(temporary);fixtures(path);(path/'check.c').write_text(HARNESS)
        # Native headers must exclude the original MSL standard-library headers.
        import shutil
        inc=path/'include';inc.mkdir()
        for folder in ('game','sdk'):shutil.copytree(ROOT/'include'/folder,inc/folder)
        for name in ('hw_div.h','hw_sqrt.h'):shutil.copy(ROOT/'include'/name,inc/name)
        shutil.copy(ROOT/'ports/compat/types.h',inc/'types.h')
        command=[os.environ.get('CC','cc'),'-std=c17','-DAWDS_NATIVE=1','-ffunction-sections','-fdata-sections',
                 '-Iports/runtime','-Iports/common','-Iports/compat','-I'+str(inc),'-Ibuild/gen',
                 str(path/'check.c'),'ports/runtime/native_battle_art.c','ports/runtime/native_data.c','ports/runtime/corner_panel.c','ports/runtime/native_cpu_data.c','ports/runtime/day_banner.c',
                 '-Wl,--gc-sections','-o',str(path/'check')]
        subprocess.run(command,cwd=ROOT,check=True)
        env=dict(os.environ,AWDS_DATA=str(path))
        def check(*args):subprocess.run([str(path/'check'),*args],env=env,check=True)
        check()
        cases=0
        for name in ('land.bin','factory.bin','corner.bin','cutscene.bin','field_v3.bin','cpu.bin','day.bin'):
            f=path/name;valid=f.read_bytes()
            for bad in (valid[:-1],valid+b'\0',b'FAIL'+valid[4:],valid[:-1]+bytes([valid[-1]^1])):
                f.write_bytes(bad);check('reject');cases+=1
            f.unlink();check('reject');cases+=1;f.write_bytes(valid)
        # Valid checksum but malformed icon payload (truncated tile data).
        f=path/'factory.bin';valid=f.read_bytes();write_blob(f,b'AWF1',valid[16:-1]);check('reject');f.write_bytes(valid);cases+=1
        f=path/'cpu.bin';valid=f.read_bytes();payload=bytearray(valid[16:])
        # Derive the precise offset from the source-only layout.
        import re
        rows=re.findall(r'^CPU_DATA\(\w+, (\w+), [^,]*, 0x[0-9a-f]+, (\d+)\)$',(ROOT/'ports/runtime/cpu_data_layout.inc').read_text(),re.M)
        payload=bytearray(valid[16:]);offset=0
        for name,size in rows:
            if name=='data_02161b8c':break
            offset+=int(size)
        payload[offset]=255;write_blob(f,b'AWI1',payload);check('reject');f.write_bytes(valid);cases+=1
        print(f'PASS: twelve extracted files, seven native loaders, {cases} invalid-data cases rejected')

if __name__=='__main__':main()
