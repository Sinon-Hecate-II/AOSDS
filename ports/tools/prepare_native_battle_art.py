"""Extract native presentation data from the user's verified ROM, not C initializers."""
import re
import struct
from pathlib import Path
from native_rom import read_region
from native_lz77 import unpack

ROOT = Path(__file__).resolve().parents[2]
LAND_NAMES = (('land_tiles', [0x02167cd8]*2+[0x02167cd4]*2),
              ('land_flat', [0x02167d04]*2+[0x02167cc8]*2),
              ('land_pal', [0x02167cf8,0x02167ce4,0x02167cb4,0x02167cf0]),
              ('land_bg_pal', [0x02167cc0,0x02167ccc,0x02167cb8,0x02167cbc]))
LAND_PALETTES = (0x02147f40,0x02148060,0x02147fa0,0x02148000)


def fixed_name(regions, address, capacity=32):
    if not address:
        return bytes(capacity)
    for base, raw in regions:
        if base <= address < base+len(raw):
            name = raw[address-base:address-base+capacity].split(b'\0',1)
            if len(name) != 2 or not name[0] or not re.fullmatch(rb'[a-zA-Z0-9_.-]+',name[0]):
                raise ValueError(f'Invalid resource name at {address:#x}')
            return name[0].ljust(capacity,b'\0')
    raise ValueError(f'Resource name outside initialized data: {address:#x}')


def checksum(data):
    result = 14695981039346656037
    for byte in data:
        result = ((result ^ byte) * 1099511628211) & 0xffffffffffffffff
    return result


def write_blob(path, magic, payload):
    path.parent.mkdir(parents=True,exist_ok=True)
    path.write_bytes(struct.pack('<4sIQ', magic,len(payload),checksum(payload))+payload)


def land_data(arm9):
    names = b''.join(b'/bmap/'+fixed_name(arm9,address,4) for _,addresses in LAND_NAMES for address in addresses)
    return names+b''.join(read_region(arm9,address,96) for address in LAND_PALETTES)


def cutscene_data(overlay):
    base,_,data = overlay
    regions = [(base,data)]
    start,end = 0x023600e4,0x0236bbc0
    raw = read_region(regions,start,end-start)
    sounds = bytearray()
    for unit in range(27):
        ptr, = struct.unpack('<I',read_region(regions,0x0236b170+unit*80+76,4))
        sounds.extend(read_region(regions,ptr,24))
    cues = read_region(regions,0x02369784,12)
    if not cues[0] or 0 not in cues:
        raise ValueError('Invalid footstep cue sequence')
    return raw+sounds+cues



def symbol_metadata(config):
    return {name:(section,int(address,16),int(size,16))
            for section,name,address,size in re.findall(r'^(\w+)\s+(\w+)\s+(0x[0-9a-f]+)\s+(0x[0-9a-f]+)\s+',
                         (config/'config/AWRE/data_inc.txt').read_text(),re.M)}


