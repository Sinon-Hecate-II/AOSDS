"""Resolve the opening missions' original event graph without inventing services.

Staging is intentionally separate from activation: an event callback must have
an implemented native lifecycle before its mission can be enabled for play.
"""
from pathlib import Path
from campaign_scope import MAP_IDS, PLAYABLE_MAP_IDS, BLOCKED_MAPS
from collections import Counter
import hashlib
import json
import re

ROOT = Path(__file__).resolve().parents[2]
DATA = ROOT / 'extracted/AWRE/data/ov001'

# Black Onyx scene callbacks are transported by the native campaign runtime.
# The OV001 wrapper at 235172c has a mistyped decomp declaration. Its
# source callee is the zero-argument 90 percent charge predicate.
TASK_REFERENCES = {
    'data_02168140': 'src/game/main/map/map_data_02167e84.c',
    'data_02157480': 'src/game/main/screen/screen_flash_start.c',
}

NATIVE_SCENE_CALLBACKS = {
    'func_ov001_023517d4': ('void', 'port_campaign_rain_sound_stop'),
    'func_ov001_023517e4': ('void', 'port_campaign_rain_sound'),
    'func_ov001_02351af0': ('void', 'port_campaign_volcano_preview'),
    'func_ov001_02351a4c': ('void', 'port_campaign_volcano_preview_other'),
    'func_ov001_02351d50': ('void', 'port_campaign_bolt_discharge'),
    'func_ov001_02351d74': ('void', 'port_campaign_bolt_impact'),
    'func_ov001_02351d9c': ('void', 'port_campaign_bolt_charge'),
    'func_ov001_02351dc8': ('void', 'port_campaign_bolt_break'),
    'func_ov001_02351dd8': ('void', 'port_campaign_bolt_flash_sound'),
    'func_ov001_02351de8': ('void', 'port_campaign_bolt_long_flash'),
    'func_ov001_02351e04': ('void', 'port_campaign_bolt_final_flash'),
    'func_ov001_02351e20': ('void', 'port_campaign_bolt_short_flash'),
    'ScreenShake_Stop': ('void', 'port_campaign_bolt_stop_shake'),
    'func_02019950': ('void', 'port_campaign_choice_enable'),
    'func_0201993c': ('void', 'port_campaign_choice_disable'),
    'func_020199a4': ('int', 'port_campaign_choice_first'),
    'MenuDepth_Push': ('void', 'port_campaign_event_push'),
    'MenuDepth_Pop': ('void', 'port_campaign_event_pop'),
    'func_ov001_02351708': ('int', 'port_campaign_satellite_destroyed'),
    'func_ov001_0235172c': ('int', 'port_campaign_satellite_nearly_charged'),
    'func_ov001_02351738': ('int', 'port_campaign_satellite_charged'),
    'func_020f2134': ('void', 'port_campaign_satellite_fire'),
    'func_020f216c': ('void', 'port_campaign_satellite_charge'),
}


def clean(text):
    return re.sub(r'/\*.*?\*/', '', text, flags=re.S)


