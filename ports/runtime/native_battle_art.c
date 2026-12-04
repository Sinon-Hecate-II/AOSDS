#include "native_battle_art.h"
#include "native_data.h"
#include "native-battle/cutscene_data.h"
#include <string.h>
#include <stdlib.h>

char land_tiles[4][10],land_flat[4][10],land_pal[4][10],land_bg_pal[4][10];
u8 land_owner_palettes[4][96];
u32 port_unit_sounds[27][6];
u8 port_unit_cue_lengths[12];
uint8_t port_battle_data[PORT_BATTLE_DATA_SIZE];

int port_battle_art_read(const char *name,const char magic[4],void *dest,size_t size)
{
    FILE *file=port_native_data_open(name);
    if(!file) return 0;
    u8 header[16];
    int ok=fread(header,1,16,file)==16 && !memcmp(header,magic,4);
    if(ok){
        uint32_t length=0; uint64_t checksum=0;
        for(unsigned i=0;i<4;i++)length|=(uint32_t)header[4+i]<<(8*i);
        for(unsigned i=0;i<8;i++)checksum|=(uint64_t)header[8+i]<<(8*i);
        ok=length==size && fread(dest,1,size,file)==size && fgetc(file)==EOF && !ferror(file) && port_native_checksum(dest,size)==checksum;
    }
    fclose(file);
    if(!ok)fprintf(stderr,"Native data: %s has incorrect format, size (expected %zu payload bytes) or checksum.\n",name,size);
    return ok;
}

FactoryPicture factory_pictures[27][5];
_Static_assert(sizeof(FactoryPicture)==192,"factory picture layout");
FactoryIcon factory_icons[336];
char move_files[27][6][32];
u16 port_unit_map_sounds[27],port_unit_map_cargo_sounds[27];
s16 port_unit_map_steps[27];
u8 info_production_frame[0x364],info_small_font[0x800];
u8 factory_icon_palettes[6][32],factory_targets[27][64],factory_move_icons[28];

u8 *port_battle_art_alloc(const char *name,const char magic[4],size_t limit,size_t *size)
{
    FILE *file=port_native_data_open(name);
    if(!file)return NULL;
    u8 header[16];uint32_t length=0;uint64_t checksum=0;u8 *data=NULL;
    if(fread(header,1,16,file)==16 && !memcmp(header,magic,4)){
        for(unsigned i=0;i<4;i++)length|=(uint32_t)header[4+i]<<(8*i);
        for(unsigned i=0;i<8;i++)checksum|=(uint64_t)header[8+i]<<(8*i);
        if(length && length<=limit && (data=malloc(length))){
            if(fread(data,1,length,file)!=length || fgetc(file)!=EOF || ferror(file) || port_native_checksum(data,length)!=checksum){free(data);data=NULL;}
        }
    }
    fclose(file);if(data)*size=length;else fprintf(stderr,"Native data: %s has incorrect format, size or checksum.\n",name);return data;
}
static unsigned half(const u8 *p){return p[0]|p[1]<<8;}
static int factory_load(void)
{
    static u8 *storage;
    if(storage)return 1;
    size_t size;u8 *data=port_battle_art_alloc("factory.bin","AWF1",2*1024*1024,&size);
    if(!data)return 0;
    size_t pos=0;
#define TAKE(a) do {if(sizeof(a)>size-pos)goto invalid;memcpy(a,data+pos,sizeof(a));pos+=sizeof(a);}while(0)
    TAKE(factory_pictures);TAKE(move_files);TAKE(port_unit_map_steps);TAKE(port_unit_map_sounds);TAKE(port_unit_map_cargo_sounds);
    TAKE(info_production_frame);TAKE(info_small_font);TAKE(factory_icon_palettes);TAKE(factory_targets);TAKE(factory_move_icons);
#undef TAKE
    for(unsigned u=0;u<27;u++){
        for(unsigned a=0;a<5;a++){
            FactoryPicture *p=&factory_pictures[u][a];
            if(!memchr(p->image,0,32)||!memchr(p->palette,0,32)||p->cells[0]>21)goto invalid;
        }
        for(unsigned a=0;a<6;a++)if(!memchr(move_files[u][a],0,32))goto invalid;
        if(!memchr(factory_targets[u],7,64))goto invalid;
    }
    memset(factory_icons,0,sizeof(factory_icons));
    while(pos<size){
        if(size-pos<8)goto invalid;
        unsigned id=half(data+pos),w=half(data+pos+2),h=half(data+pos+4),bank=half(data+pos+6);pos+=8;
        if(id>=336||!w||!h||w>32||h>32||bank>=6||factory_icons[id].tiles)goto invalid;
        size_t bytes=(size_t)w*h*32;
        if(bytes>size-pos)goto invalid;
        factory_icons[id]=(FactoryIcon){w*8,h*8,bank,data+pos};pos+=bytes;
    }
    if(!factory_icons[335].tiles)goto invalid;
    storage=data;return 1;
invalid:
    fprintf(stderr,"Native data: factory.bin invalid picture, target or icon record (offset %zu of %zu).\n",pos,size);
    memset(factory_icons,0,sizeof(factory_icons));free(data);return 0;
}

