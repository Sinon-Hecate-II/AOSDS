#!/usr/bin/env python3
"""Prepare native-width original startup scripts, with explicit missing bindings."""
import hashlib
import json
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[2]
SCRIPTS = ('data_02151c80', 'data_0216a848', 'data_0216d724', 'data_0216d754', 'data_02159b44', 'data_021599d4', 'data_02159a3c', 'data_02159a24', 'data_021572c4', 'data_021573c0', 'gSongFadeOutScript')
MUTABLE_SCRIPTS = {'gSongFadeOutScript'}
ROOT_DEFINITIONS = {'data_02151c80', 'data_0216d724', 'data_0216d754'}
# Only functions actually compiled into this entry path may be bound directly.
DIRECT = {'func_020fd934', 'func_0202d6a8', 'ScreenWipe_GrowCornersStart', 'ScreenWipe_GrowCornersUpdate'}
VOID_CALLBACKS = {'func_0200a630', 'EventScript_Init', 'MapSelect_ResetTables', 'MainMenu_ClearCursors', 'MainMenu_Prepare', 'Link_ClearPlay', 'func_0202f94c'}


def main():
    output = ROOT / 'build/gen/native-boot'
    includes = output / 'data/main'
    includes.mkdir(parents=True, exist_ok=True)
    missing = set()
    checks = set()
    sources = {}
    for name in SCRIPTS:
        original = (ROOT / 'extracted/AWRE/data/main' / (name + '.inc.c')).read_text()
        sources[name] = hashlib.sha256(original.encode()).hexdigest()

        def reference(match):
            symbol = match[1]
            if symbol in VOID_CALLBACKS:
                return '(uintptr_t)&port_bind_' + symbol
            if symbol in SCRIPTS or symbol in DIRECT:
                return '(uintptr_t)&' + symbol
            missing.add(symbol)
            return '(uintptr_t)&port_missing_' + symbol

        for line in original.splitlines():
            if 'JUMP_TO_LABEL_' in line or line.lstrip().startswith(('57,','58,')):
                match = re.search(r'\(u32\)&(\w+)',line)
                if match: checks.add(match[1])
        converted = re.sub(r'\(u32\)&(\w+)', reference, original)
        (includes / (name + '.inc.c')).write_text(converted)
    header = ['#ifndef PORT_BOOT_BINDINGS_H', '#define PORT_BOOT_BINDINGS_H', '#include "game/task.h"']
    header += [('BOOL port_missing_' + symbol + '(void);') if symbol in checks else ('void port_missing_' + symbol + '(Task *task);') for symbol in sorted(missing)]
    header += [('extern TaskScriptCmd ' if symbol in ROOT_DEFINITIONS or symbol in MUTABLE_SCRIPTS else 'extern const TaskScriptCmd ') + symbol + '[];' for symbol in SCRIPTS]
    header += ['void port_bind_' + symbol + '(Task *task);' for symbol in sorted(VOID_CALLBACKS)]
    header += ['#endif']
    (output / 'bindings.h').write_text('\n'.join(header) + '\n')
    source = ['#include "bindings.h"', '#include "task_runtime.h"']
    source += ['void ' + symbol + '(Task *task);' for symbol in sorted(DIRECT)]
    source += [('BOOL port_missing_' + symbol + '(void) { port_task_fault("' + symbol + '"); return FALSE; }') if symbol in checks else ('void port_missing_' + symbol + '(Task *task) { (void)task; port_task_fault("' + symbol + '"); }') for symbol in sorted(missing)]
    source += ['void ' + symbol + '(void); void port_bind_' + symbol + '(Task *task) { (void)task; ' + symbol + '(); }' for symbol in sorted(VOID_CALLBACKS)]
    for symbol in SCRIPTS:
        if symbol not in ROOT_DEFINITIONS:
            source += [('TaskScriptCmd ' if symbol in MUTABLE_SCRIPTS else 'const TaskScriptCmd ') + symbol + '[] = {', '#include "data/main/' + symbol + '.inc.c"', '};']
    (output / 'bindings.c').write_text('\n'.join(source) + '\n')
    (output / 'manifest.json').write_text(json.dumps({'scripts': sources, 'direct_bindings': sorted(DIRECT),
                                                    'missing_bindings': sorted(missing),
                                                    'behavior': 'Missing callbacks stop execution; they do not report successful initialization.'}, indent=2) + '\n')
    print(f'Prepared {len(SCRIPTS)} original startup scripts with native pointers; missing services fail explicitly')


if __name__ == '__main__':
    main()
