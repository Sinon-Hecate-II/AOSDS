"""Original UnitShowTask update, route and sound callbacks for unloading."""
from pathlib import Path
import re,json,hashlib
ROOT=Path(__file__).resolve().parents[2]
FILES=('unit_show_task_run_script','unit_show_task_set_path','unit_show_task_update','unit_show_task_check_visible','unit_show_task_state_move','unit_show_task_state_script','show_entry_play_sound','unit_show_task_play_special_sound','unit_show_task_play_step_sound','unit_show_task_get_terrain_sound')
def main():
 out=ROOT/'build/gen/native-retail-ai'
 rename={'SpriteAnim_SetAnimation':'PortCargo_SetAnimation','UnitShowTask_Destroy':'PortCargo_Destroy','ZoomSpriteTask_StartHeld':'PortCargo_Held','func_ov000_022ad610':'PortCargo_Stop','ShowEntry_Finish':'PortCargo_FinishEntry','UnitShowTask_PlaceSprite':'PortCargo_Place','ScriptSlot_Find':'PortCargo_ScrollPending','func_020f5888':'PortCargo_Scroll','func_020b98e8':'PortCargo_Busy','Unit_IsVisibleToActivePlayers':'PortCargo_UnitVisible','data_ov000_022db6a4':'PortCargo_Directions','gUnitShowEntries':'PortCargo_Entries','data_ov000_022db6b4':'PortCargo_States','Sound_PlaySe':'port_unit_audio_effect','Sound_PlaySubSe':'port_audio_sub','Sound_StopSubSe':'PortCargo_StopSound'}
 pieces=[];origins=[]
 for name in FILES:
  p=ROOT/'src/game/ov000/task'/(name+'.c');raw=p.read_text();origins.append(p)
  for fn in re.findall(r'^(?:void|int|BOOL) (\w+)\([^;{}]*\)\s*\{',raw,re.M):rename[fn]='PortCargo_'+fn
  if name=='unit_show_task_run_script':
   a=raw.index('        if (gLinkPlay != 0 ? MAP_STATE->unk_18 != 21 : 0) {');b=raw.index('        return;',a)
   raw=raw[:a]+'        if(gLinkPlay)port_task_fault("link cargo is outside Normal Battle");\n'+raw[b:]
  pieces.append(raw)
 header=['extern unsigned int gLinkPlay;','#include "cargo_view.h"','#include "native_audio.h"','#include "unit_audio.h"','#include "task_runtime.h"','#include "game/unit_show_entry.h"','#include "native_battle_art.h"','UnitShowEntry PortCargo_Entries[27];','s16 PortCargo_Directions[8];','static const u8 gMapScrollScript[1];','int port_native_cargo_load(void){',' static int loaded;if(loaded)return 1;',' if(!port_battle_art_read("cargo.bin","AWG1",PortCargo_Directions,sizeof(PortCargo_Directions)))return 0;',' for(unsigned i=0;i<27;i++){PortCargo_Entries[i].stepSize=port_unit_map_steps[i];PortCargo_Entries[i].stepSound=port_unit_map_sounds[i];PortCargo_Entries[i].sound=port_unit_map_cargo_sounds[i];}',' loaded=1;return 1;','}']
 bodies=[]
 for raw in pieces:
  raw=re.sub(r'^extern\s+[^;]+;','',raw,flags=re.M)
  for old,new in sorted(rename.items(),key=lambda p:-len(p[0])):raw=re.sub(r'\b'+old+r'\b',new,raw)
  # All external host callbacks have unified, typed declarations in cargo_view.h.
  for name in rename.values():raw=re.sub(r'^\w[\w\s*]*\b'+name+r'\([^;{}]*\);\s*','',raw,flags=re.M)
  for sig in re.findall(r'^(?:void|int|BOOL)\s+PortCargo_\w+\([^;{}]*\)\s*(?=\{)',raw,re.M):header.append(sig.strip()+';')
  bodies.append(raw)
 header+=['void PortCargo_Idle(UnitShowTask *t){(void)t;}','void PortCargo_Delay(UnitShowTask *t){--t->waitFrames;}','void PortCargo_Done(UnitShowTask *t){if(!PortCargo_HeldPending())t->state=UNIT_SHOW_STATE_DELAY;}','UnitShowStateHandler PortCargo_States[]={PortCargo_Idle,PortCargo_Idle,PortCargo_UnitShowTask_StateMove,PortCargo_Delay,PortCargo_UnitShowTask_StateScript,PortCargo_Done};']
 (out/'cargo_callbacks.c').write_text('\n'.join(header+bodies))
 (ROOT/'ports/audit/retail-ai-cargo-source.json').write_text(json.dumps({'parity_verified':False,'generated':'build/gen/native-retail-ai/cargo_callbacks.c','generated_sha256':hashlib.sha256((out/'cargo_callbacks.c').read_bytes()).hexdigest(),'callbacks':[{'source':str(p.relative_to(ROOT)),'sha256':hashlib.sha256(p.read_bytes()).hexdigest()} for p in origins],'native_adaptations':['two standalone native cargo actors; original command/state handlers','bounded route argument instead of reading beyond original two-byte table entry','native camera, sound and rendering callbacks; link mode rejected']},indent=2)+'\n')
if __name__=='__main__':main()
