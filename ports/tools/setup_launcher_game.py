#!/usr/bin/env python3
"""Prepare local assets and build the Windows game for the launcher."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import sys

from setup_native_assets import ROOT


def emit_progress(log, percent, message):
    print(f"@@AWDS_PROGRESS@@ {percent} {message}", file=log, flush=True)


def find_mingw_bin():
    configured = os.environ.get("AWDS_MINGW64_BIN")
    path_gcc = shutil.which("gcc.exe")
    candidates = [Path(configured)] if configured else [
        Path(path_gcc).parent if path_gcc else Path("C:/msys64/mingw64/bin"),
        Path("C:/msys64/mingw64/bin"),
    ]
    required = ("gcc.exe", "cmake.exe", "ninja.exe", "SDL2.dll")
    for directory in candidates:
        if all((directory / name).is_file() for name in required):
            return directory.resolve()
    raise RuntimeError(
        "Install the MSYS2 MINGW64 GCC, CMake, Ninja and SDL2 packages. "
        "For a custom installation, set AWDS_MINGW64_BIN to its mingw64/bin directory."
    )


def prepare_and_build(rom, log, prebuilt=False):
    env = os.environ.copy()
    env["PYTHONUNBUFFERED"] = "1"
    env["PYTHONIOENCODING"] = "utf-8"
    env["AWDS_SETUP_PROGRESS_END"] = "99" if prebuilt else "54"
    prepare_command = [sys.executable, ROOT / "ports/tools/setup_native_assets.py", rom]
    if prebuilt:
        prepare_command.append("--runtime-only")

    emit_progress(log, 5, "Preparing local game files")
    print("Preparing local game files from the ROM", file=log, flush=True)
    subprocess.run(prepare_command, cwd=ROOT, env=env, stdout=log,
                   stderr=subprocess.STDOUT, check=True)
    if prebuilt:
        emit_progress(log, 100, "Setup completed")
        print("Ready to play with the supplied game executable.", file=log)
        return

    mingw = find_mingw_bin()
    env["PATH"] = str(mingw) + os.pathsep + env.get("PATH", "")
    build_dir = ROOT / "build/launcher-game"
    cmake = mingw / "cmake.exe"
    steps = (
        ("Configuring the Windows game",
         [cmake, "-S", ROOT, "-B", build_dir, "-G", "Ninja",
          f"-DCMAKE_C_COMPILER={mingw / 'gcc.exe'}",
          f"-DCMAKE_MAKE_PROGRAM={mingw / 'ninja.exe'}",
          f"-DPython3_EXECUTABLE={sys.executable}",
          "-DCMAKE_BUILD_TYPE=Release", "-DCMAKE_C_FLAGS=-mno-ms-bitfields",
          "-DAWDS_BUILD_SDL=OFF", "-DAWDS_BUILD_BATTLE=ON",
          "-DAWDS_BUILD_LAUNCHER=OFF", "-DAWDS_RETAIL_AI_INTEGRATION=ON",
          "-DAWDS_EXTENDED_CHECKS=OFF"]),
        ("Building the Windows game",
         [cmake, "--build", build_dir, "--target", "awds_battle_live"]),
    )
    emit_progress(log, 55, "Configuring Windows game")
    for heading, command in steps:
        print(heading, file=log, flush=True)
        subprocess.run(command, cwd=ROOT, env=env, stdout=log,
                       stderr=subprocess.STDOUT, check=True)
        if "Building the Windows game" in heading:
            emit_progress(log, 85, "Publishing game files")

    # Publish the executable only after all setup steps and the build succeed.
    play_dir = ROOT / "build/launcher-play"
    play_dir.mkdir(parents=True, exist_ok=True)
    shutil.copy2(mingw / "SDL2.dll", play_dir / "SDL2.dll")
    executable = play_dir / "awds_battle_live.exe"
    temporary = executable.with_suffix(".tmp")
    try:
        shutil.copy2(build_dir / executable.name, temporary)
        temporary.replace(executable)
    finally:
        temporary.unlink(missing_ok=True)
    emit_progress(log, 100, "Setup completed")
    print(f"Ready to play. {executable}", file=log)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("rom", type=Path)
    parser.add_argument("--prebuilt", action="store_true",
                        help="prepare files for an existing Windows game executable")
    args = parser.parse_args()
    log_dir = ROOT / "build"
    log_dir.mkdir(exist_ok=True)
    with (log_dir / "launcher-setup.log").open("w", encoding="utf-8") as log:
        try:
            prepare_and_build(args.rom.resolve(), log, prebuilt=args.prebuilt)
        except subprocess.CalledProcessError as error:
            print(f"Setup stopped. The previous command exited with code {error.returncode}.", file=log)
            return 1
        except (OSError, RuntimeError) as error:
            print(f"Setup failed: {error}", file=log)
            return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
