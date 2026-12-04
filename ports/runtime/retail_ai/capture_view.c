/* Original capture task subtree and bounded native OBJ/OAM transport. */
#include "capture_host.h"
#include "tile_effects.h"
#include "match_state.h"
BOOL PortTask_IsHalted(void);
#include "sprite_transport.h"
#include "host_files.h"
#include "map_view.h"
#include "camera_state.h"
#include "game/terrain.h"
#include "game/tile_point.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static Task root;
static SpriteAnim sprites[4];
static u8 obj[32768],palettes[1024];
#ifdef AWDS_NATIVE
extern u8 port_direct_data_02138c68[32];
#define digit_palette port_direct_data_02138c68
#else
static const u8 digit_palette[]={
#include "data/main/data_02138c68.inc.c"
};
#endif
#ifdef AWDS_NATIVE
extern u8 port_direct_data_02139fd0[2048];
#define digits port_direct_data_02139fd0
#else
static const u8 digits[]={
#include "data/main/data_02139fd0.inc.c"
};
#endif
#ifdef AWDS_NATIVE
extern u8 port_direct_data_02166310[8];
#define digit_shape port_direct_data_02166310
#else
_Alignas(2) static const u8 digit_shape[]={
#include "data/main/data_02166310.inc.c"
};
#endif
static const unsigned obj_sizes[3][4][2]={
 {{8,8},{16,16},{32,32},{64,64}},
 {{16,8},{32,8},{32,16},{64,32}},
 {{8,16},{8,32},{16,32},{32,64}}
};
typedef struct Draw {const u16 *cells;unsigned base;int x,y;} Draw;
static Draw draws[32];static unsigned draw_count,ready;
typedef struct ProjectedEffect {const u16 *cells;int x,y;} ProjectedEffect;
static ProjectedEffect projected_effects[32];
static unsigned projected_count;
static u8 effect_texture[8192],effect_palette[32];
static unsigned effect_texture_size;
static s16 matrices[32][4];
static char directory[16];
Task *PortCapture_Root(void){return &root;}
u8 *PortCapture_Obj(void){return obj;}
void Task_RunTree(Task*);
void Task_JumpToLabel(Task*,int);
Task *Task_FindByScript(void*);
void PortCapture_MenuPush(Task *task){(void)task;++MAP_STATE->menuDepth;}
void PortCapture_MenuPop(Task *task){(void)task;if(MAP_STATE->menuDepth>0)--MAP_STATE->menuDepth;}
CapturePictureTask *PortCapture_Find(const TaskScriptCmd *script){return (CapturePictureTask*)Task_FindByScript((void*)script);}
int PortCapture_Jump(Task *task,int label){Task_JumpToLabel(task,label);return 0;}
void PortCapture_ResetCount(CaptureCountTask *t){t->count=0;}
void PortCapture_StartDown(CaptureCountTask *t){t->count=18;}
void PortCapture_CountSound(Task *t){(void)t;port_unit_audio_effect(152);}
void PortCapture_FreeDone(CaptureDoneTask *t){PortCapture_FreeSprite(t->sprite);}
SpriteAnim *PortCapture_CreateSprite(const void *file,int layer,int flags){
 for(unsigned i=0;i<4;++i)if(!sprites[i].data){PortRetailAiSprite_Init(&sprites[i],file,(u16)layer,(u8)flags);return &sprites[i];}
 port_task_fault("capture sprite slots exhausted");return NULL;
}
void PortCapture_SetAnimation(void *s,int animation){PortRetailAiSprite_SetAnimation(s,animation);}
void PortCapture_FreeSprite(void *p){if(p)((SpriteAnim*)p)->data=NULL;}
int PortCapture_DrawSprite(SpriteAnim *s,int x,int y){
 if(!s || !s->data)return 0;
 if(draw_count>=32){port_task_fault("capture OBJ queue exhausted");return 0;}
 if(s->affine){PortTile_SpriteAnim_LoadAffineParams(s);x|=s->affineBase<<9;}
 draws[draw_count++]=(Draw){s->cells,s->tileBase,x,y};
 return PortRetailAiSprite_Advance(s);
}
int PortCapture_DrawMapSprite(SpriteAnim *sprite, int x, int y)
{
 /* World projection gives signed pixels. Encode just the coordinates,
  * leaving the OAM shape and affine attribute bits to the sprite. */
 if (x < -128 || x >= 384 || y < -64 || y >= 320)
  return PortRetailAiSprite_Advance(sprite);
 return PortCapture_DrawSprite(sprite,x & 511,y & 255);
}
void PortCapture_Affine(int slot,int a,int b,int c,int d){
 if(slot<0 || slot>=32){port_task_fault("capture affine slot invalid");return;}
 matrices[slot][0]=(s16)a;matrices[slot][1]=(s16)b;matrices[slot][2]=(s16)c;matrices[slot][3]=(s16)d;
}
void PortCapture_ChangeDir(const char *p){
 while(*p=='/')++p;
 if(strlen(p)>=sizeof(directory) || strstr(p,"..")){port_task_fault("capture asset directory invalid");return;}
 strcpy(directory,p);
}
static int asset_path(char *path,size_t cap,const char *name){
 const char *base=getenv("AWDS_FILES");if(!base)base="extract/files";
 if(strstr(name,"..") || strchr(name,'\\') || strchr(name,':'))return 0;
 return snprintf(path,cap,"%s/%s/%s",base,directory,name)<(int)cap;
}
void PortCapture_Unpack(void *dest,const char *name){
 char path[64];size_t offset=(u8*)dest-obj;
 u32 File_UnpackTo(void*,const char*);
 if(offset>=sizeof(obj) || snprintf(path,sizeof(path),"/%s/%s",directory,name)>=(int)sizeof(path)){port_task_fault("capture texture destination invalid");return;}
 port_file_register(dest,sizeof(obj)-offset);File_UnpackTo(dest,path);
}
void PortCapture_ReadAt(void *dest,const char *name,u32 offset,u32 size){
 char path[1024];FILE *f;
 uintptr_t p=(uintptr_t)dest,a=(uintptr_t)obj,b=(uintptr_t)palettes;
 int valid=(p>=a && p-a<=sizeof(obj) && size<=sizeof(obj)-(p-a)) || (p>=b && p-b<=sizeof(palettes) && size<=sizeof(palettes)-(p-b));
 if(!valid || !asset_path(path,sizeof(path),name)){port_task_fault("capture asset range invalid");return;}
 f=fopen(path,"rb");if(!f){port_task_fault("capture asset missing");return;}
 if(fseek(f,(long)offset,SEEK_SET) || fread(dest,1,size,f)!=size){fclose(f);port_task_fault("capture asset short read");return;}
 fclose(f);
}
void PortCapture_LoadEffectTexture(const char *image,const char *palette)
{
 char texture_path[64],palette_path[1024];
 u32 File_UnpackTo(void *,const char *);
 effect_texture_size=0;
 if(snprintf(texture_path,sizeof(texture_path),"/%s/%s",directory,image)>=(int)sizeof(texture_path) ||
    !asset_path(palette_path,sizeof(palette_path),palette)){
  port_task_fault("map effect asset path invalid");
  return;
 }
 /* The original 3D effects share one texture and palette allocation. */
 port_file_register(effect_texture,sizeof(effect_texture));
 effect_texture_size=File_UnpackTo(effect_texture,texture_path);
 FILE *file=fopen(palette_path,"rb");
 if(!file || fread(effect_palette,1,sizeof(effect_palette),file)!=sizeof(effect_palette))
  port_task_fault("map effect palette missing or invalid");
 if(file)fclose(file);
}

