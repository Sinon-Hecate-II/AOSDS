#include "native_battle_art.h"
/* Original map-animation scheduling with bounded host texture backing. */
#include "task_runtime.h"
#include "map_animation.h"
#include "game/map_header.h"
#include "host_files.h"
#include "game/Unk_022a7c5c.h"
#include "game/Unk_02088d04.h"
#include <stdint.h>
#include <string.h>
typedef struct PortMapAnimationBacking {
 Unk_022a7c5c render;
 int grand_bolt_primary;
 u8 terrain_data[0x3180],unit_data[0x4400],hq_data[0x4f00],mark_data[2912];
 uint32_t frame;
 struct {u8 value[2];unsigned offset;} writes[8];
 unsigned count;
} PortMapAnimationBacking;
static PortMapAnimationBacking animation_backing[2];
Unk_022a7c5c *data_022a7c5c=&animation_backing[0].render;
static u8 terrain_frames[4][0x3180],unit_frames[3][0x4400];
static u8 grand_bolt_frames[3][0x3180];
#define anim_grand_bolt (animation_backing[data_027c0284&1].grand_bolt_primary)
#define anim_graphics (animation_backing[data_027c0284&1].render)
#define anim_terrain (animation_backing[data_027c0284&1].terrain_data)
#define anim_units (animation_backing[data_027c0284&1].unit_data)
#define anim_hq_images (animation_backing[data_027c0284&1].hq_data)
#define anim_unit_marks (animation_backing[data_027c0284&1].mark_data)
#define anim_current_frame (animation_backing[data_027c0284&1].frame)
#define anim_palette_writes (animation_backing[data_027c0284&1].writes)
#define anim_palette_count (animation_backing[data_027c0284&1].count)
void port_map_animation_bind(void){data_022a7c5c=&anim_graphics;}
void ScreenConfig_RunCycleHook(int);
void func_020f84b0(int,int);
u32 File_UnpackTo(void *,const char *);
int MapAnim_QueueFramePart(void);
int MapAnim_QueueFramePartMapF8(void);
int MapAnim_QueueSecondFramePart(void);
int MainLoop_GetFrameCount(void) { return (int)(anim_current_frame&0x7fffffffU); }
int port_map_animation_init(void) {
 port_map_animation_bind();
 static const char *terrain_names[]={"/bmap/020","/bmap/021","/bmap/022","/bmap/023"};
 static const char *unit_names[]={"/bmap/01d","/bmap/01e","/bmap/01f"};
 static const char *bolt_names[]={"/bmap/024","/bmap/025","/bmap/026"};
 anim_grand_bolt=data_027c0284==0 && MAP_STATE->unk_1c4->mapId==MAP_MEANS_TO_AN_END;
 unsigned i;
 memset(&anim_graphics,0,sizeof(anim_graphics));anim_palette_count=0;
 for(i=0;i<4;++i) {
  port_file_register(terrain_frames[i],sizeof(terrain_frames[i]));
  File_UnpackTo(terrain_frames[i],terrain_names[i]);
  anim_graphics.animFrames[i]=terrain_frames[i];
  if(anim_grand_bolt && i<3) {
   memcpy(grand_bolt_frames[i],terrain_frames[i],sizeof(grand_bolt_frames[i]));
   port_file_register(grand_bolt_frames[i],sizeof(grand_bolt_frames[i]));
   File_UnpackTo(grand_bolt_frames[i],bolt_names[i]);
   anim_graphics.animFrames[i]=grand_bolt_frames[i];
  }
 }
 for(i=0;i<3;++i) {
  port_file_register(unit_frames[i],sizeof(unit_frames[i]));
  File_UnpackTo(unit_frames[i],unit_names[i]);
  anim_graphics.anim2Frames[i]=unit_frames[i];
 }
 port_file_register(anim_unit_marks,sizeof(anim_unit_marks));
 if(File_UnpackTo(anim_unit_marks,"/bmap/01c")!=sizeof(anim_unit_marks))return -1;
 port_file_register(anim_hq_images,sizeof(anim_hq_images));
 File_UnpackTo(anim_hq_images,(MAP_STATE->unk_1c4->tileset&3)<2?"/bmap/015":"/bmap/016");
 anim_graphics.animDst=anim_terrain;anim_graphics.anim2Dst=anim_units;
 memcpy(anim_terrain,anim_graphics.animFrames[0],sizeof(anim_terrain));
 memcpy(anim_units,unit_frames[0],sizeof(anim_units));anim_current_frame=0;
 return PortTask_IsHalted()?-1:0;
}
static int contains(const void *base,size_t length,const void *pointer,size_t size) {
 uintptr_t offset=(uintptr_t)pointer-(uintptr_t)base;
 return offset<=length && size<=length-offset;
}
void GfxQueue_AddKind1(const void *source,void *destination,u32 size) {
 unsigned i;int valid_source=0;
 for(i=0;i<4;++i) valid_source|=contains(terrain_frames[i],sizeof(terrain_frames[i]),source,size);
 for(i=0;i<3;++i) valid_source|=contains(grand_bolt_frames[i],sizeof(grand_bolt_frames[i]),source,size);
 for(i=0;i<3;++i) valid_source|=contains(unit_frames[i],sizeof(unit_frames[i]),source,size);
 if(!valid_source || (!contains(anim_terrain,sizeof(anim_terrain),destination,size) && !contains(anim_units,sizeof(anim_units),destination,size))) {
  port_task_fault("invalid native animation transfer");return;
 }
 memcpy(destination,source,size);
}
void port_map_animation_tick(uint32_t frame) {
 port_map_animation_bind();
 if(data_027c027c!=data_027c0288.unk_00) return;
 anim_current_frame=frame;
 if(anim_grand_bolt) MapAnim_QueueFramePartMapF8();
 else MapAnim_QueueFramePart();
 MapAnim_QueueSecondFramePart();
 if(MAP_STATE && data_027c027c->unk_50[data_027c0284]) {
  Unk_02080440_50 *hooks=data_027c027c->unk_50[data_027c0284];
  void (*previous)(int,int)=hooks->unk_24;
  hooks->unk_24=func_020f84b0;ScreenConfig_RunCycleHook(MainLoop_GetFrameCount());hooks->unk_24=previous;
 }
}
const uint8_t *port_map_animation_marks(void){return anim_unit_marks;}
const uint8_t *port_map_animation_tall(void) { return anim_hq_images; }
unsigned port_map_animation_hq_frame(void) { return (anim_current_frame>>4)&3; }
const uint8_t *port_map_animation_walk_units(void) { return unit_frames[(anim_current_frame/4)%3]; }
const uint8_t *port_map_animation_units(void) { return anim_units; }
const uint8_t *port_map_animation_terrain(void) { return anim_terrain; }

