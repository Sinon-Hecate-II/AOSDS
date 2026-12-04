"""Transport original capture scripts/callbacks without a replacement timer."""
from pathlib import Path
import re,hashlib,json
from effect_data_codegen import emit
ROOT=Path(__file__).resolve().parents[2]
FILES=('capture_start_display','capture_picture_init','capture_picture_draw','capture_picture_init_offset','capture_picture_free_sprites','capture_count_up_start','capture_count_up_update','capture_shake_start','capture_shake_update','capture_task_show_completion','capture_done_init','capture_done_draw','capture_count_down_update','property_picture_load','capture_army_gfx_load')
SCRIPTS=('data_021690f8','data_02168df0','data_02168da8','data_02168dc8','data_02168d48','data_02168ea8')
ASSETS=('data_0214a568','data_0214a618','data_0214a670','data_021691b0','data_02169180','data_021691bc','data_021691a8','data_021691ac','data_02168d1c','data_02168d20','data_02168d24','data_02168d28','data_02168d2c','data_02166310')
BIND={'Task_FindByScript':'PortCapture_Find','Task_JumpToLabel':'PortCapture_Jump','SpriteAnim_Create':'PortCapture_CreateSprite','SpriteAnim_SetAnimation':'PortCapture_SetAnimation','SpriteAnim_Free':'PortCapture_FreeSprite','SpriteAnim_Draw':'PortCapture_DrawSprite','File_UnpackTo':'PortCapture_Unpack','File_ReadAt':'PortCapture_ReadAt','Palette_LoadFromFile':'PortCapture_LoadPalette','FS_ChangeDir':'PortCapture_ChangeDir','Oam_SetAffineParams':'PortCapture_Affine','Oam_PutSmallNumber':'PortCapture_Number','Sound_PlaySe':'port_unit_audio_effect','Capture_PlayCompleteSound':'PortCapture_CompleteSound'}
def main():
 out=ROOT/'build/gen/native-retail-ai';out.mkdir(parents=True,exist_ok=True)
 rename={**BIND,**{s:'PortCapture_'+s for s in SCRIPTS+ASSETS},'data_02168d30':'PortCapture_ArmyFiles','data_ov000_022f66c4':'PortCapture_TextFiles','data_ov000_023503a0':'PortCapture_Language'}
 origins=[];raws=[]
 for name in FILES:
  p=ROOT/'src/game/main/units'/(name+'.c');raw=p.read_text();origins.append(p)
  for n in re.findall(r'^void (\w+)\([^;{}]*\)\s*\{',raw,re.M):rename[n]='PortCapture_'+n.removeprefix('Capture_')
  raws.append(raw)
 rename['Capture_StartDisplay']='PortCapture_StartDisplay'
 header=['#include "capture_host.h"']
 decl,loader=emit('capture',{n:('char' if n.startswith('data_02169') or n.startswith('data_02168d') else 'u8') for n in ASSETS},SCRIPTS,rename,{'func_020ec04c':'PortCapture_ResetCount','func_020ebf98':'PortCapture_StartDown','func_020ebfec':'PortCapture_CountSound','func_020ecb04':'PortCapture_FreeDone','MenuDepth_Push':'PortCapture_MenuPush','MenuDepth_Pop':'PortCapture_MenuPop'},'AWA1')
 header+=decl
 header+=['char *data_02168d30[]={(char*)data_02168d2c,(char*)data_02168d2c,(char*)data_02168d20,(char*)data_02168d24,(char*)data_02168d28,(char*)data_02168d1c};','const char *data_ov000_022f66c4[]={"004","004","004","004","004"};','u8 data_ov000_023503a0;']
 for old,new in rename.items():
  # Only declarations/initializers here: include paths must remain original.
  header=[line if line.startswith('#include') else re.sub(r'\b'+old+r'\b',new,line) for line in header]
 pieces=[]
 for raw in raws:
  raw=raw.replace('#include "game/capture_picture_task.h"','#include "capture_types.h"')
  # Local resources above replace cross-TU declarations (const qualifiers in
  # the decompilation differ between the original files).
  raw=re.sub(r'^extern\s+[^;]+;', '', raw,flags=re.M)
  for old,new in sorted(rename.items(),key=lambda p:-len(p[0])):raw=re.sub(r'\b'+old+r'\b',new,raw)
  # Host bindings have one checked declaration, not the original TU's varying
  # opaque pointer prototypes.
  for name in BIND.values():raw=re.sub(r'^\w[\w\s*]*\b'+name+r'\([^;{}]*\);\s*','',raw,flags=re.M)
  raw=raw.replace('Task_Create(PortCapture_data_021690f8, TASK_LIST(3))','Task_Create(PortCapture_data_021690f8, PortCapture_Root())')
  raw=raw.replace('data_027c0280->objVram','PortCapture_Obj()')
  pieces.append(raw)
 # Export callback declarations before scripts. The source callback signatures
 # remain typed; task command pointers retain the original dispatch convention.
 for raw in pieces:
  for sig in re.findall(r'^(?:void|int)\s+PortCapture_\w+\([^;{}]*\)\s*(?=\{)',raw,re.M):header.append(sig.strip()+';')
 sprite_parts=['#include "sprite_transport.h"','static void PortRetailAiSprite_Free(SpriteAnim *s){if(s)s->data=NULL;}']
 sprite_files=('sprite_anim_set_file.c','sprite_anim_advance.c','sprite_anim_restart.c','sprite_anim_set_animation.c','sprite_anim_init.c')
 for filename in sprite_files:
  raw=(ROOT/'src/game/main/graphics'/filename).read_text()
  for name in ('SetFile','Advance','Restart','SetAnimation','Init','Free'):
   raw=raw.replace('SpriteAnim_'+name,'PortRetailAiSprite_'+name)
  raw=raw.replace('*(const u16*)(offset + (int)table)','*(const u16*)((const u8*)table + offset)')
  # The first declaration must share the typed native Free definition's linkage.
  raw=raw.replace('void PortRetailAiSprite_Free(SpriteAnim* sprite);','')
  sprite_parts.append(raw)
 (out/'sprite_transport.c').write_text('\n'.join(sprite_parts))
 (out/'capture_callbacks.c').write_text('\n'.join(header+pieces+loader))
 origins += [ROOT/'src/game/main'/name for name in ('func_020ec04c.c','func_020ebf98.c','func_020ebfec.c','func_020ecb04.c','graphics/oam_put_small_number.c')]
 (ROOT/'ports/audit/retail-ai-capture-source.json').write_text(json.dumps({'parity_verified':False,'generated':'build/gen/native-retail-ai/capture_callbacks.c','generated_sha256':hashlib.sha256((out/'capture_callbacks.c').read_bytes()).hexdigest(),'source_callbacks':[{ 'path':str(p.relative_to(ROOT)),'sha256':hashlib.sha256(p.read_bytes()).hexdigest()} for p in origins],'native_adaptations':['host task private-area offset and fit assertions','host-width callback script pointers','bounded native OBJ/palette and affine queue','isolated original task subtree, original scheduling and waits']},indent=2)+'\n')
if __name__=='__main__':main()
