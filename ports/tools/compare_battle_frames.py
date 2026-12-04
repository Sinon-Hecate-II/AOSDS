#!/usr/bin/env python3
"""Measure a recorded Artillery/APC segment against native fixture captures.
Requires ffmpeg, Pillow and NumPy. Metrics are diagnostic, not parity certification.
"""
import argparse, csv, hashlib, json, math, subprocess
from pathlib import Path
import numpy as np
from PIL import Image

def measure(path):
    a = np.asarray(Image.open(path).convert('RGB')).astype(np.int16)
    if a.shape != (192, 256, 3):
        raise ValueError(f'Expected 256x192 frame: {path}')
    r, g, b = a.transpose(2, 0, 1)
    yellow = ((r > 210) & (g > 170) & (b < 130))[75:180, :126]
    blue = ((b-r > 25) & (b-g > 15))[78:145, 145:235]
    ys, xs = np.where(blue)
    box = [int(xs.min()+145), int(ys.min()+78), int(xs.max()+145), int(ys.max()+78)] if len(xs) > 100 else None
    return a, int(yellow.sum()), blue, box

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--video', type=Path, required=True)
    p.add_argument('--native-dir', type=Path, default=Path('build/native'))
    p.add_argument('--work-dir', type=Path, required=True)
    p.add_argument('--output', type=Path, required=True)
    p.add_argument('--target-hp', type=int, default=31, choices=range(101))
    p.add_argument('--style', type=int, default=1, choices=range(1, 6))
    args = p.parse_args()
    frames = args.work_dir / 'original-arty'
    frames.mkdir(parents=True, exist_ok=True)
    subprocess.run(['ffmpeg', '-v', 'error', '-y', '-ss', '59', '-i', str(args.video), '-t', '7', '-vf', 'crop=662:498:0:498,scale=256:192:flags=neighbor', '-fps_mode', 'passthrough', str(frames / '%04d.png')], check=True)
    original = [measure(f) for f in sorted(frames.glob('*.png'))]
    native_rows = list(csv.DictReader((args.native_dir / f'reference-arty-style{args.style}-hp{args.target_hp}.csv').open()))
    native = [measure(args.native_dir / f"reference-arty-style{args.style}-hp{args.target_hp}-{int(row['frame']):03}.ppm") for row in native_rows]
    if len(original) != 420 or len(native) < 280:
        raise ValueError(f'Incomplete captures: {len(original)} original, {len(native)} native')
    candidates = []
    for lag in range(-60, 61):
        pairs = [(original[i][1], native[i-lag][1]) for i in range(150, 200) if 0 <= i-lag < len(native)]
        x, y = np.asarray(pairs).T
        if x.std() and y.std():
            correlation = float(np.corrcoef(x, y)[0, 1])
            if math.isfinite(correlation):
                candidates.append({'lag': lag, 'correlation': correlation})
    candidates.sort(key=lambda x: x['correlation'], reverse=True)
    frame = 120
    a, b = original[frame], native[frame]
    intersection, union = int((a[2] & b[2]).sum()), int((a[2] | b[2]).sum())
    rows = list(csv.DictReader((args.native_dir / f'reference-arty-style{args.style}-hp{args.target_hp}.csv').open()))
    cue_frames, old = [], 0
    for row in rows:
        count = int(row['shot_cues'])
        if count > old:
            cue_frames.append(int(row['frame']))
        old = count
    result = {
        'status': 'diagnostic; equality unverified',
        'reference_sha256': hashlib.sha256(args.video.read_bytes()).hexdigest(),
        'reference_clip': {'start_seconds': 59, 'frames': len(original), 'fps': 60, 'crop': [0,498,662,498], 'resize': [256,192], 'resampling': 'nearest'},
        'native_inputs': {'attacker': 'Artillery', 'defender': 'APC', 'terrain': 'Plains', 'attacker_hp': [100,100], 'defender_hp': [100,args.target_hp], 'defender_hp_note': 'Explicit fixture assumption, not inferred from displayed HP. Original Battle_PutSideHpBlock rounds up: settled shown 3 corresponds to 21..30; 31 corresponds to 4. Exact recorded HP/RNG unknown', 'defender_style': args.style, 'rng_seed': 0, 'counter': False},
        'native_frames': len(native), 'native_shot_cue_frames': cue_frames,
        'firing_window': [150,200], 'lag_definition': 'original[i] compared to native[i-lag]',
        'firing_mask_alignment_candidates': candidates[:8],
        'stationary_frame_120': {'original_blue_box': a[3], 'native_blue_box': b[3], 'mask_intersection': intersection, 'mask_union': union, 'mask_iou': intersection/union if union else None},
        'limits': ['Lossy resized recording', 'Formation RNG and frame epoch unknown', 'Internal target HP assumed', 'Firing-mask correlation does not establish whole-scene timing or pixel equality']
    }
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(result, indent=2)+'\n')
    with args.output.with_suffix('.csv').open('w', newline='') as f:
        out = csv.writer(f); out.writerow(['frame', 'reference_time_seconds', 'reference_firing_yellow_pixels', 'native_firing_yellow_pixels'])
        for i in range(max(len(original),len(native))):
            out.writerow([i, 59+i/60 if i < len(original) else '', original[i][1] if i < len(original) else '', native[i][1] if i < len(native) else ''])
    print(json.dumps({'report':str(args.output), 'original_frames':len(original), 'native_frames':len(native), 'best_firing_alignment':candidates[0] if candidates else None}))
if __name__ == '__main__':
    main()