int port_map_animation_hq_tiles(u8 *tiles,size_t capacity) {
 static const unsigned characters[]={0x2be,0x2bf,0x2de,0x2df};
 const u8 *linear=anim_hq_images+(2+((anim_current_frame>>4)&3))*256;
 unsigned x,y;
 if(capacity<(0x2df+1)*32)return -1;
 /* Original model 2 selects models 2,3,4,5 every sixteen frames.
  * These are the shared owned-HQ overhang characters in tileset zero. */
 for(y=0;y<16;++y) for(x=0;x<16;x+=2)
  tiles[characters[(y/8)*2+x/8]*32+(y&7)*4+(x&7)/2]=linear[y*8+x/2];
 return 0;
}

static const u16 *const cell_models = art_data_02157bc4_u16;
static const u16 *const grand_bolt_models = art_data_02157f84_u16;

/* Map3d_DrawTiles switches the model table on the primary battlefield only. */
unsigned port_map_ground_model(unsigned cell)
{
 if (data_027c0284 == 0 && MAP_STATE->unk_1c4->mapId == MAP_MEANS_TO_AN_END)
  return cell < ARRAY_COUNT(art_data_02157f84_u16) ? grand_bolt_models[cell] : grand_bolt_models[0];
 return cell < ARRAY_COUNT(art_data_02157bc4_u16) ? cell_models[cell] : cell_models[0];
}