int PortCapture_DrawEffect(SpriteAnim *sprite,int x,int y)
{
 if(!sprite || !sprite->data)return 0;
 if(projected_count>=ARRAY_COUNT(projected_effects)){
  port_task_fault("map effect queue exhausted");
  return 0;
 }
 projected_effects[projected_count++]=(ProjectedEffect){sprite->cells,x,y};
 return PortRetailAiSprite_Advance(sprite);
}

static int raster_effect_cells(u32 *pixels,const ProjectedEffect *draw,
                               const u8 *texture,unsigned texture_size,
                               const u8 *palette,int altitude)
{
 if(!draw->cells)return 0;
 const u16 *cell=draw->cells;
 unsigned count=*cell++;
 for(unsigned i=0;i<count;++i,cell+=3){
  unsigned shape=cell[0]>>14,size=cell[1]>>14;
  if(shape>=3)return -1;
  unsigned width=obj_sizes[shape][size][0],height=obj_sizes[shape][size][1];
  unsigned offset=(cell[2]&0x3ff)*32;
  if(offset+width*height/2>texture_size)return -1;
  int x=cell[1]&511,y=cell[0]&255;
  if(x>=256)x-=512;
  if(y>=128)y-=256;
  if(altitude)port_map_camera_airborne_cell(pixels,draw->x+x,draw->y+y,width,height,
                                            altitude,cell[1],texture+offset,palette);
  else port_map_camera_effect_cell(pixels,draw->x+x,draw->y+y,width,height,
                                   cell[1],texture+offset,palette);
 }
 return 0;
}
void PortCapture_LoadPalette(const char *name,int offset,int bank,int size){
 if(offset<0 || bank<0 || size<0 || bank>1024-size){port_task_fault("capture palette range invalid");return;}
 PortCapture_ReadAt(palettes+bank,name,(u32)offset,(u32)size);
}
int PortCapture_CompleteSound(int owner,int tile){
 int result=0;
 /* Normal Battle has one map context: first-screen owner data is this map. */
 if(MAP_STATE->players[owner].visionGrids&2){
  if(MAP_TILE_TERRAIN(tile)==TERRAIN_HQ){port_unit_audio_effect(153);result=1;}
  port_unit_audio_effect(241);
 }else port_unit_audio_effect(242);
 return result;
}
void PortCapture_Number(u16 x,u16 y,int value){
 if(value<0){port_task_fault("negative capture count");return;}
 do{
  if(draw_count>=32){port_task_fault("capture digit queue exhausted");return;}
  draws[draw_count++]=(Draw){(const u16*)digit_shape,(unsigned)(value%10+16),x&511,y&255};
  value/=10;x-=7;
 }while(value);
}
int PortRetailAi_CaptureViewInit(void){
 if(ready)return 1;
 memcpy(obj+0x6c00,digits,sizeof(digits));
 /* NumberFont_LoadLow/High puts this original number palette in OBJ 15. */
 memcpy(palettes+31*32,digit_palette,sizeof(digit_palette));
 ready=!PortTask_IsHalted();return ready;
}
int PortRetailAi_CaptureViewReady(void){return ready!=0;}
extern TaskScriptCmd PortCapture_data_02168df0[];
int PortRetailAi_CaptureViewPoints(void){CapturePictureTask *p=PortCapture_Find(PortCapture_data_02168df0);return p?p->points:-1;}
int PortRetailAi_CaptureViewPending(void){
#ifdef AWDS_RETAIL_AI_INTEGRATION
 if(PortVolcano_Pending())return 1;
#endif
 return root.firstChild != NULL || PortTile_DestructionPending();
}
void PortRetailAi_CaptureViewReset(void){
 PortTile_Reset();
 while(root.firstChild)Task_Destroy(root.firstChild);
 memset(&root,0,sizeof(root));memset(sprites,0,sizeof(sprites));draw_count=0;
}
/* Oam_PutSprite's attribute additions, DS 1D tiled sampling and signed 8.8
 * inverse affine parameters. Draw queues capture cells before Advance and
 * consume affine matrices after task updates, matching the source OAM pass. */
