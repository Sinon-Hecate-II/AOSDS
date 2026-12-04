"""Stage world-map coordinates and briefing dialogue directly from original data."""
from pathlib import Path
from campaign_scope import FIRST_MAP, MAP_IDS, MISSION_COUNT, PLAYABLE_MAP_IDS, BLOCKED_MAPS
import re,json,hashlib
from prepare_factory import scalar
ROOT=Path(__file__).resolve().parents[2]
def main():
 from prepare_campaign_effects import main as prepare_effects
 prepare_effects()
 from prepare_campaign_entry import main as prepare_entry
 prepare_entry()
 from prepare_day_banner import main as prepare_day
 prepare_day()
 if not (ROOT/'extracted/AWRE/data/main/gCampaignMissions.inc.c').is_file():
  return # Runtime already uses ROM-generated presentation.bin metadata.
 paths=['extracted/AWRE/data/main/gCampaignMissions.inc.c']
 raw=(ROOT/paths[0]).read_text();missions=re.findall(r'^(\d+), 0x[0-9a-f]+, (\d+), (\d+),',raw,re.M)
 lines=['/* Original campaign coordinates and supported mission dialogues. */','static const struct {unsigned id,x,y;} campaign_missions[]={']+[f'{{{a},{b},{c}}},' for a,b,c in missions]+['};']
 briefings=[];terms=[];metadata=[];counts=[];picks=[];co_rows=[]
 def dialogue(symbol):
  path=f'extracted/AWRE/data/ov001/{symbol}.inc.c';paths.append(path);result=[];pic=0;song=25;screen=1;army=1
  for row in (ROOT/path).read_text().splitlines():
   if not row.startswith('EVENT_OP_'):continue
   fields=[v.strip() for v in row.rstrip(',').split(',')]
   if fields[0] in ('EVENT_OP_CHANGE_PICTURE','EVENT_OP_SHOW_PICTURE'):pic=int(fields[5],0)
   if fields[0]=='EVENT_OP_SHOW_PICTURE':screen=int(fields[7],0)
   if fields[0]=='EVENT_OP_PLAY_SONG':song=int(fields[7],0)
   if fields[0]=='EVENT_OP_SET_PALETTE':army=int(fields[5],0)
   if fields[0]=='EVENT_OP_PRINT_WINDOW_TEXT':result.append((pic,int(fields[7],0),song,screen,army))
  return result,song
 for key in MAP_IDS:
  slot = key - FIRST_MAP
  rows,song=dialogue(f'Ov001_gMissionScript_{key:03x}');objective,_=dialogue(f'Ov001_gMapTermsScript_{key:03x}')
  if len(objective)!=1:raise ValueError('Unexpected opening mission dialogue')
  path=next((ROOT/'extracted/AWRE/assets/maps/campaign').glob(f'{key:03x}*.yaml'));paths.append(str(path.relative_to(ROOT)))
  header=path.read_text().split('tiles:')[0];players=int(re.search(r'^  playerCount: (\d+)',header,re.M)[1])
  cos=re.findall(r'CO_[A-Z_]+',re.search(r'^  co: (.+)',header,re.M)[1])
  if len(cos)!=10:raise ValueError('Unexpected campaign CO header')
  co_rows.append(f'[{slot}] = '+'{'+','.join('{'+','.join(cos[i:i+2])+'}' for i in range(2,10,2))+'}')
  allowed=[]
  if 'CO_PLAYER_PICKS' in cos:
   symbol=re.search(r'^  coList: (\w+)',header,re.M)[1]
   allowed=list(scalar(symbol,'main'))
   allowed=allowed[:allowed.index(0)]
  picks.append(f'[{slot}] = '+'{'+','.join(map(str, allowed+[0]))+'}')
  name=re.search(r'name: \{index: (0x[0-9a-f]+), group: (0x[0-9a-f]+)',header)
  metadata.append(f'[{slot}] = {{{(int(name[2],0)<<16)|int(name[1],0)}u,{cos[players*2]},{len(briefings)},{len(rows)},{song}}},')
  briefings+=rows;terms.append((slot, objective[0]));counts.append(len(rows))
 lines+=[f'#define CAMPAIGN_FRONT_SLOT_COUNT {max(MAP_IDS) - FIRST_MAP + 1}','static const struct {unsigned name,enemy,first,count,song;} campaign_front_missions[]={']+metadata+['};','typedef struct {unsigned picture,text,song,screen,army;} CampaignDialogue;','static const CampaignDialogue campaign_briefing[]={']+[f'{{{pic},0x{text:08x},{song},{screen},{army}}},' for pic,text,song,screen,army in briefings]+['};','static const CampaignDialogue campaign_terms[]={']+[f'[{index}] = {{{pic},0x{text:08x},{song},{screen},{army}}},' for index,(pic,text,song,screen,army) in terms]+['};']
 lines.append('static const u8 campaign_header_cos[CAMPAIGN_FRONT_SLOT_COUNT][4][2]={'+','.join(co_rows)+'};')
 lines.append('static const unsigned campaign_picks[CAMPAIGN_FRONT_SLOT_COUNT][CO_COUNT]={'+','.join(picks)+'};')
 count=len(briefings)
 out=ROOT/'build/gen/native-battle/campaign_front.inc';out.parent.mkdir(parents=True,exist_ok=True);out.write_text('\n'.join(lines)+'\n')
 (ROOT/'ports/audit/campaign-front-source.json').write_text(json.dumps({'missions':len(missions),'first_briefing_text_commands':counts[0],'opening_briefing_text_commands':counts,'opening_mission_count':MISSION_COUNT,'total_briefing_text_commands':count,'objective_text_commands':len(terms),'source':[{'path':p,'sha256':hashlib.sha256((ROOT/p).read_bytes()).hexdigest()} for p in paths],'presentation_references':['src/game/main/menus/campaign_map_init.c','src/game/main/menus/campaign_map_center_scroll_x.c','src/game/main/menus/campaign_map_draw_panel_text.c','src/game/main/menus/campaign_map_start_next_mission_task.c','src/game/main/menus/campaign_map_draw_callout.c','src/game/main/menus/campaign_map_draw_number_tag.c','src/game/ov005/ov005_setup_darkened_screens_with_song.c','src/game/ov005/ov005_setup_screens_with_blend.c','src/game/ov005/ov005_setup_screens_with_affine_bg.c'],'mission_gameplay_enabled':True,'playable_normal_maps':list(PLAYABLE_MAP_IDS),'blocked_battle_maps':sorted(BLOCKED_MAPS),'full_presentation_parity':False},indent=2)+'\n')
if __name__=='__main__':main()
