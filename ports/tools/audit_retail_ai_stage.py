#!/usr/bin/env python3
"""Source-only readiness gate for the retail AI. Does not compile or execute C."""
from pathlib import Path
import json,re,hashlib
ROOT=Path(__file__).resolve().parents[2]
def main():
 manifest=json.loads((ROOT/'ports/audit/retail-ai-staged-source.json').read_text())
 phases=(ROOT/'src/game/main/ai/ai_data_02161a64.c').read_text()
 tables={}
 for name in ('gAiUnitPhases','gAiUnitPhasesFog'):
  body=phases[phases.index(name):].split('{',1)[1].split('};',1)[0]
  tables[name]=re.findall(r'&([A-Za-z_]\w*)',body)
 stale=[];abi=[]
 for unit in manifest['source_units']:
  for field,path in [('source_sha256',unit['source']),('generated_sha256',unit['generated'])]:
   if hashlib.sha256((ROOT/path).read_bytes()).hexdigest()!=unit[field]:stale.append(path)
  text=(ROOT/unit['generated']).read_text()
  text=re.sub(r'/\*.*?\*/|//[^\n]*','',text,flags=re.S)
  if '(u32)data_027c027c' in text or '(u32)(players)' in text:abi.append(unit['generated'])
 for unit in manifest.get('native_boundary_units',[]):
  if hashlib.sha256((ROOT/unit['generated']).read_bytes()).hexdigest()!=unit['generated_sha256']:stale.append(unit['generated'])
  for origin in unit['origins']:
   if hashlib.sha256((ROOT/origin['source']).read_bytes()).hexdigest()!=origin['source_sha256']:stale.append(origin['source'])
 for name in ('capture','cargo'):
  extra=json.loads((ROOT/('ports/audit/retail-ai-'+name+'-source.json')).read_text())
  if hashlib.sha256((ROOT/extra['generated']).read_bytes()).hexdigest()!=extra['generated_sha256']:stale.append(extra['generated'])
  for origin in extra.get('source_callbacks',extra.get('callbacks',[])):
   path=origin.get('source',origin.get('path'))
   if hashlib.sha256((ROOT/path).read_bytes()).hexdigest()!=origin['sha256']:stale.append(path)
 if len(tables['gAiUnitPhases'])!=32 or len(tables['gAiUnitPhasesFog'])!=38:raise ValueError('Original phase tables changed; review required')
 pending=[
  {'area':'playback','status':'partially connected, activation blocked','detail':'18 Normal Battle gameplay commit branches staged; source supply/repair, capture, unloading and dive/emerge now have native presentation/completion fixtures; object/blast/Oozium presentation remains incomplete; service/dive GX pixel equality is unverified. Code coverage is not parity.'},
  {'area':'turn lifecycle','status':'partially connected','detail':'Original func_020ddb38 owns weather/RNG snapshot/cursor/refresh; prepared advance skips legacy reset and duplicate paralysis clearing. CO/Tag and completion timing still need review.'},
  {'area':'support closure','status':'under review','detail':'Add the remaining original helper/data providers, without linking DS hardware routines or placeholder strategies.'},
  {'area':'native selection','status':'blocked','detail':'Build selector and live CPU/map-reset entry points are wired in source, default off. Native services still refuse activation; Linux full-source live linking and scripted SDL smoke pass; full retail CPU turn activation is still blocked. Windows and CMake are untested.'},
  {'area':'retail undefined behaviour','status':'under review','detail':'Docs record a NULL order-7 cargo callback and an unset occupiedY in sea boarding. Need original instruction/behaviour evidence before assigning host behaviour.'},
  {'area':'verification','status':'partial','detail':'Compilation is authorized. Linux executable service/planner/dive fixtures pass; independent retail decision/RNG/frame comparison has not been performed.'}]
 validation=json.loads((ROOT/'ports/audit/retail-ai-build-validation.json').read_text())
 out={'evidence_scope':'Linux source and fixture validation only; no 1:1 certification','gameplay_action_codes_staged':[2,3,4,5,6,7,8,10,11,12,15,16,17,18,22,23,24,25],'presentation_parity_verified':False,'compiled':validation.get('live_target_linked',False),'runtime_executed':validation.get('smoke_exit_code')==0,'retail_parity_complete':False,'live_engine_switched':False,'phase_tables':tables,'stale_inputs':sorted(set(stale)),'remaining_pointer_truncations':abi,'open_items':pending}
 (ROOT/'ports/audit/retail-ai-readiness.json').write_text(json.dumps(out,indent=2)+'\n')
 print('Source-only audit: clear phases=32, fog phases=38; stale inputs='+str(len(stale))+'; known pointer truncations='+str(len(abi)))
 print('Readiness remains BLOCKED by '+str(len(pending))+' open areas; compilation not invoked.')
 if stale or abi:raise SystemExit(1)
if __name__=='__main__':main()
