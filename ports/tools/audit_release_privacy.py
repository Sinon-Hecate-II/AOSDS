#!/usr/bin/env python3
"""Flag likely local paths in release files, including unpacked PyInstaller members.

A clean result is a heuristic, not proof of anonymity. No network requests.
"""
import argparse
import io
import zipfile
from pathlib import Path
import re

# Detect common home paths, including those from another build machine.
HOME_PATH = re.compile(rb'(?:[a-z]:[/\\](?:users|documents and settings)[/\\][^/\\\x00\r\n]{1,128}[/\\]|/(?:home|Users)/[^/\x00\r\n]{1,128}/)', re.I)


def findings(data, private_paths):
    reasons = set()
    if HOME_PATH.search(data):
        reasons.add('absolute home-directory path')
    for match in re.finditer(rb'(?:[\x20-\x7e]\x00){5,}', data):
        if HOME_PATH.search(match.group()[::2]):
            reasons.add('UTF-16 home-directory path')
    lower = data.lower()
    for path in private_paths:
        for spelling in {path, path.replace('\\', '/'), path.replace('/', '\\')}:
            if len(spelling) < 5:
                continue
            for encoding in ('utf-8', 'utf-16le'):
                if spelling.encode(encoding).lower() in lower:
                    reasons.add('known local build/home path')
    return reasons


def audit_worker(path, inspect):
    # Use the installed build version's reader to inspect decompressed content.
    from PyInstaller.archive.readers import CArchiveReader
    archive = CArchiveReader(str(path))
    for name, entry in archive.toc.items():
        inspect(name.encode('utf-8'), 'worker member name')
        if entry[-1] == 'z':
            pyz = archive.open_embedded_archive(name)
            for module in pyz.toc:
                inspect(module.encode('utf-8'), 'worker module name')
                payload = pyz.extract(module, raw=True)
                if payload is not None:
                    inspect(payload, 'worker Python archive member')
        else:
            payload = archive.extract(name)
            inspect(payload, 'worker archive member')
            if name.lower().endswith('.zip'):
                with zipfile.ZipFile(io.BytesIO(payload)) as inner:
                    for member in inner.infolist():
                        inspect(member.filename.encode('utf-8'), 'worker ZIP member name')
                        if not member.is_dir():
                            inspect(inner.read(member), 'worker ZIP member')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('target', type=Path, help='release directory or file')
    parser.add_argument('--worker', action='store_true', help='also inspect a frozen PyInstaller worker internally')
    parser.add_argument('--path', action='append', default=[], help='additional private absolute path to reject')
    args = parser.parse_args()
    if not args.target.exists():
        parser.error('target does not exist')
    private = [str(Path.home()), *args.path]
    errors = set()
    def inspect(data, label):
        for reason in findings(data, private):
            errors.add((label, reason))
    files = sorted(p for p in args.target.rglob('*') if p.is_file()) if args.target.is_dir() else [args.target]
    if not files:
        parser.error('target contains no files')
    for path in files:
        inspect(path.read_bytes(), path.name)
    if args.worker:
        audit_worker(args.target, inspect)
    for label, reason in sorted(errors):
        print(f'FAIL: {label}: {reason}')
    if errors:
        raise SystemExit('Review private path findings before publishing.')
    print(f'PASS: scanned {len(files)} files' + (' and frozen worker contents' if args.worker else '') + '; no matching private paths found.')


if __name__ == '__main__':
    main()
