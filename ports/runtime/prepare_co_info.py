"""Resolve original PlayerInfo_Init resources and CO picture/name data."""
from pathlib import Path
import re
from prepare_factory import scalar
ROOT=Path(__file__).resolve().parents[2]
def unpack(data):
    if not data or data[0]!=16: raise ValueError('Expected LZ77 CO info data')
    length=int.from_bytes(data[1:4],'little'); out=bytearray(); pos=4
    while len(out)<length:
        flag=data[pos];pos+=1
        for bit in range(7,-1,-1):
            if len(out)==length:break
            if flag&(1<<bit):
                a,b=data[pos:pos+2];pos+=2;distance=((a&15)<<8)+b+1
                if distance>len(out):raise ValueError('Invalid LZ77 distance')
                for _ in range((a>>4)+3):
                    out.append(out[-distance])
                    if len(out)==length:break
            else:out.append(data[pos]);pos+=1
    return bytes(out)
def main():
    result=''
    def array(name,data):
        nonlocal result
        result+='static const u8 '+name+'[]={'+','.join(map(str,data))+'};\n'
    file=(ROOT/'extract/files/ohashi/res_syoguninfo').read_bytes()
    lang=(ROOT/'extract/files/ohashi/res_syoguninfo_lang_E').read_bytes()
    array('co_info_arrows',unpack((ROOT/'extract/files/ohashi/res_tpicon2_lang_E').read_bytes()))
    skill_icons=(ROOT/'extract/files/ohashi/res_skill').read_bytes()
    array('co_info_skill_palette',skill_icons[:32])
    array('co_info_skill_tiles',skill_icons[160:])
    for name,data in [('co_info_lower_tiles',unpack(file[0x20:])),('co_info_lower_map',unpack(file[0x638:])),('co_info_lower_palette',file[0x7e8:0x808]),('co_info_upper_tiles',unpack(lang[0x428:])),('co_info_upper_map',unpack(file[0x8a8:])),('co_info_upper_palette',file[0x808:0x8a8]),('co_info_upper_frames',file[0x99c:0xa28]),('co_info_lang',unpack(lang)),('co_info_obj_palette',file[:32]),('co_info_body_oam',scalar('gCoPortraitSprite','main')),('co_info_name_oam',scalar('data_02151d10','main')),('co_info_face_oam',scalar('data_02151ccc','main')),('co_info_name_palette',scalar('gObjRowPalette','main')[:32]),('co_info_unit_rows',scalar('gUnitRowTypes','main'))]:array(name,data)
    graphics=re.sub(r'/\*.*?\*/','', (ROOT/'extracted/AWRE/data/main/gCoGraphics.inc.c').read_text(),flags=re.S)
    fields=[v.strip() for v in graphics.split(',') if v.strip()]
    files=[];faces=[]
    for co in range(28):
        names=[];pictures=[]
        for variant in range(2):
            symbol=re.search(r'&(\w+)',fields[co*21+variant*2])
            names.append(scalar(symbol[1],'main').split(b'\0')[0].decode() if symbol else '')
            symbol=re.search(r'&(\w+)',fields[co*21+16+variant])
            image=scalar(symbol[1],'main')[:384] if symbol else bytes(384)
            if len(image)!=384:raise ValueError('Unexpected CO face size')
            pictures.append('{'+','.join(map(str,image))+'}')
        files.append('{'+','.join('"'+n+'"' for n in names)+'}');faces.append('{'+','.join(pictures)+'}')
    result+='static const char *const co_info_body_files[CO_COUNT][2]={'+','.join(files)+'};\n'
    result+='static const u8 co_info_faces[CO_COUNT][2][384]={'+','.join(faces)+'};\n'
    rows=[l for l in (ROOT/'extracted/AWRE/data/main/gCoTable.inc.c').read_text().splitlines() if l and not l.startswith('/*')]
    for co,row in enumerate(rows):
        symbol=re.search(r'&(\w+)',row.split(',')[46])[1]
        name_tiles=unpack(scalar(symbol,'main'))
        if len(name_tiles)!=384:raise ValueError('Unexpected CO name layout')
        array('co_info_name_'+str(co),name_tiles)
    result+='static const u8 *const co_info_names[CO_COUNT]={'+','.join('co_info_name_'+str(co) for co in range(28))+'};\n'
    (ROOT/'build/gen/native-battle/co_info.inc').write_text(result)
    result=''
    editor=(ROOT/'extract/files/ohashi/res_skilledit').read_bytes()
    language=(ROOT/'extract/files/ohashi/res_skilledit_lang_E').read_bytes()
    array('force_rank_tiles',unpack(language))
    # The retail map covers 32 by 24 tiles. Fill the unused rows for the
    # host compositor and use palette bank zero instead of the DS BG slot.
    array('force_rank_map',unpack(editor).ljust(32*32*2,b'\0'))
    array('force_rank_palette',editor[0x138:0x158])
    array('force_rank_skill_icons',skill_icons[32:])
    array('force_rank_skill_palette',skill_icons[:32])
    (ROOT/'build/gen/native-battle/force_rank.inc').write_text(result)

if __name__=='__main__':main()
