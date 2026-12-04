#!/usr/bin/env python3
"""Stage original OV004 scenes 5-10, with host-width task/data pointers.

Original callbacks are retained. DS FIFO writes become explicit bridge calls;
private task/state prefix padding follows native offsetof rather than DS bytes.
"""
from pathlib import Path
import json,re,hashlib
ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'build/gen/native-intro'
ROOTS=['Ov004Task_InitSpriteScene','Ov004Task_PlayTwoTurningQuadsScene','Ov004Task_InitPictureScene','Ov004Task_RunBannerTimeline','Ov004Task_SetupLayer3SceneWithLayers1And2','Ov004Task_PlayTurningQuadScene2','Ov004Task_SetupLayer2Scene','Ov004Task_RunSlidingQuadsTimeline','Ov004Task_SetupLayer3Scene','Ov004Task_PlayTurningQuadScene','Ov004Task_SetupEntryScene','Ov004Task_RunSceneTimeline']
OVERRIDES={'Ov004_GetResourceData','Ov004_FindResource','Ov004_CopyResource','Ov004_UnpackResource','Ov004_UpdateElapsedFrames','Ov004_StartClock','Ov004_ResetClock','Ov004_ApplyBgCharBase','func_ov004_022ada10'}
SERVICES=['Task_Create','Task_Destroy','Task_ResumeScript','Screen_SetCurrent','Screen_SetCurrentGfx','Screen_InitLayers','Screen_SetBgMode','Screen_IsAffineBg','Screen_IsTextBg','Gfx_ClearLayerMap','Gfx_RequestLayerCopy','Palette_Flush','Mem_Copy32','Mem_Zero32','Data_Unpack','TileMap_AddToEntries','Bg_FillRect','Sprite_Queue','func_0200270c','func_020fccd8','BrightnessFade_StartOutBlackScreen0','PaletteFade_StartFromBlack','G3X_Reset','G3X_SetClearColor','G3i_LookAt_','G3i_PerspectiveW_','G3i_OrthoW_','G3_RotY','OS_GetTick']
def write(path,text):
 if not path.exists() or path.read_text()!=text:path.write_text(text)
def clean(s):return re.sub(r'/\*.*?\*/|//[^\n]*','',s,flags=re.S)
def functions(path):
 t=path.read_text();c=clean(t);out=[]
 for m in re.finditer(r'^(?:[A-Za-z_]\w*[ *]+)+(\w+)\([^;{}]*\)\s*\{',c,re.M):
  p=m.end();depth=1
  while depth:
   if c[p]=='{':depth+=1
   elif c[p]=='}':depth-=1
   p+=1
  out.append((m.group(1),c[m.start():p],c[:m.start()]))
 return out

