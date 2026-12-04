/* Original service popup OBJ data. This renderer is not an activation override;
 * the independent sub-SE provider must be supplied by the audio backend. */
#include "task_runtime.h"
#include "service.h"
#include "sprite_view.h"
#include "native_audio.h"
#include "host_files.h"
#include "map_view.h"
#include "camera_state.h"
#include "unit_audio.h"
#include <stdio.h>
#include <stdlib.h>
#ifdef AWDS_NATIVE
extern u8 port_direct_data_0214a69c[256];
#define file port_direct_data_0214a69c
#else
static const u8 file[]={
#include "data/main/data_0214a69c.inc.c"
};
#endif
static u8 tiles[65536],palette[32];
static unsigned active,animation,scale,assets_ready;
static int tile_x,tile_y;
static SpriteAnim sprite;
static int begin(const ServiceCostPopupSlot *p){
 int sx=p->tileX*16+8-MAP_STATE->unk_1c4->scrollX;
 tile_x=p->tileX;tile_y=p->tileY;animation=p->zoomVariant==1?4:2;
 if(sx>=128)++animation;
 PortRetailAiSprite_Init(&sprite,file,1,30);
 PortRetailAiSprite_SetAnimation(&sprite,(int)animation);
 active=p->visible!=0;scale=512;return 1;
}
static int update(const ServiceCostPopupSlot *p){(void)p;return 1;}
static void end(void){active=0;}
int PortRetailAi_ServiceViewBind(void (*counting_sound)(int)){
 const char *root=getenv("AWDS_FILES");char path[1024];FILE *f;
 u32 File_UnpackTo(void*,const char*);
 PortRetailAiServicePresentation p={begin,update,end,counting_sound};
 if(!counting_sound)return 0;
 port_file_register(tiles,sizeof(tiles));File_UnpackTo(tiles,"/national/002");
 if(!root)root="extract/files";
 if(snprintf(path,sizeof(path),"%s/bmap/0bc",root)>=(int)sizeof(path))return 0;
 f=fopen(path,"rb");if(!f)return 0;
 {size_t n=fread(palette,1,32,f);fclose(f);if(n!=32)return 0;}
 assets_ready=!PortTask_IsHalted();
 return assets_ready && PortRetailAi_BindServicePresentation(&p);
}
/* Called once after map composition. Source ZoomSpriteTask_Update draws before
 * halving the scale toward 0x100; countdown owns the popup's lifetime. */
int PortRetailAi_ServiceViewDraw(u32 *pixels){
 if(!active)return 0;
 if(PortRetailAiSprite_Draw(pixels,&sprite,file,sizeof(file),tiles,sizeof(tiles),palette,tile_x*16+8,tile_y*16+16,scale)<0)return -1;
 PortRetailAiSprite_Advance(&sprite);
 {unsigned next=scale-(scale-256)/2;if(next-256==4)next=256;scale=next;}
 return 0;
}

static void counting_sound(int enabled){port_audio_sub(enabled?0x10005u:0xffffffffu);}
int PortRetailAi_ServiceViewInit(void){return PortRetailAi_ServiceViewBind(counting_sound);}

/* Source data_021665d0: one-frame task creation fence, camera wait,
 * InitWithSound, UpdateThenResume's 60-frame hold, then END next frame. */
static struct Held {SpriteAnim sprite;int x,y,hold;unsigned stage,scale;} held[2];
int PortRetailAi_HeldStart(int x,int y){
 if(!assets_ready)return 0;
 for(unsigned i=0;i<2;++i)if(!held[i].stage){held[i]=(struct Held){.x=x,.y=y,.stage=1,.scale=512,.hold=-1};++MAP_STATE->menuDepth;(void)port_camera_scroll_tile(x,y,0);return 1;}
 return 0;
}
int PortRetailAi_HeldReady(void){return assets_ready!=0;}
int PortRetailAi_HeldPending(void){return held[0].stage || held[1].stage;}
void PortRetailAi_HeldReset(void){for(unsigned i=0;i<2;++i)if(held[i].stage){held[i].stage=0;if(MAP_STATE->menuDepth>0)--MAP_STATE->menuDepth;}}
int PortRetailAi_HeldDraw(u32 *pixels){
 for(unsigned i=0;i<2;++i){struct Held *h=&held[i];
  if(!h->stage)continue;
  if(h->stage==1){h->stage=2;continue;}
  if(h->stage==2){
   if(port_camera_busy())continue;
   PortRetailAiSprite_Init(&h->sprite,file,1,30);
   PortRetailAiSprite_SetAnimation(&h->sprite,h->x*16+8-MAP_STATE->unk_1c4->scrollX>=128?1:0);
   port_unit_audio_effect(154);h->stage=3;
  }
  if(h->stage==4){h->stage=0;if(MAP_STATE->menuDepth>0)--MAP_STATE->menuDepth;continue;}
  if(PortRetailAiSprite_Draw(pixels,&h->sprite,file,sizeof(file),tiles,sizeof(tiles),palette,h->x*16+8,h->y*16+16,h->scale)<0)return -1;
  PortRetailAiSprite_Advance(&h->sprite);
  if(h->hold>0){if(--h->hold==0)h->stage=4;}
  else{unsigned next=h->scale-(h->scale-256)/2;if(next-256==4){h->hold=60;next=256;}h->scale=next;}
 }
 return 0;
}
