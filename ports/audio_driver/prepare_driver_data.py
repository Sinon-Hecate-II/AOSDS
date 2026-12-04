#!/usr/bin/env python3
"""Native sequence-driver input. Local ROM data only; no PCM rendering."""
import argparse
import hashlib
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import arm7
import sound

BASE = 0x02000000
SDAT_SHA = 'a855f2ec3925aad4f7124bf4e14666a2a8099cc1e69deeac0743d48039d0603e'
PACK_SHA = '1d55bb612b9f1c0f6ba690954c91564fe0314c1168de7bd28fdb6e9509c18fea'
PACK_SIZE = 18930504
VOLUME_SHA = "23f9a4739634a8efaf331affbd056dc0584e315fa26d31541a107529b3224660"
VOLUME_OFFSET = 0x02151634 - BASE
ARM7_SHA = 'ab0efe1f2a29fd34c4d93f5cd3164dfe56df31c425915a29667f1cbe53aea741'


def prepare(sdat, binary, arm9, output):
    volume = arm9.read_bytes()[VOLUME_OFFSET:VOLUME_OFFSET + 724]
    prepare_bytes(sdat.read_bytes(), binary.read_bytes(), volume, output)


def valid_pack(path):
    try:
        return path.stat().st_size == PACK_SIZE and hashlib.sha256(path.read_bytes()).hexdigest() == PACK_SHA
    except OSError:
        return False


def prepare_bytes(raw, arm, volume, output):
    if hashlib.sha256(volume).hexdigest() != VOLUME_SHA:
        raise ValueError("Expected verified AWRE ARM9 volume lookup table")
    if hashlib.sha256(raw).hexdigest() != SDAT_SHA or hashlib.sha256(arm).hexdigest() != ARM7_SHA:
        raise ValueError('Expected verified AWRE retail SDAT and ARM7 binary')
    region = next(r for r in arm7.regions(arm) if r.base == 0x037f8000)
    segment = arm[region.offset:region.offset + region.size]
    assert len(segment) >= 0xf888
    arc = sound.Archive(raw)
    data = bytearray(0x400)
    files, banks, records = {}, {}, []

    def append(blob):
        while len(data) % 4:
            data.append(0)
        addr = BASE + len(data)
        data.extend(blob)
        data.extend(b'\0' * 16)  # sequencer's read-ahead cache
        return addr

    def load(fid):
        if fid not in files:
            files[fid] = append(arc.files[fid])
        return files[fid]

    def bank(index):
        if index not in banks:
            info = arc.entries['bank'][index]
            blob = bytearray(arc.files[info['fileId']])
            assert blob[:4] == b'SBNK'
            for slot in range(4):
                waves = info['waveArc']
                wave = waves[slot] if slot < len(waves) else None
                addr = load(arc.entries['wavearc'][wave]['fileId']) if wave is not None else 0
                struct.pack_into('<I', blob, 0x18 + slot * 8, addr)
            banks[index] = append(blob)
        return banks[index]

    def add(ident, info, seq, offset):
        player = info['playerNo']
        mask = arc.entries['player'][player]['trackChannelMask']
        records.append((ident, seq, offset, bank(info['bankNo']), mask,
                        info['volume'], info['channelPrio'], info['playerPrio'], player))

    for i, info in enumerate(arc.entries['seq']):
        if not info:
            continue
        fid = info['fileId']
        blob = arc.files[fid]
        assert blob[:4] == b'SSEQ'
        start = struct.unpack_from('<I', blob, 0x18)[0]
        add(i, info, load(fid) + start, 0)
    for i, info in enumerate(arc.entries['seqarc']):
        if not info or not i:
            continue
        fid = info['fileId']
        blob = arc.files[fid]
        assert blob[:4] == b'SSAR'
        start, count = struct.unpack_from('<II', blob, 0x18)
        seq = load(fid) + start
        for j in range(count):
            off, b, vol, cp, pp, player = struct.unpack_from('<IHBBBB', blob, 0x20 + 12*j)
            if off != 0xffffffff:
                add((i << 16) | j, dict(bankNo=b, volume=vol, channelPrio=cp,
                                        playerPrio=pp, playerNo=player), seq, off)
    # One original ADPCM STRM, read in bounded blocks at playback time.
    info = arc.entries['strm'][0]
    blob = arc.files[info['fileId']]
    assert blob[:4] == b'STRM'
    records.append((0x70000000, load(info['fileId']), len(blob), 0, 0,
                    info['volume'], 0, info['priority'], 0))
    records.sort()
    assert len(data) < 0x04000000
    output.parent.mkdir(parents=True, exist_ok=True)
    temporary = output.with_suffix('.tmp')
    with temporary.open('wb') as out:
        out.write(struct.pack('<4sIII', b'AWD4', len(segment), len(records), len(data)))
        out.write(segment)
        out.write(volume)
        for row in records:
            out.write(struct.pack('<5I4B', *row))
        out.write(data)
    if not valid_pack(temporary):
        temporary.unlink(missing_ok=True)
        raise ValueError('Generated sound pack does not match verified AWRE layout')
    temporary.replace(output)
    print(f'{len(records)} entries (including staff stream), {len(banks)} banks, {len(files)} shared files, {output.stat().st_size} bytes')


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--sdat', type=Path, default=ROOT / sound.SDAT)
    p.add_argument('--arm7', type=Path, default=ROOT / 'extract/arm7/arm7.bin')
    p.add_argument('--arm9', type=Path, default=ROOT / 'extract/arm9/arm9.bin')
    p.add_argument('--output', type=Path, default=ROOT / 'build/native-audio-driver/awds.bin')
    a = p.parse_args()
    prepare(a.sdat, a.arm7, a.arm9, a.output)
