import sys
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from audit_release_privacy import findings


class PrivacyTests(unittest.TestCase):
    def test_windows_paths(self):
        for path in (r'C:\Users\Example\project\source.c', 'D:/Users/Example/project/file.c'):
            for encoding in ('utf-8', 'utf-16le'):
                self.assertTrue(findings(path.encode(encoding), []))

    def test_unix_paths(self):
        self.assertTrue(findings(b'/home/example/build/file.c', []))

    def test_explicit_source_path(self):
        self.assertTrue(findings(b'D:/private/project/source.c', [r'D:\private\project']))

    def test_relative_paths(self):
        self.assertFalse(findings(b'./ports/runtime/frontend.c\x00Advanced Orbital Strike DS', []))


if __name__ == '__main__':
    unittest.main()
