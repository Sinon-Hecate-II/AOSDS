#!/usr/bin/env python3
"""Source-only AI dependency inventory. Never invokes a compiler or build tool."""
from pathlib import Path
import re,json,hashlib
ROOT=Path(__file__).resolve().parents[2]
FUNC=re.compile(r'^(?:(?:static|inline|const|unsigned|signed)\s+)*(?:[A-Za-z_]\w*)[ \t*\n]+(\w+)\s*\([^;{}]*\)\s*\{',re.M)
COMMENT=re.compile(r'/\*.*?\*/|//[^\n]*',re.S)
def clean(s):return COMMENT.sub(lambda m:'\n'*m[0].count('\n'),s)
def functions(p):
 s=clean(p.read_text(errors='replace'));out={}
 for m in FUNC.finditer(s):
  start=m.end()-1;end=start+1;depth=1
  while depth and end<len(s):depth+=(s[end]=='{')-(s[end]=='}');end+=1
  out[m[1]]=s[start:end]
 return out

def main():
 index={};bodies={}
 for p in sorted((ROOT/'src').rglob('*.c')):
  for n,b in functions(p).items():index.setdefault(n,[]).append(str(p.relative_to(ROOT)));bodies[(str(p.relative_to(ROOT)),n)]=b
 ai=sorted((ROOT/'src/game/main/ai').glob('*.c'))
 own={n for p in ai for n in functions(p)}
 calls={};macros=set()
 for p in list((ROOT/'include').rglob('*.h'))+ai:
  macros.update(re.findall(r'^#define\s+(\w+)\s*\(',p.read_text(errors='replace'),re.M))
 for p in ai:
  for n,b in functions(p).items():
   for callee in re.findall(r'\b(\w+)\s*\(',b):
    if callee in own or callee in macros or callee in ('if','switch','for','while','sizeof','return'):continue
    calls.setdefault(callee,set()).add(n)
 result={'scope':'source inventory only; not compiled, linked, executed or parity-certified','source_files':len(ai),'defined_functions':len(own),'external_functions':[{ 'symbol':n,'sources':index.get(n,[]),'callers':sorted(v)} for n,v in sorted(calls.items())],'source_sha256':{str(p.relative_to(ROOT)):hashlib.sha256(p.read_bytes()).hexdigest() for p in ai}}
 out=ROOT/'ports/audit/retail-ai-source-inventory.json';out.write_text(json.dumps(result,indent=2)+'\n')
 print(json.dumps({'files':len(ai),'functions':len(own),'external_names':len(calls),'without_source':[n for n in calls if n not in index]},indent=2))
if __name__=='__main__':main()