def main():
 OUT.mkdir(parents=True,exist_ok=True)
 defs={};files={}
 for p in (ROOT/'src/game/ov004').glob('*.c'):
  f=functions(p);files[p]=f
  for n,body,prefix in f:defs[n]=(p,body,prefix)
 # Fixed-width, pointer-free arrays can be allocated from metadata alone.
 declarations={}
 for path in (ROOT/'src/game/ov004').glob('*.c'):
  for m in re.finditer(r'(?:extern\s+)?((?:const\s+)?(?:char|u8|u16|u32|s16|TaskScriptCmd|GfxLayer|Ov004SlotInit))\s+(\w+)\[\]',clean(path.read_text())):
   declarations[m.group(2)]=m.group(1).replace('const ','')
 raw={}; structured={}
 overlay=ROOT/'config/AWRE/arm9/overlays/ov004'
 symbols={int(addr,16):name for name,addr in re.findall(r'^(\w+) kind:function[^\n]*? addr:(0x[0-9a-f]+)',(overlay/'symbols.txt').read_text(),re.M)}
 relocs={int(src,16):(int(dst,16),module) for src,dst,module in re.findall(r'^from:(0x[0-9a-f]+) kind:load to:(0x[0-9a-f]+) module:(\S+)',(overlay/'relocs.txt').read_text(),re.M)}
 for line in (ROOT/'config/AWRE/data_inc.txt').read_text().splitlines():
  m=re.match(r'^ov004\s+(\w+)\s+(0x[0-9a-f]+)\s+(0x[0-9a-f]+)\s+(\S+)\s*$',line)
  if not m:continue
  n,addr,size,kind=m.groups();typ=declarations.get(n)
  if (kind=='u8' and typ in ('char','u8')) or (kind=='u32' and typ=='u32'):
   raw[n]=(int(addr,16),int(size,16),typ)
  elif (typ,kind) in (('TaskScriptCmd','{s16,s16,u32}'),('Ov004SlotInit','{s32,s32,s32,s32,s32,s32,s32}')) or (typ=='GfxLayer' and kind in ('{u8,u8,u8[2],u32,u32,u16*,u8,u8[3]}','{u8,u8,u8[2],u32,u32,void*,u8,u8[3]}')):
   structured[n]=(int(addr,16),int(size,16),typ)
 def script_refs(n):
  addr,size,typ=structured[n]
  if size%8:raise ValueError('Invalid script size '+n)
  result={}
  for pos,(dest,module) in relocs.items():
   if addr<=pos<addr+size:
    if (pos-addr)%8!=4 or module!='overlay(4)' or dest not in symbols:raise ValueError('Unsupported script relocation '+n+' '+hex(pos))
    result[(pos-addr)//8]=(dest,symbols[dest])
  return result
 def read_table(n):
  if n in raw or n in structured:return ''
  return None
 q=list(ROOTS);seen=set();data={};scripts=set()
 while q:
  n=q.pop()
  if n in seen or n in OVERRIDES:continue
  if n not in defs:raise ValueError('Missing original callback '+n)
  seen.add(n);body=defs[n][1]
  q += [c for c in re.findall(r'\b(\w+)\s*\(',body) if c in defs and c not in seen]
  for d in re.findall(r'\b(?:data_ov004_[0-9a-f]+|gRikiishi\w+)\b',body):
   s=read_table(d)
   if s is None:continue
   data[d]=s
   if d in structured and structured[d][2]=='TaskScriptCmd':
    scripts.add(d);q += [fn for _,fn in script_refs(d).values()]
   elif re.search(r'^\s*[0-9]+,\s*[0-9]+,\s*\(u32\)&',s,re.M):
    scripts.add(d);q+=re.findall(r'&([A-Za-z_]\w+)',s)
 # Callback names referenced inside scripts may not be directly called.
 all_names=seen|OVERRIDES|set(SERVICES)
 global_names=['gTaskSystemReady','data_027c0280','data_027c0288','data_027c027c','data_027c0284','data_ov004_022bf158','data_ov004_022bf150','data_ov004_022bf154','data_ov004_022bf140']
 names=sorted(all_names|set(global_names)|set(data))
 write(OUT/'namespace.h','\n'.join('#define '+n+' B_'+n for n in names)+'\n')
 # Native state has room for all original slot flags (rather than a one-element view).
 h=(ROOT/'include/game/Unk_ov004_022bf158.h').read_text().replace('u32 unk_998[1];','u32 unk_998[32];').replace('u8 pad_99c[0xa18 - 0x99c];','')
 write(OUT/'state.h',h)
 offsets=json.loads((ROOT/'ports/runtime/intro_original/ds_offsets.json').read_text())
 if hashlib.sha256((ROOT/'include/game/Unk_ov004_022bf158.h').read_text().encode()).hexdigest()!=offsets['_source_header_sha256']:raise ValueError('Original intro state layout changed; refresh DS offset fixture')
 def pads(s):
  def sub(m):
   off=int(m.group(1),16);typ='Ov004Task' if off<0x80 else 'Unk_ov004_022bf158'
   table=offsets[typ];prior=max((int(v,16) for v in table if int(v,16)<=off),default=0);field=table[hex(prior)]
   return 'u8 pad_00[offsetof('+typ+','+field+')'+('+'+str(off-prior) if off!=prior else '')+'];'
  return re.sub(r'u8\s+pad_00\[0x([0-9a-fA-F]+)\];',sub,s)
 source_names=[]
 for path in sorted({defs[n][0] for n in seen}):
  parts=[];prefix=files[path][0][2]
  prefix=re.sub(r'^\s*#include.*$','',prefix,flags=re.M)
  # Data definitions live in generated data.c. Retain private type declarations/prototypes.
  prefix=re.sub(r'\b(?:char|u8|u16|u32|s16|TaskScriptCmd|GfxLayer|Ov004SlotInit)\s+\w+\[\]\s*=\s*\{.*?\};','',prefix,flags=re.S)
  prefix=re.sub(r'^\s*#pragma[^\n]*','',prefix,flags=re.M)
  prefix=re.sub(r'^\s*#define\s+(?:GXFIFO_\w+|REG_\w+).*$', '',prefix,flags=re.M)
  prefix=re.sub(r'\bconst\s+','',prefix)
  for fn in SERVICES+list(OVERRIDES):
   prefix=re.sub(r'^[ \t]*(?:extern\s+)?(?:void|int|Task|BOOL|u64)[ \t\n*]+'+re.escape(fn)+r'\s*\([^;{}]*\)\s*;','',prefix,flags=re.M)
  parts=[prefix]+[body for n,body,_ in files[path] if n in seen]
  s=pads('\n'.join(parts)).replace('const ','').replace('(u32)state->tileMap','(uintptr_t)state->tileMap')
  s=re.sub(r'\*(GXFIFO_\w+|REG_MTX_(?:PUSH|POP|SCALE))\s*=\s*(.*?);',lambda m:'B_GxWrite(B_'+m.group(1)+', '+m.group(2)+');',s,flags=re.S)
  # Non-FIFO register setup becomes bridge register storage.
  s=re.sub(r'\*(REG_\w+)',r'B_\1',s)
  s=s.replace('(int)a0 + 0x800','(int)(uintptr_t)a0 + 0x800')
  s=s.replace('((u16)(t) << 16)','((u32)(u16)(t) << 16)').replace('((u16)(y) << 16)','((u32)(u16)(y) << 16)')
  target=OUT/path.name;write(target,'/* Generated from '+str(path.relative_to(ROOT))+'; original callback logic, native transport. */\n#include "bridge.h"\n'+s+'\n');source_names.append(str(target.relative_to(ROOT)))
 # Dependencies within table initializers (map buffers, nested scripts and file strings).
 pending=list(data)
 while pending:
  d=pending.pop()
  for other in re.findall(r'&?(data_ov004_[0-9a-f]+|gRikiishi\w+)\b',data[d]):
   if other not in data:
    value=read_table(other)
    if value is not None:data[other]=value;pending.append(other)
 # Include the full layer configs/slot defaults used by callbacks.
 missing=[]
 for n in seen:
  for d in re.findall(r'\bdata_ov004_[0-9a-f]+\b',defs[n][1]):
   if d not in data and d not in global_names:missing.append(d)
 if missing:raise ValueError('Unresolved data '+str(sorted(set(missing))))
 # Namespace can grow through data dependencies.
 write(OUT/'namespace.h','\n'.join('#define '+n+' B_'+n for n in sorted(set(names)|set(data)))+'\n')
 write(OUT/'data_decls.h','\n'.join('extern '+declarations.get(n,'char')+' '+n+'[];' for n in sorted(data))+'\n')
 out=['#include "bridge.h"', '#include "intro_data_reader.h"', '#include "native_data.h"', '#include <string.h>']
 callbacks=set(c for d in scripts for c in re.findall(r'&([A-Za-z_]\w+)',data[d]))
 callbacks.update(fn for d in scripts if d in structured for _,fn in script_refs(d).values())
 out += ['extern void '+n+'();' for n in sorted(callbacks)]
 out += ['extern '+declarations.get(n,'char')+' '+n+'[];' for n in sorted(data)]
 for n,s in sorted(data.items()):
  typ=declarations.get(n,'char')
  if n in raw:
   addr,size,typ=raw[n];width=4 if typ=='u32' else 1
   if size % width:raise ValueError('Unaligned intro array '+n)
   out.append(f'{typ} {n}[{size//width}];');continue
  if n in structured:
   addr,size,typ=structured[n];width={'TaskScriptCmd':8,'GfxLayer':20,'Ov004SlotInit':28}[typ]
   if size%width:raise ValueError('Misaligned table '+n)
   out.append(f'{typ} {n}[{size//width}];')
   out.append(f'static unsigned char raw_{n}[{size}];');continue
  s=s.replace('(u32)&','(uintptr_t)&')
  if typ=='GfxLayer':s=re.sub(r'&data_(02177b08|02178b08|02179b08|0217ab08)',r'&B_data_\1',s)
  out.append(typ+' '+n+'[]={'+s+'};')
 out.append('int B_LoadIntroData(void) {')
 out.append('  const PortIntroDataTarget targets[] = {')
 for n in sorted(set(data)&(set(raw)|set(structured)),key=lambda n:(raw.get(n) or structured[n])[0]):
  addr,size,typ=raw.get(n) or structured[n]
  target=n if n in raw else 'raw_'+n
  out.append(f'    {{0x{addr:08x}u, sizeof({target}), {target}, {int(typ=="char")}}},')
 out += ['  };','  FILE *file = port_native_data_open("intro_data_v2.bin");',
         '  if (!file) return 0;',
         '  int ok = port_intro_data_read(file, targets, sizeof(targets)/sizeof(targets[0]));',
         '  fclose(file);','  if (!ok) return 0;']
 for n in sorted(set(data)&set(structured)):
  addr,size,typ=structured[n]
  if typ=='TaskScriptCmd':
   refs=script_refs(n)
   for i in range(size//8):
    ptr,fn=refs.get(i,(0,None))
    callback=f'(uintptr_t)&{fn}' if fn else '0'
    out.append(f'  if (!port_intro_decode_command(raw_{n}+{i*8}, 0x{ptr:08x}u, {callback}, &{n}[{i}].type, &{n}[{i}].arg, &{n}[{i}].value)) return 0;')
   out.append(f'  if ({n}[{size//8-1}].type != 0 && {n}[{size//8-1}].type != 16) return 0;')
  elif typ=='GfxLayer':
   maps={0x02177b08:'B_data_02177b08',0x02178b08:'B_data_02178b08',0x02179b08:'B_data_02179b08',0x0217ab08:'B_data_0217ab08'}
   for i in range(size//20):
    ptr,module=relocs.get(addr+i*20+12,(0,None))
    if ptr and (module!='main' or ptr not in maps):raise ValueError('Unsupported layer map relocation '+n)
    target=maps.get(ptr,'NULL')
    x=f'{n}[{i}]';r=f'raw_{n}+{i*20}'
    out.append(f'  if (!port_intro_decode_layer({r}, 0x{ptr:08x}u, &{x}.mode, &{x}.bg, &{x}.charBase, &{x}.screenBase, &{x}.screenSize)) return 0;')
    out.append(f'  {x}.map = {target};')
  else:
   out.append(f'  _Static_assert(sizeof({n}) == sizeof(raw_{n}), "slot table layout");')
   out.append(f'  memcpy({n}, raw_{n}, sizeof({n}));')
 out += ['  return 1;','}']
 write(OUT/'data.c','\n'.join(out)+'\n');source_names.append(str((OUT/'data.c').relative_to(ROOT)))
 write(OUT/'sources.txt','\n'.join(source_names)+'\n')
 write(OUT/'coverage.json',json.dumps({'source_callbacks':sorted(seen),'source_scripts':sorted(scripts),'source_files':[{'path':str(p.relative_to(ROOT)),'sha256':hashlib.sha256(p.read_bytes()).hexdigest()} for p in sorted({defs[n][0] for n in seen})],'transport_changes':['isolated symbol namespace','host-width script pointers','native offsetof for private prefix padding','explicit GX FIFO transport','defined unsigned vertex packing','host pointer arithmetic','legacy compiler pragmas removed','consistent host const declarations']},indent=2)+'\n')
 print('Staged',len(seen),'original intro callbacks and',len(scripts),'child scripts')
if __name__=='__main__':main()
