"""Prepare campaign presentation and shared battle graphics data locally."""
import re
import struct

from native_lz77 import unpack
from prepare_native_commanders import commander_graphics, write_commander_rules
from native_rom import read_region
from prepare_native_ui import ROOT

LAYOUT = "ports/runtime/presentation_layout.inc"


def campaign_presentation(files, arm9):
    def resource(name):
        return (files / name).read_bytes()

    def arm(address, size):
        return read_region(arm9, address, size)

    def tilemap(raw, size, bank, start=0):
        output = bytearray(size)
        for index, (cell,) in enumerate(struct.iter_unpack("<H", raw)):
            struct.pack_into("<H", output, start + index * 2, cell + bank)
        return bytes(output)

    def palette(raw, size, start):
        output = bytearray(size)
        output[start:start + len(raw)] = raw
        return bytes(output)

    world = resource("ohashi/res_gmap")
    cloud = tilemap(unpack(world[0x36d4:]), 2048, 0x2000)
    data = {
        "campaign_rank_palette": arm(0x02139288, 32),
        "campaign_rank_blink": resource("ohashi/res_icon_blink")[:32],
        "campaign_panel_tiles": unpack(resource("ohashi/res_gmap_lang_E")),
        "campaign_panel_map": tilemap(unpack(world[0x18c4:]), 2048, 0x1000),
        "campaign_panel_palette": palette(world[0x1a70:0x1ab0], 512, 32),
        "campaign_marker_tiles": unpack(world[0xed8:]),
        "campaign_marker_palette": world[0x1884:0x18c4],
        "campaign_cloud_tiles": unpack(world[0x1ab0:]),
        "campaign_cloud_map": cloud * 2,
        "campaign_cloud_palette": palette(world[0x3ae8:0x3b08], 512, 64),
    }
    for name, address, size in (
        ("campaign_flag_cells", 0x027c0040, 8), ("campaign_tag_cells", 0x027c0128, 16),
        ("campaign_callout_cells", 0x027c00d8, 16), ("campaign_digit_cells", 0x027c0038, 8),
        ("campaign_dialogue_cells", 0x02151df8, 76), ("campaign_small_cells", 0x02151ccc, 16),
        ("campaign_cursor_tiles", 0x02149cc0, 288),
        ("entry_letter_cells", 0x027c0018, 8), ("entry_zoom_cells", 0x027c0030, 8),
        ("entry_square_cells", 0x027c0048, 8), ("entry_label_cells", 0x027c0148, 20),
        ("entry_digit_cells", 0x027c0040, 8),
    ):
        data[name] = arm(address, size)

    faces, small, palettes, clones = bytearray(), bytearray(), bytearray(), bytearray()
    for row in struct.iter_unpack("<21I", arm(0x02152b38, 33 * 84)):
        for pointer in row[4:7]:
            name = arm(pointer, 32).split(b"\0", 1)[0] if pointer else b""
            if len(name) >= 32:
                raise ValueError("Campaign portrait filename is too long")
            faces.extend(name.ljust(32, b"\0"))
        small.extend(arm(row[16], 384) if row[16] else bytes(384))
        palettes.extend(arm(row[20], 32))
        # Some COs share a single palette and have no clone row.
        clones.extend(arm(row[20] + 224, 32) if row[20] in CLONE_PALETTES else bytes(32))
    data.update(campaign_face_files=faces, campaign_small_faces=small,
                campaign_face_palettes=palettes, campaign_clone_palettes=clones)

    for number, offsets in ((1, (0x2cd0, 0x4794, 0x4d58, 0x50ac)),
                            (2, (0x3e04, 0x5b80, 0x620c, 0x65f4))):
        wall = resource(f"ohashi/res_titlecall_wall{number}")
        tiles2, map1, map2, colors = offsets
        prefix = f"entry_wall{number}_"
        data[prefix + "tiles1"] = unpack(wall)
        data[prefix + "tiles2"] = unpack(wall[tiles2:])
        data[prefix + "map1"] = tilemap(unpack(wall[map1:]), 4096, 0x1000)
        data[prefix + "map2"] = tilemap(unpack(wall[map2:]), 4096, 0x1000, 2048)
        data[prefix + "palette"] = palette(wall[colors:colors + 256], 512, 32)

    title = resource("ohashi/res_titlecall")
    for name, offset in (("obj", 0), ("sub_obj", 0x3a0), ("ring_tiles", 0x7f8),
                         ("ring_map", 0x14cc), ("flash_tiles", 0x1818)):
        data["entry_" + name] = unpack(title[offset:])
    data.update(entry_flash_map=tilemap(unpack(title[0x3194:]), 4096, 0x9000),
                entry_flash_palette=palette(title[0x3578:0x35d8], 512, 288),
                entry_ring_palette=title[0x17f8:0x1818], entry_obj_palette=title[0x7d8:0x7f8],
                entry_font_palette=title[0x35d8:0x35f8])
    font = resource("ohashi/res_titlecall_font")
    data["entry_glyphs"] = b"".join(
        struct.pack("<II", letter, width) + unpack(font[offset:])
        for offset, letter, width in struct.iter_unpack("<IHH", arm(0x0215bce0, 0x208))
    )
    window = resource("sys/res_talkwin")
    data["campaign_dialogue_frame"] = b"".join(
        window[0x1dc + y * 64:0x1dc + (y + 1) * 64] for y in reversed(range(6))
    )

    effect_tiles = bytearray(32768)
    for source, destination in ((0xed8, 0), (0x848, 0x2080), (0xdcc, 0x2f80), (0, 0x3140)):
        tiles = unpack(world[source:])
        effect_tiles[destination:destination + len(tiles)] = tiles
    data.update(campaign_fx_obj=effect_tiles,
                campaign_fx_palette=world[0x1884:0x18c4] + world[0x834:0x854])
    for name, offset, size in (("cross", 0xe4c, 0x8c), ("clear", 0x6d4, 0x160),
                               ("arrival", 0xd08, 0xc4)):
        data[f"campaign_fx_{name}_file"] = world[offset:offset + size]
    return data


