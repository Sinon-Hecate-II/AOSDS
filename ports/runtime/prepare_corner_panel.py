"""Stage original field InfoPanel code/art for a bounded native OAM transport."""
from pathlib import Path
import re,json,hashlib
import sys
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'ports/tools'))
from prepare_native_battle_art import CORNER_ARRAYS,CORNER_TYPED,symbol_metadata

def main():
 out=[];meta=symbol_metadata(ROOT);fields=[]
 for name,sym in CORNER_ARRAYS:
  size=meta[sym][2];out.append(f'_Alignas(4) u8 {name}[{size}];\n');fields.append((name,size))
 for name,typ,dim in CORNER_TYPED:
  size=meta[name][2];out.append(f'{typ} {name}{dim};\n');fields.append((name,size))
 out.append('s16 data_0216635e[2][3],data_02166360[2][3];\n')
 out.append('static u32 corner_language_size,corner_damage_size;\nstatic u8 corner_language[0x860],corner_damage_tiles[0x5580];\n')
 fields.extend((('corner_language_size',4),('corner_language',0x860),('corner_damage_size',4),('corner_damage_tiles',0x5580)))
 out.append('int port_corner_art_load(void){\n static u8 raw['+str(sum(size for _,size in fields))+'];\n if(!port_battle_art_read("corner.bin","AWC1",raw,sizeof(raw)))return 0;\n')
 offset=0
 for name,size in fields:
  out.append(f' _Static_assert(sizeof({name})=={size},"corner field {name}"); memcpy(&{name},raw+{offset},{size});\n');offset+=size
 out.append(' if(!corner_language_size||corner_language_size>sizeof(corner_language)||!corner_damage_size||corner_damage_size>sizeof(corner_damage_tiles))return 0;\n memset(data_0216635e,0,sizeof(data_0216635e));memset(data_02166360,0,sizeof(data_02166360));\n memcpy(data_0216635e,(const u8*)data_0216635c+2,10);memcpy(data_02166360,(const u8*)data_0216635c+4,8);\n return 1;\n}\n')
 out.append('void *data_021663b4[]={data_02166368,data_02166318,data_02166368,data_02166318,data_02166318};\nvoid *data_021663c8[]={data_02166338,data_02166318,data_02166338,data_02166318,data_02166318};\nTaskScriptCmd data_02166430[1];\n')
 files=['map/info_panel_count_unit_boxes.c','map/info_panel_follow_cursor.c','map/info_panel_slide_left.c','map/info_panel_slide_right.c','map/info_panel_pick_side.c','map/info_panel_draw_number.c','map/info_panel_draw_unit.c','map/info_panel_draw_hidden_cargo.c','map/info_panel_draw_unit_picture.c','map/info_panel_draw_terrain_picture.c','map/info_panel_draw.c','number_sprite_put_digits.c','func_020d2df0.c','graphics/anim_get_pulse_frame.c']
 names=['InfoPanel_CountUnitBoxes','InfoPanel_FollowCursor','InfoPanel_SlideLeft','InfoPanel_SlideRight','InfoPanel_StepAwayFromCursor','InfoPanel_DrawNumber','InfoPanel_DrawUnit','InfoPanel_DrawHiddenCargoMark','InfoPanel_DrawUnitPicture','InfoPanel_DrawTerrainPicture','InfoPanel_Draw','NumberSprite_PutDigits','func_020d2df0','Anim_GetPulseFrame']
 services=['Map_GetTileColour','Oam_PutSprite','TransferQueue_Add','Palette_Load','SpriteFile_Queue','Map_GetDisplayTile','Terrain_GetIconTiles','Palette_GetBlock','Terrain_GetPalette','UnitType_GetPictureTiles','Task_FindByScript','func_020cb0cc','func_020cb0f4','InfoPanel_DrawDamageForecast']
 for name in names+services:out.append('#define '+name+' NativeCorner_'+name+'\n')
 out.append('#define data_027c0280 (&corner_gfx)\n#define data_ov000_022cb630 corner_icons_file\n')
 audit=[]
 for file in files:
  path=ROOT/'src/game/main'/file;raw=path.read_text();audit.append({'path':str(path.relative_to(ROOT)),'sha256':hashlib.sha256(path.read_bytes()).hexdigest()})
  raw=re.sub(r'^#include.*\n','',raw,flags=re.M)
  # The linked owner query has the identical implementation; import a private one below.
  raw=raw.replace('volatile int unusedB = 0;', 'volatile int unusedB = 0;\n  (void)unusedA; (void)unusedB;')
  raw=raw.replace('NumberSprite_PutDigits(int x, int y, int value, int tile);','NumberSprite_PutDigits(int x, int y, u32 value, int tile);')
  out.append(raw+'\n')
  macros=re.findall(r'^#define\s+(\w+)',raw,re.M)
  for macro in macros:
   if macro!='MAP_STATE':out.append('#undef '+macro+'\n')
 out.append('#undef data_027c0280\n#undef data_ov000_022cb630\n')
 (ROOT/'build/gen/native-battle/corner_panel.inc').write_text(''.join(out))
 (ROOT/'ports/audit/corner-panel-source.json').write_text(json.dumps({'source':audit,'damage_file':'ROM filename at 0x02166e08','retail_damage_first_tile':112,'window_height':56,'original_darken_evy':5},indent=2)+'\n')
if __name__=='__main__':main()
