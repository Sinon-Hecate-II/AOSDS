#!/usr/bin/env python3
"""Replay Survival menus and optional persistent battle and save checks against isolated retail save copies."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import tempfile


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('save', type=Path, help='Retail save, read only')
    p.add_argument('--fresh', type=Path, help='Optional fresh retail save, read only')
    p.add_argument('--battle', action='store_true', help='Run all six battle variants with the populated save')
    p.add_argument('--persistence', action='store_true', help='Check suspend, Continue and completion records in disposable saves')
    p.add_argument('--self-play', action='store_true', help='Resolve one battle with both sides using retail CPU')
    p.add_argument('--binary', type=Path, default=Path('build/linux/awds_battle_menu_checks'))
    args = p.parse_args()
    root = Path(__file__).resolve().parents[2]
    for source in (args.save, args.fresh):
        if source is None:
            continue
        original = source.read_bytes()
        with tempfile.TemporaryDirectory(prefix='awds-survival-') as tmp:
            folder = Path(tmp)
            save = folder / 'retail.sav'
            shutil.copyfile(source, save)
            env = os.environ.copy()
            env.update(AWDS_RETAIL_SAVE=str(save), AWDS_SAVE_FORMAT='retail',
                       AWDS_NATIVE_IMPORT=str(folder / 'native-import.sav'),
                       AWDS_SAVE=str(folder / 'versus.save'), AWDS_CAMPAIGN_SAVE=str(folder / 'campaign.save'),
                       AWDS_DESIGN_DIR=str(folder / 'design'), AWDS_WALLPAPER_SAVE=str(folder / 'wallpaper.save'),
                       AWDS_PLAY_COUNTERS=str(folder / 'counters.save'),
                       SDL_VIDEODRIVER='dummy', SDL_AUDIODRIVER='dummy')
            subprocess.run([str(args.binary.resolve()), '--survival'], cwd=root, env=env, check=True)
            if save.read_bytes() != original:
                raise RuntimeError('Read-only menu replay modified its disposable save')
            if source == args.save:
                checks = []
                if args.battle:
                    checks.append(('--survival-battle', 'retail'))
                if args.persistence:
                    checks.extend([('--survival-suspend', 'retail'), ('--survival-suspend', 'native'), ('--survival-finish', 'retail'), ('--survival-all-suspends', 'retail')])
                if args.self_play:
                    checks.append(('--survival-self-play', 'retail'))
                for command, fmt in checks:
                    save.write_bytes(original)
                    Path(env['AWDS_NATIVE_IMPORT']).write_bytes(original)
                    env['AWDS_SAVE_FORMAT'] = fmt
                    subprocess.run([str(args.binary.resolve()), command], cwd=root, env=env, check=True)
            if source.read_bytes() != original:
                raise RuntimeError('Survival replay modified the original save')
            print(f'PASS: {source.name} unchanged')


if __name__ == '__main__':
    main()
