#!/usr/bin/env python3
"""Prepare the Windows/Linux native build inputs from a local AWRE cartridge dump."""
import argparse
import os
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]

RUNTIME_STEPS = (
    ("ports/tools/prepare_native_ui.py",),
    ("ports/tools/prepare_native_campaign.py",),
    ("ports/tools/prepare_native_presentation.py",),
    ("ports/tools/prepare_native_intro.py",),
    ("ports/tools/prepare_native_battle_art.py",),
)

DATA_STEPS = (
    ("tools/maps.py", "unpack", "--native-layout"),
    ("tools/maps.py", "pack"),
    ("tools/data_inc.py", "write", "--quiet"),
    *RUNTIME_STEPS,
    ("ports/tools/prepare_text_checks.py",),
)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("rom", type=Path, help="your US/Australia AWRE .nds dump")
    audio = parser.add_mutually_exclusive_group()
    audio.add_argument("--driver-audio", action="store_true", help="prepare real-time driver input (default)")
    audio.add_argument("--no-audio", action="store_true", help="skip audio preparation for headless tests")
    parser.add_argument("--runtime-only", action="store_true",
                        help="extract assets for a prebuilt game without preparing a build")
    args = parser.parse_args()
    if not args.rom.is_file():
        parser.error("the selected ROM file does not exist")
    env = os.environ.copy()
    extract = ("ports/tools/extract_rom.py", str(args.rom.resolve()))
    steps = (extract,)
    if not args.runtime_only:
        steps += DATA_STEPS
    if args.runtime_only:
        steps += RUNTIME_STEPS
    steps += (("ports/tools/prepare_native_combat.py", str(args.rom.resolve())),)
    if not args.no_audio:
        steps += (("ports/audio_driver/prepare_driver_data.py",),)
    progress_end = int(env.get("AWDS_SETUP_PROGRESS_END", "0"))
    for index, step in enumerate(steps):
        if progress_end:
            start = 5 + (progress_end - 5) * index // len(steps)
            name = Path(step[0]).stem.replace("_", " ").capitalize()
            print(f"@@AWDS_PROGRESS@@ {start} {name}", flush=True)
        print(f"Running {step[0]}", flush=True)
        result = subprocess.run([sys.executable, *step], cwd=ROOT, env=env)
        if result.returncode:
            return result.returncode
    print("Local assets are ready." if args.no_audio else
          "Local assets and real-time audio data are ready. No WAV conversion performed.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