static const u16 *const terrain_palettes = art_data_02157ae4_u16;
int MapTile3d_GetTextureOffset(int);
int port_map_animation_ground_tiles(u8 *tiles,size_t capacity,u16 *map,unsigned view_x,unsigned view_y) {
 int cache[99];unsigned x,y,next=0,i;
 for(i=0;i<99;++i)cache[i]=-1;
 for(y=view_y;y<view_y+13 && y<MAP_STATE->unk_1c4->mapHeight;++y)
  for(x=view_x;x<view_x+17 && x<MAP_STATE->unk_1c4->mapWidth;++x) {
   unsigned at=MAP_STATE->mapTiles->rowStart[y]+x,cell=MAP_STATE->mapTiles->mapCells[at];
   unsigned model,graphic,index,base,offset,qx,qy,flip_x,flip_y,palette;
   model=port_map_ground_model(cell);graphic=model&0x3fff;
   if(graphic<120 || graphic>=219)continue;
   index=graphic-120;
   if(cache[index]<0) {
    unsigned px,py;int source=MapTile3d_GetTextureOffset((int)graphic)-0x6380;
    base=0x2e0+next*4;
    if(source<0 || (unsigned)source+128>sizeof(anim_terrain) || (base+4)*32>capacity || base+3>1023)return -1;
    for(py=0;py<16;++py)for(px=0;px<16;px+=2)
     tiles[(base+(py/8)*2+px/8)*32+(py&7)*4+(px&7)/2]=anim_terrain[source+py*8+px/2];
    cache[index]=(int)base;++next;
   }
   base=(unsigned)cache[index];flip_x=!!(model&PORT_MAP_MODEL_FLIP_X);flip_y=!!(model&PORT_MAP_MODEL_FLIP_Y);
   palette=terrain_palettes[MAP_TILE_TERRAIN(MAP_STATE->mapTiles->tiles[at])]+2;
   offset=((y-view_y)&15)*64+((x-view_x)&15)*2+(((x-view_x)&16)?1024:0);
   for(qy=0;qy<2;++qy)for(qx=0;qx<2;++qx)
    map[offset+qy*32+qx]=(u16)(base+(qy^flip_y)*2+(qx^flip_x)+(flip_x?0x400:0)+(flip_y?0x800:0)+(palette<<12));
  }
 return 0;
}

void Palette_LoadWithCopy(const void *source,int offset,u32 size) {
 unsigned i;
 if(offset<0 || offset>510 || size!=2) { port_task_fault("invalid animated palette write");return; }
 for(i=0;i<anim_palette_count;++i)if(anim_palette_writes[i].offset==(unsigned)offset)break;
 if(i==8) { port_task_fault("animated palette queue overflow");return; }
 if(i==anim_palette_count)++anim_palette_count;
 anim_palette_writes[i].offset=(unsigned)offset;memcpy(anim_palette_writes[i].value,source,2);
}
int port_map_animation_palette(u8 *palette,size_t capacity) {
 unsigned i;
 for(i=0;i<anim_palette_count;++i) {
  if(anim_palette_writes[i].offset+2>capacity)return -1;
  memcpy(palette+anim_palette_writes[i].offset,anim_palette_writes[i].value,2);
 }
 return 0;
}

/* UnitShowTask uses /mu direction animations, not idle /bmap textures. */
#include <stdio.h>
#include <stdlib.h>
/* Original UnitShowTask has two anim_graphics slots. Retain both cargo sets so
 * alternating actors do not reopen four files on every displayed frame. */