static int raster(u32 *pixels,const Draw *q,const u8 *tiles,size_t tiles_size,const u8 *colors){
 const u16 *cells=q->cells;unsigned count=*cells++;
 for(unsigned i=0;i<count;++i,cells+=3){
  unsigned a=((cells[0]|q->y)&0xff00)|((cells[0]+q->y)&255),b=((cells[1]|q->x)&0xfe00)|((cells[1]+q->x)&511),c=cells[2]+q->base;
  unsigned shape=a>>14,size=b>>14,w,h,affine=a&0x100,matrix=(b>>9)&31;
  int left=b&511,top=a&255;
  if(shape>=3 || (affine && matrix>=32))return -1;
  w=obj_sizes[shape][size][0];h=obj_sizes[shape][size][1];
  if(left>=256)left-=512;
  if(top>=192)top-=256;
  if(!affine && (a&0x200))continue;
  unsigned boxw=affine && (a&0x200)?w*2:w,boxh=affine && (a&0x200)?h*2:h;
  for(unsigned yy=0;yy<boxh;++yy)for(unsigned xx=0;xx<boxw;++xx){
   int sx=(int)xx,sy=(int)yy,px=left+sx,py=top+sy;unsigned at,ink,rgb,pal;
   if(affine){int dx=sx-(int)boxw/2,dy=sy-(int)boxh/2;const s16 *m=matrices[matrix];sx=((m[0]*dx+m[1]*dy)>>8)+(int)w/2;sy=((m[2]*dx+m[3]*dy)>>8)+(int)h/2;}
   else {if(b&0x1000)sx=w-1-sx;if(b&0x2000)sy=h-1-sy;}
   if(sx<0 || sy<0 || sx>=(int)w || sy>=(int)h || px<0 || py<0 || px>=256 || py>=192)continue;
   at=((c&1023)+(sy/8)*(w/8)+sx/8)*32+(sy&7)*4+(sx&7)/2;
   if(at>=tiles_size)return -1;
   ink=(tiles[at]>>((sx&1)*4))&15;if(!ink)continue;
   pal=512+((c>>12)&15)*32+ink*2;rgb=colors[pal]|colors[pal+1]<<8;
   pixels[py*256+px]=0xff000000|((rgb&31)*255/31<<16)|(((rgb>>5)&31)*255/31<<8)|(((rgb>>10)&31)*255/31);
  }
 }
 return 0;
}
int PortCapture_RasterSceneSprite(u32 *pixels, const SpriteAnim *sprite, int x, int y,
                                  const u8 *tiles, const u8 *colors)
{
 if (!sprite->data || !sprite->cells) return 0;
 const Draw draw = {sprite->cells,sprite->tileBase,x & 511,y & 255};
 return raster(pixels,&draw,tiles,sizeof(obj),colors);
}
#ifdef AWDS_RETAIL_AI_INTEGRATION
#include "volcano_view.inc.c"
#endif

