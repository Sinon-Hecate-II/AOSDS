#!/usr/bin/env python3
"""ROM-local verification of the new release worker. No user files are changed."""
import argparse
from pathlib import Path
import subprocess
import sys
import tempfile
import time

ROOT = Path(__file__).resolve().parents[2]


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('rom', type=Path)
    p.add_argument('probe', type=Path)
    args = p.parse_args()
    worker = ROOT / 'ports/tools/prepare_release_assets.py'
    with tempfile.TemporaryDirectory(prefix='awds-driver-worker-test-') as directory:
        install = Path(directory)
        old = install / 'awds-data-v9'
        old.mkdir()
        (old / 'ready').write_bytes(b'previous cache')
        old10 = install / 'awds-data-v10'
        old10.mkdir()
        (old10 / 'ready').write_bytes(b'previous SDAT cache')
        old11 = install / 'awds-data-v11'
        old11.mkdir()
        (old11 / 'ready').write_bytes(b'previous Survival cache')
        save = install / 'awds-retail.sav'
        save.write_bytes(b'untouched save fixture')
        def run(rom, dest=install):
            return subprocess.run([sys.executable, str(worker), str(rom.resolve()), str(dest)], check=False)
        start = time.monotonic()
        assert run(args.rom).returncode == 0
        elapsed = time.monotonic() - start
        current = install / 'awds-data-v15'
        pack = current / 'build/native-audio-driver/awds.bin'
        assert (current / 'ready').is_file() and pack.is_file()
        survival = current / 'build/native/survival.bin'
        assert survival.is_file() and survival.stat().st_size == 172
        assert not list(current.rglob('*.wav'))
        assert not list(current.rglob('*.loop'))
        assert subprocess.run([str(args.probe.resolve()), str(pack), '0', '2', '-']).returncode == 0
        print(f'PASS: fresh no-WAV release preparation ({elapsed:.2f} seconds)')
        assert run(args.rom).returncode == 0
        assert 'already prepared' in (install / 'awds-setup.log').read_text()
        assert (old / 'ready').read_bytes() == b'previous cache'
        assert save.read_bytes() == b'untouched save fixture'
        assert (old10 / 'ready').read_bytes() == b'previous SDAT cache'
        assert (old11 / 'ready').read_bytes() == b'previous Survival cache'
        events = current / 'build/native/campaign_events.bin'
        original_events = events.read_bytes()
        events.write_bytes(original_events[:-1] + bytes([original_events[-1] ^ 1]))
        assert run(args.rom).returncode == 1
        assert events.read_bytes() != original_events
        events.write_bytes(original_events)
        original_survival = survival.read_bytes()
        survival.write_bytes(original_survival[:-1])
        assert run(args.rom).returncode == 1
        assert survival.read_bytes() == original_survival[:-1]
        survival.write_bytes(original_survival)
        print('PASS: reuse, old cache and save preservation')
        original = pack.read_bytes()
        for name, data in [('truncated', original[:-1]), ('damaged', original[:-1]+bytes([original[-1]^1])), ('outdated', b'AWD3'+original[4:])]:
            bad = install / (name+'.bin')
            bad.write_bytes(data)
            assert subprocess.run([str(args.probe.resolve()), str(bad), '0', '1', '-'], capture_output=True).returncode == 1
        pack.write_bytes(original[:-1])
        assert run(args.rom).returncode == 1
        assert pack.read_bytes() == original[:-1]
        print('PASS: reject damaged or obsolete packs; do not overwrite incomplete cache')
        wrong = install / 'wrong.nds'
        wrong.write_bytes(b'wrong ROM')
        badinstall = install / 'wrong-install'
        badinstall.mkdir()
        assert run(wrong, badinstall).returncode == 1
        assert not (badinstall / 'awds-data-v15').exists() and not list(badinstall.glob('.awds-setup-*'))
        print('PASS: wrong ROM rejected without publishing partial data')


if __name__ == '__main__':
    main()
