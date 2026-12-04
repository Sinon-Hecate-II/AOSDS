#!/usr/bin/env python3
"""ROM-free conversion tests; optional SDL2 playback-format check."""
import ctypes as C
import ctypes.util
import math
from array import array
from pathlib import Path
import struct
import tempfile
import unittest
import wave
from native_wav import convert_wav, RATE, BLOCK, SAMPLES

class AudioSpec(C.Structure):
    _fields_ = [('frequency', C.c_int), ('format', C.c_uint16), ('channels', C.c_uint8),
                ('silence', C.c_uint8), ('samples', C.c_uint16), ('padding', C.c_uint16),
                ('size', C.c_uint32), ('callback', C.c_void_p), ('userdata', C.c_void_p)]

def sdl_decode(path):
    name = ctypes.util.find_library('SDL2-2.0') or ctypes.util.find_library('SDL2')
    if not name: return None
    sdl = C.CDLL(name)
    sdl.SDL_RWFromFile.argtypes = [C.c_char_p,C.c_char_p]; sdl.SDL_RWFromFile.restype = C.c_void_p
    sdl.SDL_LoadWAV_RW.argtypes = [C.c_void_p,C.c_int,C.POINTER(AudioSpec),C.POINTER(C.c_void_p),C.POINTER(C.c_uint32)]
    sdl.SDL_LoadWAV_RW.restype = C.c_void_p
    sdl.SDL_FreeWAV.argtypes = [C.c_void_p]
    spec, ptr, length = AudioSpec(), C.c_void_p(), C.c_uint32()
    rw = sdl.SDL_RWFromFile(str(path).encode(),b'rb')
    assert rw and sdl.SDL_LoadWAV_RW(rw,1,C.byref(spec),C.byref(ptr),C.byref(length)), 'SDL2 rejected WAV'
    try:
        assert (spec.frequency,spec.format,spec.channels)==(22050,0x8010,1)
        return array('h', C.string_at(ptr,length.value))
    finally: sdl.SDL_FreeWAV(ptr)

class NativeWavTest(unittest.TestCase):
    def test_formats(self):
        with tempfile.TemporaryDirectory() as tmp:
            for rate in (11025,22050,32768,44100,48000):
                for channels in (1,2):
                    with self.subTest(rate=rate,channels=channels):
                        src,dst = Path(tmp)/'in.wav',Path(tmp)/'out.wav'
                        frames=rate//2+1
                        with wave.open(str(src),'wb') as f:
                            f.setparams((channels,2,rate,0,'NONE','not compressed'))
                            f.writeframes(b''.join(struct.pack('<h',round(12000*math.sin(2*math.pi*440*i/rate)))*channels for i in range(frames)))
                        convert_wav(src,dst)
                        data=dst.read_bytes()
                        self.assertEqual(struct.unpack_from('<I',data,4)[0]+8,len(data))
                        self.assertEqual(struct.unpack_from('<HHI',data,20),(17,1,RATE))
                        count=(frames*RATE+rate-1)//rate
                        self.assertEqual(struct.unpack_from('<I',data,48)[0],count)
                        self.assertEqual(len(data)-60,((count+SAMPLES-1)//SAMPLES)*BLOCK)
                        samples=sdl_decode(dst)
                        if samples is not None:
                            self.assertGreaterEqual(len(samples),count)
                            self.assertLess(len(samples),count+SAMPLES)
                            # Check decoded frequency, amplitude and waveform error,
                            # excluding the short predictor warmup and padded end.
                            ref=[12000*math.sin(2*math.pi*440*i/RATE) for i in range(100,count-10)]
                            rms=math.sqrt(sum((a-b)**2 for a,b in zip(samples[100:],ref))/len(ref))
                            self.assertLess(rms,1800)
    def test_single_sample_and_invalid(self):
        with tempfile.TemporaryDirectory() as tmp:
            src,dst=Path(tmp)/'in.wav',Path(tmp)/'out.wav'
            with wave.open(str(src),'wb') as f:
                f.setparams((1,2,44100,0,'NONE','not compressed')); f.writeframes(struct.pack('<h',1234))
            convert_wav(src,dst)
            self.assertEqual(struct.unpack_from('<I',dst.read_bytes(),48)[0],1)
            samples=sdl_decode(dst)
            if samples is not None: self.assertEqual(samples[0],1234)
            with wave.open(str(src),'wb') as f:
                f.setparams((1,1,44100,0,'NONE','not compressed')); f.writeframes(b'\x00')
            with self.assertRaises(ValueError): convert_wav(src,dst)

if __name__=='__main__': unittest.main()
