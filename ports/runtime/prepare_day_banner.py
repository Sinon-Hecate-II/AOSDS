"""Stage retail day-call resources and original Init/Open/Hold/Close callbacks."""
from pathlib import Path
import re,struct,json,hashlib
from prepare_co_info import unpack
ROOT=Path(__file__).resolve().parents[2]
FILES=['day_banner_'+n+'.c' for n in ('init','open_update','hold_update','close_update')]
def main():
 parts=['/* Generated original day-banner callbacks; assets loaded from day.bin. */']
 renames={'DayBanner_Init':'NativeDay_Init','DayBanner_OpenUpdate':'NativeDay_Open','DayBanner_HoldUpdate':'NativeDay_Hold','DayBanner_CloseUpdate':'NativeDay_Close','DayBanner_RefreshLayer':'NativeDay_Refresh','Task_ResumeScript':'NativeDay_Next','Gfx_RequestLayerCopy':'NativeDay_Copy','Sprite_QueueAt':'NativeDay_QueueAt','Sprite_Queue':'NativeDay_Queue','Oam_SetAffineParams':'NativeDay_Affine','data_027c0048':'DayCells','data_027c0280':'day_gfx'}
 for f in FILES:
  raw=(ROOT/'src/game/main'/f).read_text();raw=re.sub(r'^#include[^\n]*\n','',raw,flags=re.M);raw=raw.replace('data_027c027c->unk_48[data_027c0284]->day','MAP_STATE->day')
  for a,c in renames.items():raw=re.sub(r'\b'+a+r'\b',c,raw)
  # Typed host declarations replace original TUs' opaque pointer prototypes.
  raw=re.sub(r'^void NativeDay_(?:Refresh|Next|Copy|QueueAt|Queue|Affine)\([^;{}]*\);\s*','',raw,flags=re.M)
  parts.append(raw)
  parts.extend("#undef "+n for n in re.findall(r"^#define (\w+)",raw,re.M))
 (ROOT/'build/gen/native-battle/day_banner.inc').write_text('\n'.join(parts)+'\n')
if __name__=='__main__':main()
