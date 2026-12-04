"""Stage original normal-silo and Black Bomb scripts and 2D sprite callbacks."""
from pathlib import Path
import re,json,hashlib
from effect_data_codegen import emit
ROOT=Path(__file__).resolve().parents[2]
FILES=['silo/'+n+'.c' for n in ('silo_missile_gfx_load','silo_missile_launch','silo_missile_launch_task_create','silo_missile_launch_init','silo_missile_launch_update','silo_missile_fall_start','silo_missile_fall_task_create','silo_missile_fall_init','silo_missile_fall_update','silo_missile_explode')]+['units/'+n+'.c' for n in ('black_bomb_explosion_start_blast','black_bomb_blast_start','black_bomb_blast_init_position','black_bomb_blast_hit')]+['graphics/sprite_anim_task_start.c','graphics/sprite_anim_task_update.c']
SCRIPTS=['data_02168e48','data_02168e78','data_02168f10','data_02168f90','data_02169344','data_02158838','data_0216928c']
def main():
 out=ROOT/'build/gen/native-retail-ai';out.mkdir(parents=True,exist_ok=True)
 raws=[(ROOT/'src/game/main'/p).read_text() for p in FILES]
 funcs={n for s in raws for n in re.findall(r'^\w[\w* ]*\b(\w+)\([^;{}]*\)\s*\{',s,re.M)}
 assets={'data_0213dd38','data_0213d11c','data_02169180','data_0216919c','data_021691a0','data_021691a4','data_021691c0','data_021691c4'}
 names={n:'PortBlast_'+n for n in funcs|assets|set(SCRIPTS)}
 names.update({'SpriteAnimTask':'PortBlastSpriteTask','SpriteAnim_Create':'PortCapture_CreateSprite','SpriteAnim_SetAnimation':'PortCapture_SetAnimation','SpriteAnim_Draw':'PortCapture_DrawMapSprite','SpriteAnim_Free':'PortCapture_FreeSprite','FS_ChangeDir':'PortCapture_ChangeDir','File_UnpackTo':'PortCapture_Unpack','Palette_LoadFromFile':'PortCapture_LoadPalette','Sound_PlaySe':'port_unit_audio_effect','ScreenShake_Start':'PortTile_Shake','ScreenFlash_Start':'PortTile_Flash','MenuDepth_Push':'PortCapture_MenuPush','MenuDepth_Pop':'PortCapture_MenuPop','Sound_DimSong':'PortBlast_Dim','Sound_RestoreSongVolume':'PortBlast_Restore','func_020eef40':'PortBlast_ScrollSilo','func_020eef10':'PortBlast_Launch','func_020eef28':'PortBlast_ScrollTarget','TileEffectTask_StartMissileFallNoEffect':'PortBlast_Fall','func_020eeec8':'PortBlast_ScrollTarget','TileEffectTask_StartMissileFall':'PortBlast_ScriptedFall','func_020ebb98':'PortBlast_ScrollBlast','func_02021bac':'PortBlast_SpriteFree','func_02021b34':'PortBlast_SpritesPending'})
 pieces=['#include "blast_effects.h"','#include "game/player.h"','#include "game/terrain.h"','#include "map_view.h"']
 decl,loader=emit('blastfx',{n:('char' if n.startswith('data_021691') else 'u8') for n in assets},SCRIPTS,names,{'gMapScrollScript':'PortTile_WaitCamera'},'AWX1')
 pieces+=decl
 # Prototypes are explicit, since source-local declarations are DS ABI views.
 protos=['void SiloMissile_LoadGfx(int,int);','void SiloMissileLaunch_CreateTask(int,int,int,int,Task*);','void SiloMissileFall_CreateTask(int,int,int,int,int,int,Task*);','void BlackBombBlast_Start(int,int,int,int,int,Task*);','PortBlastSpriteTask *SpriteAnimTask_Start(const void*,int,int,u32,int,int);','BOOL Map_AddTileOffset(int*,int*,int,int);','int DamageFromSilos(int,int);','void Unit_DamageAtTile(int,int,int);','void Units_DamageAroundTile(int,int,int,int);','void MapSiteList_RefreshTiles(void);','void func_020c4018(void);','int MapScript_RunList10(int,MapUnit*);']
 for s in protos:
  for a,b in names.items():s=re.sub(r'\b'+a+r'\b',b,s)
  pieces+=[s]
 for file,raw in zip(FILES,raws):
  raw=re.sub(r'^#include.*\n|^extern\s+[^;]+;','',raw,flags=re.M)
  raw=re.sub(r'^\w[\w\s*]*\b\w+\([^;{}]*\);\s*','',raw,flags=re.M)
  if file.endswith('black_bomb_blast_start.c'):
   a=raw.index('  if (data_027c027c');b=raw.index('    FS_ChangeDir',raw.index('  } else {',a));e=raw.index('  task =',b)
   raw=raw[:a]+raw[b:e].rsplit('  }',1)[0]+raw[e:]
  if file.endswith('silo_missile_fall_update.c'):
   old='''  SpriteAnim_Draw(task->sprite, task->pixelX - MAP_STATE->unk_1c4->scrollX,
                  task->fallY - MAP_STATE->unk_1c4->scrollY);'''
   new='''  int x=task->pixelX-MAP_STATE->unk_1c4->scrollX;
  int y=task->fallY-MAP_STATE->unk_1c4->scrollY;
  if (!task->damage) {
    int target_y;
    port_map_camera_point(task->pixelX,task->y*16+8,&x,&target_y);
    y += target_y-(task->y*16-MAP_STATE->unk_1c4->scrollY);
  }
  SpriteAnim_Draw(task->sprite,x,y);'''
   raw=raw.replace(old,new)
  if file.endswith('silo_missile_explode.c'):
   # Zero is visual-only playback for damage already committed by Covering Fire.
   raw=raw.replace('  while (1) {','  while (task->damage > 0) {',1)
   old='''  SpriteAnimTask_Start(
      data_0213dd38, task->pixelX - MAP_STATE->unk_1c4->scrollX,
      task->pixelY - MAP_STATE->unk_1c4->scrollY, task->spriteAttr, 3, 1);'''
   new='''  int x=task->pixelX-MAP_STATE->unk_1c4->scrollX;
  int y=task->pixelY-MAP_STATE->unk_1c4->scrollY;
  if (!task->damage) port_map_camera_point(task->pixelX,task->y*16+8,&x,&y);
  SpriteAnimTask_Start(data_0213dd38,x,y,task->spriteAttr,3,1);'''
   raw=raw.replace(old,new)
  if file.endswith('black_bomb_blast_hit.c'):
   a=raw.index('  if (data_027c027c');b=raw.index('    SpriteAnimTask_Start(',raw.index('  } else {',a));e=raw.index('  Sound_PlaySe',b)
   raw=raw[:a]+raw[b:e].rsplit('  }',1)[0]+raw[e:];raw=raw.replace('  VecFx32 pos;','')
  raw=raw.replace('data_027c0280->objVram','PortCapture_Obj()').replace('TASK_LIST(3)','PortCapture_Root()').replace('Task_ResumeScript(task)','Task_ResumeScript((Task*)task)')
  for a,b in sorted(names.items(),key=lambda x:-len(x[0])):raw=re.sub(r'\b'+a+r'\b',b,raw)
  pieces+=[raw]
 pieces+=loader
 (out/'blast_callbacks.c').write_text('\n'.join(pieces))
 (ROOT/'ports/audit/retail-ai-blast-source.json').write_text(json.dumps({'parity_verified':False,'callbacks':[{'path':'src/game/main/'+p,'sha256':hashlib.sha256((ROOT/'src/game/main'/p).read_bytes()).hexdigest()} for p in FILES],'scripts':SCRIPTS,'adaptations':['Native private-work types and pointers','Shared 2D OBJ queue instead of GX branch','Root-owned one-shot sprite tasks','Native camera wait','Visual-only Covering Fire missile playback with projected impact coordinates']},indent=2)+'\n')
if __name__=='__main__':main()
