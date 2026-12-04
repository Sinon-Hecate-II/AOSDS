#!/usr/bin/env python3
"""First-run worker bundled into the Windows launcher."""
import argparse
from contextlib import redirect_stderr, redirect_stdout
from pathlib import Path
import struct
import sys
import tempfile

from extract_rom import ROOT, extract
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "audio_driver"))
from prepare_driver_data import prepare_bytes, valid_pack, VOLUME_OFFSET
from prepare_native_campaign import write_campaign, write_credits, write_maps, valid_campaign
from prepare_native_ui import read_overlay, write_ui
from native_rom import arm9_regions
from prepare_native_presentation import write_presentation, write_startup, write_survival, valid_survival
from prepare_native_commanders import write_commander_rules
from prepare_native_intro import write_intro
from prepare_native_battle_art import write_battle_art
from prepare_native_combat import write_combat


def co_themes(rom):
    # The verified AWRE image stores gCoTable at 0x0215360c.
    # See config/AWRE/data_inc.txt and include/game/co_data.h.
    arm9_offset, _, arm9_address, arm9_size = struct.unpack_from("<4I", rom, 0x20)
    table_offset = 0x0215360C - arm9_address
    record_size = 0x220
    if not 0 <= table_offset <= arm9_size - 28 * record_size:
        raise ValueError("The commander table is outside ARM9")
    table = arm9_offset + table_offset
    return [struct.unpack_from("<H", rom, table + co * record_size + 0x14)[0]
            for co in range(1, 28)]


def emit_progress(percent, message):
    print(f"@@AWDS_PROGRESS@@ {percent} {message}", flush=True)


def prepare(rom, install, config):
    destination = install / "awds-data-v15"
    if destination.exists():
        if ((destination / "ready").is_file()
                and (destination / "extract/files").is_dir()
                and valid_pack(destination / "build/native-audio-driver/awds.bin")
                and (destination / "build/native/ui_data.bin").is_file()
                and valid_campaign(destination / "build/native/campaign_events.bin")
                and (destination / "build/native/campaign_credits.bin").is_file()
                and (destination / "build/native/presentation.bin").is_file()
                and (destination / "build/native/commander_rules.bin").is_file()
                and (destination / "build/native/startup.bin").is_file()
                and valid_survival(destination / "build/native/survival.bin")
                and (destination / "build/native/combat_arena.bin").is_file()
                and (destination / "build/native/intro_data_v2.bin").is_file()
                and (destination / "build/native/map_catalog.bin").is_file()
                and all((destination / "build/native" / name).is_file() for name in ("land.bin","cutscene.bin","factory.bin","corner.bin","field_v3.bin","cpu.bin","day.bin","tilefx.bin","capture.bin","objectfx.bin","blastfx.bin","cargo.bin"))):
            emit_progress(100, "Game data is already prepared")
            print("Game data is already prepared.")
            return
        raise FileExistsError("Rename the incomplete awds-data-v15 folder and retry setup.")
    # Keep the staging directory on the destination drive so publishing is a rename.
    with tempfile.TemporaryDirectory(prefix=".awds-setup-", dir=install) as temporary:
        stage = Path(temporary) / "data"
        emit_progress(5, "Verifying ROM")
        print("Verifying the ROM and extracting game files.", flush=True)
        verified_rom = extract(rom, files_only=True, root=stage, config=config)
        emit_progress(25, "Preparing original text and maps")
        print("Preparing original font, text, and campaign events.", flush=True)
        overlay0 = read_overlay(verified_rom, 0)
        write_ui(stage / "build/native/ui_data.bin", overlay0, config)
        arm9 = arm9_regions(verified_rom)
        files = stage / "extract/files"
        write_maps(stage / "build/native/map_catalog.bin", overlay0, arm9, files)
        emit_progress(32, "Preparing graphics and presentation")
        overlay1 = read_overlay(verified_rom, 1)
        write_presentation(stage / "build/native/presentation.bin", files, arm9, overlay0, overlay1, config)
        write_commander_rules(stage / "build/native/commander_rules.bin", arm9, overlay0, config)
        write_startup(stage / "build/native/startup.bin", arm9, config)
        write_survival(stage / "build/native/survival.bin", arm9, overlay0)
        write_combat(stage / "build/native/combat_arena.bin", read_overlay(verified_rom, 3))
        write_intro(stage / "build/native/intro_data_v2.bin", read_overlay(verified_rom, 4), config, arm9)
        emit_progress(45, "Preparing battle graphics")
        write_battle_art(stage / "build/native", arm9, overlay0, read_overlay(verified_rom, 2), read_overlay(verified_rom, 5), read_overlay(verified_rom, 6), files, config)
        write_campaign(stage / "build/native/campaign_events.bin", overlay1, config)
        emit_progress(60, "Preparing campaign credits")
        write_credits(stage / "build/native/campaign_credits.bin", read_overlay(verified_rom, 5))
        emit_progress(70, "Preparing real-time sound data")
        offset, _, _, size = struct.unpack_from("<4I", verified_rom, 0x30)
        arm9_offset, _, arm9_base, _ = struct.unpack_from("<4I", verified_rom, 0x20)
        if arm9_base != 0x02000000:
            raise ValueError("Unexpected ARM9 base")
        volume_offset = arm9_offset + VOLUME_OFFSET
        prepare_bytes((files / "data/sound_data.sdat").read_bytes(),
                      verified_rom[offset:offset + size],
                      verified_rom[volume_offset:volume_offset + 724],
                      stage / "build/native-audio-driver/awds.bin")
        emit_progress(92, "Finalising installation")
        (stage / "ready").touch()
        stage.rename(destination)
    emit_progress(100, "Setup completed")
    print("Setup completed.")


def main():
    if len(sys.argv) > 1 and sys.argv[1] in ("--update-check", "--update-apply"):
        from launcher_update import main as update_main
        return update_main(sys.argv[1:])
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("rom", type=Path)
    parser.add_argument("install", type=Path)
    args = parser.parse_args()

    bundle = Path(getattr(sys, "_MEIPASS", ROOT))
    try:
        with (args.install / "awds-setup.log").open("w", encoding="utf-8", buffering=1) as log:
            with redirect_stdout(log), redirect_stderr(log):
                try:
                    prepare(args.rom, args.install, bundle)
                except Exception as error:
                    print(f"Setup failed: {error}")
                    return 1
    except OSError:
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
