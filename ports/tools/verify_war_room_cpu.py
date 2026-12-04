#!/usr/bin/env python3
"""Run native War Room CPU and suspend replays on separate disposable copies of a retail save."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import tempfile


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('save', type=Path, help='Original retail .sav (read only)')
    parser.add_argument('--binary', type=Path, default=Path('build/linux/awds_battle_menu_checks'))
    parser.add_argument('--case', choices=('all', 'idle', 'self', 'rules', 'resume', 'suspend-retail', 'suspend-native', 'linked'), default='all')
    args = parser.parse_args()
    root = Path(__file__).resolve().parents[2]
    binary = args.binary.resolve()
    save = args.save.resolve()
    cases = {'idle': '--war-room-cpu', 'self': '--war-room-self-play', 'rules': '--war-room-cpu-rules',
             'resume': '--war-room-resumed-cpu', 'suspend-retail': '--war-room-suspend',
             'suspend-native': '--war-room-suspend', 'linked': '--war-room-linked'}
    for case, flag in cases.items():
        if args.case not in ('all', case):
            continue
        with tempfile.TemporaryDirectory(prefix='awds-war-cpu-') as tmp:
            folder = Path(tmp)
            copy = folder / 'retail.sav'
            shutil.copyfile(save, copy)
            env = os.environ.copy()
            env.update(AWDS_RETAIL_SAVE=str(copy), AWDS_SAVE_FORMAT='native' if case == 'suspend-native' else 'retail',
                       AWDS_NATIVE_IMPORT=str(folder / 'native-import.sav'),
                       AWDS_SAVE=str(folder / 'versus.save'), AWDS_CAMPAIGN_SAVE=str(folder / 'campaign.save'),
                       AWDS_DESIGN_DIR=str(folder / 'design'), AWDS_WALLPAPER_SAVE=str(folder / 'wallpaper.save'),
                       AWDS_PLAY_COUNTERS=str(folder / 'counters.save'),
                       SDL_VIDEODRIVER='dummy', SDL_AUDIODRIVER='dummy')
            print(f'Running {case} with disposable save', flush=True)
            subprocess.run([str(binary), flag], cwd=root, env=env, check=True)


if __name__ == '__main__':
    main()
