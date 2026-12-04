#!/usr/bin/env python3
"""Resolve original C support functions without invoking any build tool.

This is a review manifest, not a claim that runtime/data dependencies are closed.
Hardware/lifecycle boundaries are deliberately left explicit.
"""
from pathlib import Path
import json,re
from audit_retail_ai import functions,clean
ROOT=Path(__file__).resolve().parents[2]
BOUNDARY={'strlen','strcpy','strchr','strstr','fseek','snprintf','fopen','fread','fclose','getenv','setjmp','longjmp','abs','memset','memcpy','PortRetailAi_PowerHook','func_020f5878','func_020f5888','Link_SendPacket','Link_SendWeather','UnitAction_Send','Link_GetOwnPlayer','Link_IsActive'}
CALLBACK={'data_0229e174','gAiQueueRoutine','gAiUnloadTest','gAiUnloadScore','check','test','BOOL','s8','u8','u16','s16','u32','s32','busy','playAction','endTurn','fault','sink'}
KEYWORDS={'if','for','while','switch','sizeof','return','__asm__','_Static_assert'}
def calls(body):
 # Struct-member calls are registered callbacks, not standalone C symbols.
 return {m[1] for m in re.finditer(r'\b(\w+)\s*\(',body)
         if not body[:m.start()].rstrip().endswith(('.', '->'))}-KEYWORDS-CALLBACK

def main():
 index={};parsed={};macros=set()
 for p in sorted((ROOT/'src').rglob('*.c')):
  rel=str(p.relative_to(ROOT));parsed[rel]=functions(p)
  for name in parsed[rel]:index.setdefault(name,[]).append(rel)
 for p in (ROOT/'include').rglob('*.h'):
  macros.update(re.findall(r'^#define\s+(\w+)\s*\(',p.read_text(errors='replace'),re.M))
  macros.update(functions(p))
 staged=(ROOT/'ports/runtime/retail_ai_sources.txt').read_text().splitlines()
 owners={};required={'func_020b4d04','func_020b4da8','func_020b4e84','func_020b5098','func_020b507c','func_020b5198','func_020b52cc'} # Original cargo callback-table targets confirmed by native linker
 for name in staged:
  p=ROOT/name
  if not p.exists():raise ValueError('Stage file missing '+name)
  parsed[name]=functions(p)
  for n in parsed[name]:owners[n]=name
  for b in parsed[name].values():required.update(calls(b))
  macros.update(re.findall(r'^#define\s+(\w+)\s*\(',p.read_text(),re.M))
 provided={}
 for n,b in functions(ROOT/'ports/runtime/task_runtime.c').items():provided[n]='ports/runtime/task_runtime.c'
 for listfile in ('task_sources.txt','boot_sources.txt','battle_sources.txt'):
  for name in (ROOT/'ports/runtime'/listfile).read_text().splitlines():
   if not name or name.startswith('src/game/main/ai/') or name.startswith('build/gen/native-battle/cpu_') or name in ('ports/runtime/cpu_policy.c','ports/runtime/cpu_jump.c'):continue
   p=ROOT/name
   if not p.exists():continue
   defs=functions(p)
   # Native implementation fragments belong to their including C file.
   for inc in re.findall(r'^#include "([^"\n]+\.inc\.c)"',p.read_text(),re.M):
    child=p.parent/inc
    if child.exists():defs.update(functions(child))
   for n in defs:provided[n]=name
 selected=set();pending={};done=set()
 while required-done:
  n=sorted(required-done)[0];done.add(n)
  if n in owners or n in provided or n in macros:continue
  if n in BOUNDARY:pending[n]={'reason':'native ABI or lifecycle boundary','sources':index.get(n,[])};continue
  choices=index.get(n,[])
  # Prefer original gameplay over SDK/ARM7 names, but never guess between
  # multiple gameplay definitions.
  game=[x for x in choices if x.startswith('src/game/')]
  candidates=game or choices
  if len(candidates)!=1:pending[n]={'reason':'missing or ambiguous C provider','sources':choices};continue
  source=candidates[0]
  if source in selected:continue
  selected.add(source)
  for f,b in parsed[source].items():owners[f]=source;required.update(calls(b))
  macros.update(re.findall(r'^#define\s+(\w+)\s*\(',(ROOT/source).read_text(),re.M))
 result={'compiled':False,'linked':False,'data_dependencies_closed':False,'source_files_to_review':sorted(selected),'native_boundaries_or_unresolved':pending,'already_provided_functions':len(provided),'note':'File-level lexical dependency inventory; preprocessor, data aliases, callback signatures and hardware services still require review.'}
 (ROOT/'ports/audit/retail-ai-support-closure.json').write_text(json.dumps(result,indent=2)+'\n')
 (ROOT/'ports/runtime/retail_ai_support_sources.txt').write_text('\n'.join(sorted(selected))+'\n')
 print('Original support C files identified:',len(selected));print('Explicit boundaries or unresolved names:',len(pending))
 print(json.dumps(pending,indent=2))
if __name__=='__main__':main()
