#!/usr/bin/env python3
"""Check the current startup boundary, not whether the game is playable."""
import json
import os
from pathlib import Path
import subprocess

ROOT = Path(__file__).resolve().parents[2]
results = []
for arguments, blocker in [([], 'Overlay_SwapSlots0And1ForSlot4'),
                           (['--skip-intro'], 'MainMenu_Setup')]:
    env = dict(os.environ, ASAN_OPTIONS='detect_leaks=0', UBSAN_OPTIONS='halt_on_error=1')
    run = subprocess.run([str(ROOT / 'build/native/awds_native_boot'), *arguments],
                         cwd=ROOT, env=env, capture_output=True, text=True)
    output = run.stdout + run.stderr
    print(output, end='')
    if run.returncode != 2 or f'blocked at {blocker} ' not in output:
        raise SystemExit('FAIL: unexpected startup boundary or runtime error')
    if 'runtime error:' in output or 'AddressSanitizer' in output:
        raise SystemExit('FAIL: sanitizer diagnostic')
    results.append(dict(arguments=arguments, exit_code=run.returncode,
                        blocker=blocker, output=output))
status = dict(playable=False, interactive_menu=False, windows_verified=False,
              test='expected unimplemented-service boundaries', runs=results)
(ROOT / 'build/native/boot_status.json').write_text(json.dumps(status, indent=2) + '\n')
print('PASS: startup stops explicitly at the known unported services. NOT a gameplay test.')
