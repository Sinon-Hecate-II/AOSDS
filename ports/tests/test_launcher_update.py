"""ROM-free update transaction tests. Run with Python's unittest."""
import hashlib
import io
import json
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch
import zipfile

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
import launcher_update as u

REPO = 'example/AOSDS'
NEW = {'awds_launcher.exe': b'MZ new launcher', 'awds_battle_live.exe': b'MZ new game',
       'SDL2.dll': b'MZ new SDL', 'libgcc_s_seh-1.dll': b'MZ dependency',
       'LICENSE': b'CC0', 'NOTICE.md': b'Notices', 'README.txt': b'Instructions',
       'third-party-notices/ZXTune/COPYING.LGPLv2.1': b'Licence'}


def zip_bytes(files):
    buf = io.BytesIO()
    with zipfile.ZipFile(buf, 'w', zipfile.ZIP_DEFLATED) as z:
        for name, data in files.items():
            z.writestr(name, data)
    return buf.getvalue()


def release(blob, tag='v0.1.0', **changes):
    result = {'tag_name': tag, 'draft': False, 'prerelease': False, 'assets': [{
        'name': u.ASSET, 'state': 'uploaded', 'size': len(blob),
        'digest': 'sha256:' + hashlib.sha256(blob).hexdigest(),
        'browser_download_url': f'https://github.com/{REPO}/releases/download/{tag}/{u.ASSET}'}]}
    result.update(changes)
    return result


class UpdaterTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        self.old = {'awds_launcher.exe': b'MZ old launcher', 'awds_battle_live.exe': b'MZ old game',
                    'SDL2.dll': b'MZ old SDL', 'awds-retail.sav': b'USER SAVE',
                    'awds-versus.save': b'USER PROGRESS', 'awds-data-v9/ready': b'ASSETS',
                    'awds-data-v9/audio/music.wav': b'USER MUSIC',
                    'awds-data-v10/ready': b'NEW ASSETS', 'awds-data-v10/build/native-audio-driver/awds.bin': b'SOUND DATA', 'launcher.ini': b'OPTIONS'}
        for name, data in self.old.items():
            p = self.root / name
            p.parent.mkdir(parents=True, exist_ok=True)
            p.write_bytes(data)

    def stage(self, files=None):
        blob = zip_bytes(NEW if files is None else files)
        with patch.object(u, 'fetch', side_effect=[io.BytesIO(json.dumps(release(blob)).encode()), io.BytesIO(blob)]) as fetch:
            self.assertEqual(u.check(self.root, REPO, 'v0.1.0-rc9'), 10)
            self.assertEqual(fetch.call_count, 2)

    def assert_old(self):
        for name, data in self.old.items():
            self.assertEqual((self.root / name).read_bytes(), data, name)

    def test_version_order(self):
        self.assertLess(u.version('v0.1.0-rc9'), u.version('v0.1.0'))
        self.assertLess(u.version('v0.9.9'), u.version('v0.10.0'))
        self.assertLess(u.version('v0.1.0-rc9'), u.version('v0.1.0-rc10'))
        with self.assertRaises(ValueError): u.version('latest')

    def test_same_or_older_no_download(self):
        for tag in ('v0.1.0', 'v0.0.9'):
            with patch.object(u, 'fetch', return_value=io.BytesIO(json.dumps(release(b'x', tag)).encode())) as fetch:
                self.assertEqual(u.check(self.root, REPO, 'v0.1.0'), 0)
                self.assertEqual(fetch.call_count, 1)
        self.assert_old()

    def test_release_restrictions(self):
        for change in ({'draft': True}, {'prerelease': True}, {'assets': []}):
            with self.assertRaises(ValueError): u.select_release(release(b'x', **change), REPO, 'v0.0.1')
        for field, value in [('digest', None), ('browser_download_url', 'https://evil.test/x'), ('size', u.LIMIT+1), ('state', 'new')]:
            r = release(b'x'); r['assets'][0][field] = value
            with self.assertRaises(ValueError): u.select_release(r, REPO, 'v0.0.1')
        self.assertFalse(u.trusted_url('http://github.com/x'))
        self.assertFalse(u.trusted_url('https://github.com.evil.test/x'))
        self.assertFalse(u.trusted_url('https://evil@github.com/x'))
        self.assertTrue(u.trusted_url('https://release-assets.githubusercontent.com/x'))

    def test_bad_download_hash(self):
        blob = zip_bytes(NEW)
        r = release(blob); r['assets'][0]['digest'] = 'sha256:' + '0' * 64
        with patch.object(u, 'fetch', side_effect=[io.BytesIO(json.dumps(r).encode()), io.BytesIO(blob)]):
            with self.assertRaises(ValueError): u.check(self.root, REPO, 'v0.0.1')
        self.assertFalse((self.root / '.awds-update/pending.json').exists())
        self.assert_old()

    def test_reject_unsafe_members(self):
        for name in ('../outside.exe', 'awds-retail.sav', 'awds-data-v9/ready', 'awds-data-v10/ready', 'C:/evil.dll',
                     'evil\\file.dll', 'third-party-notices/../evil.dll', 'third-party-notices/CON.txt',
                     'third-party-notices/a.exe', 'sdl2.DLL', 'third-party-notices/thing.txt:evil'):
            with self.subTest(name=name):
                with tempfile.TemporaryDirectory() as tmp:
                    tmp = Path(tmp); archive = tmp / 'test.zip'; payload = tmp / 'payload'; payload.mkdir()
                    archive.write_bytes(zip_bytes({**NEW, name: b'bad'}))
                    with self.assertRaises(ValueError): u.unpack(archive, payload)
        self.assert_old()

    def test_symlink_member(self):
        archive = self.root / 'test.zip'; payload = self.root / 'payload'; payload.mkdir()
        with zipfile.ZipFile(archive, 'w') as z:
            for n, b in NEW.items(): z.writestr(n, b)
            i = zipfile.ZipInfo('extra.dll'); i.create_system = 3; i.external_attr = 0o120777 << 16
            z.writestr(i, 'target')
        with self.assertRaises(ValueError): u.unpack(archive, payload)

    def test_install_both_exes_and_preserve_assets(self):
        self.stage()
        self.assert_old()  # downloading must not touch live files
        self.assertTrue(u.install(self.root))
        for name, data in NEW.items(): self.assertEqual((self.root/name).read_bytes(), data)
        for name, data in self.old.items():
            if name not in NEW: self.assertEqual((self.root/name).read_bytes(), data)
        self.assertFalse((self.root/'.awds-update/pending.json').exists())
        self.assertFalse((self.root/'.awds-update/payload').exists())
        self.assertFalse(u.install(self.root))

    def test_failed_replacement_rolls_back(self):
        self.stage()
        replace = u.replace_from
        def fail(source, dest, scratch):
            if dest.name == 'awds_launcher.exe' and 'payload' in source.parts: raise PermissionError('locked')
            replace(source, dest, scratch)
        with patch.object(u, 'replace_from', side_effect=fail):
            with self.assertRaises(PermissionError): u.install(self.root)
        self.assert_old()
        self.assertFalse((self.root/'libgcc_s_seh-1.dll').exists())
        self.assertFalse((self.root/'.awds-update/pending.json').exists())

    def test_recover_interrupted_install(self):
        self.stage()
        replace = u.replace_from
        class SimulatedPowerLoss(BaseException): pass
        def interrupt(source, dest, scratch):
            if dest.name == 'awds_launcher.exe': raise SimulatedPowerLoss()
            replace(source, dest, scratch)
        with patch.object(u, 'replace_from', side_effect=interrupt):
            with self.assertRaises(SimulatedPowerLoss): u.install(self.root)
        self.assertTrue((self.root/'.awds-update/journal.json').exists())
        self.assertEqual((self.root/'awds_battle_live.exe').read_bytes(), NEW['awds_battle_live.exe'])
        self.assertEqual((self.root/'awds_launcher.exe').read_bytes(), self.old['awds_launcher.exe'])
        self.assertTrue(u.install(self.root))
        for name, data in NEW.items(): self.assertEqual((self.root/name).read_bytes(), data)

    def test_modified_payload_rolls_back(self):
        self.stage()
        (self.root/'.awds-update/payload/SDL2.dll').write_bytes(b'MZ tampered')
        with self.assertRaises(ValueError): u.install(self.root)
        self.assert_old()

    def test_archive_requires_notices_and_both_binaries(self):
        for missing in ('awds_launcher.exe', 'awds_battle_live.exe', 'SDL2.dll', 'LICENSE'):
            with self.subTest(missing=missing), tempfile.TemporaryDirectory() as d:
                p = Path(d); archive=p/'test.zip'; payload=p/'payload'; payload.mkdir()
                archive.write_bytes(zip_bytes({n:b for n,b in NEW.items() if n!=missing}))
                with self.assertRaises(ValueError): u.unpack(archive,payload)


if __name__ == '__main__': unittest.main()
