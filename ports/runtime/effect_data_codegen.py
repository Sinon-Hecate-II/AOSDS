"""Generate native task storage and checked relocation from DS metadata, not ROM bytes."""
from pathlib import Path
import re
ROOT=Path(__file__).resolve().parents[2]
META={n:(int(a,16),int(s,16)) for n,a,s in re.findall(r'^main\s+(\w+)\s+(0x[0-9a-f]+)\s+(0x[0-9a-f]+)',(ROOT/'config/AWRE/data_inc.txt').read_text(),re.M)}
SYMBOLS={int(a,16):n for n,a in re.findall(r'^(\w+) .*?addr:(0x[0-9a-f]+)',(ROOT/'config/AWRE/arm9/symbols.txt').read_text(),re.M)}
RELOCS={int(a,16):int(b,16) for a,b in re.findall(r'from:(0x[0-9a-f]+) kind:load to:(0x[0-9a-f]+) module:main',(ROOT/'config/AWRE/arm9/relocs.txt').read_text())}

def emit(prefix, assets, scripts, rename, overrides, magic):
    names=sorted(assets)+list(scripts)
    layout=''.join(f'{n} 0x{META[n][0]:08x} {META[n][1]}\n' for n in names)
    path=ROOT/'ports/runtime'/f'{prefix.lower()}_data_layout.txt'
    if path.exists() and path.read_text()!=layout:raise ValueError('Effect layout differs from checked metadata')
    if not path.exists():path.write_text(layout)
    declarations=[];body=[];offset=0
    for n in names:
        address,size=META[n];target=rename[n]
        if n in assets:
            kind=assets[n];declarations.append(f'_Alignas(4) {kind} {target}[{size}];')
            body.append(f' memcpy({target},raw+{offset},{size});')
            if kind=='char':body.append(f' if(!memchr({target},0,sizeof({target}))){{fprintf(stderr,"Native data: {prefix}.bin {n}: missing string terminator at payload offset {offset}.\\n");return 0;}}')
        else:
            if size%8:raise ValueError(n)
            declarations.append(f'TaskScriptCmd {target}[{size//8}];')
            for i in range(size//8):
                ptr=RELOCS.get(address+i*8+4,0);symbol=SYMBOLS.get(ptr)
                if ptr and symbol is None:raise ValueError(f'Unknown relocation {ptr:x}')
                fn=overrides.get(symbol,rename.get(symbol,symbol)) if symbol else None
                v=f'(uintptr_t)&{fn}' if fn else '0'
                at=offset+i*8; item=f'{target}[{i}]'
                body.append(f' if(!effect_decode(raw+{at},0x{ptr:08x}u,{v},&{item})){{effect_error("{n}",{i},raw+{at},0x{ptr:08x}u);return 0;}}')
                if symbol=='gMapScrollScript':body.append(f' if({item}.op!=26){{effect_error("{n}",{i},raw+{at},0x{ptr:08x}u);return 0;}} {item}.op=3; {item}.arg=0;')
            body.append(f' if({target}[{size//8-1}].op!=0 && {target}[{size//8-1}].op!=16 && {target}[{size//8-1}].op!=61){{fprintf(stderr,"Native data: {prefix}.bin {n}: invalid final opcode %d (record {size//8-1}).\\n",(int){target}[{size//8-1}].op);return 0;}}')
        offset+=size
    # 17 and 23 inspect task->script, not pc->value (see original task handlers).
    # They carry no relocation and the retail records use zero for value.
    loader=['#include "native_battle_art.h"','#include <string.h>','#include <stdio.h>',f'static void effect_error(const char *name,unsigned index,const u8 *p,u32 expected){{fprintf(stderr,"Native data: {prefix}.bin %s[%u]: opcode=%u arg=%u value=0x%08x expected relocation=0x%08x.\\n",name,index,(unsigned)(p[0]|p[1]<<8),(unsigned)(p[2]|p[3]<<8),(unsigned)((u32)p[4]|(u32)p[5]<<8|(u32)p[6]<<16|(u32)p[7]<<24),(unsigned)expected);}}','static int effect_decode(const u8 *p,u32 expected,uintptr_t native,TaskScriptCmd *out){',' u32 value=(u32)p[4]|(u32)p[5]<<8|(u32)p[6]<<16|(u32)p[7]<<24;',' if(expected && value!=expected)return 0;',' out->op=(s16)(p[0]|p[1]<<8);out->arg=(s16)(p[2]|p[3]<<8);out->value=expected?native:value;',' switch(out->op){case 17:case 23:return !expected && !value;case 2:case 3:case 4:case 5:case 6:case 7:case 8:case 9:case 10:case 13:case 20:case 22:case 24:case 26:case 57:case 58:return expected && native;default:return !expected && out->op>=0 && out->op<62;}','}',f'int port_native_{prefix.lower()}_load(void){{',f' static u8 raw[{offset}];static int loaded;if(loaded)return 1;',f' if(!port_battle_art_read("{prefix.lower()}.bin","{magic}",raw,sizeof(raw)))return 0;']+body+[' loaded=1;return 1;','}']
    return declarations,loader