typedef struct MoveCache {u8 cells[4096],texture[65536];size_t cell_size,texture_size;unsigned key;} MoveCache;
static MoveCache move_cache[2],*move_current;static unsigned move_replace;
#define move_cells (move_current->cells)
#define move_texture (move_current->texture)
#define move_cell_size (move_current->cell_size)
#define move_texture_size (move_current->texture_size)
#define move_key (move_current->key)
static int move_read(const char *leaf,u8 *dst,size_t capacity,size_t *size){
 char path[1024];const char *root=getenv("AWDS_FILES");FILE *f;
 if(!root)root="extract/files";
 if(snprintf(path,sizeof(path),"%s/mu/%s",root,leaf)>=(int)sizeof(path))return -1;
 f=fopen(path,"rb");if(!f)return -1;*size=fread(dst,1,capacity,f);fclose(f);return *size?0:-1;
}
static unsigned move_half(unsigned at){return move_cells[at]|move_cells[at+1]<<8;}
static int moving_draw(u32 *pixels,unsigned type,unsigned style,unsigned direction,int cx,int bottom,unsigned tick,int retail){
 static const unsigned sizes[3][4][2]={{{8,8},{16,16},{32,32},{64,64}},{{16,8},{32,8},{32,16},{64,32}},{{8,16},{8,32},{16,32},{32,64}}};
 extern u16 gArmyPalettes[][16];unsigned key=type*8+style,table,step,end,total=0,time,cell,count,i,source_indices;int anchor_shift=0;
 if(type>=27 || style<1 || style>5 || direction>3)return -1;
 move_current=NULL;
 for(unsigned i=0;i<2;++i)if(move_cache[i].key==key){move_current=&move_cache[i];break;}
 if(!move_current){move_current=&move_cache[move_replace++%2];move_key=0;}
 if(move_key!=key){
  if(move_read(move_files[type][0],move_cells,sizeof(move_cells),&move_cell_size) || move_read(move_files[type][style],move_texture,sizeof(move_texture),&move_texture_size))return -1;
  move_key=key;
 }
 table=move_half(2);if(table+direction*2+1>=move_cell_size)return -1;
 step=table+move_half(table+direction*2);end=step;
 /* Native routes take eight ticks per tile; long retail poses (notably 32-tick
  * naval frames) must advance during a short route while keeping pose order. */
 while(end+3<move_cell_size && move_half(end)){total+=(!retail && move_half(end)>4)?4:move_half(end);end+=4;}
 if(!total)return -1;
 time=tick%total;
 while(step<end && time>=((!retail && move_half(step)>4)?4:move_half(step))){time-=(!retail && move_half(step)>4)?4:move_half(step);step+=4;}
 table=move_half(0);cell=table+move_half(table+move_half(step+2)*2);count=move_half(cell);cell+=2;source_indices=cell+count*6;
 /* Megatank's asymmetrical tread footprint needs a native half-size anchor.
  * Use the bottom contact row, never the gun barrel or whole-art centroid. */
 if(type==UNIT_MEGATANK && count==1){
  unsigned a=move_half(cell),b=move_half(cell+2),shape=a>>14,size=b>>14,w,h,x,y;int ox=b&511,oy=a&255,bottom_y=-10000,left=0,right=0;
  if(shape>2)return -1;
  w=sizes[shape][size][0];h=sizes[shape][size][1];if(ox&256)ox-=512;if(oy&128)oy-=256;
  for(y=0;y<h;y+=2)for(x=0;x<w;x+=2){unsigned sx=b&4096?w-1-x:x,sy=b&8192?h-1-y:y,at=move_half(source_indices)*32+sy*w/2+sx/2;int px=(ox+(int)x)/2,py=(oy+(int)y)/2;
   if(at>=move_texture_size)return -1;
   if(!((move_texture[at]>>((sx&1)*4))&15))continue;
   if(py>bottom_y){bottom_y=py;left=right=px;}else if(py==bottom_y){if(px<left)left=px;if(px>right)right=px;}
  }
  if(bottom_y>-10000)anchor_shift=-(left+right+1)/2;
 }
 for(i=0;i<count && cell+5<move_cell_size;++i,cell+=6){
  unsigned a=move_half(cell),b=move_half(cell+2),shape=a>>14,size=b>>14,w,h,x,y;int ox=b&511,oy=a&255;
  if(shape>2)return -1;
  w=sizes[shape][size][0];h=sizes[shape][size][1];if(ox&256)ox-=512;if(oy&128)oy-=256;
  for(y=0;y<h;y+=2)for(x=0;x<w;x+=2){
   unsigned sx=b&4096?w-1-x:x,sy=b&8192?h-1-y:y,at=move_half(source_indices+i*2)*32+sy*w/2+sx/2,ink;int px=cx+anchor_shift+(ox+(int)x)/2,py=bottom+(oy+(int)y)/2;
   if(at>=move_texture_size)return -1;
   ink=(move_texture[at]>>((sx&1)*4))&15;
   if(ink && px>=0 && px<256 && py>=0 && py<192){unsigned colour=gArmyPalettes[(unsigned)MAP_STATE->players[MAP_STATE->currentPlayer].armyColour-1][ink];pixels[py*256+px]=0xff000000|((colour&31)*255/31<<16)|(((colour>>5)&31)*255/31<<8)|((colour>>10)&31)*255/31;}
  }
 }
 return 0;
}

int port_map_moving_draw(u32 *p,unsigned t,unsigned s,unsigned d,int x,int y,unsigned clock){return moving_draw(p,t,s,d,x,y,clock,0);}
int port_map_moving_draw_retail(u32 *p,unsigned t,unsigned s,unsigned d,int x,int y,unsigned clock){return moving_draw(p,t,s,d,x,y,clock,1);}
