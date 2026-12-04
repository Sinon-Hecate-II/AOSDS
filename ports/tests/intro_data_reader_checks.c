/* Standalone, ROM-free test for the AWI1 runtime reader. */
#include "intro_data_reader.h"
#include <assert.h>
#include <string.h>

static void put32(FILE *f, uint32_t v) {
    for (unsigned i=0;i<4;++i) fputc((v >> (8*i)) & 255,f);
}
static void record(FILE *f, uint32_t address, const char *data, uint32_t size) {
    put32(f,address); put32(f,size); assert(fwrite(data,1,size,f)==size);
}
static void check(int mode) {
    char first[4], last[4];
    const PortIntroDataTarget targets[] = {{0x100,4,first,1},{0x120,4,last,0}};
    FILE *f=tmpfile(); assert(f);
    fwrite(mode==1?"BAD!":"AWI1",1,4,f); put32(f,3);
    record(f,0x100,mode==6?"abcd":"abc",4);
    record(f,mode==2?0x100:0x110,"skip",4);
    if(mode==3) record(f,0x130,"1234",4);
    else if(mode==4) {put32(f,0x120);put32(f,4);fputc('x',f);}
    else if(mode==7) record(f,0x120,"12",2);
    else record(f,0x120,"1234",4);
    if(mode==5) fputc('x',f);
    rewind(f); memset(first,1,4); memset(last,1,4);
    assert(port_intro_data_read(f,targets,2)==(mode==0));
    if(!mode){assert(!memcmp(first,"abc",4));assert(!memcmp(last,"1234",4));}
    else {assert(!memcmp(first,"\0\0\0\0",4));assert(!memcmp(last,"\0\0\0\0",4));}
    fclose(f);
}
static void check_relocations(void) {
    unsigned char command[8] = {3,0,0,0,0x34,0x12,0x2b,0x02};
    uintptr_t callback = (uintptr_t)0x12345678u;
#if UINTPTR_MAX > UINT32_MAX
    callback |= (uintptr_t)1 << 40;
#endif
    uint16_t op; int16_t arg; uintptr_t value;
    assert(port_intro_decode_command(command,0x022b1234,callback,&op,&arg,&value));
    assert(op==3 && arg==0 && value==callback);
    assert(!port_intro_decode_command(command,0x022b1238,callback,&op,&arg,&value));
    assert(!port_intro_decode_command(command,0,0,&op,&arg,&value));
    assert(!port_intro_decode_command(command,0x022b1234,0,&op,&arg,&value));
    command[0]=1;
    assert(!port_intro_decode_command(command,0x022b1234,callback,&op,&arg,&value));
    memset(command,0,sizeof(command)); command[0]=14; command[2]=10;
    assert(port_intro_decode_command(command,0,0,&op,&arg,&value) && op==14 && arg==10);
    command[3]=255;
    assert(!port_intro_decode_command(command,0,0,&op,&arg,&value));
    command[0]=255;
    assert(!port_intro_decode_command(command,0,0,&op,&arg,&value));
    unsigned char layer[20]={1,3,0,0,0,0x40,0,0,0,0x08,0,0,8,0x7b,0x17,2,2,0,0,0};
    uint8_t mode,bg,size; uintptr_t chars,screen;
    assert(port_intro_decode_layer(layer,0x02177b08,&mode,&bg,&chars,&screen,&size));
    assert(mode==1 && bg==3 && chars==0x4000 && screen==0x800 && size==2);
    assert(!port_intro_decode_layer(layer,0x02178b08,&mode,&bg,&chars,&screen,&size));
    layer[1]=4;
    assert(!port_intro_decode_layer(layer,0x02177b08,&mode,&bg,&chars,&screen,&size));
    layer[1]=3;layer[16]=4;
    assert(!port_intro_decode_layer(layer,0x02177b08,&mode,&bg,&chars,&screen,&size));
}
int main(void) {for(int i=0;i<8;++i) check(i); check_relocations(); puts("AWI1 reader and relocation checks passed");return 0;}
