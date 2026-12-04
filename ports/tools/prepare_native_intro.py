"""Extract declared OV004 initialized data, without copying overlay code."""
import re
import struct
from pathlib import Path
from native_rom import read_region

INTRO_CELLS = ((0x02151dac, 76), (0x027c0028, 8), (0x027c0040, 8), (0x027c01c0, 28))


def write_intro(destination, overlay, config, arm9):
    base, _, data = overlay
    entries = []
    for line in (config / 'config/AWRE/data_inc.txt').read_text().splitlines():
        match = re.match(r'^ov004\s+(\w+)\s+(0x[0-9a-f]+)\s+(0x[0-9a-f]+)\s+', line)
        if not match:
            continue
        name, address, size = match.groups()
        address, size = int(address, 16), int(size, 16)
        offset = address - base
        if size <= 0 or offset < 0 or offset + size > len(data):
            raise ValueError(f'OV004 data outside initialized overlay: {name}')
        entries.append((address, data[offset:offset + size]))
    if not entries:
        raise ValueError('No declared OV004 data found')
    entries.extend((address, read_region(arm9, address, size))
                   for address, size in INTRO_CELLS)
    entries.sort()
    destination.parent.mkdir(parents=True, exist_ok=True)
    with destination.open('wb') as output:
        output.write(struct.pack('<4sI', b'AWI1', len(entries)))
        for address, payload in entries:
            output.write(struct.pack('<II', address, len(payload)))
            output.write(payload)


if __name__ == "__main__":
    import yaml
    root = Path(__file__).resolve().parents[2]
    directory = root / "extract/arm9_overlays"
    metadata = yaml.safe_load((directory / "overlays.yaml").read_text())["overlays"][4]
    arm9 = []
    for name in ("arm9", "itcm", "dtcm"):
        directory9 = root / "extract/arm9"
        meta = yaml.safe_load((directory9 / f"{name}.yaml").read_text())
        arm9.append((meta["base_address"], (directory9 / f"{name}.bin").read_bytes()))
    write_intro(root / "build/native/intro_data_v2.bin",
                (metadata["base_address"], metadata["bss_size"],
                 (directory / metadata["file_name"]).read_bytes()), root, arm9)
