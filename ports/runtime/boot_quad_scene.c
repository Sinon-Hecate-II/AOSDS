/* OV004 fourth scene: source picture/quad timeline and affine background.
 * Software texture sampling, not a claim of GX rasterizer/frame parity. */
#include "boot_quad_scene.h"
#include "boot_assets.h"
#include "video.h"
#include "game/math.h"
#include "game/affine_params.h"
#include <string.h>
typedef struct QuadBg {unsigned char tiles[24576],map[2048],palette[256];unsigned ts,ps;} QuadBg;
static QuadBg title,photos[4];
static unsigned char affine_tiles[16384],affine_map[2048],palette[32],textures[2][16384],texture_palette[32];
static unsigned elapsed;static int ready,active;
void Palette_Darken(u16 *,int,int,int);
static int load_bg(QuadBg *bg,const char *t,unsigned ts,const char *m,const char *p,unsigned ps){bg->ts=ts;bg->ps=ps;return port_boot_read_resource(t,bg->tiles,ts,1) || port_boot_read_resource(m,bg->map,sizeof(bg->map),1) || port_boot_read_resource(p,bg->palette,ps,0);}
static unsigned limit(unsigned n,unsigned maximum){return n>maximum?maximum:n;}
static uint32_t rgb(unsigned v){unsigned r=v&31,g=v>>5&31,b=v>>10&31;return 0xff000000|((r<<3|r>>2)<<16)|((g<<3|g>>2)<<8)|(b<<3|b>>2);}
static int draw_bg(QuadBg *bg,unsigned scroll,unsigned dark,uint32_t *out){u16 pal[128];memcpy(pal,bg->palette,bg->ps);Palette_Darken(pal,0,(int)bg->ps/32,(int)dark);return port_text_bg(bg->tiles,bg->ts,bg->map,sizeof(bg->map),(unsigned char *)pal,bg->ps,4,32,32,0,scroll,out);}
void port_boot_quad_close(void){elapsed=0;ready=active=0;}
int port_boot_quad_begin(void){
 static const char *const names[4][3]={{"082","084","083"},{"085","087","086"},{"088","08a","089"},{"08b","08d","08c"}};
 unsigned i;uint32_t check[256*192];port_boot_quad_close();
 if(load_bg(&title,"06f",17408,"074","070",32) || port_boot_read_resource("075",affine_tiles,sizeof(affine_tiles),1) || port_boot_read_resource("076",affine_map,sizeof(affine_map),1) || port_boot_read_resource("070",palette,sizeof(palette),0) || port_boot_read_resource("0a6",textures[0],sizeof(textures[0]),1) || port_boot_read_resource("0a7",textures[1],sizeof(textures[1]),1) || port_boot_read_resource("0a8",texture_palette,sizeof(texture_palette),0))return -1;
 for(i=0;i<4;++i)if(load_bg(&photos[i],names[i][0],24576,names[i][1],names[i][2],256) || draw_bg(&photos[i],0,0,check))return -1;
 for(i=0;i<sizeof(affine_tiles);++i)if(affine_tiles[i]>=16)return -1;
 if(draw_bg(&title,0,0,check))return -1;
 ready=active=1;return 0;
}
unsigned port_boot_quad_frame(void){return elapsed;}
int port_boot_quad_active(void){return active;}
void port_boot_quad_tick(void){if(active && ++elapsed>=223)active=0;}
int port_boot_quad_skip(unsigned confirm,unsigned touch){if(!active || !(confirm || touch))return 0;active=0;return 1;}
static void draw_affine(uint32_t *out,int scale){
 AffineParams params={128,96,128,96,(s16)scale,(s16)scale,0};BgAffine matrix;unsigned x,y;
 BgAffine_FromParams(&params,&matrix);
 for(y=0;y<192;++y)for(x=0;x<256;++x){int sx=(matrix.x+matrix.pa*(int)x+matrix.pb*(int)y)>>8,sy=(matrix.y+matrix.pc*(int)x+matrix.pd*(int)y)>>8;unsigned index;
  if(sx<0 || sy<0 || sx>=256 || sy>=256)continue;
  index=affine_tiles[affine_map[sy/8*32+sx/8]*64+(sy&7)*8+(sx&7)];
  if(index)out[y*256+x]=rgb(palette[index*2]|palette[index*2+1]<<8);
 }
}
static void draw_quad(uint32_t *out,unsigned id,int origin_x,int origin_y){
 unsigned x,y;
 /* Source eye (0,0,-166), up (0,-4096,0), FOV sin=0x800,
  * cos=0xddb: world +X/+Y map to display right/down. Both quads z=0.
  * Inverse project pixel centres; 4bpp linear texture, index 0 transparent. */
 const int focal=96*0xddb,denom=166*0x800;
 for(y=0;y<192;++y)for(x=0;x<256;++x){int u=((int)x-128)*denom/focal-origin_x,v=((int)y-96)*denom/focal-origin_y;unsigned index,p;
  if(u<0 || v<0 || u>=256 || v>=128)continue;
  p=(unsigned)v*128+(unsigned)u/2;index=textures[id][p]>>((u&1)*4)&15;
  if(index)out[y*256+x]=rgb(texture_palette[index*2]|texture_palette[index*2+1]<<8);
 }
}
int port_boot_quad_draw(uint32_t *out){
 unsigned i,t=elapsed,white=0;int error=0;
 if(!ready || !out)return -1;
 for(i=0;i<256*192;++i)out[i]=0xff000000;
 if(t<106){unsigned dark=t<30?(unsigned)Math_Ease(0,16,0,(int)t,30):t>=82?(unsigned)Math_Ease(0,0,16,(int)(t-82),24):0;error=draw_bg(&title,(unsigned)Math_Ease(0,0,32,(int)t,106),dark,out);}
 else if(t<122){draw_affine(out,Math_Ease(0,336,256,(int)limit(t-106,16),16));white=(unsigned)Math_Ease(0,16,0,(int)limit(t-106,13),13);}
 else if(t<130)error=draw_bg(&photos[0],0,0,out);
 else if(t<136)draw_quad(out,0,-104,-90);
 else if(t<142)error=draw_bg(&photos[1],0,0,out);
 else if(t<150)draw_quad(out,1,-152,0);
 else if(t<158)error=draw_bg(&photos[2],0,0,out);
 else if(t<170)error=draw_bg(&photos[3],0,0,out);
 else {draw_affine(out,Math_Ease(0,256,128,(int)limit(t-170,54),54));if(t>=200)white=(unsigned)Math_Ease(0,0,16,(int)limit(t-200,23),23);}
 for(i=0;i<256*192;++i){unsigned c=out[i],r=c>>19&31,g=c>>11&31,b=c>>3&31;if(!c){r=g=b=0;}r+=(31-r)*white/16;g+=(31-g)*white/16;b+=(31-b)*white/16;out[i]=rgb(r|g<<5|b<<10);}
 return error;
}