def factory_data(arm9,overlay0,files,config):
    base,_,raw=overlay0
    ov=[(base,raw)]
    meta=symbol_metadata(config)
    by_address={address:size for section,address,size in meta.values() if section=='ov000'}
    def scalar(name):
        section,address,size=meta[name]
        return read_region(ov if section=='ov000' else arm9,address,size)
    pictures=bytearray()
    for row in struct.iter_unpack('<15I',read_region(ov,0x0234f384,27*60)):
        for army in range(5):
            if not row[army]:
                pictures.extend(bytes(192));continue
            cells=read_region(ov,row[army],by_address[row[army]])
            if len(cells)>128 or len(cells)<2 or (struct.unpack_from('<H',cells)[0]*3+1)*2>len(cells):
                raise ValueError('Invalid factory OAM list')
            pictures.extend(fixed_name(ov,row[5+army])+fixed_name(ov,row[10+army])+cells.ljust(128,b'\0'))
    moves,steps,sounds,cargo_sounds=bytearray(),bytearray(),bytearray(),bytearray()
    for row in struct.iter_unpack('<12IhHH2x',scalar('gUnitShowEntries')):
        moves.extend(b''.join(fixed_name(ov,pointer) for pointer in (row[11],*row[6:11])))
        steps.extend(struct.pack('<h',row[12]));sounds.extend(struct.pack('<H',row[13]));cargo_sounds.extend(struct.pack('<H',row[14]))
    if len(moves)!=27*6*32:raise ValueError('Invalid movement table size')
    panel=b''.join(scalar(name) for name in ('data_ov000_022da898','data_02139fd0'))
    palettes=b''.join(read_region(arm9,0x02139208+bank*32,32) for bank in range(6))
    targets=bytearray()
    for pointer, in struct.iter_unpack('<I',read_region(ov,0x022f5d1c,27*4)):
        data=read_region(ov,pointer,by_address[pointer]) if pointer else b'\x07'
        end=data.index(7)+1
        if end>64:raise ValueError('Invalid factory target card')
        targets.extend(data[:end].ljust(64,b'\0'))
    sizes=scalar('gIconSize');starts=(0,75,89,90,102,276,336)
    selected={139,160,161,162,193,197,213,223,224}|set(range(140,160))|set(range(174,181))|set(range(225,266))|set(range(89))|set(range(90,102))|set(range(120,130))|set(range(204,209))|set(range(276,336))
    icons=bytearray()
    for bank in range(6):
        data=(files/f'icon/res_icon{bank}_cg_E').read_bytes();offset=0
        for icon in range(starts[bank],starts[bank+1]):
            width,height=sizes[icon*2:icon*2+2];length=width*height*32
            if offset+length>len(data):raise ValueError('Icon bank dimensions exceed file')
            if icon in selected and length:
                icons.extend(struct.pack('<4H',icon,width,height,bank)+data[offset:offset+length])
            offset+=length
    return pictures+moves+steps+sounds+cargo_sounds+panel+palettes+targets+scalar('data_ov000_022f5cc8')+icons


CORNER_ARRAYS = (
 ('corner_common','data_ov000_022cea50'),('corner_unit_labels','data_ov000_022cfdec'),
 ('corner_terrain_labels','data_ov000_022d17ec'),('corner_small_font','data_02139fd0'),
 ('corner_label_palette','data_02139248'),('corner_digit_palette','data_02138c68'),
 ('corner_terrain_tiles','data_0214a79c'),('corner_terrain_palettes','data_0214d19c'),
 ('corner_army_tiles','data_0214c79c'),('corner_terrain_indices','data_02166758'),
 ('corner_unit_indices','data_02166598'),('corner_icons_file','data_ov000_022cb630'),
 ('gInfoPanelHiddenCargoMark','gInfoPanelHiddenCargoMark'))
CORNER_TYPED = (
 ('data_0216635c','s16','[2][3]'),('data_02166308','u16','[3]'),
 ('gInfoPanelRestPos','InfoPanelRestPos','[2]'),('gInfoPanelWindowLeft','s16','[2][3]'),
 ('data_021663f4','InfoPanelLayout',''),('data_02166310','u8','[8]'),
 ('data_02166318','u32','[2]'),('data_02166320','u8','[8]'),('data_02166338','u32','[2]'),
 ('data_02166368','u32','[4]'),('data_02166348','u8','[8]'),('data_02166330','u8','[8]'),
 ('gInfoPanelUnitPictureShape','u8','[8]'),('data_027c0010','u16','[4]'),
 ('data_027c0038','u16','[4]'),('data_027c0028','u16','[4]'),('data_027c0048','u16','[4]'))


def corner_data(arm9,overlay0,files,config):
    meta=symbol_metadata(config);base,_,raw=overlay0;ov=[(base,raw)]
    def scalar(name):
        section,address,size=meta[name]
        return read_region(ov if section=='ov000' else arm9,address,size)
    payload=b''.join(scalar(sym) for _,sym in CORNER_ARRAYS)
    payload+=b''.join(scalar(sym) for sym,_,_ in CORNER_TYPED)
    language=unpack(scalar('data_ov000_022cb4ac'))
    leaf=fixed_name(arm9,0x02166e08,4).rstrip(b'\0').decode('ascii')
    damage=unpack((files/'bmap'/leaf).read_bytes())
    for data,limit in ((language,0x860),(damage,0x5580)):
        if not 0<len(data)<=limit:raise ValueError('Invalid corner decompressed graphics size')
        payload+=struct.pack('<I',len(data))+data.ljust(limit,b'\0')
    return payload