#define FIELD_ART(type,name,dimensions,section,address,size) _Alignas(type) _Alignas(4) type name dimensions; _Static_assert(sizeof(name)==size,"field art layout");
#include "field_art_layout.inc"
#undef FIELD_ART
#define FIELD_ART(type,name,dimensions,section,address,size) + size
static int field_load(void)
{
    static u8 raw[0
#include "field_art_layout.inc"
    ];
#undef FIELD_ART
    if(!port_battle_art_read("field_v3.bin","AWM3",raw,sizeof(raw)))return 0;
    size_t offset=0;
#define FIELD_ART(type,name,dimensions,section,address,size) do { volatile u8 *dst=(volatile u8 *)&name; for(size_t i=0;i<size;i++)dst[i]=raw[offset+i]; offset+=size; } while(0);
#include "field_art_layout.inc"
#undef FIELD_ART
    return 1;
}

int port_native_battle_art_load(void)
{
    static int loaded;
    if(loaded)return 1;
    u8 land[4*4*10+4*96];
    static u8 battle[PORT_BATTLE_DATA_SIZE+sizeof(port_unit_sounds)+sizeof(port_unit_cue_lengths)];
    if(!port_battle_art_read("land.bin","AWL1",land,sizeof(land)) ||
       !port_battle_art_read("cutscene.bin","AWB1",battle,sizeof(battle)))return 0;
    for(unsigned i=0;i<16;i++)if(memcmp(land+i*10,"/bmap/",6) || !memchr(land+i*10+6,0,4)){fprintf(stderr,"Native data: land.bin invalid resource name %u.\n",i);return 0;}
    memcpy(land_tiles,land,40);memcpy(land_flat,land+40,40);memcpy(land_pal,land+80,40);memcpy(land_bg_pal,land+120,40);
    memcpy(land_owner_palettes,land+160,sizeof(land_owner_palettes));
    memcpy(port_battle_data,battle,sizeof(port_battle_data));
    memcpy(port_unit_sounds,battle+sizeof(port_battle_data),sizeof(port_unit_sounds));
    memcpy(port_unit_cue_lengths,battle+sizeof(port_battle_data)+sizeof(port_unit_sounds),sizeof(port_unit_cue_lengths));
    if(!port_unit_cue_lengths[0] || !memchr(port_unit_cue_lengths,0,sizeof(port_unit_cue_lengths))){fprintf(stderr,"Native data: cutscene.bin invalid sound cues.\n");return 0;}
    int port_corner_art_load(void);
    if(!factory_load()){fprintf(stderr,"Native data: factory.bin rejected.\n");return 0;}
    if(!port_corner_art_load()){fprintf(stderr,"Native data: corner.bin rejected.\n");return 0;}
    if(!field_load()){fprintf(stderr,"Native data: field_v3.bin rejected.\n");return 0;}
    loaded=1;return loaded;
}
