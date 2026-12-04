"""Extract commander rules, portrait metadata, and power and result art at setup."""
import re
import struct

from native_lz77 import unpack, unpack_with_length
from native_rom import read_region

CO_TABLE = 0x0215360C
CO_COUNT = 28
CO_RECORD_BYTES = 0x220


def write_commander_rules(destination, arm9, overlay0, config):
    overlay = [(overlay0[0], overlay0[2])]
    records = read_region(arm9, CO_TABLE, CO_COUNT * CO_RECORD_BYTES)
    layout = (config / "ports/runtime/co_data_layout.inc").read_text(encoding="utf-8")
    parts = [records]
    for space, address, size in re.findall(r"^CO_DATA\((\w+), (0x\w+), (0x\w+)\)$", layout, re.M):
        parts.append(read_region(arm9 if space == "main" else overlay,
                                 int(address, 16), int(size, 16)))
    destination.parent.mkdir(parents=True, exist_ok=True)
    destination.write_bytes(b"AWD1" + b"".join(parts))


def commander_graphics(files, arm9, overlay0, config):
    regions = arm9 + [(overlay0[0], overlay0[2])]

    def arm(address, count):
        return read_region(regions, address, count)

    def read(name):
        return (files / name).read_bytes()

    def asset(name):
        return read("ohashi/" + name)

    def words(address, count):
        return struct.unpack_from(f"<{count}I", arm(address, count * 4))

    def name_at(address, size=48, prefix=b""):
        name = prefix + arm(address, size).split(b"\0", 1)[0] if address else b""
        if len(name) >= size:
            raise ValueError("Retail resource filename exceeds its native field")
        return name.ljust(size, b"\0")

    data = {}
    layout = (config / "ports/runtime/co_graphics_layout.txt").read_text(encoding="utf-8")
    for line in layout.splitlines():
        if line and not line.startswith("#"):
            field, address, size = line.split()
            data[field] = arm(int(address, 16), int(size, 16))

    portrait_rows = list(struct.iter_unpack("<21I", arm(0x02152b38, CO_COUNT * 84)))
    for field, columns, width in (
        ("power_portrait_files", (0,), 48), ("tag_lower_files", (1,), 48),
        ("result_portrait_files", (0,), 48), ("result_happy_files", (5,), 48),
        ("result_sad_files", (6,), 48), ("co_info_body_files", (0, 2), 48),
        ("port_co_battle_names", (10,), 4), ("port_co_medium_names", (18,), 4),
        ("port_co_mood_names", range(10, 16), 4),
    ):
        data[field] = b"".join(name_at(row[column], width) for row in portrait_rows for column in columns)
    data["port_co_palettes"] = b"".join(arm(row[20], 32) for row in portrait_rows)
    data["port_co_mood_palettes"] = b"".join(arm(row[20], 256) for row in portrait_rows)
    data["co_info_faces"] = b"".join(arm(row[i], 384) if row[i] else bytes(384)
                                     for row in portrait_rows for i in (16, 17))
    rendered_names = [unpack(arm(words(CO_TABLE + i * CO_RECORD_BYTES + 0x58, 1)[0], 512))
                      for i in range(CO_COUNT)]
    data["co_info_names"] = b"".join(rendered_names)
    data["result_names"] = b"".join(n.ljust(512, b"\0") for n in rendered_names)
    data["result_name_sizes"] = struct.pack("<28I", *map(len, rendered_names))

    for field, path in (
        ("power_change_resource", "res_syogunchange"), ("power_change_font", "res_changefont"),
        ("power_break_resource", "res_syogunbreak"), ("power_break_font", "res_breakfont"),
        ("power_tag_font", "res_tagbreakfont"), ("super_banner_resource", "res_syogunbreak_lang_E"),
        ("super_change_resource", "res_syogunchange"), ("tag_frame_resource", "res_tagbreak"),
        ("tag_change_resource", "res_tagchange"), ("tag_union_resource", "res_tagbreak_union"),
        ("tag_mix_resource", "res_tagbreak_mix"), ("tag_black_resource", "res_tagbreak_black"),
        ("tag_thunder_resource", "res_tagbreak_thunder"), ("tag_head_resource", "res_tagbreak_head"),
    ):
        data[field] = asset(path)
    for field, base in (("power_effect_files", 0x02168854), ("power_effect_palettes", 0x02168858)):
        data[field] = b"".join(name_at(words(base + 12 * i, 1)[0], prefix=b"/bmap/")
                               for i in range(9))
    wallpapers = [name_at(pointer, prefix=b"/ohashi/") for pointer in words(0x021595cc, CO_COUNT)]
    data["transition_wallpaper_paths"] = b"".join(wallpapers)
    sizes, maps, palettes = [], [], []
    for path in wallpapers:
        paper = read(path.rstrip(b"\0").decode("ascii").lstrip("/"))
        _, map_offset = unpack_with_length(paper)
        map_offset = (map_offset + 3) & ~3
        _, map_length = unpack_with_length(paper[map_offset:])
        sizes.append(len(paper))
        maps.append(map_offset)
        palettes.append((map_offset + map_length + 3) & ~3)
    for suffix, values in (("sizes", sizes), ("maps", maps), ("palettes", palettes)):
        data["transition_wallpaper_" + suffix] = struct.pack("<28I", *values)
    data["upper_digit_palette"] = read("bmap/0a0")

    lion, winlose = asset("res_result_lion"), asset("res_winlose")
    caption, points = asset("res_result_obj"), asset("res_result_point_obj")
    stats_map = unpack(winlose[0xd10:])
    data.update(result_lion_tiles=unpack(lion), result_lion_map=unpack(lion[0x22ec:]).ljust(2048, b"\0"),
                result_unicorn_map=unpack(lion[0x2568:]).ljust(2048, b"\0"),
                result_lion_palette=lion[0x27a4:0x27e4], result_winlose_tiles=unpack(winlose),
                result_win_map=unpack(winlose[0x6e0:]).ljust(2048, b"\0"),
                result_lose_map=unpack(winlose[0x884:]).ljust(2048, b"\0"),
                result_winlose_palette=winlose[0xcf0:0xd10], result_stats_sub_map=stats_map.ljust(2048, b"\0"),
                result_stats_main_map=stats_map[64:].ljust(2048, b"\0"),
                result_caption_tiles=unpack(caption[0x1024:]), result_caption_palette=caption[0x14cc:0x14ec],
                result_point_digits=unpack(points[0xfc:])[32 * 32:72 * 32], result_point_palette=points[0x9a8:0x9c8])

    info, lang = asset("res_syoguninfo"), asset("res_syoguninfo_lang_E")
    skills, editor = asset("res_skill"), asset("res_skilledit")
    data.update(co_info_arrows=unpack(asset("res_tpicon2_lang_E")), co_info_skill_palette=skills[:32],
                co_info_skill_tiles=skills[160:], co_info_lower_tiles=unpack(info[0x20:]),
                co_info_lower_map=unpack(info[0x638:]), co_info_lower_palette=info[0x7e8:0x808],
                co_info_upper_tiles=unpack(lang[0x428:]), co_info_upper_map=unpack(info[0x8a8:]),
                co_info_upper_palette=info[0x808:0x8a8], co_info_upper_frames=info[0x99c:0xa28],
                co_info_lang=unpack(lang), co_info_obj_palette=info[:32],
                force_rank_tiles=unpack(asset("res_skilledit_lang_E")),
                force_rank_map=unpack(editor).ljust(2048, b"\0"),
                force_rank_palette=editor[0x138:0x158], force_rank_skill_icons=skills[32:],
                force_rank_skill_palette=skills[:32])
    return data