def main():
    definitions = {}
    for path in sorted((ROOT / 'src/game/ov001/map_scripts').glob('*.c')):
        for kind, name, body in re.findall(
                r'(MapScript|EventTrigger|EventScriptCommand)\s+(\w+)'
                r'(?:\[\])?\s*=\s*\{(.*?)\};', path.read_text(), re.S):
            include = re.search(r'#include "data/ov001/(\w+)\.inc\.c"', body)
            source = DATA / (include[1] + '.inc.c') if include else path
            payload = clean(source.read_text()) if include else clean(body)
            if name in definitions:
                raise ValueError('Duplicate event object: ' + name)
            definitions[name] = (kind, source, payload)
    by_function = {}
    for path in sorted((ROOT / 'src/game').rglob('*.c')):
        # Definitions only: declarations and callback references are not services.
        for name in re.findall(r'^\w[\w\s*]*?\b(\w+)\([^;{}]*\)\s*\{',
                               path.read_text(), re.M):
            by_function.setdefault(name, []).append(str(path.relative_to(ROOT)))
    missions = []
    for mid in MAP_IDS:
        pending = [f'Ov001_gMapScript_{mid:03x}',
                   f'Ov001_gMissionScript_{mid:03x}',
                   f'Ov001_gMapTermsScript_{mid:03x}']
        objects, callbacks = {}, {}
        opcodes, triggers = Counter(), Counter()
        while pending:
            name = pending.pop()
            if name in objects:
                continue
            if name not in definitions:
                raise ValueError('Unresolved event data object: ' + name)
            kind, source, payload = definitions[name]
            rows = [line.strip().rstrip(',') for line in payload.splitlines()
                    if line.strip()]
            objects[name] = {'kind': kind,
                             'source': str(source.relative_to(ROOT)),
                             'sha256': hashlib.sha256(source.read_bytes()).hexdigest(),
                             'rows': rows}
            for opcode in re.findall(r'\bEVENT_OP_\w+', payload):
                opcodes[opcode] += 1
            for trigger in re.findall(r'\bEVENT_TRIGGER_\w+', payload):
                triggers[trigger] += 1
            references = (re.findall(r'\b\w+\b', payload) if kind == 'MapScript'
                          else re.findall(r'&\s*(\w+)', payload))
            for reference in references:
                if reference in definitions:
                    pending.append(reference)
                elif reference != 'NULL':
                    callbacks[reference] = by_function.get(reference, [])
        for name in callbacks.keys() & TASK_REFERENCES.keys():
            callbacks[name] = [TASK_REFERENCES[name]]
        map_path = next((ROOT / 'extracted/AWRE/assets/maps/campaign').glob(f'{mid:03x}*.yaml'))
        # Retain native typed map/unit initializers, including AI orders, cargo,
        # fuel and HP. Do not reduce them to a custom deployment format.
        header_text = (ROOT / 'build/gen/maps/map_headers.inc').read_text()
        header = re.search(r'/\* 0x' + f'{mid:03x}' + r' [^\n]+\*/\s*([^\n]+)', header_text)[1]
        units_text = (ROOT / 'build/gen/maps/map_units.inc').read_text()
        units = {}
        for symbol in set(re.findall(r'Ov000_gMap(?:Hard)?Units_[\w]+', header)):
            block = re.search(r'PredeployedUnit ' + symbol + r'\[.*?\n};', units_text, re.S)
            if not block:
                raise ValueError('Missing original deployment: ' + symbol)
            units[symbol] = block[0]
        tile_names = re.findall(r'Ov000_gMapTiles\.(m\w+)', header)
        tile_symbols = re.findall(r'u8 (m\w+)\[', (ROOT / 'build/gen/maps/map_data.h').read_text())
        tile_blocks = re.findall(r'\{([^{}]+)\}', (ROOT / 'build/gen/maps/map_tiles.inc').read_text())
        tiles = {name: [int(v.strip(), 0) for v in block.split(',') if v.strip()]
                 for name, block in zip(tile_symbols, tile_blocks) if name in tile_names}
        if set(tiles) != set(tile_names):
            raise ValueError('Missing original campaign tile block')
        if any(not sources for sources in callbacks.values()):
            raise ValueError(f'Unresolved callbacks on {mid:03x}: {[name for name, sources in callbacks.items() if not sources]}')
        missions.append({'map_id': mid, 'name': map_path.read_text().splitlines()[0][2:],
                         'map_source': str(map_path.relative_to(ROOT)),
                         'map_sha256': hashlib.sha256(map_path.read_bytes()).hexdigest(),
                         'header_initializer': header.strip(), 'unit_initializers': units,
                         'lz77_tile_blocks': tiles,
                         'objects': dict(sorted(objects.items())),
                         'opcodes': dict(sorted(opcodes.items())),
                         'trigger_kinds': dict(sorted(triggers.items())),
                         'callback_sources': dict(sorted(callbacks.items()))})
    out = ROOT / 'build/gen/native-campaign'
    out.mkdir(parents=True, exist_ok=True)
    (out / 'opening_missions.json').write_text(json.dumps(missions, indent=2) + '\n')
    # Native pointer-width records, with original commands and trigger lists intact.
    all_objects={name:obj for m in missions for name,obj in m['objects'].items()}
    callbacks={name:sources for m in missions for name,sources in m['callback_sources'].items()}
    code=['#include "types.h"','#include "game/event_script.h"','#include "game/map_script.h"','#include "game/unit_stats.h"']
    for name,obj in sorted(all_objects.items()):
        code.append('extern '+obj['kind']+' '+name+(';' if obj['kind']=='MapScript' else '[];'))
    for name,sources in sorted(callbacks.items()):
        if name in TASK_REFERENCES:
            code.append(f'static const unsigned char {name};')
            continue
        if name in NATIVE_SCENE_CALLBACKS:
            return_type, native_name = NATIVE_SCENE_CALLBACKS[name]
            code.append(f'{return_type} {native_name}(void);')
            continue
        original=(ROOT/sources[0]).read_text()
        kind=re.search(r'^(BOOL|void|int) '+name+r'\(void\)',original,re.M)
        if not kind:raise ValueError('Unsupported campaign callback ABI: '+name)
        code.append(kind[1]+' '+name+'(void);')
    for name,obj in sorted(all_objects.items()):
        payload=','.join(obj['rows']) if obj['kind']=='MapScript' else '\n'.join(obj['rows'])
        # Preserve commas between the original records, which the audit strips.
        if obj['kind']!='MapScript':payload='\n'.join(row+',' for row in obj['rows'])
        for source_name, (_, native_name) in NATIVE_SCENE_CALLBACKS.items():
            payload = re.sub(r'\b' + source_name + r'\b', native_name, payload)
        payload = re.sub(r'\(u32\)&', '(uintptr_t)&', payload)
        code.append(obj['kind']+' '+name+('' if obj['kind']=='MapScript' else '[]')+'={'+payload+'};')
    dependencies={o['source'] for o in all_objects.values()} | {p for paths in callbacks.values() for p in paths} | {'src/game/main/script/event_script_step_slot.c'}
    (out/'inputs.txt').write_text('\n'.join(sorted(dependencies))+'\n')
    (out/'events.c').write_text('\n'.join(code)+'\n')
    # Remove the four DS linker aliases into EventScriptSlot. Access the same
    # fields through the native struct; retain the original step loop itself.
    step=(ROOT/'src/game/main/script/event_script_step_slot.c').read_text()
    step=re.sub(r'extern (?:Unk_0201d320|EventSlotHold|EventSlotWait) \w+\[\];', '', step)
    for old,new in [('data_022977f4[index].unk_00','data_022977f0[index].pc'),('data_022977f8[index].hold','data_022977f0[index].hold'),('data_022977fc[index].wait','data_022977f0[index].wait')]:step=step.replace(old,new)
    (out/'step.c').write_text(step)
    audit = {'live_mission_execution_enabled': True,'playable_normal_maps':list(PLAYABLE_MAP_IDS),'blocked_battle_maps':sorted(BLOCKED_MAPS),
             'native_transport':'Original EventTriggers_Run and EventScript_StepSlot with native slot-field access; host command presentation services',
             'missions': [{k: v for k, v in m.items()
                           if k not in ('objects', 'header_initializer', 'unit_initializers', 'lz77_tile_blocks')}
                          | {'event_objects': len(m['objects']),
                             'deployment_lists': sorted(m['unit_initializers'])}
                          for m in missions],
             'remaining_services': ['Full portrait/window transition choreography and helper screen composition', 'Retail campaign score/record screens and persistent between-mission progression', 'Hard campaign and ending presentation']}
    (ROOT / 'ports/audit/campaign-opening-events.json').write_text(json.dumps(audit, indent=2) + '\n')
    print('Resolved opening campaign event graphs:', ', '.join(
        f"{m['map_id']:03x}={len(m['objects'])} objects" for m in missions))


if __name__ == '__main__':
    main()