def field_data(arm9,overlays,config):
    regions={section:[(base,raw)] for section,(base,_,raw) in overlays.items()}
    layout=(config/'ports/runtime/field_art_layout.inc').read_text()
    fields=re.findall(r'^FIELD_ART\(\w+, \w+, [^,]*, (\w+), (0x[0-9a-f]+), (\d+)\)$',layout,re.M)
    if not fields or len(fields) != sum(line.startswith('FIELD_ART(') for line in layout.splitlines()):
        raise ValueError('Missing or invalid field art layout')
    return b''.join(read_region(regions[section] if section.startswith("ov") else arm9,int(address,16),int(size)) for section,address,size in fields)

def cpu_data(arm9,config):
    layout=(config/'ports/runtime/cpu_data_layout.inc').read_text()
    fields=re.findall(r'^CPU_DATA\(\w+, \w+, [^,]*, (0x[0-9a-f]+), (\d+)\)$',layout,re.M)
    if len(fields)!=10:raise ValueError('Invalid CPU data layout')
    return b''.join(read_region(arm9,int(address,16),int(size)) for address,size in fields)

def day_data(arm9,files):
    b=(files/'ohashi/res_daycall').read_bytes()
    tiles=[];maps=[]
    for tiles_at,map_at in ((0,0xf30),(0x133c,0x1aa8)):
        tiles.append(unpack(b[tiles_at:]));raw=unpack(b[map_at:]);m=bytearray(4096)
        for i in range(1024):struct.pack_into('<H',m,i*2,struct.unpack_from('<H',raw,i*2)[0]+0x1000)
        maps.append(m)
    obj=unpack(b[0x1eac:])
    return struct.pack('<3I',len(tiles[0]),len(tiles[1]),len(obj))+b''.join(maps)+b[0x1e0c:0x1eac]+read_region(arm9,0x027c0048,8)+b''.join(tiles)+obj

def effects_data(arm9,config,name):
    layout=(config/'ports/runtime'/f'{name}_data_layout.txt').read_text()
    return b''.join(read_region(arm9,int(address,16),int(size)) for _,address,size in (line.split() for line in layout.splitlines()))

def write_battle_art(destination, arm9, overlay0, overlay2, overlay5, overlay6, files, config=ROOT):
    write_blob(destination/'objectfx.bin',b'AWO1',effects_data(arm9,config,'objectfx'))
    write_blob(destination/'blastfx.bin',b'AWX1',effects_data(arm9,config,'blastfx'))
    base,_,raw=overlay0
    write_blob(destination/'cargo.bin',b'AWG1',read_region([(base,raw)],0x022db6a4,16))
    write_blob(destination/'tilefx.bin',b'AWT1',effects_data(arm9,config,'tilefx'))
    write_blob(destination/'capture.bin',b'AWA1',effects_data(arm9,config,'capture'))
    write_blob(destination/'day.bin',b'AWD1',day_data(arm9,files))
    write_blob(destination/'cpu.bin',b'AWI1',cpu_data(arm9,config))
    write_blob(destination/'land.bin',b'AWL1',land_data(arm9))
    write_blob(destination/'cutscene.bin',b'AWB1',cutscene_data(overlay2))
    write_blob(destination/'factory.bin',b'AWF1',factory_data(arm9,overlay0,files,config))
    write_blob(destination/'corner.bin',b'AWC1',corner_data(arm9,overlay0,files,config))
    write_blob(destination/'field_v3.bin',b'AWM3',field_data(arm9,{"ov000":overlay0,"ov002":overlay2,"ov005":overlay5,"ov006":overlay6},config))


if __name__ == '__main__':
    import yaml
    root = ROOT
    regions = []
    for name in ('arm9','itcm','dtcm'):
        directory = root/'extract/arm9'
        meta = yaml.safe_load((directory/f'{name}.yaml').read_text())
        regions.append((meta['base_address'],(directory/f'{name}.bin').read_bytes()))
    directory = root/'extract/arm9_overlays'
    metadata = yaml.safe_load((directory/'overlays.yaml').read_text())['overlays']
    def overlay(index):
        meta = metadata[index]
        return meta['base_address'],meta['bss_size'],(directory/meta['file_name']).read_bytes()
    write_battle_art(root/'build/native',regions,overlay(0),overlay(2),overlay(5),overlay(6),root/'extract/files',root)
