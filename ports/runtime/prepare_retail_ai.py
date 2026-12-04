#!/usr/bin/env python3
"""Stage the complete original AI source set. This script NEVER compiles.

Retail is the default live selection; the legacy build remains selectable.
The generator stages source only and does not certify retail parity.
"""
from pathlib import Path
import hashlib,json,re,sys
ROOT=Path(__file__).resolve().parents[2]
ALIAS={'data_0229e5bd','data_0229e5be','data_0229e5bf','data_0229e5c0','data_0229e19e','data_0229e1a4','data_ov000_022dbd69'}
def remove_function(text,name):
 m=re.search(r'^void '+name+r'\([^;{}]*\)\s*\{',text,re.M)
 if not m:raise ValueError('Missing lifecycle function '+name)
 i=m.end();depth=1
 while depth:
  depth+=(text[i]=='{')-(text[i]=='}');i+=1
 return text[:m.start()]+text[i:]
def main():
 from prepare_object_effects import main as prepare_objects
 prepare_objects()
 from prepare_blast_effects import main as prepare_blast
 prepare_blast()
 out=ROOT/'build/gen/native-retail-ai';out.mkdir(parents=True,exist_ok=True)
 symbols=(ROOT/'config/AWRE/arm9/symbols.txt').read_text()
 rows=[];manifest=[]
 for p in sorted((ROOT/'src/game/main/ai').glob('*.c')):
  if p.name in ('ai_bss.c','ai_bss_0229ea4c.c','ai_show_action.c'):continue
  text=p.read_text();adapt=[]
  for alias in sorted(ALIAS):
   text,n=re.subn(r'^extern\b[^;]*\b'+alias+r'\b[^;]*;\s*','',text,flags=re.M)
   if n:adapt.append('native storage alias '+alias)
  if p.name in ('ai_build_transport.c','ai_build_units.c','ai_unload.c'):
   text,n=re.subn(r'^#define STATE\s+\\\n.*?(?=\n#define)', '#define STATE (data_027c027c->unk_48[data_027c0284])',text,flags=re.M|re.S)
   if n!=1:raise ValueError('Native STATE replacement failed '+p.name)
   adapt.append('64-bit-safe state member access')
  if '#define PLAYER_AT(players, offset)' in text:
   text=text.replace('#define PLAYER_AT(players, offset) ((Player*)((u32)(players) + (offset)))', '#define PLAYER_AT(players, offset) ((Player*)((u8*)(players) + (offset)))')
   adapt.append('byte-pointer player offset without truncation')
  if p.name=='ai_build_buy.c':
   text=text.replace('func_020f5878(site->x, site->y);','PortRetailAi_ScrollToSite(site->x, site->y);')
   text=text.replace('ScriptSlot_Find(gMapScrollScript) != -1','PortRetailAi_ScrollPending()')
   adapt.append('native scroll lifecycle; original purchase/order/role updates retained')
  if p.name=='ai_perform_action.c':
   text=text.replace('void longjmp(void* p, int n);','').replace('int setjmp(void* p);','')
   adapt.append('native libc setjmp/longjmp declarations')
  if p.name=='ai_turn_state.c':
   text=remove_function(text,'AiTurn_Restart');adapt.append('end-turn lifecycle owned by driver')
  if p.name=='ai_power.c':
   text=text.replace('#define POWER_HOOK ((BOOL (*)(int))gAiProfile->unk_00)', '#define POWER_HOOK (PortRetailAi_PowerHook(gAiProfile->unk_00))')
   adapt.append('checked ARM power-hook descriptor dispatch')
  if p.name=='ai_turn_setup.c':
   text,n=re.subn(r'^#define MAP_AI_SET\s+\\\n[^\n]+', '#define MAP_AI_SET (Ov000_gMapHeaders[MAP_STATE->unk_1c4->mapId].unk_41)',text,flags=re.M)
   if n!=1:raise ValueError('Native map-set replacement failed')
   adapt.append('typed map-header field lookup')
  if p.name in ('ai_data.c','ai_data_02161a64.c','ai_data_02161b80.c'):
   for table in ('gUnitFitsLander','gUnitSupplyKind','gTerrainIsProperty','gTerrainFactoryKind','gTerrainSupplyKind','data_02161a64','gAiTargetGroupType','data_02161b8c','gAiProfileMods','gAiProfileTemplates'):
    text=re.sub(r'^\w+ '+table+r'(?:\[\])?\s*=\s*\{\s*#include "data/main/[^"\n]+"\s*\};','',text,flags=re.M)
   text='#include "native_cpu_data.h"\n'+text.replace('void func_02099520(void);','int func_02099520(void);')
   adapt.append('ROM-generated native CPU tables')
  text='#include "retail_ai_host.h"\n'+text
  dest=out/p.name;dest.write_text(text)
  rows.append(str(dest.relative_to(ROOT)))
  manifest.append({'source':str(p.relative_to(ROOT)),'generated':str(dest.relative_to(ROOT)),'source_sha256':hashlib.sha256(p.read_bytes()).hexdigest(),'generated_sha256':hashlib.sha256(text.encode()).hexdigest(),'adaptations':adapt})
 # Keep the original capture transaction, including its shown-HP division,
 # skill bonus, cap, records, HQ/Lab marking and owner refresh. The native
 # capture-picture/task boundary uses original scripts and native OBJ transport.
 capture=(ROOT/'src/game/main/units/unit_action_capture.c').read_text()
 capture=capture.replace('Capture_StartDisplay','PortCapture_StartDisplay').replace('Capture_PlayCompleteSound','PortCapture_CompleteSound')
 # No Visual also suppresses the native HQ/Lab capture picture.
 capture=capture.replace(
  'if (MAP_STATE->visualMode == VISUAL_A ||\n'
  '        MAP_STATE->visualMode == VISUAL_B ||\n'
  '        MAP_TILE_TERRAIN(tile) == TERRAIN_HQ ||\n'
  '        MAP_TILE_TERRAIN(tile) == TERRAIN_LAB) {',
  'if (MAP_STATE->visualMode != VISUAL_NONE &&\n'
  '        (MAP_STATE->visualMode == VISUAL_A ||\n'
  '         MAP_STATE->visualMode == VISUAL_B ||\n'
  '         MAP_TILE_TERRAIN(tile) == TERRAIN_HQ ||\n'
  '         MAP_TILE_TERRAIN(tile) == TERRAIN_LAB)) {')

 capture=capture.replace('    Task_Create(data_02168d88, TASK_LIST(3));','    port_task_fault("link capture is outside Normal Battle");')
 capture='#include "capture_view.h"\n#include "task_runtime.h"\n'+capture
 capture=capture.replace('void UnitAction_Capture(void)', 'void PortRetailAi_CaptureCommit(void)')
 (out/'capture_commit.c').write_text(capture)
 rows.append(str((out/'capture_commit.c').relative_to(ROOT)))
 # Original silo damage loop, separate from its hardware sprite task.
 silo=(ROOT/'src/game/main/silo/silo_missile_explode.c').read_text()
 a=silo.index('  index = 0;')
 b=silo.index('  SpriteAnimTask_Start(',a)
 body=silo[a:b].replace('task->x','x').replace('task->y','y').replace('task->damage','30').replace('task->effect','0')
 silo_native='\n'.join(['#include "types.h"','#include "game/Unk_02080440.h"','#include "game/player.h"','BOOL Map_AddTileOffset(int*,int*,int,int);','int DamageFromSilos(int,int);','void Unit_DamageAtTile(int,int,int);','void func_020c4018(void);','void port_unit_audio_effect(unsigned);','void PortRetailAi_SiloDamage(int x,int y){','int pos[2],index,damage,reduction;MapUnit* unit;',body,'port_unit_audio_effect(172);','}'])+'\n'
 (out/'silo_damage.c').write_text(silo_native)
 rows.append(str((out/'silo_damage.c').relative_to(ROOT)))
 # Original damage/count logic; presentation is owned by original attack tasks.
 pieces=['#include "object_effects.h"','#include "retail_ai_host.h"','#include "game/Unk_02080440.h"']
 raw=(ROOT/'src/game/main/units/object_attack_show_hit.c').read_text()
 a=raw.index('#define STATE_INDEX_LOADED_FIRST');b=raw.index('#define DESTROYED_COUNT',a)
 raw=raw[:a]+'#define STATE_INDEX_LOADED_FIRST MAP_STATE\n'+raw[b:]
 raw=raw.replace('MapObjectHitTask_Start','PortObject_MapObjectHitTask_Start').replace('PipeSeamHitTask_Start','PortObject_PipeSeamHitTask_Start').replace('ObjectAttack_ShowHit','PortRetailAi_CountObjectHit')
 pieces.append(raw)
 for name,fn in [('acting_unit_attack_object.c','ActingUnit_AttackObject'),('acting_unit_attack_tile.c','ActingUnit_AttackTile')]:
  raw=(ROOT/'src/game/main/units'/name).read_text().replace('  ScreenConfig_RunActionHook();','').replace('(ObjectAttackTask*)Task_Create(data_02168380, TASK_LIST(3))','(ObjectAttackTask*)PortObject_Allocate()')
  raw=raw.replace(fn,'PortRetailAi_'+fn)
  if name=='acting_unit_attack_object.c':raw=raw.replace('ActingUnit_AttackTile','PortRetailAi_ActingUnit_AttackTile')
  pieces.append(raw)
 (out/'object_transactions.c').write_text('\n'.join(pieces))
 rows.append(str((out/'object_transactions.c').relative_to(ROOT)))
 # Preserve service target ordering, cost rules and counters. Only script/
 # popup ownership is retargeted; no timeout is substituted for completion.
 service=['#include "service.h"','#include "unit_audio.h"','#include "camera_state.h"','void PortRetailAi_ServicePopupClose(void);']
 names={'Supply_FlagAdjacentTargets':'PortRetailAi_SupplyFlag','Supply_RefillAdjacentStep':'PortRetailAi_SupplyStep','RepairTask_ServiceUnit':'PortRetailAi_RepairService','ServiceCostPopup_Begin':'PortRetailAi_PopupBegin','ServiceCostPopup_CountDown':'PortRetailAi_PopupCountDown','ServiceCostPopup_Start':'PortRetailAi_ServicePopupStart'}
 for filename in ('supply_flag_adjacent_targets.c','supply_refill_adjacent_step.c','repair_task_service_unit.c','service_cost_popup_begin.c','service_cost_popup_count_down.c'):
  raw=(ROOT/'src/game/main/units'/filename).read_text()
  for old,new in names.items():raw=raw.replace(old,new)
  if filename=='supply_flag_adjacent_targets.c':
   raw=raw.replace('PortRetailAi_SupplyFlag(ScriptSlot* slot)','PortRetailAi_SupplyFlag(SupplySlot* slot)').replace('slot->unk_1e','slot->side')
  raw=raw.replace('ScriptSlot_Find(data_021666e8) != -1','PortRetailAi_ServicePopupPending()')
  raw=raw.replace('ScriptSlot_Stop(*data_027c027c->scriptSlotCurrent);', 'PortRetailAi_ServiceMarkDone();' if filename=='supply_refill_adjacent_step.c' else 'PortRetailAi_ServicePopupStopped();')
  raw=raw.replace('      ActingUnit_FinishAction();','      PortRetailAi_FinishUnitAction();')
  raw=raw.replace('      MenuDepth_Pop();','      /* Native playback owns this action; no DS script menu depth. */')
  raw=raw.replace('  func_020f5888(slot->tileX, slot->tileY);','  (void)port_camera_scroll_tile(slot->tileX, slot->tileY, 0);')
  raw=raw.replace('Sound_PlaySubSe(0x10005);','PortRetailAi_ServiceCountingSound(1);').replace('Sound_StopSubSe(0);','PortRetailAi_ServiceCountingSound(0);').replace('Sound_PlaySe(0x10004);','port_unit_audio_effect(0x10004);').replace('    func_020d0478();','    PortRetailAi_ServicePopupClose();')
  raw=re.sub(r'^extern const ScriptCommand data_021666e8\[\];\n','',raw,flags=re.M)
  service.append(raw)
 (out/'service_callbacks.c').write_text('\n'.join(service))
 rows.append(str((out/'service_callbacks.c').relative_to(ROOT)))
 # Preserve original packet construction; its interior packed-path symbol
 # aliases the snapshot storage rather than creating a second host array.
 send=(ROOT/'src/game/main/units/unit_action_send.c').read_text()
 send=send.replace('extern u8 data_0229d8d4[];', '#define data_0229d8d4 (data_0229d8c8.packed)')
 (out/'unit_action_send.c').write_text(send)
 rows.append(str((out/'unit_action_send.c').relative_to(ROOT)))
 # Use the original frame interpreter, with host-width pointer transports.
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
 rows.append(str((out/'sprite_transport.c').relative_to(ROOT)))
 from prepare_retail_capture import main as prepare_capture
 prepare_capture()
 rows.append(str((out/'capture_callbacks.c').relative_to(ROOT)))
 from prepare_retail_cargo import main as prepare_cargo
 prepare_cargo()
 rows.append(str((out/'cargo_callbacks.c').relative_to(ROOT)))
 # Reuse the checked native descriptor generator, without its partial planner
 # files: only its power-hook dispatch table belongs in this full source set.
 sys.path.insert(0,str(ROOT/'ports/runtime'))
 from prepare_cpu import emit_power
 scratch=out/'hook-data';scratch.mkdir(exist_ok=True);emit_power(scratch)
 text=(scratch/'cpu_power_hooks.c').read_text().replace('port_cpu_lookup_power_hook','PortRetailAi_LookupPowerHook')
 text='#include "game/Unk_02080440.h"\n#include "game/co_data.h"\n'+text
 text+='\nBOOL (*PortRetailAi_PowerHook(u32 descriptor))(int){unsigned co=MAP_STATE->players[MAP_STATE->currentPlayer].front.id&CO_ID_MASK;if(!MAP_STATE->coEffectsOn || !MAP_STATE->unk_5c || !co || co>=CO_COUNT)return 0;return PortRetailAi_LookupPowerHook(descriptor); }\n'
 (out/'power_hooks.c').write_text(text);rows.append(str((out/'power_hooks.c').relative_to(ROOT)))
 rows+=['src/game/main/func_020dd138.c','src/game/main/combat/combat_write_back_attacker.c','build/gen/native-retail-ai/object_effect_callbacks.c','ports/runtime/retail_ai/object_effects.c','src/game/ov000/event_triggers_skip_block.c','build/gen/native-retail-ai/blast_callbacks.c','ports/runtime/retail_ai/blast_effects.c','ports/runtime/retail_ai/cargo_view.c','ports/runtime/retail_ai/capture_view.c','ports/runtime/retail_ai/sprite_view.c','ports/runtime/retail_ai/dive_view.c','ports/runtime/retail_ai/storage.c','ports/runtime/retail_ai/driver.c','ports/runtime/retail_ai/bootstrap.c','ports/runtime/retail_ai/path.c','ports/runtime/retail_ai/scroll.c','ports/runtime/retail_ai/object_data.c','ports/runtime/retail_ai/playback.c','ports/runtime/retail_ai/native_services.c','ports/runtime/retail_ai/trace.c','ports/runtime/retail_ai/service.c','ports/runtime/retail_ai/live_entry.c','ports/runtime/retail_ai/link_boundary.c','ports/runtime/retail_ai/service_view.c']
 (ROOT/'ports/runtime/retail_ai_sources.txt').write_text('\n'.join(rows)+'\n')
 boundary_origins={
  'sprite_transport.c':['graphics/'+n for n in sprite_files],
  'capture_commit.c':['units/unit_action_capture.c'],
  'silo_damage.c':['silo/silo_missile_explode.c'],
  'object_transactions.c':['units/acting_unit_attack_object.c','units/acting_unit_attack_tile.c','units/object_attack_show_hit.c','map/map_object_destroy_minicannon.c','map/map_object_destroy_black_crystal.c','map/map_object_destroy_weak_point.c','map/pipe_seam_break.c'],
  'service_callbacks.c':['units/'+n for n in ('supply_flag_adjacent_targets.c','supply_refill_adjacent_step.c','repair_task_service_unit.c','service_cost_popup_begin.c','service_cost_popup_count_down.c')]}
 boundaries=[]
 for generated,origins in boundary_origins.items():
  dest=out/generated
  boundaries.append({'generated':str(dest.relative_to(ROOT)),'generated_sha256':hashlib.sha256(dest.read_bytes()).hexdigest(),'origins':[{'source':'src/game/main/'+n,'source_sha256':hashlib.sha256((ROOT/'src/game/main'/n).read_bytes()).hexdigest()} for n in origins]})
 result={'compiled':False,'default_live_selection':True,'parity_complete':False,'gate':'Compilation is authorized. Effect/service readiness gates are implemented; optional live native activation is tested separately. Retail trace/GX parity is unverified.','source_units':manifest,'native_boundary_units':boundaries,'quote_include_roots_before_project':['ports/runtime/retail_ai/include','ports/runtime/retail_ai'],'replaces':['ports/runtime/cpu_policy.c','ports/runtime/cpu_jump.c','build/gen/native-battle/cpu_*.c','src/game/main/ai/*.c'],'phase_tables_source':'src/game/main/ai/ai_data_02161a64.c'}
 (ROOT/'ports/audit/retail-ai-staged-source.json').write_text(json.dumps(result,indent=2)+'\n')
 print('Staged',len(manifest),'original AI source units; live build remains unchanged; no compilation')
if __name__=='__main__':main()
