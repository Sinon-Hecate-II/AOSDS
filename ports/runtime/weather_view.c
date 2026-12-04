#include "native_battle_art.h"
/* Original precipitation art/OAM/speeds; deterministic cosmetic placement.
 * Analytic clock sampling keeps repeat/HD draws from consuming game RNG. */
#include "task_runtime.h"
#include "weather_view.h"
#include "host_files.h"
#include "game/weather.h"
static u8 images[3][1024], bird_tiles[256];
static const u16 *const speeds = art_gWeatherParticleSpeeds_u16;
static const u16 (*const snow)[4] = art_gWeatherSnowSprites_u16_4;
static const u16 (*const rain)[4] = art_gWeatherRainSprites_u16_4;
static const u16 *const sand = art_gWeatherSandSprite_u16;
/* ObjGfx_LoadLanguageTiles loads data_02139208+0x40 into OBJ row one. */
static const u32 *const palette = art_data_02139248_u32;
static unsigned changed,bird_changed;
unsigned port_weather_bird_pixels(void){return bird_changed;}
unsigned port_weather_pixels(void){return changed;}
int port_weather_init(void){
 unsigned i;u32 File_UnpackTo(void *,const char *);static const char *files[]={"/bmap/0b0","/bmap/0b1","/bmap/0b2"};
 for(i=0;i<3;++i){port_file_register(images[i],sizeof(images[i]));if(!File_UnpackTo(images[i],files[i]))return -1;}
 port_file_register(bird_tiles,sizeof(bird_tiles));
 if(File_UnpackTo(bird_tiles,"/bmap/0b3")!=sizeof(bird_tiles))return -1;
 return PortTask_IsHalted()?-1:0;
}
static unsigned seed(unsigned v){v^=v>>16;v*=0x7feb352d;v^=v>>15;v*=0x846ca68b;return v^(v>>16);}
/* The original names these WeatherClouds, but /bmap/0b3 contains four
 * 8x16 flying bird poses (bird and shadow). gWeatherCloudAnim (0x0213f0e4) queues one
 * vertical OAM cell at (-8,-8); durations are 8,6,8,10,75 with a
 * long glide on pose 2. SpriteFile_GetCells treats the boundary frame
 * as belonging to the preceding pose. gWeatherCloudSpeeds (0x021393d0)
 * supplies signed 8.8 velocities. Match the original wrap and cull rules.
 * Use cosmetic seeds instead of consuming battle RNG, as for precipitation.
 */
