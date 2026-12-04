#!/usr/bin/env python3
"""Collect private evidence from an actual Windows build; not a legal clearance.

Run with the same MinGW Python used to freeze the launcher. Never publish this
output without reviewing it; build metadata may contain local paths.
"""
import argparse
import ast
import hashlib
import importlib.metadata
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys


def digest(path):
    h = hashlib.sha256()
    with path.open('rb') as f:
        for block in iter(lambda: f.read(1024 * 1024), b''):
            h.update(block)
    return h.hexdigest()


def toc_entries(obj):
    if isinstance(obj, (list, tuple)):
        if len(obj) == 3 and all(isinstance(v, str) for v in obj) and obj[2] in {
            'BINARY', 'EXTENSION', 'DATA', 'PYMODULE', 'PYSOURCE', 'PYZ',
            'PKG', 'EXECUTABLE', 'DEPENDENCY', 'OPTION', 'SYMLINK', 'ZIPFILE',
            'PYMODULE-1', 'PYMODULE-2', 'PYSOURCE-1', 'PYSOURCE-2',
        }:
            yield tuple(obj)
        else:
            for item in obj:
                yield from toc_entries(item)
    elif isinstance(obj, dict):
        for item in obj.values():
            yield from toc_entries(item)


def section(text, key):
    match = re.search(r'^%' + re.escape(key) + r'%\r?\n(.*?)(?=\r?\n\r?\n|\Z)', text, re.M | re.S)
    return match.group(1).splitlines() if match else []


