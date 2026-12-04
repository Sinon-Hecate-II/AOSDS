"""Expose retail ov002 read-only resource data, no executable code; DS addresses are interpreted by the native reader."""
from pathlib import Path
import re
ROOT=Path(__file__).resolve().parents[2]
def main():
    symbols=(ROOT/'config/AWRE/arm9/overlays/ov002/symbols.txt').read_text()
    def address(name):
        match=re.search(r'^'+re.escape(name)+r'\s+.*?addr:(0x[0-9a-fA-F]+)',symbols,re.M)
        if not match: raise ValueError('Missing battle symbol '+name)
        return int(match[1],16)
    # All texture cells, animation scripts, filenames and unit records sit in data.
    start=address('data_ov002_023600e4'); end=address('data_ov002_0236bbc0')
    out=ROOT/'build/gen/native-battle'; out.mkdir(parents=True,exist_ok=True)
    names=['data_ov002_0236b170','data_ov002_02369830','data_ov002_02360b90','data_ov002_0236049c','data_ov002_0236bc7c']+['gBattleDrainProfile'+str(i) for i in range(5)]
    header='#ifndef PORT_CUTSCENE_DATA_H\n#define PORT_CUTSCENE_DATA_H\n#include <stdint.h>\n'
    header+=f'#define PORT_BATTLE_DATA_BASE {start}u\n#define PORT_BATTLE_DATA_SIZE {end-start}u\n'
    for name in names: header+=f'#define PORT_{name} {address(name)}u\n'
    empty=re.findall(r'^data_ov002_[0-9a-f]+\s+kind:bss\(size=0x2\) addr:(0x[0-9a-f]+)',symbols,re.M)
    header+='static inline int port_battle_empty_cell(uint32_t p){switch(p){'+''.join('case '+p+':' for p in empty)+'return 1;default:return 0;}}\n'
    header+='extern uint8_t port_battle_data[PORT_BATTLE_DATA_SIZE];\n#endif\n'
    (out/'cutscene_data.h').write_text(header)
if __name__=='__main__':main()
