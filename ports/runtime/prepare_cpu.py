"""Emit connected retail AI profiles and threat functions with checked data IDs."""
from pathlib import Path
import re
ROOT=Path(__file__).resolve().parents[2]
def function(text,name):
    m=re.search(r'^(?:BOOL|int|void) '+name+r'\(',text,re.M)
    if not m:raise ValueError('Missing AI function '+name)
    start=m.start();brace=text.index('{',start);depth=1;end=brace+1
    while depth:
        depth+=(text[end]=='{')-(text[end]=='}');end+=1
    return text[start:end]+'\n'
def main():
    out=ROOT/'build/gen/native-battle';out.mkdir(parents=True,exist_ok=True)
    source='#include "game/Unk_02080440.h"\n#include "game/ai_profile.h"\n#include "game/math.h"\ns32 Rng_Range(s32,s32);\n'
    source+='#include "native_cpu_data.h"\n'
    text=(ROOT/'src/game/main/ai/ai_turn_setup.c').read_text()
    for name in ('AiProfile_Randomise','AiProfile_Build','AiProfile_RerollThreatLimits','AiTurn_FindUnitDomains'):source+=function(text,name)
    source+='unsigned port_cpu_template(unsigned set,unsigned co){if(set>=sizeof(data_02161b8c)/sizeof(*data_02161b8c))set=1;if(co>=CO_COUNT)co=0;return data_02161b8c[set].templateIds[co];}\n'
    source+='unsigned port_cpu_mods(unsigned set){if(set>=sizeof(data_02161b8c)/sizeof(*data_02161b8c))set=1;return data_02161b8c[set].modsId;}\n'
    source='#include "game/ai_unit_action.h"\n#include "game/unit_stats.h"\n#include "game/ai/ai_turn_setup.h"\nextern u8 gTerrainFactoryKind[];\nBOOL Player_IsInGame(u8);\nBOOL Map_IsTileOwnedByTeamOf(int,int,int);\nBOOL Unit_IsCurrentPlayers(s16);\n'+source
    (out/'cpu_profiles.c').write_text(source)
    text=(ROOT/'src/game/main/ai/ai_threat.c').read_text()
    m=re.search(r'^int Ai_CountReachableAdjacentTiles\([^;]+?\) \{',text,re.M)
    generated=text[:m.start()]+'\n#include <stdlib.h>\n'
    for name in ('Ai_UnitUsesThreatMaps','Ai_RatedBaseDamage','Ai_EnemyWithinReach','Ai_AddOoziumThreat','Ai_AddEnemyThreat','Ai_ClearThreatMaps','Ai_CountReachableAdjacentTiles'):generated+=function(text,name)
    (out/'cpu_threat.c').write_text(generated)
    emit_planning(out)
    emit_power(out)
def emit_power(out):
    original=(ROOT/'src/game/main/ai/ai_power.c').read_text()
    prefix=original[:original.index('void AiTurn_RunPowerStep(')]
    prefix=prefix.replace('#define POWER_HOOK ((BOOL (*)(int))gAiProfile->unk_00)', '#define POWER_HOOK port_cpu_power_hook\nextern BOOL (*port_cpu_power_hook)(int);')
    generated=prefix+''.join(function(original,n) for n in ('AiPlayer_TryUsePower','AiTurn_IsPhase3','func_02099528','AiCo_TagRank','AiCo_FrontCloserToSuper','AiTurn_RunPowerStep'))
    (out/'cpu_power.c').write_text(generated)
    (out/'cpu_power_checks.c').write_text((ROOT/'src/game/main/ai/ai_power_check.c').read_text())
    symbols=(ROOT/'config/AWRE/arm9/symbols.txt').read_text()
    targets={int(t,16) for a,t in re.findall(r'from:(0x[0-9a-f]+) kind:load to:(0x[0-9a-f]+) module:main', (ROOT/'config/AWRE/arm9/relocs.txt').read_text()) if 0x02162a90<=int(a,16)<0x021658c8 and (int(a,16)-0x02162a90)%348==0}
    names=sorted(n for n,a in re.findall(r'^(\w+) .*?addr:(0x[0-9a-f]+)',symbols,re.M) if int(a,16) in targets)
    if len(names)!=len(targets):raise ValueError('Unknown AI power hook relocation')
    dispatch='#include "game/ai/ai_power_check.h"\n#include "game/ai/ai_power.h"\nint func_02099520(void);\n'
    # Three retail hooks take no arguments. Use explicit ABI-safe wrappers.
    for name in ('AiTurn_IsPhase3','func_020991f4','func_02099338','func_02099520'):
        dispatch+='static BOOL hook_'+name+'(int kind){(void)kind;return '+name+'();}\n'
    dispatch+='BOOL (*port_cpu_lookup_power_hook(u32 descriptor))(int){switch(descriptor){\n'
    for name in names:
        address=re.search(r'^'+re.escape(name)+r' .*?addr:(0x[0-9a-fA-F]+)',symbols,re.M)[1]
        callback='hook_'+name if name in ('AiTurn_IsPhase3','func_020991f4','func_02099338','func_02099520') else name
        dispatch+='case '+address+'u:return '+callback+';\n'
    dispatch+='default:return 0;}}\n'
    (out/'cpu_power_hooks.c').write_text(dispatch)
def emit_planning(out):
    groups={
      'cpu_tiles.c':('ai_tile_search.c',['AiTile_ScoreAttackFrom','FindAttackTile','Ai_CanEndMoveAt','AiActingUnit_GetSearchMovement','AiUnit_TeammateOutdamages','Ai_IsTileNeededByAlly']),
      'cpu_claims.c':('ai_unit_claims.c',['AiTile_HasStrongAllyInReach','AiUnit_CruiserCanReachSub']),
      'cpu_attacks.c':('ai_unit_move.c',['AiUnit_PickDirectAttack','Ai_PlanIndirectAttack','AiUnit_PlanAttack','AiUnit_AttackAdjacent','AiUnit_MoveToSafestTile']),
      'cpu_repair.c':('ai_service.c',['AiUnit_NeedsService','AiUnit_RetreatToRepair']),
      'cpu_targets.c':('ai_capture_site.c',['Ai_ClearActingUnitTarget']),
    }
    for output,(filename,names) in groups.items():
        original=(ROOT/'src/game/main/ai'/filename).read_text()
        first=re.search(r'^(?:BOOL|int|void) \w+\([^;]+?\) \{',original,re.M)
        generated=original[:first.start()]
        for name in names:generated+=function(original,name)
        (out/output).write_text(generated)
if __name__=='__main__':main()
