"""Stage original campaign title-call art, glyphs and event dialogue frame."""
from pathlib import Path
import json,hashlib
ROOT=Path(__file__).resolve().parents[2]
def main():
 if not (ROOT/'extract/files/ohashi/res_titlecall_wall1').is_file():return
 resources=[]
 for name in ('ohashi/res_titlecall_wall1', 'ohashi/res_titlecall_wall2',
              'ohashi/res_titlecall', 'ohashi/res_titlecall_font', 'sys/res_talkwin'):
  p=ROOT/'extract/files'/name
  resources.append({'path':str(p.relative_to(ROOT)),'sha256':hashlib.sha256(p.read_bytes()).hexdigest()})
 refs=['src/game/main/title_call_set_up_screens.c','src/game/main/screen/screens_zoom_in_fade_update.c','src/game/main/screen/title_call_sub_letters_grow_in.c','src/game/main/screen/title_call_number_slide_in.c','src/game/main/screen/title_call_draw_number.c','src/game/main/screen/title_call_hold_number.c','src/game/main/screen/title_call_scroll_walls.c','src/game/main/screen/sprite_strip_load_map_name.c','src/game/main/screen/sprite_strip_queue.c','src/game/main/screen/screen_wipe_grow_corners_update.c','src/game/main/func_02004284.c','src/game/main/text/text_printer_init_full.c','src/game/main/text/text_printer_update.c','src/game/main/script/event_script_start_screen_slide_out.c','extracted/AWRE/data/main/data_0215bc10.inc.c','extracted/AWRE/data/main/data_0215bbc8.inc.c']
 (ROOT/'ports/audit/campaign-entry-source.json').write_text(json.dumps({'resources':resources,'glyph_count':65,'dialogue_default_frames_per_character':2,'native_wipe_speed':30,'full_retail_task_lifecycle':False,'references':[{'path':f,'sha256':hashlib.sha256((ROOT/f).read_bytes()).hexdigest()} for f in refs]},indent=2)+'\n')
if __name__=='__main__':main()