def package_index(msys):
    owners, packages = {}, {}
    db = msys / 'var/lib/pacman/local'
    if not db.is_dir():
        raise ValueError(f'Missing MSYS2 package database: {db}')
    for desc in sorted(db.glob('*/desc')):
        files = desc.with_name('files')
        if not files.is_file():
            continue
        data = desc.read_text(encoding='utf-8', errors='replace')
        name, version = section(data, 'NAME'), section(data, 'VERSION')
        if not name or not version:
            continue
        name = name[0]
        paths = section(files.read_text(encoding='utf-8', errors='replace'), 'FILES')
        notices = [p for p in paths if not p.endswith('/') and (
            '/share/licenses/' in '/' + p.lower() or '/dist-info/licenses/' in p.lower()
            or ('.dist-info/' in p.lower() and Path(p).name.lower().startswith(('license', 'copying', 'notice'))))]
        packages[name] = {'version': version[0], 'declared_licences': section(data, 'LICENSE'), 'notice_paths': notices}
        for path in paths:
            if not path.endswith('/'):
                owners.setdefault(path.casefold(), []).append(name)
    return owners, packages


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build', type=Path, required=True, help='directory containing the two EXEs')
    parser.add_argument('--worker', type=Path, help='PyInstaller output directory; default BUILD/launcher-worker-sdat')
    parser.add_argument('--stage', type=Path, help='optional final distribution directory, for staged DLLs')
    parser.add_argument('--msys-root', type=Path, default=Path('C:/msys64'))
    parser.add_argument('--out', type=Path, required=True, help='new private evidence directory (must not exist)')
    args = parser.parse_args()
    build = args.build.resolve()
    worker = (args.worker or build / 'launcher-worker-sdat').resolve()
    msys = args.msys_root.resolve()
    out = args.out.resolve()
    if out.exists():
        parser.error('--out must be a new directory')
    root = Path(__file__).resolve().parents[2]
    mingw = msys / 'mingw64/bin'
    objdump = mingw / 'objdump.exe'
    inputs = [build / 'awds_launcher.exe', build / 'awds_battle_live.exe', worker / 'awds_prepare_assets.exe', mingw / 'SDL2.dll', objdump]
    tocs = sorted((worker / 'work/awds_prepare_assets').glob('*.toc'))
    missing = [str(p) for p in inputs if not p.is_file()]
    if missing or not any(p.name == 'Analysis-00.toc' for p in tocs) or not any(p.name == 'PKG-00.toc' for p in tocs):
        parser.error('Missing build evidence: ' + ', '.join(missing) + '; Analysis and PKG TOCs are required')
    owners, packages = package_index(msys)
    out.mkdir(parents=True)
    found, rows, unresolved, seen = set(), [], [], set()

    def inspect(label, path, kind, *, pe=False):
        key = (label, str(path).casefold(), kind)
        if key in seen:
            return
        seen.add(key)
        row = {'label': label, 'kind': kind, 'present': path.is_file()}
        if path.is_file():
            row['sha256'] = digest(path)
            try:
                rel = path.resolve().relative_to(msys).as_posix().casefold()
            except ValueError:
                rel = ''
            row['msys_packages'] = owners.get(rel, [])
            found.update(row['msys_packages'])
            if pe:
                result = subprocess.run([str(objdump), '-p', str(path)], capture_output=True, text=True, errors='replace')
                if result.returncode == 0:
                    row['pe_imports'] = sorted(set(re.findall(r'DLL Name:\s*(\S+)', result.stdout)), key=str.casefold)
                else:
                    row['pe_error'] = 'objdump failed'
        if not row['present'] or (pe and 'pe_error' in row):
            unresolved.append(label)
        rows.append(row)

    # The worker's data collection includes pure Python modules, extensions,
    # audio executables and DLLs. Record provenance even for static/optional
    # dependencies that a PE import scan alone cannot identify.
    for toc in tocs:
        try:
            data = ast.literal_eval(toc.read_text(encoding='utf-8'))
        except (ValueError, SyntaxError, UnicodeError) as exc:
            raise SystemExit(f'Cannot parse {toc.name}: {exc}')
        for label, source, kind in toc_entries(data):
            if kind in ('OPTION', 'SYMLINK', 'DEPENDENCY'):
                rows.append({'label': label, 'kind': kind, 'requires_review': True})
                continue
            p = Path(source)
            if p.is_absolute():
                inspect(label, p, kind, pe=kind in ('BINARY', 'EXTENSION', 'EXECUTABLE') and p.suffix.lower() in ('.dll', '.exe', '.pyd'))
            else:
                rows.append({'label': label, 'kind': kind, 'requires_review': True, 'reason': 'relative or generated TOC entry'})
    for p in inputs[:-1]:
        inspect(p.name, p, 'release-input', pe=True)
    # Legacy local audio tools are not build inputs for the SDAT release.
    # Frozen TOCs above record the actual worker content, not unrelated local files.
    # Resolve the native game's SDL and other MinGW DLL closure. Windows
    # system DLLs are not copied. Record unresolved imports for manual review.
    windows = Path(os.environ.get('SystemRoot', 'C:/Windows')) / 'System32'
    queue = list(rows)
    walked = set()
    for row in queue:
        for dll in row.get('pe_imports', []):
            key = dll.casefold()
            if key in walked:
                continue
            walked.add(key)
            if key.startswith(('api-ms-win-', 'ext-ms-win-')) or (windows / dll).is_file():
                continue
            path = mingw / dll
            if path.is_file():
                before = len(rows)
                inspect(dll, path, 'mingw-import', pe=True)
                queue.extend(rows[before:])
            elif not any(r.get('label', '').replace('\\', '/').split('/')[-1].casefold() == key and r.get('present') for r in rows):
                unresolved.append('unresolved PE import: ' + dll)
    if args.stage:
        for p in sorted(args.stage.glob('*')):
            if p.suffix.lower() in ('.dll', '.exe'):
                inspect(p.name, p, 'staged', pe=True)
                match = mingw / p.name
                if match.is_file() and digest(match) == digest(p):
                    inspect(p.name, match, 'staged-package-source', pe=False)
    # Include the actual tool versions even if no source file was found in a TOC.
    versions = {}
    for dist in ('pyinstaller', 'pyinstaller-hooks-contrib', 'PyYAML'):
        try:
            versions[dist] = importlib.metadata.version(dist)
        except importlib.metadata.PackageNotFoundError:
            versions[dist] = None
    for name in ('mingw-w64-x86_64-python', 'mingw-w64-x86_64-pyinstaller', 'mingw-w64-x86_64-pyinstaller-hooks-contrib', 'mingw-w64-x86_64-python-yaml'):
        if name in packages:
            found.add(name)
    for name in sorted(found):
        info = packages[name]
        info['copied_notices'] = []
        for rel in info['notice_paths']:
            p = msys / rel
            if p.is_file():
                target = out / 'notices' / name / rel
                target.parent.mkdir(parents=True, exist_ok=True)
                shutil.copyfile(p, target)
                info['copied_notices'].append(target.relative_to(out).as_posix())
    report = {'status': 'EVIDENCE_ONLY_NOT_CLEARANCE', 'python': sys.version.split()[0],
              'python_packages': versions, 'components': rows,
              'msys_packages': {name: packages[name] for name in sorted(found)},
              'unresolved': sorted(set(unresolved)),
              'manual_review': ['Static and delay-loaded libraries and exact corresponding source', 'MSYS2 package source recipes and patches', 'PyInstaller bootloader and hooks', 'Reconstructed game and SDK rights', 'Final release licence and source availability']}
    (out / 'inventory.json').write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
    print(f'Collected {len(rows)} entries, {len(found)} MSYS2 packages, {len(report["unresolved"])} unresolved observations.')
    print('Private evidence only; review notices and exact source before redistribution.')


if __name__ == '__main__':
    main()
