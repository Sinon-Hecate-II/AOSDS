#!/usr/bin/env python3
"""Extract verified AWRE inputs for the native data tools, without a DS compiler."""
import argparse
import hashlib
import json
from pathlib import Path
import struct

ROOT = Path(__file__).resolve().parents[2]


def extract(path, files_only=False, *, root=ROOT, config=ROOT):
    rom = path.read_bytes()
    expected = (config / 'config/AWRE/rom.sha1').read_text().split()[0]
    digest = hashlib.sha1(rom).hexdigest()
    if digest != expected:
        raise ValueError('Input does not match the repository AWRE SHA-1')

    def region(start, size):
        if start < 0 or size < 0 or start + size > len(rom):
            raise ValueError('ROM region outside file')
        return rom[start:start + size]

    def write(name, data):
        target = root / 'extract' / name
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_bytes(data)

    def metadata(name, data):
        import yaml

        write(name, yaml.safe_dump(data, sort_keys=False).encode())

    if not files_only:
        offset, entry, base, size = struct.unpack_from('<4I', rom, 0x20)
        arm9 = region(offset, size)
        params = struct.unpack_from('<9I', arm9, 0xb00)
        start, end, source, bss_start, bss_end, packed = params[:6]
        if packed:
            raise ValueError('Compressed ARM9 is outside this exact-AWRE extractor')
        if not base <= source <= start <= end <= base + len(arm9):
            raise ValueError('Invalid autoload table')
        main = arm9[:source - base]
        write('arm9/arm9.bin', main)
        metadata('arm9/arm9.yaml', {'base_address': base, 'entry_function': entry,
                                    'bss_size': bss_end - bss_start})
        position = source - base
        modules = {'main': {'base': base, 'size': len(main), 'sha256': hashlib.sha256(main).hexdigest()}}
        for address, count, bss in struct.iter_unpack('<3I', arm9[start - base:end - base]):
            name = {0x01ff8000: 'itcm', 0x027c0000: 'dtcm'}[address]
            block = arm9[position:position + count]
            if len(block) != count:
                raise ValueError('Truncated autoload')
            write(f'arm9/{name}.bin', block)
            metadata(f'arm9/{name}.yaml', {'base_address': address, 'bss_size': bss})
            modules[name] = {'base': address, 'size': count, 'sha256': hashlib.sha256(block).hexdigest()}
            position += count
        if position != start - base:
            raise ValueError('Autoload data does not end at its table')
        a7, _, _, n7 = struct.unpack_from('<4I', rom, 0x30)
        write('arm7/arm7.bin', region(a7, n7))
    fnt_start, fnt_size, fat_start, fat_size = struct.unpack_from('<4I', rom, 0x40)
    fnt, fat = region(fnt_start, fnt_size), region(fat_start, fat_size)
    files = {}

    def file_bytes(identifier):
        if identifier * 8 + 8 > len(fat):
            raise ValueError('File ID outside FAT')
        first, last = struct.unpack_from('<2I', fat, identifier * 8)
        return region(first, last - first)

    seen = set()

    def directory(identifier, parent):
        index = identifier - 0xf000
        if index in seen or index < 0 or index * 8 + 8 > len(fnt):
            raise ValueError('Invalid or cyclic directory')
        seen.add(index)
        position, file_id, _ = struct.unpack_from('<IHH', fnt, index * 8)
        while True:
            length = fnt[position]
            position += 1
            if not length:
                break
            is_dir, count = bool(length & 0x80), length & 0x7f
            name = fnt[position:position + count].decode('ascii')
            position += count
            if name in ('.', '..') or '/' in name or '\\' in name or ':' in name:
                raise ValueError('Unsafe filename')
            relative = parent / name
            if is_dir:
                child, = struct.unpack_from('<H', fnt, position)
                position += 2
                directory(child, relative)
            else:
                block = file_bytes(file_id)
                write('files/' + relative.as_posix(), block)
                files[relative.as_posix()] = {'id': file_id, 'size': len(block), 'sha256': hashlib.sha256(block).hexdigest()}
                file_id += 1

    directory(0xf000, Path())
    if files_only:
        print(f'AWRE verified: {len(files)} game files extracted')
        return rom

    overlay_start, overlay_size = struct.unpack_from('<2I', rom, 0x50)
    overlays = []
    for values in struct.iter_unpack('<8I', region(overlay_start, overlay_size)):
        identifier, address, count, bss, init, init_end, file_id, flags = values
        if flags:
            raise ValueError('Packed overlay outside exact-AWRE extractor')
        block = file_bytes(file_id)
        if len(block) != count:
            raise ValueError('Overlay file/RAM size mismatch')
        name = f'ov{identifier:03d}.bin'
        write('arm9_overlays/' + name, block)
        overlays.append({'id': identifier, 'base_address': address, 'bss_size': bss,
                         'file_name': name, 'static_init_start': init, 'static_init_end': init_end})
        modules[f'ov{identifier:03d}'] = {'base': address, 'size': count, 'sha256': hashlib.sha256(block).hexdigest()}
    metadata('arm9_overlays/overlays.yaml', {'table_signed': False, 'overlays': overlays})
    report = {'sha1': digest, 'files_count': len(files), 'overlays_count': len(overlays),
              'modules': modules, 'files': files,
              'scope': 'Input metadata for Python data tools; not a full dsd extraction/configuration.'}
    target = root / 'build/native/rom_report.json'
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_text(json.dumps(report, indent=2) + '\n')
    print(f'AWRE verified: {len(files)} files, {len(overlays)} overlays, main/ITCM/DTCM and ARM7 extracted')
    return report


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('rom', type=Path)
    parser.add_argument('--files-only', action='store_true',
                        help='extract cartridge filesystem files only')
    args = parser.parse_args()
    extract(args.rom, files_only=args.files_only)
