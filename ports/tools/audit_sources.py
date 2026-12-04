#!/usr/bin/env python3
"""Inventory every C translation unit; syntax checks are evidence, not playability."""
import argparse
import concurrent.futures
import csv
import hashlib
import json
from pathlib import Path
import re
import subprocess

ROOT = Path(__file__).resolve().parents[2]


def inspect(path, probe):
    text = path.read_text()
    relative = path.relative_to(ROOT).as_posix()
    includes = re.findall(r'^\s*#\s*include\s*"([^"]+)"', text, re.M)
    missing = [name for name in includes if not (path.parent / name).exists() and not (ROOT / 'include' / name).exists()]
    flags = []
    if re.search(r'0x0[4567][0-9a-fA-F]{6}', text): flags.append('hardware_address')
    if '__MWERKS__' in text or re.search(r'\basm\b|#pragma\s+(thumb|arm)', text): flags.append('compiler_or_assembly')
    if re.search(r'\((?:u32|s32|int)\)\s*[A-Za-z_]\w*(?:->|\[)', text): flags.append('possible_pointer_narrowing')
    if missing: flags.append('generated_or_missing_include')
    functions = re.findall(r'^\s*(?:[A-Za-z_]\w*[ \t*]+)+([A-Za-z_]\w*)\s*\([^;{}]*\)\s*\{', text, re.M)
    code, diagnostic = '', ''
    if probe:
        result = subprocess.run(['gcc', '-std=c17', '-fsyntax-only', '-Werror=pointer-to-int-cast',
                                 '-Werror=int-to-pointer-cast', '-Wno-unknown-pragmas', '-iquote', str(ROOT / 'include'), str(path)],
                                capture_output=True, text=True)
        code = str(result.returncode)
        diagnostic = '\n'.join(result.stderr.splitlines()[:6]).replace(str(ROOT) + '/', '')
    if relative.startswith(('src/sdk/crt0/', 'src/sdk/msl/', 'src/sdk/runtime/')):
        category = 'D candidate'
    elif relative.startswith(('src/sdk/', 'src/arm7/')) or 'hardware_address' in flags:
        category = 'C candidate'
    else:
        category = 'B pending review'
    return {'source': relative, 'functions': ';'.join(functions), 'headers': ';'.join(includes),
            'missing_includes': ';'.join(missing), 'flags': ';'.join(flags), 'category': category,
            'syntax_exit': code, 'diagnostic': diagnostic}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--probe', action='store_true')
    args = parser.parse_args()
    paths = sorted((ROOT / 'src').rglob('*.c'))
    with concurrent.futures.ThreadPoolExecutor(max_workers=8) as pool:
        rows = list(pool.map(lambda path: inspect(path, args.probe), paths))
    out = ROOT / 'ports/audit'
    out.mkdir(exist_ok=True)
    with (out / 'source_inventory.csv').open('w', newline='') as handle:
        writer = csv.DictWriter(handle, fieldnames=rows[0].keys())
        writer.writeheader(); writer.writerows(rows)
    headers = sorted((ROOT / 'include').rglob('*.h'))
    with (out / 'header_inventory.csv').open('w', newline='') as handle:
        writer = csv.writer(handle); writer.writerow(['path', 'sha256'])
        for path in headers:
            writer.writerow([path.relative_to(ROOT).as_posix(), hashlib.sha256(path.read_bytes()).hexdigest()])
    documents = sorted((ROOT / 'docs').rglob('*'))
    with (out / 'documentation_inventory.csv').open('w', newline='') as handle:
        writer = csv.writer(handle); writer.writerow(['path', 'bytes', 'headings'])
        for path in documents:
            if path.is_file():
                body = path.read_text(errors='replace')
                writer.writerow([path.relative_to(ROOT).as_posix(), path.stat().st_size,
                                 ';'.join(re.findall(r'^#+ (.*)', body, re.M))])
    summary = {'c_files': len(rows), 'headers': len(headers),
               'syntax_pass': sum(row['syntax_exit'] == '0' for row in rows),
               'syntax_fail': sum(row['syntax_exit'] not in ('', '0') for row in rows),
               'note': 'Syntax success does not establish correct layout, linking, data, or runtime behavior.'}
    (out / 'scan_summary.json').write_text(json.dumps(summary, indent=2) + '\n')
    print(json.dumps(summary))


if __name__ == '__main__':
    main()
