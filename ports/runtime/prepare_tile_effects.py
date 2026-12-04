"""Original tile-effect, screen flash/shake and destruction task transport."""
from pathlib import Path
import re,json,hashlib
from effect_data_codegen import emit
ROOT=Path(__file__).resolve().parents[2]
FILES=['map/map_sprite_task_load_kind_graphics.c','map/map_sprite_task_play_kind_effects.c','map/tile_effect_task_update.c','tile_effect_task_destroy.c','screen/screen_shake_init.c','screen/screen_shake_update.c','screen/screen_shake_end.c','screen/screen_flash_init.c','screen/screen_flash_update_fade_in.c','screen/screen_flash_update_hold.c','screen/screen_flash_update_fade_out.c','screen/screen_flash_end.c','units/unit_crash_scroll_to_unit.c','units/unit_destroy_task_play_effect_and_remove.c','graphics/sprite_anim_load_affine_params.c']
SCRIPTS=['gTileEffectTaskScript','gScreenShakeScript','data_02157480','data_02168f48']
def main():
 out=ROOT/'build/gen/native-retail-ai';out.mkdir(parents=True,exist_ok=True)
 raws=[(ROOT/'src/game/main'/f).read_text() for f in FILES]
 names={n:'PortTile_'+n for s in raws for n in re.findall(r'^void (\w+)\([^;{}]*\)\s*\{',s,re.M)}
 assets=set(re.findall(r'^extern (?:const )?(?:char|u8) (\w+)\[\]',raws[0],re.M))|{'data_021571fc','data_02157210','data_021574c0','data_02157364'}
 names.update({n:'PortTile_'+n for n in assets|set(SCRIPTS)})
 names.update({'Oam_SetAffineParams':'PortCapture_Affine','Sound_PlaySe':'port_unit_audio_effect','FS_ChangeDir':'PortCapture_ChangeDir','File_UnpackTo':'PortCapture_Unpack','Palette_LoadFromFile':'PortCapture_LoadPalette','SpriteAnim_Create':'PortCapture_CreateSprite','SpriteAnim_Free':'PortCapture_FreeSprite','SpriteAnim_Draw':'PortCapture_DrawMapSprite','ScreenShake_Start':'PortTile_Shake','ScreenFlash_Start':'PortTile_Flash','func_02021b20':'PortTile_Event','func_020f5888':'PortTile_Scroll','func_020c7388':'PortTile_Remove','func_020c8888':'PortTile_Refresh','TileEffectTask_Create':'PortTile_Start','MenuDepth_Push':'PortCapture_MenuPush','MenuDepth_Pop':'PortCapture_MenuPop','Game_EnterState18':'PortTile_Refresh','TileEffectTask_ScrollToTile':'PortTile_ScrollTask','gScreenShakeX':'PortTile_ShakeX','gScreenShakeY':'PortTile_ShakeY'})
 result=['#include "tile_effects.h"', '#include "game/Unk_02088d04.h"']
 decl,loader=emit('tilefx',{n:('char' if n.startswith('data_02169') else 'u8') for n in assets},SCRIPTS,names,{'gMapScrollScript':'PortTile_WaitCamera'},'AWT1')
 result+=decl
 for file,raw in zip(FILES,raws):
  raw=re.sub(r'^#include.*\n|^extern\s+[^;]+;','',raw,flags=re.M)
  if file==FILES[0]:
   start=raw.index('  if (SpriteAnim_Find(NULL)')
   end=raw.index('\n  switch (task->kind)',start)
   raw=raw[:start]+"""  task->sprite = SpriteAnim_Create(anim, 1, 2);
  if (!task->sprite) return;
  FS_ChangeDir(data_02169180);
  if (data_027c027c == data_027c0288.unk_00) {
    PortCapture_LoadEffectTexture(file3d, palette);
  } else {
    task->sprite->tileBase = (5 << 12) | 404;
    File_UnpackTo(PortCapture_Obj() + 404 * 32, file2d);
    Palette_LoadFromFile(palette, 0, (5 + 16) << 5, 32);
  }
"""+raw[end:]
  if file=='map/tile_effect_task_update.c':
   start=raw.index('  if (data_027c027c ==')
   fallback=raw.index('  } else {',start)
   raw=raw[:start]+"""  if (data_027c027c == data_027c0288.unk_00) {
    if (!PortCapture_DrawEffect(task->sprite, task->x * 16 + 8, task->y * 16 + 16)) {
      Task_ResumeScript(task);
    }
"""+raw[fallback:]
   raw=raw.replace('  Vec3 pos;','')
  raw=raw.replace('task->unk_58 != task->unk_44','task->unk_58 != (u32)task->unk_44')
  raw=raw.replace('COS(entry->angle) << 4','COS(entry->angle) * 16').replace('-SIN(entry->angle) << 4','-SIN(entry->angle) * 16').replace('SIN(entry->angle) << 4','SIN(entry->angle) * 16')
  raw=raw.replace('task->parent','((Task*)task)->parent').replace('data_027c0280->masterBrightness','PortTile_Brightness').replace('Task_ResumeScript(task)','Task_ResumeScript((Task*)task)')
  for a,b in sorted(names.items(),key=lambda v:-len(v[0])):raw=re.sub(r'\b'+a+r'\b',b,raw)
  raw=re.sub(r'^\w[\w\s*]*\b\w+\([^;{}]*\);\s*','',raw,flags=re.M)
  result+=[raw]
 result+=['void PortTile_SetShake(Unk_02003f44 *t,int n){static const u8 *p[]={PortTile_data_02157210,PortTile_data_021571fc,PortTile_data_021574c0,PortTile_data_02157364};t->unk_4c=(const s16*)p[n];}']
 result+=loader
 (out/'tile_effect_callbacks.c').write_text('\n'.join(result))
 (ROOT/'ports/audit/retail-ai-tile-source.json').write_text(json.dumps({'parity_verified':False,'callbacks':[{ 'path':'src/game/main/'+f,'sha256':hashlib.sha256((ROOT/'src/game/main'/f).read_bytes()).hexdigest()} for f in FILES],'scripts':SCRIPTS,'transport':'Native private-work layouts; original 3D map effect textures, interpreter and task clocks; native camera projection and screen compositor'},indent=2)+'\n')
if __name__=='__main__':main()
