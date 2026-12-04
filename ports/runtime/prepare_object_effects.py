"""Transport original map-object/pipe hit and attack completion scripts."""
from pathlib import Path
import re,json,hashlib
from effect_data_codegen import emit
ROOT=Path(__file__).resolve().parents[2]
FILES=['map/'+n+'.c' for n in ('map_object_hit_task_start','pipe_seam_hit_task_start','map_hit_task_show_result','map_object_destroy_minicannon','map_object_destroy_black_crystal','map_object_destroy_weak_point','pipe_seam_break','func_020ed744','func_020eed64','func_020eeda0')]+['func_020ed774.c','func_020eed28.c']
SCRIPTS=['data_02168380','data_02168d68','data_02168e18']
def main():
 out=ROOT/'build/gen/native-retail-ai';out.mkdir(parents=True,exist_ok=True)
 raws=[(ROOT/'src/game/main'/p).read_text() for p in FILES]
 funcs={n for s in raws for n in re.findall(r'^void (\w+)\([^;{}]*\)\s*\{',s,re.M)}
 names={n:'PortObject_'+n for n in funcs|set(SCRIPTS)}
 names.update({'TileEffectTask_Create':'PortTile_Start','MenuDepth_Push':'PortCapture_MenuPush','MenuDepth_Pop':'PortCapture_MenuPop','Sound_DimSong':'PortBlast_Dim','Sound_RestoreSongVolume':'PortBlast_Restore','func_0201d7bc':'PortObject_Busy','func_0201d7a8':'PortObject_Idle','ObjectAttackTask_Finish':'PortObject_Finish','func_020dc698':'PortObject_Refresh','func_020dc55c':'PortObject_AfterAction','ObjectAttack_ShowHit':'PortRetailAi_CountObjectHit','func_020eeddc':'PortObject_HitEffect','data_02168f48':'PortTile_data_02168f48'})
 pieces=['#include "object_effects.h"','#include "blast_effects.h"','#include "game/terrain.h"','BOOL MapObject_GetTargetTile(MapObject*,s16*);','void MapObject_Remove(MapObject*);','void func_020c4018(void);','void func_020c4448(void);','void Combat_WriteBackAttacker(void);','void func_020dd138(int);','extern TaskScriptCmd PortTile_data_02168f48[];','static void PortObject_HitEffect(int x,int y,Task *p){PortTile_Start(x,y,0,p);}']
 decl,loader=emit('objectfx',{},SCRIPTS,names,{'gMapScrollScript':'PortTile_WaitCamera'},'AWO1')
 pieces+=decl
 for s in raws:
  s=re.sub(r'^#include.*\n|^extern\s+[^;]+;','',s,flags=re.M)
  # Original cannon/obelisk wrappers declared a parent as int (ARM pointer).
  s=s.replace('int arg)', 'Task* arg)').replace('(int)task','(Task*)task').replace('TASK_LIST(3)','PortCapture_Root()')
  for a,b in sorted(names.items(),key=lambda x:-len(x[0])):s=re.sub(r'\b'+a+r'\b',b,s)
  pieces+=[s]
 # Cross-callback prototypes precede bodies.
 protos=[]
 for s in pieces:
  for m in re.finditer(r'^void (\w+)\(([^;{}]*)\)\s*\{',s,re.M):protos+=['void '+m[1]+'('+m[2]+');']
 pieces.insert(1,'\n'.join(protos))
 pieces+=loader
 (out/'object_effect_callbacks.c').write_text('\n'.join(pieces))
 (ROOT/'ports/audit/retail-ai-object-source.json').write_text(json.dumps({'parity_verified':False,'callbacks':[{'path':'src/game/main/'+p,'sha256':hashlib.sha256((ROOT/'src/game/main'/p).read_bytes()).hexdigest()} for p in FILES],'scripts':SCRIPTS,'adaptations':['Native task work/pointer-width parents','Shared original 2D tile effects','Native finish-action and map refresh boundary']},indent=2)+'\n')
if __name__=='__main__':main()
