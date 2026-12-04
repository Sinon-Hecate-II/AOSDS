#!/usr/bin/env python3
"""Synthetic retail save import must work before ROM asset preparation."""
import os
from pathlib import Path
import struct
import subprocess
import sys
import tempfile


def main():
    game = str(Path(sys.argv[1]).resolve())
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp)
        slot = bytearray(0x3000)
        struct.pack_into('<I4BI', slot, 0, 0x6a777364, 0x55, 29, 0, 255, 1)
        struct.pack_into('<H', slot, 0x64, 0x1684)
        slot[0x2fea:0x2fff] = b'\xff' * 21
        slot[0x2fea] = 0
        slot[-1] = 0xaa
        slot[6] = sum(slot) & 255
        slot[7] = slot[6] ^ 255
        source = path / 'fixture.sav'
        original = slot + b'\xff' * (0x40000 - len(slot))
        source.write_bytes(original)
        env = dict(os.environ, AWDS_DATA=str(path / 'missing'), AWDS_LAUNCHER_WORKDIR='1')
        env.pop('AWDS_RETAIL_SAVE', None)
        env.pop('AWDS_NATIVE_IMPORT', None)
        def run(*args):
            return subprocess.run([game, *args], cwd=path, env=env, capture_output=True, text=True)
        result = run('--check-retail-save', str(source))
        assert result.returncode == 0, result.stderr
        assert set(path.iterdir()) == {source} and source.read_bytes() == original
        assert run('--check-retail-save').returncode == 2
        for fmt, output in [('native', 'awds-imported.save'), ('retail', 'awds-retail.sav')]:
            env['AWDS_SAVE_FORMAT'] = fmt
            result = run('--import-save', str(source))
            assert result.returncode == 0, result.stderr
            dest = path / output
            data = dest.read_bytes()
            assert data and source.read_bytes() == original
            # Emulate the launcher's temporary ASCII basename, relative to the
            # child's working folder; no ROM assets or original file changes.
            staged = path / 'aws1234.tmp'
            staged.write_bytes(original)
            result = run('--import-save', staged.name)
            assert result.returncode == 0 and dest.read_bytes() == data, result.stderr
            assert staged.read_bytes() == original and source.read_bytes() == original
            staged.unlink()
            if fmt == 'retail':
                result = run('--check-retail-save', str(dest))
                assert result.returncode == 0 and dest.read_bytes() == data, result.stderr
            bad = path / 'bad.sav'
            bad.write_bytes(b'invalid')
            result = run('--check-retail-save', str(bad))
            assert result.returncode != 0 and 'Retail save' in result.stderr, result.stderr
            assert bad.read_bytes() == b'invalid' and dest.read_bytes() == data
            result = run('--import-save', str(bad))
            assert result.returncode != 0 and 'Retail save' in result.stderr, result.stderr
            assert dest.read_bytes() == data
        result = run('--check-data')
        assert result.returncode == 1 and 'ui_data.bin' in result.stderr, result.stderr
        print('PASS: read-only save validation, repeat native and retail imports without assets, invalid save preserves destination, missing asset diagnosed')


if __name__ == '__main__':
    main()
