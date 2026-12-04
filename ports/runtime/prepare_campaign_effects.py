"""Stage campaign sprite files and original playback/crossing callbacks for host pointers."""
from pathlib import Path
import re,json,hashlib,struct
ROOT=Path(__file__).resolve().parents[2]
FILES=['graphics/'+n+'.c' for n in ('sprite_anim_set_file','sprite_anim_advance','sprite_anim_restart','sprite_anim_set_animation','sprite_anim_init')]+['menus/'+n+'.c' for n in ('campaign_map_init_crossing_sprites','campaign_map_update_crossing_sprites','func_0204f200','func_0204f160','func_0204f0c0')]
def main():
 out=ROOT/'build/gen/native-battle/campaign_effects.inc'
 out.parent.mkdir(parents=True, exist_ok=True)
 parts=['/* Generated from original source; bounded native queues replace DS OAM. */']
 assets=[]
 res_path=ROOT/'extract/files/ohashi/res_gmap'
 res=res_path.read_bytes() if res_path.is_file() else None
 if res is not None:
  for name,off,size,nanim in [('cross',0xe4c,0x8c,2),('clear',0x6d4,0x160,2),('arrival',0xd08,0xc4,1)]:
   data=res[off:off+size];cell,anim=struct.unpack_from('<HH',data);ncell=(anim-cell)//2;animations=[]
   for i in range(ncell):
    at=cell+struct.unpack_from('<H',data,cell+i*2)[0];count=struct.unpack_from('<H',data,at)[0]
    if count&0x8000:raise ValueError('Unexpected affine campaign sprite')
    for j in range(count):
     attr=struct.unpack_from('<H',data,at+2+j*6)[0]
     if attr&0x100:raise ValueError('Unexpected affine campaign cell')
   for i in range(nanim):
    at=anim+struct.unpack_from('<H',data,anim+i*2)[0];steps=[]
    for j in range(128):
     duration,value=struct.unpack_from('<HH',data,at+j*4);steps.append([duration,value])
     if not duration and value in (0,1,255):break
     if duration and value>=ncell:raise ValueError('Campaign cell outside table')
    else:raise ValueError('Unterminated campaign sprite script')
    animations.append({'steps':steps,'frames':sum(d for d,v in steps),'loop':steps[-1]==[0,255]})
   assets.append({'name':name,'offset':off,'size':size,'cell_sets':ncell,'animations':animations,'sha256':hashlib.sha256(data).hexdigest()})
 names={**{'SpriteAnim_'+n:'CampaignFx_'+n for n in ('SetFile','Advance','Restart','SetAnimation','Init','Free','Create','Draw')},'CampaignMap_InitCrossingSprites':'CampaignFx_InitCrossing','CampaignMap_UpdateCrossingSprites':'CampaignFx_UpdateCrossing','Rng_Range':'CampaignFx_Range','SpriteAnimTask_Start':'CampaignFx_Start','func_0204f200':'CampaignFx_BurstRight','func_0204f160':'CampaignFx_BurstLeft','func_0204f0c0':'CampaignFx_BurstUp','Unk_027c0280':'CampaignFxGfx','data_027c0280':'campaign_fx_gfx','gCampaignMissions':'campaign_missions','gCampaignMapState':'campaign_fx_state','ShowSprite':'SpriteAnim','unk_24':'tileBase'}
 for name in FILES:
  raw=(ROOT/'src/game/main'/name).read_text()
  raw=re.sub(r'^#include[^\n]*\n','',raw,flags=re.M)
  raw=re.sub(r'^extern CampaignMission gCampaignMissions\[\];\s*','',raw,flags=re.M)
  raw=re.sub(r'#define WORK_FIELD\(field\) \\\n[^\n]*\n','',raw)
  raw=raw.replace('WORK_FIELD(unk_244)','campaign_fx_cross_file').replace('WORK_FIELD(unk_0e4)','campaign_fx_clear_file')
  raw=raw.replace('gMenuState.campaignMap.sprites','campaign_fx_cross')
  for a,b in names.items():raw=re.sub(r'\b'+a+r'\b',b,raw)
  raw=raw.replace('*(const u16*)(offset + (int)table)','*(const u16*)((const u8*)table + offset)')
  # Bind host service prototypes once, with const-correct original file bytes.
  raw=re.sub(r'^(?:SpriteAnim\*|struct SpriteAnimTask\*|void|s32)\s+(?:CampaignFx_(?:Create|Draw|Start|Range|Free|SetAnimation))\([^;{}]*\);\s*','',raw,flags=re.M)
  parts.append(raw)
 out.write_text('\n'.join(parts)+'\n')
 refs=['src/game/main/'+n for n in FILES]+['src/game/main/menus/func_0204e808.c','src/game/main/menus/campaign_map_start_script.c','src/game/main/menus/campaign_map_draw_markers.c','extracted/AWRE/data/main/data_0215b870.inc.c','extracted/AWRE/data/main/data_0215b4d0.inc.c','include/game/sprite_anim.h','include/game/campaign_map.h','src/game/main/rng/rng_next.c','src/game/main/rng/rng_next_mixed.c','src/game/main/rng/rng_range.c']
 if res is not None and all((ROOT/p).is_file() for p in refs):
  (ROOT/'ports/audit/campaign-effects-source.json').write_text(json.dumps({'original_callbacks':FILES,'original_assets':'ohashi/res_gmap','resource_sha256':hashlib.sha256(res).hexdigest(),'sprite_assets':assets,'native_adaptations':['host-width animation-table pointer arithmetic','private bounded OBJ and sprite queue','cosmetic RNG stream isolated from combat RNG','native campaign-return stage scheduling'],'full_presentation_parity':False,'source':[{'path':p,'sha256':hashlib.sha256((ROOT/p).read_bytes()).hexdigest()} for p in refs]},indent=2)+'\n')
if __name__=='__main__':main()
