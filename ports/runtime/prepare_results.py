"""Extract the original win/lose, victory caption, and quote-screen assets."""
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[2]


def main():
    from prepare_power_transitions import scalar
    sys.path.insert(0, str(ROOT / "tools"))
    from gfx import lz77_unpack

    lines = []
    def array(name, data):
        if name.endswith("_map") and len(data)==1536:
            data=data+bytes(512)
        lines.append("static const u8 " + name + "[]={" + ",".join(map(str, data)) + "};")

    assets = ROOT / "extract/files/ohashi"
    lion = (assets / "res_result_lion").read_bytes()
    array("result_lion_tiles", lz77_unpack(lion)[0])
    array("result_lion_map", lz77_unpack(lion[0x22ec:])[0])
    array("result_unicorn_map", lz77_unpack(lion[0x2568:])[0])
    array("result_lion_palette", lion[0x27a4:0x27e4])
    winlose = (assets / "res_winlose").read_bytes()
    array("result_winlose_tiles", lz77_unpack(winlose)[0])
    array("result_win_map", lz77_unpack(winlose[0x6e0:])[0])
    array("result_lose_map", lz77_unpack(winlose[0x884:])[0])
    array("result_winlose_palette", winlose[0xcf0:0xd10])
    # WinLoseScreen_Init preserves this map for ResultStats_Init.
    stats_map = lz77_unpack(winlose[0xd10:])[0]
    if len(stats_map) != 32 * 24 * 2:
        raise ValueError("Unexpected results stats tilemap")
    array("result_stats_sub_map", stats_map)
    array("result_stats_main_map", stats_map[64:] + bytes(64))
    array("result_stats_digits", scalar("gDigitFontTiles", "main")[:640])
    obj = (assets / "res_result_obj").read_bytes()
    array("result_caption_tiles", lz77_unpack(obj[0x1024:])[0])
    array("result_caption_palette", obj[0x14cc:0x14ec])
    points = (assets / "res_result_point_obj").read_bytes()
    digits = lz77_unpack(points[0xfc:])[0]
    array("result_point_digits", digits[32 * 32:72 * 32])
    array("result_point_palette", points[0x9a8:0x9c8])
    array("result_name_palette", scalar("gObjRowPalette", "main")[:32])
    array("result_portrait_cells", scalar("gCoPortraitSprite", "main"))
    array("result_face_cells", scalar("data_02151df8", "main"))
    array("result_name_cells", scalar("data_02151d10", "main"))

    graphics = (ROOT / "extracted/AWRE/data/main/gCoGraphics.inc.c").read_text()
    entries = [v.strip() for v in re.sub(r"/\*.*?\*/", "", graphics, flags=re.S).split(",") if v.strip()]
    for name, word in [("result_portrait_files", 0), ("result_happy_files", 5), ("result_sad_files", 6)]:
        names = []
        for co in range(28):
            match = re.search(r"&([A-Za-z_]\w*)", entries[co * 21 + word])
            names.append(scalar(match[1], "main").split(b"\0")[0].decode() if match else "")
        lines.append("static const char *const " + name + "[]={" + ",".join('"' + n + '"' for n in names) + "};")

    rows = (ROOT / "extracted/AWRE/data/main/gCoTable.inc.c").read_text().splitlines()[1:]
    names = []
    for row in rows:
        symbol = re.search(r"&([A-Za-z_]\w*)", row)[1]
        name = lz77_unpack(scalar(symbol, "main"))[0]
        if len(name) > 512:
            raise ValueError("CO name exceeds result buffer")
        names.append(name)
    lines.append("static const unsigned result_name_sizes[]={" + ",".join(str(len(n)) for n in names) + "};")
    lines.append("static const u8 result_names[CO_COUNT][512]={")
    lines.extend("{" + ",".join(map(str, n)) + "}," for n in names)
    lines.append("};")

    # Wallpaper offsets and names use the same verified metadata as powers.
    source = (ROOT / "build/gen/native-battle/power_transitions.inc").read_text()
    for name in ("paths", "sizes", "maps", "palettes"):
        match = re.search(r"static const [^\n]+ transition_wallpaper_" + name + r"\[\]=\{[^\n]+", source)
        lines.append(match[0].replace("transition_wallpaper_", "result_wallpaper_"))
    (ROOT / "build/gen/native-battle/result_graphics.inc").write_text("\n".join(lines) + "\n")


if __name__ == "__main__":
    main()