def campaign_front_metadata(arm9, overlay0, overlay1, config):
    event_base, _, events = overlay1
    registry = (config / "ports/runtime/campaign_event_symbols.inc").read_text(encoding="utf-8")
    command_counts = {int(address, 16): int(count) for address, count in re.findall(
        r"^EVENTSCRIPTCOMMAND\(\w+, (0x[0-9a-f]+), (\d+)\)$", registry, re.M)}

    def dialogue(address):
        picture, song, screen, army = 0, 25, 1, 1
        result = []
        start = address - event_base
        script = events[start:start + command_counts[address] * 16]
        for opcode, first, arg in struct.iter_unpack("<B7xH2xI", script):
            if opcode in (23, 57):  # Show or change picture
                picture = first
            if opcode == 23:
                screen = arg
            elif opcode == 71:  # Play song
                song = arg
            elif opcode == 50:  # Set army palette
                army = first
            elif opcode == 25:  # Display text
                result.append(struct.pack("<5I", picture, arg, song, screen, army))
        return result, song

    missions, front, briefing, terms, commanders, picks = (bytearray() for _ in range(6))
    records = read_region(arm9, 0x0215ba04, 29 * 12)
    for map_id, _, x, y, intro in struct.iter_unpack("<4HI", records):
        missions.extend(struct.pack("<3I", map_id, x, y))
        if not map_id:  # Last world-map record is an all-zero terminator.
            break
        base, _, raw = overlay0
        header = read_region([(base, raw)], 0x022dbd28 + map_id * 160, 160)
        name = struct.unpack_from("<I", header, 0x14)[0]
        pick_list = struct.unpack_from("<I", header, 0x20)[0]
        players = header[0x24]
        cos = header[0x54:0x5e]
        rows, song = dialogue(intro)
        objective, _ = dialogue(struct.unpack_from("<I", header, 4)[0])
        if len(objective) != 1:
            raise ValueError("Campaign objective must have one text command")
        front.extend(struct.pack("<5I", name, cos[players * 2], len(briefing) // 20, len(rows), song))
        briefing.extend(b"".join(rows))
        terms.extend(objective[0])
        commanders.extend(cos[2:])
        available = read_region(arm9, pick_list, 28).split(b"\0", 1)[0] if 28 in cos else b""
        picks.extend(struct.pack("<28I", *available.ljust(28, b"\0")))
    return dict(campaign_missions=missions, campaign_front_missions=front,
                campaign_briefing=briefing, campaign_terms=terms,
                campaign_header_cos=commanders, campaign_picks=picks)


def write_presentation(destination, files, arm9, overlay0, overlay1, config=ROOT):
    data = campaign_presentation(files, arm9)
    data.update(campaign_front_metadata(arm9, overlay0, overlay1, config))
    region = [(base, raw) for base, raw in arm9] + [(overlay0[0], overlay0[2])]
    for name, address, size in SHARED_TABLES:
        data[name] = read_region(region, address, size)
    for name, address, size in (
        ("terrain_picture_bytes", 0x022caf24, 63184),
        ("unit_terrain_bytes", 0x022f4538, 5772),
        ("terrain_owned_hq", 0x023501e8, 144),
        ("terrain_owned_city", 0x02350278, 144),
    ):
        data[name] = read_region([(overlay0[0], overlay0[2])], address, size)
    data.update(commander_graphics(files, arm9, overlay0, config))
    output = bytearray(b"AWP2")
    sizes = {"u8": 1, "u16": 2, "s16": 2, "u32": 4, "char": 1, "PortTitleGlyph": 520,
             "PortCampaignMission": 12, "PortCampaignFrontMission": 20, "CampaignDialogue": 20}
    for kind, name, dimensions in re.findall(
        r"^PRESENTATION\((\w+), (\w+), ([\[\]0-9]+)\)$",
        (config / LAYOUT).read_text(encoding="utf-8"), re.M
    ):
        size = sizes[kind]
        for dimension in re.findall(r"\d+", dimensions):
            size *= int(dimension)
        value = data.pop(name)
        if len(value) != size:
            raise ValueError(f"{name} has {len(value)} bytes, expected {size}")
        output.extend(value)
    if data:
        raise ValueError(f"Presentation records missing from layout: {', '.join(data)}")
    destination.parent.mkdir(parents=True, exist_ok=True)
    destination.write_bytes(output)


SHARED_TABLES = (
    ("gMapCellGroundTiles", 0x02143f40, 0x2000), ("gMapCellOverhangTiles", 0x02145f40, 0x2000),
    ("gMountainCellVariants", 0x02169e58, 0x20), ("data_02169eb8", 0x02169eb8, 0x40),
    ("data_02169e78", 0x02169e78, 0x40), ("gCycleHookSteps", 0x02169d9c, 0x10),
    ("data_02143f38", 0x02143f38, 4), ("data_02143f3c", 0x02143f3c, 4), ("data_02143f40", 0x02143f40, 0x2000),
    ("data_02147f40", 0x02147f40, 0x60), ("data_021480c0", 0x021480c0, 0x20),
    ("gUnit3dTextureBlocks", 0x01ffb9bc, 0x288), ("data_021406f8", 0x021406f8, 0x3300),
    ("data_021439f8", 0x021439f8, 0x3c0), ("gArmyPalettes", 0x021405b8, 0x140),
    ("gUnitIconTileBase", 0x0214d39c, 0xc), ("gUnitIconHpDigit", 0x0214d3c8, 0x18),
    ("data_ov000_022f5d88", 0x022f5d88, 0x144),
)

# Palette symbols in config/AWRE/data_inc.txt that contain eight rows.
CLONE_PALETTES = {*range(0x02131fb8, 0x02133ab8, 0x100), 0x02133b58}


def write_startup(destination, arm9, config=ROOT):
    layout = (config / "ports/runtime/startup_layout.inc").read_text(encoding="utf-8")
    data = b"".join(read_region(arm9, int(address, 16), int(count) * 8)
                    for address, count in re.findall(
                        r"^BOOT_SCRIPT\(\w+, (0x[0-9a-f]+), (\d+)\)$", layout, re.M))
    destination.write_bytes(b"AWS1" + data)


# Original AWRE addresses from config/AWRE/data_inc.txt, in mode order 0..5.
SURVIVAL_LISTS = (0x022f64fc, 0x022f652c, 0x022f6514,
                  0x022f64e4, 0x022f6544, 0x022f64cc)


def valid_survival_bytes(data):
    if len(data) != 172 or data[:4] != b"AWV1":
        return False
    checksum = 14695981039346656037
    for byte in data[4:]:
        checksum = ((checksum ^ byte) * 1099511628211) & ((1 << 64) - 1)
    return checksum == 0xa4686bd93f38ae1c


def valid_survival(path):
    try:
        return valid_survival_bytes(path.read_bytes())
    except OSError:
        return False


def write_survival(destination, arm9, overlay0):
    base, _, data = overlay0
    payload = read_region(arm9, 0x02168d04, 24)
    payload += b"".join(read_region([(base, data)], address, 24)
                        for address in SURVIVAL_LISTS)
    result = b"AWV1" + payload
    if not valid_survival_bytes(result):
        raise ValueError("Unexpected AWRE Survival table data")
    destination.parent.mkdir(parents=True, exist_ok=True)
    destination.write_bytes(result)


if __name__ == "__main__":
    import yaml

    extract = ROOT / "extract"
    overlay_dir = extract / "arm9_overlays"
    overlays = yaml.safe_load((overlay_dir / "overlays.yaml").read_text())["overlays"]

    def read_overlay_file(index):
        meta = overlays[index]
        return meta["base_address"], meta["bss_size"], (overlay_dir / meta["file_name"]).read_bytes()

    arm9 = []
    for name in ("arm9", "itcm", "dtcm"):
        directory = extract / "arm9"
        meta = yaml.safe_load((directory / f"{name}.yaml").read_text())
        arm9.append((meta["base_address"], (directory / f"{name}.bin").read_bytes()))
    write_presentation(ROOT / "build/native/presentation.bin", extract / "files", arm9,
                       read_overlay_file(0), read_overlay_file(1))

    write_commander_rules(ROOT / "build/native/commander_rules.bin", arm9, read_overlay_file(0), ROOT)
    write_startup(ROOT / "build/native/startup.bin", arm9)
    write_survival(ROOT / "build/native/survival.bin", arm9, read_overlay_file(0))
