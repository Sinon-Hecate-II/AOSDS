#!/usr/bin/env python3
"""Short headless smoke for every original AWRE sequence and the staff stream.
Usage: python ports/audio_driver/check_driver.py PROBE PACK
No decoded tracks or game assets are written by this check.
"""
import argparse
import concurrent.futures
import re
import struct
import subprocess
from pathlib import Path


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('probe', type=Path)
    p.add_argument('pack', type=Path)
    a = p.parse_args()
    with a.pack.open('rb') as f:
        magic, segment, n, size = struct.unpack('<4sIII', f.read(16))
        if magic != b'AWD4' or n != 363:
            raise SystemExit('Expected the complete AWRE driver pack')
        f.seek(segment + 724, 1)
        ids = [struct.unpack('<5I4B', f.read(24))[0] for _ in range(n)]

    def run(ident, seconds, extra=()):
        return subprocess.run([str(a.probe.resolve()), str(a.pack.resolve()), str(ident), str(seconds), '-', *extra],
                              capture_output=True, text=True, timeout=15)

    def check(ident):
        result = run(ident, 8 if ident < 67 else 3)
        # This is a variable initializer (SE_TAGPT_COUNT01_INIT), not a sound.
        expected = 3 if ident == 235 else 0
        if result.returncode != expected:
            raise AssertionError((hex(ident), result.returncode, result.stdout, result.stderr))
        return ident

    with concurrent.futures.ThreadPoolExecutor(max_workers=4) as pool:
        list(pool.map(check, ids))
    print('PASS: 362 audible entries plus one silent variable initializer')

    def hash_of(result):
        result.check_returncode()
        return re.search(r'hash=([0-9a-f]+)', result.stdout)[1]

    first = hash_of(run(0, 10))
    assert first == hash_of(run(0, 10)), 'Non-deterministic single-sequence output'
    assert first != hash_of(run(0, 10, ('0x10003',))), 'Simultaneous effect made no difference'
    print('PASS: deterministic music and simultaneous archive effect')
    stream = run(0x70000000, 120)
    stream.check_returncode()
    assert 'active=1' in stream.stdout
    print('PASS: staff stream plays across the end and loops')
    for ident in (48, 57):
        check_result = run(ident, 160)
        check_result.check_returncode()
        assert 'active=1' in check_result.stdout
    print('PASS: both tempo-changing music sequences remain active after 160 seconds')


if __name__ == '__main__':
    main()
