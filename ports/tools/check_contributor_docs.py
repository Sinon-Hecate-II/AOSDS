#!/usr/bin/env python3
"""Check contributor Markdown links, source line anchors and generated freshness."""
import re
import sys
import json
from pathlib import Path
from urllib.parse import unquote
from generate_contributor_reference import render
from generate_launcher_changelog import render_history, OUTPUT as HISTORY_OUTPUT

ROOT = Path(__file__).resolve().parents[2]
DOCS = ROOT / 'docs/contributors'
FILES = [ROOT/'AGENTS.md', ROOT/'README.md', ROOT/'CONTRIBUTING.md', ROOT/'NOTICE.md',
         *sorted((ROOT/'docs').rglob('*.md')), *sorted((ROOT/'.github').rglob('*.md')),
         ROOT/'third_party/licences/README.md', ROOT/'third_party/licences/windows-v15/README.md',
         ROOT/'third_party/khdays-sound/README.md']
errors = []
checked = 0
for path in FILES:
    text = path.read_text(encoding='utf-8')
    # Active guides must not carry retired renderer instructions or legal-advice boilerplate.
    if re.search(r'\b(?:ffmpeg|ffprobe|zxtune(?:123)?|legal advice|legal clearance|qualified legal advice)\b', text, re.I):
        errors.append(f'{path.relative_to(ROOT)}: retired dependency or legal-advice wording in active documentation')
    for m in re.finditer(r'\]\(([^\s)]+)\)', text):
        target = m.group(1)
        if target.startswith(('http:', 'https:', 'mailto:', '#')):
            continue
        target, _, anchor = target.partition('#')
        dest = (path.parent / unquote(target)).resolve()
        checked += 1
        if not dest.is_relative_to(ROOT) or not dest.exists():
            errors.append(f'{path.relative_to(ROOT)}: invalid link {target}')
            continue
        if anchor.startswith('L') and dest.is_file():
            match = re.fullmatch(r'L(\d+)(?:-L(\d+))?', anchor)
            if not match:
                errors.append(f'{path.relative_to(ROOT)}: invalid anchor {anchor}')
                continue
            a = int(match.group(1)); b = int(match.group(2) or a)
            if not 1 <= a <= b <= len(dest.read_text(encoding='utf-8', errors='replace').splitlines()):
                errors.append(f'{path.relative_to(ROOT)}: invalid line range {target}#{anchor}')
for source in json.loads((DOCS/'reference-files.json').read_text()):
    ref = DOCS/'source'/(source.replace('/', '__')+'.md')
    expected = render(source)[0]
    if not ref.is_file() or ref.read_text(encoding='utf-8') != expected:
        errors.append(f'stale generated reference: {source}; regenerate')
# Keep the visible launcher checkpoint and current changelog heading in sync.
header = (ROOT/'ports/windows/launcher_changelog.h').read_text(encoding='utf-8')
changelog = (ROOT/'CHANGELOG.md').read_text(encoding='utf-8')
version = re.search(r'^#define AWDS_CHECKPOINT_VERSION L"(V[0-9]+(?:\.[0-9]+)+)"$', header, re.M)
heading = re.search(r'^## (?:Advanced Orbital Strike DS|Port Continue) (V[0-9]+(?:\.[0-9]+)+) — ', changelog, re.M)
if not version or not heading or version.group(1) != heading.group(1):
    errors.append('Launcher checkpoint version must match the first checkpoint heading in CHANGELOG.md.')
if not HISTORY_OUTPUT.is_file() or HISTORY_OUTPUT.read_text(encoding="ascii") != render_history():
    errors.append("Launcher history is stale; regenerate with ports/tools/generate_launcher_changelog.py.")
if errors:
    print('\n'.join(errors), file=sys.stderr)
    raise SystemExit(1)
print(f'PASS: {len(FILES)} Markdown files, {checked} relative links; source line anchors and generated references valid.')
