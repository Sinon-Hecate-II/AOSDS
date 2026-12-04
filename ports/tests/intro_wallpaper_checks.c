/* ROM-free checks of the intro wallpaper container parser. */
#include "video.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static size_t literal(uint8_t *out, size_t n) {
    size_t at=4;
    out[0]=0x10; out[1]=n&255; out[2]=(n>>8)&255; out[3]=(n>>16)&255;
    for(size_t i=0;i<n;) {
        out[at++]=0;
        for(unsigned j=0;j<8 && i<n;++j,++i) out[at++]=(uint8_t)i;
    }
    while(at%4) out[at++]=0;
    return at;
}
int main(void) {
    uint8_t data[6000]={0}, scratch[4096]; size_t m,p;
    size_t map=literal(data,64), pal=map+literal(data+map,4096), len=pal+512;
    assert(!port_wallpaper_offsets(data,len,scratch,sizeof scratch,&m,&p));
    assert(m==map && p==pal);
    assert(port_wallpaper_offsets(data,len-1,scratch,sizeof scratch,&m,&p));
    assert(m==0 && p==0);
    assert(port_wallpaper_offsets(data,map-1,scratch,sizeof scratch,&m,&p));
    assert(port_wallpaper_offsets(data,len,scratch,63,&m,&p));
    data[map]=0; assert(port_wallpaper_offsets(data,len,scratch,sizeof scratch,&m,&p));
    data[map]=0x10; data[map+2]=0; assert(port_wallpaper_offsets(data,len,scratch,sizeof scratch,&m,&p));
    data[0]=0; assert(port_wallpaper_offsets(data,len,scratch,sizeof scratch,&m,&p));
    puts("Intro wallpaper parser: 7 checks passed"); return 0;
}
