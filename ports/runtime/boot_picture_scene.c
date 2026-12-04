/* Resource/animation port of Ov004Task_InitButtonScene and
 * Ov004Task_RunPictureTimeline. Parent/child scheduler phase is still staged.
 * Keeps palette operations separate: a picture is darkened on load and its
 * later fade takes that already darkened palette as its snapshot. */
#include "boot_picture_scene.h"
#include "boot_assets.h"
#include "video.h"
#include "game/math.h"
#include <string.h>
typedef struct BootPictureBg {
 unsigned char tiles[24576],map[2048],palette[256];
 unsigned tile_bytes,palette_bytes;
} BootPictureBg;
static BootPictureBg main_bg,other_bg,photos[4];
static unsigned char skip_tiles[512],skip_palette[32];
static unsigned elapsed;
static int ready,active;
static int load_bg(BootPictureBg *bg,const char *tiles,unsigned tile_bytes,const char *map,const char *palette,unsigned palette_bytes){
 bg->tile_bytes=tile_bytes;bg->palette_bytes=palette_bytes;
 return port_boot_read_resource(tiles,bg->tiles,tile_bytes,1) || port_boot_read_resource(map,bg->map,sizeof(bg->map),1) || port_boot_read_resource(palette,bg->palette,palette_bytes,0);
}
void Palette_Darken(u16 *palettes,int firstSlot,int slotCount,int level);
static int draw_bg(const BootPictureBg *bg,unsigned scroll,unsigned first_dark,unsigned fade,uint32_t *out){
 u16 palette[128];
 memcpy(palette,bg->palette,bg->palette_bytes);
 Palette_Darken(palette,0,(int)bg->palette_bytes/32,(int)first_dark);Palette_Darken(palette,0,(int)bg->palette_bytes/32,(int)fade);
 return port_text_bg(bg->tiles,bg->tile_bytes,bg->map,sizeof(bg->map),(const unsigned char *)palette,bg->palette_bytes,4,32,32,0,scroll,out);
}
static unsigned clamp(unsigned value,unsigned limit){return value>limit?limit:value;}
static uint32_t shade(uint32_t c,unsigned dark){
 unsigned r=c>>19&31,g=c>>11&31,b=c>>3&31;
 r-=r*dark/16;g-=g*dark/16;b-=b*dark/16;
 return 0xff000000|((r<<3|r>>2)<<16)|((g<<3|g>>2)<<8)|(b<<3|b>>2);
}
void port_boot_picture_close(void){elapsed=0;ready=active=0;}
int port_boot_picture_begin(void){
 static const char *const names[4][3]={{"082","084","083"},{"085","087","086"},{"088","08a","089"},{"08b","08d","08c"}};
 unsigned i;uint32_t check[256*192];
 port_boot_picture_close();
 if(load_bg(&main_bg,"06f",17408,"073","070",32) || load_bg(&other_bg,"0b7",8192,"0b9","0b8",32) || port_boot_read_resource("0b5",skip_tiles,sizeof(skip_tiles),1) || port_boot_read_resource("0b6",skip_palette,sizeof(skip_palette),0))return -1;
 for(i=0;i<4;++i)if(load_bg(&photos[i],names[i][0],24576,names[i][1],names[i][2],256) || draw_bg(&photos[i],0,0,0,check))return -1;
 if(draw_bg(&main_bg,0,0,0,check) || draw_bg(&other_bg,0,0,0,check))return -1;
 ready=active=1;return 0;
}
unsigned port_boot_picture_frame(void){return elapsed;}
int port_boot_picture_active(void){return active;}
void port_boot_picture_tick(void){if(active && ++elapsed>=223)active=0;}
int port_boot_picture_skip(unsigned confirm_pressed,unsigned touch_pressed){
 if(!active || !(confirm_pressed || touch_pressed))return 0;
 active=0;return 1;
}
int port_boot_picture_draw(uint32_t *pixels,int upper){
 static const unsigned cues[]={108,136,164,192};
 uint32_t layer[256*192];unsigned i,at=elapsed,fade;
 if(!ready || !pixels)return -1;
 for(i=0;i<256*192;++i)pixels[i]=0xff000000;
 if(upper){
  unsigned x,y;fade=(unsigned)-Math_Ease(0,-16,0,(int)clamp(at,32),32);
  if(draw_bg(&other_bg,0,0,0,pixels))return -1;
  /* Original button 253: (224,160), 32x32, tile 0, palette 0,
   * one 4bpp 1D OBJ cell. It sets the shared intro skip latch. */
  for(y=0;y<32;++y)for(x=0;x<32;++x){unsigned p=(y/8*4+x/8)*32+(y&7)*4+(x&7)/2,index=skip_tiles[p]>>((x&1)*4)&15;
   if(index){unsigned v=skip_palette[index*2]|skip_palette[index*2+1]<<8;pixels[(y+160)*256+x+224]=0xff000000|((v&31)<<19)|((v>>5&31)<<11)|((v>>10&31)<<3);}
  }
  for(i=0;i<256*192;++i)pixels[i]=shade(pixels[i],fade);
  return 0;
 }
 for(i=4;i>0;--i)if(at>=cues[i-1])break;
 if(i){unsigned age=at-cues[i-1];fade=age<10?0:(unsigned)Math_Ease(0,4,16,(int)clamp(age-10,16),16);
  if(draw_bg(&photos[i-1],0,4,fade,pixels))return -1;
 }
 fade=at<30?(unsigned)Math_Ease(0,16,0,(int)at,30):at>=190?(unsigned)Math_Ease(0,0,16,(int)clamp(at-190,28),28):0;
 if(draw_bg(&main_bg,(unsigned)Math_Ease(0,0,-48,(int)clamp(at,220),220),0,fade,layer))return -1;
 for(i=0;i<256*192;++i){if(layer[i])pixels[i]=layer[i];else if(!pixels[i])pixels[i]=0xff000000;}
 return 0;
}
