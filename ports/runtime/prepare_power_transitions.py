"""Bounded original transition resources and upper-screen HUD inputs."""
from pathlib import Path
import re,sys
from prepare_factory import scalar as unsigned_scalar
def scalar(symbol,section="ov000"):
 text=(ROOT/f"extracted/AWRE/data/{section}/{symbol}.inc.c").read_text();kind=re.search(r"bytes of ([us](?:8|16|32))",text)
 if not kind and section!="dtcm":return unsigned_scalar(symbol,section)
 width=int(kind[1][1:])//8 if kind else 2;values=re.sub(r"/\*.*?\*/","",text,flags=re.S).replace("{","").replace("}","")
 return b"".join((int(v.strip(),0)&((1<<(width*8))-1)).to_bytes(width,"little") for v in values.split(",") if v.strip())
ROOT=Path(__file__).resolve().parents[2]
def main():
 out=ROOT/'build/gen/native-battle';text=''
 for path,name in [('res_syogunbreak_lang_E','super_banner_resource'),('res_syogunchange','super_change_resource'),('res_tagbreak','tag_frame_resource'),('res_tagchange','tag_change_resource'),('res_tagbreak_union','tag_union_resource'),('res_tagbreak_mix','tag_mix_resource'),('res_tagbreak_black','tag_black_resource'),('res_tagbreak_thunder','tag_thunder_resource'),('res_tagbreak_head','tag_head_resource')]:
  data=(ROOT/'extract/files/ohashi'/path).read_bytes();text+='static const u8 '+name+'[]={'+','.join(map(str,data))+'};\n'
 for symbol,section,name in [('data_02151d38','main','tag_lower_oam'),('data_027c00d8','dtcm','tag_cap_oam'),('data_027c0028','dtcm','tag_bar_oam'),('data_027c0040','dtcm','tag_digit_oam')]:
  text+='static const u8 '+name+'[]={'+','.join(map(str,scalar(symbol,section)))+'};\n'
 graphics=re.sub(r'/\*.*?\*/','',(ROOT/'extracted/AWRE/data/main/gCoGraphics.inc.c').read_text(),flags=re.S);entries=[v.strip() for v in graphics.split(',') if v.strip()]
 text+='static const char *const tag_lower_files[CO_COUNT]={\n'
 for co in range(28):
  symbol=re.search(r'&([A-Za-z_]\w*)',entries[co*21+1]);name=scalar(symbol[1],'main').split(b'\0')[0].decode() if symbol else ''
  text+='"'+name+'",\n'
 text+='};\n'
 sys.path.insert(0,str(ROOT/'tools'));import gfx
 src=(ROOT/'src/game/main/graphics/graphics_data_0215915c.c').read_text();symbols=re.findall(r'&([A-Za-z_]\w*)',src.split('const char* data_021595cc[] = {')[1].split('};')[0])
 paths=[];lengths=[];maps=[];palettes=[]
 for symbol in symbols[:28]:
  name=scalar(symbol,'main').split(b'\0')[0].decode();data=(ROOT/'extract/files/ohashi'/name).read_bytes();mo,pa=gfx.wallpaper_offsets(data)
  paths.append('"/ohashi/'+name+'"');lengths.append(len(data));maps.append(mo);palettes.append(pa)
 for name,values in [('transition_wallpaper_paths',paths),('transition_wallpaper_sizes',lengths),('transition_wallpaper_maps',maps),('transition_wallpaper_palettes',palettes)]:
  text+=('static const char *const ' if name.endswith('paths') else 'static const unsigned ')+name+'[]={'+','.join(map(str,values))+'};\n'
 (out/'power_transitions.inc').write_text(text)
 # The retail BG icons have a 32-tile row stride, not contiguous 16x16 OBJ order.
 hud=''
 for symbol,section,name in [('data_ov000_022dabfc','ov000','army_row_tiles'),('data_ov000_022db3fc','ov000','army_row_palettes'),('data_0213f12c','main','upper_hud_frames'),('data_ov000_0234ebf0','ov000','upper_face_oam'),('data_ov000_0234ec00','ov000','upper_single_oam'),('data_ov000_0234ec08','ov000','upper_pair_oam'),('data_ov000_0234ec10','ov000','upper_money_oam'),('data_ov000_0234ebe8','ov000','upper_star_oam'),('data_ov000_0234ebf8','ov000','upper_super_oam'),('data_ov000_0234ec18','ov000','upper_power_oam'),('data_ov000_0234ec28','ov000','upper_tag_oam'),('data_ov000_0234ec38','ov000','upper_super_power_oam'),('gDigitFontTiles','main','upper_digits')]:
  hud+='static const u8 '+name+'[]={'+','.join(map(str,scalar(symbol,section)))+'};\n'
 hud+='static const u8 upper_digit_palette[]={'+','.join(map(str,(ROOT/'extract/files/bmap/0a0').read_bytes()))+'};\n'
 (out/'upper_hud.inc').write_text(hud)
if __name__=='__main__':main()