static unsigned bird_pose(unsigned age){
 static const unsigned end[]={8,14,22,32,107};
 static const unsigned pose[]={0,1,2,3,2};
 age%=107;
 for(unsigned i=0;i<5;++i)if(age<=end[i])return pose[i];
 return 2;
}
void port_weather_draw_birds(u32 *pixels,unsigned scale,int scroll_x,int scroll_y){
 static const int velocity[4][2]={{48,-80},{96,-32},{64,-112},{128,-32}};
 unsigned frame,maskx,masky;
 int MainLoop_GetFrameCount(void);
 bird_changed=0;
 if(!scale || MAP_STATE->unk_1c4->weather!=WEATHER_CLEAR ||
    (MAP_STATE->unk_1c4->tileset&0x7f) || MAP_STATE->gameMode==GAME_MODE_DESIGN_ROOM)return;
 frame=(unsigned)MainLoop_GetFrameCount();
 maskx=MAP_STATE->unk_1c4->mapWidth>32?1023:511;
 masky=MAP_STATE->unk_1c4->mapHeight>32?1023:511;
 /* The original queues at the head of its OAM list; draw in ascending
  * order so later birds have the same priority when they overlap. */
 for(unsigned i=0;i<4;++i){
  unsigned h=seed(0xb17d0000u+i+MAP_STATE->unk_1c4->mapId*97u+((unsigned)data_027c0284<<16));
  unsigned h2=seed(h^0x91a2b3c4u),initialx=MAP_STATE->unk_1c4->mapWidth>=32?1023:511,initialy=MAP_STATE->unk_1c4->mapHeight>=32?1023:511;
  unsigned fx=((h&initialx)<<8)+(unsigned)velocity[i][0]*frame;
  unsigned fy=(((h>>16)&initialy)<<8)+(unsigned)velocity[i][1]*frame;
  int px=(int)((fx>>8)&maskx)-scroll_x,py=(int)((fy>>8)&masky)-scroll_y;
  if(px<0 || px>255 || py<0 || py>255)continue;
  unsigned pose=bird_pose(h2%255+frame);
  px-=8;py-=8;
  /* OAM wraps Y at 256. Negative offsets at the top still clip normally. */
  if(py>=192)py-=256;
  for(unsigned y=0;y<16*scale;++y)for(unsigned x=0;x<8*scale;++x){
   unsigned sx=x/scale,sy=y/scale,off=pose*64+(sy/8)*32+(sy&7)*4+sx/2;
   unsigned ink=(bird_tiles[off]>>((sx&1)*4))&15;
   int dx=px*(int)scale+(int)x,dy=py*(int)scale+(int)y;
   if(!ink || dx<0 || dy<0 || dx>=(int)(256*scale) || dy>=(int)(192*scale))continue;
   unsigned c=(palette[ink/2]>>((ink&1)*16))&65535,r=c&31,g=(c>>5)&31,b=(c>>10)&31;
   pixels[dy*256*scale+dx]=0xff000000|(((r<<3)|(r>>2))<<16)|(((g<<3)|(g>>2))<<8)|((b<<3)|(b>>2));
   ++bird_changed;
  }
 }
}
void port_weather_draw(u32 *pixels,unsigned scale,int scroll_x,int scroll_y){
 static const unsigned sizes[3][4][2]={{{8,8},{16,16},{32,32},{64,64}},{{16,8},{32,8},{32,16},{64,32}},{{8,16},{8,32},{16,32},{32,64}}};
 unsigned weather=MAP_STATE->unk_1c4->weather,frame,i,start;int MainLoop_GetFrameCount(void);
 changed=0;port_weather_draw_birds(pixels,scale,scroll_x,scroll_y);
 if(weather<WEATHER_SNOW || weather>WEATHER_SAND || !scale)return;
 frame=(unsigned)MainLoop_GetFrameCount();start=(frame&1)*16;
 for(i=start;i<start+16;++i){unsigned row=(i%16)*3,sp=speeds[row+2],vx=speeds[row],vy=speeds[row+1],at_seed=seed(i+MAP_STATE->unk_1c4->mapId*97),shape,size,w,h,x,y;int px,py;const u16 *obj=weather==WEATHER_SNOW?snow[sp]:weather==WEATHER_RAIN?rain[sp]:sand;
  if(weather==WEATHER_RAIN){vx*=3;vy*=8;}else if(weather==WEATHER_SAND)vx*=20;
  px=((((at_seed&65535)+vx*frame)&65535)>>8)-scroll_x;py=(((((at_seed>>16)&65535)+vy*frame)&65535)>>8)-scroll_y;
  px&=255;py&=255;if(weather==WEATHER_SAND)px-=16;
  shape=obj[1]>>14;size=obj[2]>>14;if(shape>2)continue;w=sizes[shape][size][0];h=sizes[shape][size][1];
  for(y=0;y<h*scale;++y)for(x=0;x<w*scale;++x){unsigned sx=x/scale,sy=y/scale,off=(obj[3]&1023)*32+((sy/8)*(w/8)+sx/8)*32+(sy&7)*4+(sx&7)/2,ink,c,r,g,b;int dx=px*(int)scale+(int)x,dy=py*(int)scale+(int)y;
   if(off>=sizeof(images[0]) || dx<0 || dy<0 || dx>=(int)(256*scale) || dy>=(int)(192*scale))continue;
   ink=images[weather-1][off]>>((sx&1)*4)&15;if(!ink)continue;
   c=(palette[ink/2]>>((ink&1)*16))&65535;r=c&31;g=(c>>5)&31;b=(c>>10)&31;
   pixels[dy*256*scale+dx]=0xff000000|(((r<<3)|(r>>2))<<16)|(((g<<3)|(g>>2))<<8)|((b<<3)|(b>>2));++changed;
  }
 }
}
