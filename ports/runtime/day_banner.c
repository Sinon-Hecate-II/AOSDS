/* Original day banner callbacks, native bounded BG/OBJ transport. */
#include "day_banner.h"
#include "task_runtime.h"
#include "game/day_banner_task.h"
#include "game/math.h"
#include "game/keypad.h"
#include "game/screen.h"
#include "video.h"
#include "native_battle_art.h"
#include <stdlib.h>
#include <string.h>
typedef struct {int bgScrollX[4],bgScrollY[4],layer0Bg,blendMode,blendEva,blendEvb,blendEvy;} NativeDayGfx;
static NativeDayGfx gfx,*day_gfx=&gfx;
static DayBannerTask task;
static unsigned enabled,stage,army,last_keys,swallow;
static u8 map[4096],palette[512];static const u8 *tiles;static unsigned tile_size;
static s16 matrices[32][4];
typedef struct {const u16 *cells;int x,y;unsigned base;} DayDraw;
static DayDraw queue[8];static unsigned count;
static u32 overlay[256*192];
static void NativeDay_Next(DayBannerTask *t){(void)t;++stage;}
static void NativeDay_Refresh(void);
static void NativeDay_Queue(int list,int x,int y,const void *cells,int base,int tile){(void)list;if(count>=8){port_task_fault("day OBJ queue exhausted");return;}queue[count++]=(DayDraw){cells,x,y,(unsigned)(base+tile)};}
static void NativeDay_QueueAt(int list,int x,int y,const void *cells,int base,int tile){NativeDay_Queue(list,x&511,y&255,cells,base,tile);}
static void NativeDay_Affine(int slot,int a,int b,int c,int d){if(slot<0 || slot>=32){port_task_fault("day affine slot invalid");return;}matrices[slot][0]=a;matrices[slot][1]=b;matrices[slot][2]=c;matrices[slot][3]=d;}
static const u8 *day_allied_tiles,*day_black_tiles,*day_obj;
static size_t day_allied_size,day_black_size,day_obj_size;
static u8 day_allied_map[4096],day_black_map[4096],day_palettes[160];
static u16 DayCells[4];
static unsigned day_u32(const u8 *b){return (u32)b[0]|(u32)b[1]<<8|(u32)b[2]<<16|(u32)b[3]<<24;}
int port_native_day_load(void){
 static u8 *storage;if(storage)return 1;
 size_t size;u8 *raw=port_battle_art_alloc("day.bin","AWD1",1024*1024,&size);if(!raw)return 0;
 const size_t fixed=12+sizeof(day_allied_map)+sizeof(day_black_map)+sizeof(day_palettes)+sizeof(DayCells);
 if(size<fixed){free(raw);return 0;}
 day_allied_size=day_u32(raw);day_black_size=day_u32(raw+4);day_obj_size=day_u32(raw+8);
 if(!day_allied_size||!day_black_size||!day_obj_size||day_allied_size>size-fixed||day_black_size>size-fixed-day_allied_size||day_obj_size!=size-fixed-day_allied_size-day_black_size){free(raw);return 0;}
 size_t at=12;
#define DAY_TAKE(a) memcpy(a,raw+at,sizeof(a));at+=sizeof(a)
 DAY_TAKE(day_allied_map);DAY_TAKE(day_black_map);DAY_TAKE(day_palettes);DAY_TAKE(DayCells);
#undef DAY_TAKE
 day_allied_tiles=raw+at;day_black_tiles=day_allied_tiles+day_allied_size;day_obj=day_black_tiles+day_black_size;storage=raw;return 1;
}
#include "native-battle/day_banner.inc"
static void NativeDay_Refresh(void){
 memcpy(map,army==5?day_black_map:day_allied_map,sizeof(map));int edge=gfx.bgScrollY[0];if(edge<0)edge=0;
 unsigned first=(unsigned)edge/8;int bottom=(gfx.bgScrollY[0]+199)&~7;if(bottom>256)bottom=256;if(bottom<0)bottom=0;unsigned last=(unsigned)bottom/8;
 for(unsigned y=0;y<32;++y)if(y<first || y>=last)memset(map+y*64,0,64);
}
static u32 colour(unsigned ink){unsigned c=day_palettes[(army-1)*32+ink*2]|day_palettes[(army-1)*32+ink*2+1]<<8;return 0xff000000|((c&31)*255/31<<16)|(((c>>5)&31)*255/31<<8)|((c>>10)&31)*255/31;}
void port_day_banner_reset(void){stage=count=last_keys=swallow=0;}
void port_day_banner_enable(int value){enabled=value!=0;port_day_banner_reset();}
int port_day_banner_active(void){return enabled && stage>0 && stage<4;}
unsigned port_day_banner_stage(void){return stage;}
void port_day_banner_start(void){
 port_day_banner_reset();if(!enabled)return;army=MAP_STATE->players[MAP_STATE->currentPlayer].armyColour;if(army<1 || army>5){port_task_fault("day banner army invalid");return;}
 memset(&task,0,sizeof(task));memset(&gfx,0,sizeof(gfx));memset(palette,0,sizeof(palette));memcpy(palette+32,day_palettes+(army-1)*32,32);tiles=army==5?day_black_tiles:day_allied_tiles;tile_size=army==5?day_black_size:day_allied_size;stage=1;NativeDay_Init(&task);
}
int port_day_banner_input(unsigned keys){unsigned pressed=keys&~last_keys;last_keys=keys;if(swallow){if(!keys)swallow=0;return 1;}int consumed=port_day_banner_active();if(consumed && (pressed&(PAD_BUTTON_A|PAD_BUTTON_B|PAD_BUTTON_START))){stage=count=0;swallow=1;}return consumed;}
static int raster(u32 *pixels,const DayDraw *q){
 static const unsigned widths[3][4]={{8,16,32,64},{16,32,32,64},{8,8,16,32}},heights[3][4]={{8,16,32,64},{8,8,16,32},{16,32,32,64}};
 const u16 *c=q->cells;unsigned n=*c++;
 for(unsigned i=0;i<n;++i,c+=3){unsigned a=((c[0]|q->y)&0xff00)|((c[0]+q->y)&255),b=((c[1]|q->x)&0xfe00)|((c[1]+q->x)&511),base=(c[2]+q->base)&1023,shape=a>>14,size=b>>14,affine=a&256,matrix=(b>>9)&31;
  if(shape>=3 || base<404)return -1;
  unsigned w=widths[shape][size],h=heights[shape][size],bw=affine && (a&512)?w*2:w,bh=affine && (a&512)?h*2:h;int x=b&511,y=a&255;if(x>=256)x-=512;if(y>=192)y-=256;
  for(unsigned yy=0;yy<bh;++yy)for(unsigned xx=0;xx<bw;++xx){int sx=xx,sy=yy,px=x+sx,py=y+sy;if(px<0 || py<0 || px>=256 || py>=192)continue;
   if(affine){int dx=sx-(int)bw/2,dy=sy-(int)bh/2;const s16 *m=matrices[matrix];sx=((m[0]*dx+m[1]*dy)>>8)+(int)w/2;sy=((m[2]*dx+m[3]*dy)>>8)+(int)h/2;}
   else {if(b&0x1000)sx=w-1-sx;if(b&0x2000)sy=h-1-sy;}
   if(sx<0 || sy<0 || sx>=(int)w || sy>=(int)h)continue;
   unsigned at=(base-404+(unsigned)sy/8*(w/8)+(unsigned)sx/8)*32+((unsigned)sy&7)*4+((unsigned)sx&7)/2;if(at>=day_obj_size)return -1;unsigned ink=day_obj[at]>>((sx&1)*4)&15;if(ink)pixels[py*256+px]=colour(ink);
  }
 }
 return 0;
}
int port_day_banner_draw(u32 *pixels){
 if(!port_day_banner_active())return 0;
 count=0;
 if(stage==1)NativeDay_Open(&task);else if(stage==2)NativeDay_Hold(&task);else NativeDay_Close(&task);
 if(port_text_bg(tiles,tile_size,map,sizeof(map),palette,sizeof(palette),4,64,32,(unsigned)gfx.bgScrollX[0]&511,(unsigned)gfx.bgScrollY[0]&255,overlay))return -1;
 unsigned a=(unsigned)gfx.blendEva,b=(unsigned)gfx.blendEvb;
 for(unsigned i=0;i<256*192;++i)if(overlay[i]){u32 p=pixels[i],q=overlay[i];unsigned r=((p>>16&255)*b+(q>>16&255)*a)/16,g=((p>>8&255)*b+(q>>8&255)*a)/16,v=((p&255)*b+(q&255)*a)/16;pixels[i]=0xff000000|(r<<16)|(g<<8)|v;}
 for(unsigned i=0;i<count;++i)if(raster(pixels,&queue[i])){port_task_fault("day banner OBJ raster failed");return -1;}
 return 0;
}
