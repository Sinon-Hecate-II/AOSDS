"""Build native CO tables from extracted initializers with real host pointers.

Only connected native lifecycle callbacks are exposed; other power callbacks fail explicitly.
"""
from pathlib import Path
import re
ROOT=Path(__file__).resolve().parents[2]
def main():
    original=(ROOT/'extracted/AWRE/data/main/gCoTable.inc.c').read_text()
    functions=set()
    for config in ('config/AWRE/arm9/symbols.txt','config/AWRE/arm9/overlays/ov000/symbols.txt'):
        functions.update(re.findall(r'^(\w+) kind:function', (ROOT/config).read_text(),re.M))
    supported={'CoveringFire','ExMachina','MarketCrash','UrbanBlight','CopterCommand','AirborneAssault','CoNoPower','Blizzard','WinterFury','Tsunami','Typhoon','BlackWave','BlackStorm','GoldRush','HachiFlash','SonjaFlash','WarBonds','PowerDefaultBonus','MoneyMultiplier','UrbanMultiplier','UnitNoBonus','UnitNonInfantryMove','UnitRepair2HP','UnitRepair5HP','UnitResupply','UnitHighlightAirUnits','UnitHighlightAllButOozium','UnitHighlightAllButOozium2','UnitHighlightDirectCombat','UnitHighlightFootUnits','UnitHighlightIndirectCombat','UnitHighlightNonFootUnits'}
    source='#include "game/co_data.h"\nvoid port_co_unavailable(void);\n'
    for symbol in sorted(set(re.findall(r'&([A-Za-z_]\w*)',original))):
        paths=[ROOT/f'extracted/AWRE/data/{section}/{symbol}.inc.c' for section in ('main','ov000')]
        path=next((p for p in paths if p.is_file()),None)
        if symbol=='data_0216e03c':source+='CoStatRow data_0216e03c;\n';continue
        if symbol=='Ov000_gNoBoost':source+='s8 Ov000_gNoBoost[32];\n';continue
        if path is None:
            if symbol not in functions: raise ValueError('Missing CO data initializer: '+symbol)
            if symbol in supported: source+='void '+symbol+'();\n'
            else: original=original.replace('(void*)&'+symbol+',','(void*)&port_co_unavailable,')
            continue
        data=path.read_text();header=data.splitlines()[0]
        match=re.search(r'(0x[0-9a-f]+) bytes of (\w+)',header)
        if not match: raise ValueError('Unknown CO data '+symbol)
        kind=match[2];size=int(match[1],16)
        if kind=='structs':
            kind={8:'CoStatRow',20:'CoTagRecord'}[size]
            source+=f'static const {kind} {symbol} = {{\n{data}\n}};\n'
        elif re.fullmatch(r'[us](8|16|32)',kind):
            dimensions='[32]' if symbol.startswith('Ov000_gCost') else ''
            source+=f'static const {kind} {symbol}[]{dimensions} = {{\n{data}\n}};\n'
        else:raise ValueError('Unsupported CO data '+symbol+' '+kind)
    graphics=re.sub(r'/\*.*?\*/','',(ROOT/'extracted/AWRE/data/main/gCoGraphics.inc.c').read_text(),flags=re.S)
    entries=[v.strip() for v in graphics.split(',') if v.strip()]
    source+='const u8 port_co_palettes[CO_COUNT][32]={\n'
    for co in range(28):
        symbol=re.search(r'&([A-Za-z_]\w*)',entries[co*21+20])[1]
        data=(ROOT/f'extracted/AWRE/data/main/{symbol}.inc.c').read_text()
        data=re.sub(r'/\*.*?\*/','',data,flags=re.S)
        values=[int(v.strip(),0) for v in data.split(',') if v.strip()]
        raw=b''.join(v.to_bytes(4,'little') for v in values)[:32]
        source+='{'+','.join(str(v) for v in raw)+'},\n'
    source+='};\nconst char port_co_battle_names[CO_COUNT][4]={\n'
    for co in range(28):
        symbol=re.search(r'&([A-Za-z_]\w*)',entries[co*21+10])
        if not symbol: source+='"",\n';continue
        text=(ROOT/f'extracted/AWRE/data/main/{symbol[1]}.inc.c').read_text()
        text=re.sub(r'/\*.*?\*/','',text,flags=re.S)
        name=bytes(int(v.strip(),0) for v in text.split(',') if v.strip()).split(b'\0')[0].decode('ascii')
        if len(name)!=3:raise ValueError('Unexpected CO battle picture name')
        source+='"'+name+'",\n'
    source+='};\nconst char port_co_medium_names[CO_COUNT][4]={\n'
    for co in range(28):
        symbol=re.search(r'&([A-Za-z_]\w*)',entries[co*21+18])
        if not symbol:source+='"",\n';continue
        text=(ROOT/f'extracted/AWRE/data/main/{symbol[1]}.inc.c').read_text()
        text=re.sub(r'/\*.*?\*/','',text,flags=re.S)
        name=bytes(int(v.strip(),0) for v in text.split(',') if v.strip()).split(b'\0')[0].decode('ascii')
        source+='"'+name+'",\n'
    # All retail battle moods/outfits and palette variants, not inferred from video.
    source+='};\nconst char port_co_mood_names[CO_COUNT][2][3][4]={\n'
    for co in range(28):
        names=[]
        for word in range(10,16):
            symbol=re.search(r'&([A-Za-z_]\w*)',entries[co*21+word])
            if not symbol: names.append('""');continue
            text=(ROOT/f'extracted/AWRE/data/main/{symbol[1]}.inc.c').read_text()
            text=re.sub(r'/\*.*?\*/','',text,flags=re.S)
            name=bytes(int(v.strip(),0) for v in text.split(',') if v.strip()).split(b'\0')[0].decode('ascii')
            names.append('"'+name+'"')
        source+='{{'+','.join(names[:3])+'},{'+','.join(names[3:])+'}},\n'
    source+='};\nconst u8 port_co_mood_palettes[CO_COUNT][8][32]={\n'
    for co in range(28):
        symbol=re.search(r'&([A-Za-z_]\w*)',entries[co*21+20])[1]
        text=(ROOT/f'extracted/AWRE/data/main/{symbol}.inc.c').read_text()
        text=re.sub(r'/\*.*?\*/','',text,flags=re.S)
        raw=b''.join(int(v.strip(),0).to_bytes(4,'little') for v in text.split(',') if v.strip())
        if len(raw)!=256:raise ValueError('Unexpected CO palette size')
        source+='{'+','.join('{'+','.join(map(str,raw[n:n+32]))+'}' for n in range(0,256,32))+'},\n'
    source+='};\nconst u8 port_co_faces[CO_COUNT-1][256]={\n'+(ROOT/'extracted/AWRE/data/main/gCoPanelFaces.inc.c').read_text()+'\n};\n'
    source+='CoRecord gCoTable[CO_COUNT]={\n'+original+'\n};\n'
    out=ROOT/'build/gen/native-battle';out.mkdir(parents=True,exist_ok=True)
    (out/'co_data.c').write_text(source)
    from prepare_factory import scalar
    resources=''
    for symbol,section,name in [('data_ov000_022cea50','ov000','power_tiles'),('data_0213fd2c','main','power_palettes'),('data_021686d4','main','power_frame'),('data_021686f0','main','power_frame_right'),('data_02168670','main','power_face_right_oam'),('data_02168658','main','power_money_oam'),('data_02168668','main','power_face_oam'),('data_02168660','main','power_star_oam'),('data_02168678','main','power_super_oam'),('data_02168680','main','power_active_oam'),('data_021686c0','main','power_super_active_oam'),('data_0216872c','main','power_bounce'),('data_0213fdcc','main','power_ready_colours'),('data_0213fdec','main','power_idle_colours'),('gCoPortraitSprite','main','power_portrait_oam'),('data_021596c8','main','power_font_offsets'),('data_02159748','main','power_tag_font_offsets'),('data_021686a0','main','power_tag_oam')]:
        resources+='static const u8 '+name+'[]={'+','.join(map(str,scalar(symbol,section)))+'};\n'
    for path,name in [('ohashi/res_syogunchange','power_change_resource'),('ohashi/res_changefont','power_change_font'),('ohashi/res_syogunbreak','power_break_resource'),('ohashi/res_breakfont','power_break_font'),('ohashi/res_tagbreakfont','power_tag_font')]:
        resources+='static const u8 '+name+'[]={'+','.join(map(str,(ROOT/'extract/files'/path).read_bytes()))+'};\n'
    alpha=(ROOT/'extracted/AWRE/data/main/data_02159684.inc.c').read_text()
    alpha=re.sub(r'/\*.*?\*/','',alpha,flags=re.S)
    resources+='static const u8 power_alphabet[]={'+','.join(str(int(v.strip(),0)&255) for v in alpha.split(',') if v.strip())+'};\n'
    resources+='static const char *const power_portrait_files[CO_COUNT]={\n'
    for co in range(28):
        symbol=re.search(r'&([A-Za-z_]\w*)',entries[co*21])
        if not symbol: resources+='"",\n';continue
        raw=scalar(symbol[1],'main').split(b'\0')[0].decode('ascii')
        resources+='"'+raw+'",\n'
    resources+='};\n'
    # PowerHighlight_LoadGraphics indexes interleaved file-name pointers.
    relocs=(ROOT/'config/AWRE/arm9/relocs.txt').read_text()
    for name,base,count in [('power_effect_files',0x02168854,9),('power_effect_palettes',0x02168858,9)]:
        resources+=f'static const char *const {name}[]={{\n'
        for index in range(count):
            address=base+12*index
            target=re.search(fr'^from:0x{address:08x} kind:load to:0x([0-9a-f]+) module:main$',relocs,re.M)[1]
            filename=scalar('data_'+target,'main').split(b'\0')[0].decode('ascii')
            if not (ROOT/'extract/files/bmap'/filename).is_file():
                raise ValueError('Missing power effect asset '+filename)
            resources+=f'"/bmap/{filename}",\n'
        resources+='};\n'
    (out/'power_graphics.inc').write_text(resources)
    import prepare_power_transitions
    prepare_power_transitions.main()
    import prepare_results
    prepare_results.main()
if __name__=='__main__':main()
