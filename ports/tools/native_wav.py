#!/usr/bin/env python3
"""AWDS first-run PCM WAV -> mono Microsoft IMA ADPCM WAV.

Original implementation of the standard IMA algorithm; no external codec.
CC0-1.0, as applicable to project contributions.
"""
from array import array
from pathlib import Path
import struct
import sys
import wave

RATE = 22050
BLOCK = 1024
SAMPLES = 1 + 2 * (BLOCK - 4)
STEPS = (7,8,9,10,11,12,13,14,16,17,19,21,23,25,28,31,34,37,41,45,50,55,60,66,73,80,88,97,107,118,130,143,157,173,190,209,230,253,279,307,337,371,408,449,494,544,598,658,724,796,876,963,1060,1166,1282,1411,1552,1707,1878,2066,2272,2499,2749,3024,3327,3660,4026,4428,4871,5358,5894,6484,7132,7845,8630,9493,10442,11487,12635,13899,15289,16818,18500,20350,22385,24623,27086,29794,32767)
ADJUST = (-1,-1,-1,-1,2,4,6,8)
# Precompute decoder deltas and index transitions (standard integer rounding).
TABLE = tuple(tuple(((s >> 3) + (s if c & 4 else 0) + (s >> 1 if c & 2 else 0) + (s >> 2 if c & 1 else 0),
                     max(0, min(88, i + ADJUST[c]))) for c in range(8)) for i,s in enumerate(STEPS))


def read_pcm(path):
    with wave.open(str(path), 'rb') as f:
        channels, width, rate, frames = f.getnchannels(), f.getsampwidth(), f.getframerate(), f.getnframes()
        if channels not in (1, 2) or width != 2 or not rate or not frames:
            raise ValueError(f'Expected nonempty 16-bit mono/stereo PCM WAV: {path}')
        raw = f.readframes(frames)
    if len(raw) != frames * channels * 2:
        raise ValueError(f'Truncated PCM WAV: {path}')
    pcm = array('h', raw)
    if sys.byteorder != 'little': pcm.byteswap()
    if channels == 2:
        pcm = array('h', ((a+b)//2 for a,b in zip(pcm[::2], pcm[1::2])))
    return pcm, rate


def resample(pcm, rate):
    if rate == RATE: return pcm
    # Integer area averaging when reducing the rate (box low-pass); linear
    # interpolation when increasing it. Preserve the duration to one sample.
    n = len(pcm)
    out = array('h')
    append = out.append
    if rate == RATE * 2:
        for i in range(0,n-1,2): append((pcm[i]+pcm[i+1])//2)
        if n % 2: append(pcm[-1])
    elif rate > RATE:
        for start in range(0, n*RATE, rate):
            end = min(start+rate, n*RATE)
            i, frac = divmod(start, RATE)
            remaining = end-start
            weight = min(RATE-frac, remaining)
            total = pcm[i]*weight
            left = remaining-weight
            i += 1
            while left >= RATE:
                total += pcm[i]*RATE; i += 1; left -= RATE
            if left: total += pcm[i]*left
            append(total//remaining)
    else:
        for start in range(0, n*RATE, rate):
            i, frac = divmod(start, RATE)
            append((pcm[i]*(RATE-frac)+pcm[min(i+1,n-1)]*frac)//RATE)
    return out


def encode_blocks(pcm):
    index = 0
    for start in range(0,len(pcm),SAMPLES):
        samples = pcm[start:start+SAMPLES]
        # Complete the final block; fact records the true number of samples.
        if len(samples) < SAMPLES: samples.extend(array('h',[0])*(SAMPLES-len(samples)))
        predictor = samples[0]
        block = bytearray(struct.pack('<hBB', predictor, index, 0))
        low = 0
        for j in range(1,SAMPLES):
            diff = samples[j]-predictor
            sign = 8 if diff < 0 else 0
            if sign: diff = -diff
            step = STEPS[index]
            code = 0
            if diff >= step: code = 4; diff -= step
            if diff >= step >> 1: code |= 2; diff -= step >> 1
            if diff >= step >> 2: code |= 1
            delta,index = TABLE[index][code]
            predictor = predictor-delta if sign else predictor+delta
            if predictor < -32768: predictor = -32768
            elif predictor > 32767: predictor = 32767
            code |= sign
            if j & 1: low = code
            else: block.append(low | (code << 4))
        yield block


def convert_wav(source, destination):
    pcm, rate = read_pcm(source)
    pcm = resample(pcm, rate)
    size = ((len(pcm)+SAMPLES-1)//SAMPLES)*BLOCK
    fmt = struct.pack('<HHIIHHHH', 0x11, 1, RATE, RATE*BLOCK//SAMPLES, BLOCK, 4, 2, SAMPLES)
    with Path(destination).open('wb') as f:
        f.write(struct.pack('<4sI4s4sI', b'RIFF', 52+size, b'WAVE', b'fmt ', len(fmt)))
        f.write(fmt)
        f.write(struct.pack('<4sII4sI', b'fact', 4, len(pcm), b'data', size))
        for block in encode_blocks(pcm): f.write(block)
