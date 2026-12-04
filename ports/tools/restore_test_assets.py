#!/usr/bin/env python3
"""Verify and restore the bundled test assets into ignored build/input paths."""
import hashlib
import json
from pathlib import Path
import shutil

ROOT = Path(__file__).resolve().parents[2]
ALLOWED = ('extract/files/', 'extract/arm9_overlays/', 'extracted/AWRE/data/',
           'extracted/AWRE/assets/', 'build/gen/', 'build/native-assets/', 'build/native-audio/')


def restore(root):
    bundle = root / 'test-assets'
    manifest = json.loads((bundle / 'manifest.json').read_text())
    if manifest.get('format') != 1 or manifest.get('rom_included') is not False:
        raise ValueError('Unknown testing asset manifest')
    checked = []
    for entry in manifest['files']:
        relative = entry['path']
        target = root / relative
        source = bundle / 'payload' / relative
        if (not relative.startswith(ALLOWED) and relative != 'build/native/text_checks.bin') or \
                not target.resolve().is_relative_to(root.resolve()) or \
                not source.resolve().is_relative_to((bundle / 'payload').resolve()) or \
                target.suffix.lower() in ('.nds', '.srl'):
            raise ValueError('Asset path outside allowed input/build directories')
        data = source.read_bytes()
        if len(data) != entry['size'] or hashlib.sha256(data).hexdigest() != entry['sha256']:
            raise ValueError(f'Asset integrity check failed: {relative}')
        checked.append((source, target))
    for source, target in checked:
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(source, target)
    print(f'Restored {len(checked)} verified test files; cartridge and Download Play ROMs excluded')
    return len(checked)


if __name__ == '__main__':
    restore(ROOT)