int PortRetailAi_CaptureViewDraw(u32 *pixels){
 int was_pending=PortRetailAi_CaptureViewPending();draw_count=projected_count=0;
#ifdef AWDS_RETAIL_AI_INTEGRATION
 if(draw_volcano(pixels,(unsigned)data_027c0284,0,0,0)){
  port_task_fault("volcano effect texture cell is out of bounds");
  return -1;
 }
 for(unsigned front=0;front<ARRAY_COUNT(volcano_effects);++front)
  tick_volcano(&volcano_effects[front],front);
#endif
 if(!root.firstChild)PortTile_StartNextDestruction();
 if(root.firstChild)Task_RunTree(root.firstChild);
 for(unsigned i=0;i<projected_count;++i)if(raster_effect_cells(pixels,&projected_effects[i],effect_texture,effect_texture_size,effect_palette,0)){
  port_task_fault("map effect texture cell is out of bounds");
  return -1;
 }
 for(unsigned i=0;i<draw_count;++i)if(raster(pixels,&draws[i],obj,sizeof(obj),palettes)){port_task_fault("capture OBJ raster failed");return -1;}
 PortTile_Compose(pixels);
 if(was_pending && !PortRetailAi_CaptureViewPending())port_match_check();
 return PortTask_IsHalted()?-1:0;
}
