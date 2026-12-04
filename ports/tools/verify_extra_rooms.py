#!/usr/bin/env python3
"""Verify the shop, sound room, and CO editor with disposable retail saves."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import tempfile


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('save', type=Path, help='Completed retail save, read only')
    parser.add_argument('--fresh', type=Path, help='Optional fresh retail save, read only')
    parser.add_argument('--binary', type=Path, default=Path('build/linux/awds_battle_menu_checks'))
    args = parser.parse_args()
    root = Path(__file__).resolve().parents[2]
    cases = [(args.save, '--shop-full'), (args.save, '--sound-room'), (args.save, '--design-co')]
    if args.fresh:
        cases.insert(0, (args.fresh, '--shop-fresh'))
    for save, case in cases:
        with tempfile.TemporaryDirectory(prefix='awds-extra-room-') as tmp:
            folder = Path(tmp)
            copy = folder / 'retail.sav'
            shutil.copyfile(save, copy)
            env = os.environ.copy()
            env.update(AWDS_RETAIL_SAVE=str(copy), AWDS_SAVE_FORMAT='retail',
                       AWDS_NATIVE_IMPORT=str(folder / 'native-import.sav'),
                       AWDS_SAVE=str(folder / 'versus.save'), AWDS_CAMPAIGN_SAVE=str(folder / 'campaign.save'),
                       AWDS_DESIGN_DIR=str(folder / 'design'), AWDS_WALLPAPER_SAVE=str(folder / 'wallpaper.save'),
                       AWDS_PLAY_COUNTERS=str(folder / 'counters.save'),
                       SDL_VIDEODRIVER='dummy', SDL_AUDIODRIVER='dummy')
            subprocess.run([str(args.binary.resolve()), case], cwd=root, env=env, check=True)


if __name__ == '__main__':
    main()
