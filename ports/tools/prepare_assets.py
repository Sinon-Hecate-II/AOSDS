#!/usr/bin/env python3
"""Import user archives and export wallpaper layers using the existing extractor."""
import argparse
import ctypes
import hashlib
import json
from pathlib import Path
import struct
import sys
import zipfile

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import gfx


def safe_import(archive, destination):
    destination.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(archive) as z:
        if z.testzip():
            raise ValueError('ZIP integrity check failed')
        for item in z.infolist():
            path = destination / item.filename
            if not path.resolve().is_relative_to(destination.resolve()):
                raise ValueError('Archive path leaves destination')
            if not item.is_dir():
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_bytes(z.read(item))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--assets', type=Path, required=True)
    parser.add_argument('--overlays', type=Path)
    parser.add_argument('--decoder-library', type=Path)
    args = parser.parse_args()
    files = ROOT / 'extract/files'
    safe_import(args.assets, files)
    if args.overlays:
        safe_import(args.overlays, ROOT / 'extract/native-overlays')
    out = ROOT / 'build/native-assets'
    out.mkdir(parents=True, exist_ok=True)
    report = {'files': [], 'lz77_checked': 0, 'wallpaper_layers': 0,
              'raw_files_starting_with_0x10': [], 'rom_present': (ROOT / 'orig/AWRE.nds').exists()}
    decoder = None
    if args.decoder_library:
        lib = ctypes.CDLL(str(args.decoder_library.resolve()))
        decoder = lib.port_lz77
        decoder.argtypes = [ctypes.c_void_p, ctypes.c_size_t, ctypes.c_void_p,
                            ctypes.c_size_t, ctypes.POINTER(ctypes.c_size_t), ctypes.POINTER(ctypes.c_size_t)]
        decoder.restype = ctypes.c_int

    def check_stream(data):
        reference, _ = gfx.lz77_unpack(data)
        if decoder:
            target = ctypes.create_string_buffer(len(reference) or 1)
            written, consumed = ctypes.c_size_t(), ctypes.c_size_t()
            status = decoder(data, len(data), target, len(reference), ctypes.byref(written), ctypes.byref(consumed))
            if status or written.value != len(reference) or target.raw[:written.value] != reference:
                raise ValueError('Native LZ77 disagrees with original extractor')
        report['lz77_checked'] += 1

    for path in sorted(files.rglob('*')):
        if not path.is_file():
            continue
        data = path.read_bytes()
        name = path.relative_to(files).as_posix()
        report['files'].append({'path': name, 'size': len(data), 'sha256': hashlib.sha256(data).hexdigest()})
        spec = gfx.res_spec(name)
        if spec:
            parts = gfx.split_res(data, spec['parts'], spec.get('offsets'))
            for index, kind in enumerate(spec['parts']):
                if kind == 'lz77':
                    check_stream(data[parts[index][0]:])
            for index, picture in enumerate(spec['pictures']):
                tiles = parts[picture['tiles']][1]
                tilemap = parts[picture['map']][1]
                palette = parts[spec['palette']][1]
                bpp = spec['bpp']
                # Preserve each original palette-bank choice of the resource.
                if bpp == 4:
                    palette = palette[:32] * 16
                header = struct.pack('<4s6I', b'AWBG', bpp, picture['width'] // 8,
                                     picture['height'] // 8, len(tiles), len(tilemap), len(palette))
                target = out / (path.name + f'_{index}.awbg')
                target.write_bytes(header + tiles + tilemap + palette)
                report['wallpaper_layers'] += 1
        elif data[:1] == b'\x10' and not path.name.startswith('res_'):
            try:
                gfx.lz77_unpack(data)
            except (ValueError, IndexError):
                report['raw_files_starting_with_0x10'].append(name)
            else:
                check_stream(data)
    (out / 'asset_report.json').write_text(json.dumps(report, indent=2) + '\n')
    print(json.dumps({k: len(v) if k == 'files' else v for k, v in report.items()}))


if __name__ == '__main__':
    main()
