/* OV004 startup scenes 1 and 2. Resource associations come from
 * Ov004Task_InitLayer1SceneDark/InitLayer1BothScreensDark. Fade levels use
 * the same integer Math_Ease as BrightnessFade_Update. Native task scheduling
 * and the remaining eight scenes are not implemented by this component. */
#include "boot_logos.h"
#include "boot_assets.h"
#include "video.h"
#include "game/math.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint32_t pictures[3][256*192];
static unsigned scene, phase, frame;
static int ready;
/* Engine 0 is main, engine 1 is other. Intro display routing is in boot_display.c. */
static int picture(unsigned id,const char *tiles_name,size_t tile_size,const char *map_name,const char *palette_name,size_t palette_size){
 unsigned char tiles[17408],map[2048],palette[64];unsigned i;
 if(port_boot_read_resource(tiles_name,tiles,tile_size,1) || port_boot_read_resource(map_name,map,sizeof(map),1) || port_boot_read_resource(palette_name,palette,palette_size,0))return -1;
 if(port_text_bg(tiles,tile_size,map,sizeof(map),palette,palette_size,4,32,32,0,0,pictures[id]))return -1;
 for(i=0;i<256*192;++i)if(!pictures[id][i])pictures[id][i]=0xff000000;
 return 0;
}
void port_boot_logos_close(void){scene=phase=frame=0;ready=0;}
int port_boot_logos_begin(void){
 port_boot_logos_close();
 if(picture(0,"06c",2048,"06e","06d",64) || picture(1,"06f",17408,"071","070",32) || picture(2,"06f",17408,"072","070",32))return -1;
 ready=1;scene=1;return 0;
}
unsigned port_boot_logos_scene(void){return scene;}
void port_boot_logos_tick(void){
 unsigned duration;
 if(!ready || scene>2)return;
 duration=phase==1?60:phase==0?30:scene==1?30:50;
 if(frame<duration){++frame;return;}
 frame=0;
 if(++phase==3){phase=0;++scene;}
}
int port_boot_logos_skip(unsigned confirm_pressed,unsigned touch_pressed){
 /* RunSceneSequence checks skip while waiting for scene 2, not scene 1. */
 if(!ready || scene!=2 || !(confirm_pressed || touch_pressed))return 0;
 scene=3;phase=frame=0;return 1;
}
int port_boot_logos_draw(uint32_t *pixels,int upper){
 unsigned i,index;int level;
 if(!pixels || !ready)return -1;
 if(scene>2 || (scene==1 && upper)){for(i=0;i<256*192;++i)pixels[i]=0xff000000;return 0;}
 index=scene==1?0:upper?2:1;
 level=phase==0?Math_Ease(0,-16,0,(int)frame,30):phase==1?0:Math_Ease(0,0,-16,(int)frame,scene==1?30:50);
 for(i=0;i<256*192;++i){uint32_t c=pictures[index][i];unsigned r=(c>>19)&31,g=(c>>11)&31,b=(c>>3)&31,dark=(unsigned)-level;
  r-=r*dark/16;g-=g*dark/16;b-=b*dark/16;
  pixels[i]=0xff000000|(((r<<3)|(r>>2))<<16)|(((g<<3)|(g>>2))<<8)|((b<<3)|(b>>2));
 }
 return 0;
}
