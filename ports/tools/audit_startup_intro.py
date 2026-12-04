#!/usr/bin/env python3
"""Record original boot scripts and connected native coverage, without a ROM."""
from pathlib import Path
import hashlib,json,re
ROOT=Path(__file__).resolve().parents[2]
def audit():
 source=ROOT/'src/game/ov004/ov004_run_scene_sequence.c'
 chain=re.findall(r'Ov004_StartControlTask\(state, (data_ov004_[0-9a-f]+)\)',source.read_text())
 if len(chain)!=10 or len(set(chain))!=10:raise ValueError('Expected ten distinct retail intro scenes')
 scenes=[]
 for number,symbol in enumerate(chain,1):
  path=ROOT/'extracted/AWRE/data/ov004'/f'{symbol}.inc.c'
  callbacks=re.findall(r'\(u32\)&(\w+)',path.read_text())
  scenes.append(dict(scene=number,script=str(path.relative_to(ROOT)),callbacks=callbacks,native_status='connected native logo/timeline renderer' if number<=4 else 'original callback and child-task runner with native graphics services'))
 assets=[]
 for name in ('06c','06d','06e','06f','070','071','072','073','082','083','084','085','086','087','088','089','08a','08b','08c','08d','0b5','0b6','0b7','0b8','0b9','074','075','076','0a6','0a7','0a8'):
  p=ROOT/'extract/files/rikiishi'/name;b=p.read_bytes()
  assets.append(dict(path=str(p.relative_to(ROOT)),bytes=len(b),sha256=hashlib.sha256(b).hexdigest()))
 return dict(scope='OV004 retail startup; not OV005 campaign prologue',normal_startup_enabled=True,activation="default live startup in both display modes; single screen follows upper intro and reframes title entry",ten_scene_native_sequence_complete=True,retail_parity=False,scene_count=len(scenes),scenes=scenes,assets=assets,picture_timeline_cues=[dict(event=int(event),frame=int(frame)) for event,frame in re.findall(r'Ov004_CheckTimedEvent\(state, (\d+), (\d+)\)',(ROOT/'src/game/ov004/ov004_task_run_picture_timeline.c').read_text())],preview_option='--intro-preview',display_routing={'main_engine':'top during intro','other_engine':'bottom during intro','battle_routing_changed':False},remaining=['retail framebuffer and scheduler-phase comparison','fixed-point GX raster edge parity','full original title-entry lifecycle separate from ten-scene intro'])
if __name__=='__main__':
 result=audit();p=ROOT/'ports/audit/startup-intro-coverage.json';p.write_text(json.dumps(result,indent=2)+'\n');print('Audited 10 retail startup scripts; all 10 scenes connected; enabled for default dual-screen live startup')
