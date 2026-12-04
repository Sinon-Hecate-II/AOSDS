#!/usr/bin/env python3
"""Check a frozen real-time worker contains no bundled audio renderers."""
import argparse
from PyInstaller.archive.readers import CArchiveReader


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('worker')
    args = parser.parse_args()
    archive = CArchiveReader(args.worker)
    names = [name.replace('\\', '/').lower() for name in archive.toc]
    forbidden = {'zxtune123.exe', 'zxtune123', 'ffmpeg.exe', 'ffmpeg', 'flac.dll', 'libmp3lame.dll', 'ogg.dll', 'vorbis.dll', 'vorbisenc.dll'}
    bad = [name for name in names if name.rsplit('/', 1)[-1] in forbidden or name.startswith('audio-tools/')]
    if bad:
        raise SystemExit(f'Unexpected legacy audio tools: {bad}')
    print('PASS: no bundled legacy audio rendering tools')


if __name__ == '__main__':
    main()
