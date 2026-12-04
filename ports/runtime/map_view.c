#include "native_battle_art.h"
/* Clear-weather tileset zero; original BG draw commands, host composition. */
#include "task_runtime.h"
#include "game/Unk_02088d04.h"
#include "host_files.h"
#include "map_view.h"
#include "camera_state.h"
#include "game/camera_preset.h"
#include "camera_clip.h"
#include "design_ui_layout.h"
#include "move_route.h"
#ifdef AWDS_RETAIL_AI_INTEGRATION
#include "cargo_view.h"
#include "capture_view.h"
#endif
#include "compose.h"
#include "map_animation.h"
#include "weather_view.h"
#include "unit_animation_view.h"
#include "game/terrain.h"
#include "game/map_header.h"
#include "game/map_object.h"
#include "battle_actions.h"
#include "game/map_bg.h"
#include "game/unit_stats.h"
#include "game/map_unit_marks.h"
#include "game/skills.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct PortMapViewBacking {
 u8 tile_data[32768],palette_data[512],unit_data[32768];
 u16 ground_map[2048],overhang_map[2048],unit_map[2048];
} PortMapViewBacking;
static PortMapViewBacking view_backing[2];
#define view_tiles (view_backing[data_027c0284&1].tile_data)
#define view_palette (view_backing[data_027c0284&1].palette_data)
#define view_unit_tiles (view_backing[data_027c0284&1].unit_data)
#define view_ground (view_backing[data_027c0284&1].ground_map)
#define view_overhang (view_backing[data_027c0284&1].overhang_map)
#define view_units (view_backing[data_027c0284&1].unit_map)
#include "native-battle/land_assets.inc"
#define owner_palette land_owner_palettes[MAP_STATE->unk_1c4->tileset&3]
static const u32 *const owner_offsets = art_data_0216826c_u32;

void UnitIcons_LoadMapGraphics(void);
void MapView_DrawUnitTile(int,int);
static PortComposeWork work;
static u8 volcano_obj_tiles[64 * 64 / 2];
static u8 volcano_obj_palettes[2][32];
static int volcano_obj_loaded;
/* The retail 2D map queues 16x32 Mini Cannon OBJ cells above the tile.
 * Weather_LoadTileGraphics loads /bmap/0a1 (or 0a2) at OBJ tile 0x94.
 * The four cell descriptors select relative tiles 24,32,8,16. */
static u8 minicannon_obj_tiles[2][48*32],minicannon_obj_palettes[4][32];
static unsigned minicannon_obj_loaded,minicannon_palette_loaded;
MapObject *Map_FindObjectCovering(int x, int y);
void TileCodeTable_Load(void);
u32 File_UnpackTo(void *,const char *);
void MapBg_DrawTileRow(int,int,int,int);
static void bind_map_view(void){
 data_027c0280->layer3Map=view_ground;data_027c0280->layer2Map=view_overhang;
 data_027c0280->layer1Map=view_units;data_027c0280->unk_f8=view_unit_tiles;
 port_map_animation_bind();
}
int port_map_view_init_pair(void){
 int selected=data_027c0284,result=0;
 data_027c0284=selected^1;if(port_map_view_init())result=-1;
 data_027c0284=selected;if(port_map_view_init())result=-1;
 bind_map_view();return result;
}
int port_map_view_draw_other(u32 *pixels,unsigned frame){
 int selected=data_027c0284,result;
 data_027c0284^=1;bind_map_view();port_map_animation_tick(frame);
 unsigned x=MAP_STATE->unk_1c4->scrollX/16,y=MAP_STATE->unk_1c4->scrollY/16;
 if(x>=MAP_STATE->unk_1c4->mapWidth)x=0;
 if(y>=MAP_STATE->unk_1c4->mapHeight)y=0;
 result=port_map_view_draw(x,y,pixels);
 data_027c0284=selected;bind_map_view();return result;
}
static int grand_bolt_primary(void)
{
 return data_027c0284==0 && MAP_STATE->unk_1c4->mapId==MAP_MEANS_TO_AN_END;
}
int port_map_view_init(void) {
 char path[1024]; FILE *file;
 const char *root=getenv("AWDS_FILES");
 if(!root) root="extract/files";
 port_file_register(view_tiles,sizeof(view_tiles));
 File_UnpackTo(view_tiles,land_tiles[MAP_STATE->unk_1c4->tileset&3]); /* Original tileset-zero record points at 000. */
 if(snprintf(path,sizeof(path),"%s%s",root,grand_bolt_primary()?"/bmap/00b":land_bg_pal[MAP_STATE->unk_1c4->tileset&3])>=(int)sizeof(path)) return -1;
 file=fopen(path,"rb"); if(!file) return -1;
 memset(view_palette,0,sizeof(view_palette));
 if(fread(view_palette+0x40,1,0xc0,file)!=0xc0) { fclose(file); return -1; }
 fclose(file);
 data_027c0280->layer3Map=view_ground; data_027c0280->layer2Map=view_overhang;
 data_027c0280->layer1Map=view_units;data_027c0280->unk_f8=view_unit_tiles;
 {
  unsigned player;
  for(player=1;player<5;++player) if(MAP_STATE->players[player].armyColour<1 || MAP_STATE->players[player].armyColour>5 || MAP_STATE->players[player].armyStyle<1 || MAP_STATE->players[player].armyStyle>6) return -1;
 }
 UnitIcons_LoadMapGraphics();
 if(port_map_animation_init() || port_map_camera_init() || port_feedback_init()) return -1;
 return 0;
}
static int map_palette_prepare(void){
 unsigned player,color;
 /* Retail Weather_LoadTileGraphics copies Palette_GetArmyBlock into
  * four owner-specific BG blocks at 0x4c00..0x4f00. The camera uses these
  * same BG cells for its tall billboards. Reload on draw so CO selection
  * after map initialization and each independent battlefront work too.
  * Style chooses the shape; armyColour still chooses the palette below. */
 for(player=1;player<ARMY_SLOT_COUNT;++player){
  unsigned style=MAP_STATE->players[player].armyStyle;
  if(style<1 || style>5)style=1;
  unsigned block=(style-1)*2+((player-1)&1);
  memcpy(view_tiles+0x4c00+(player-1)*256,art_data_0214c79c_u8+block*256,256);
 }
 /* The original map BG refers to owner colours in view_palette rows 8–10. */
 memcpy(view_palette+0x100,owner_palette,sizeof(owner_palette));
 for(player=0;player<5;++player) {
  unsigned army=MAP_STATE->players[player].armyColour;
  if(army>=sizeof(art_data_0216826c_u32)/sizeof(owner_offsets[0])) return -1;
  for(color=10;color<=22;color+=4)
   memcpy(view_palette+0x100+owner_offsets[player]+color,owner_palette+owner_offsets[army]+color,2);
 }
 if(port_map_animation_palette(view_palette,sizeof(view_palette)))return -1;
 if(port_map_animation_hq_tiles(view_tiles,sizeof(view_tiles)))return -1;
 return 0;
}
/* Map_LoadExtraObjTiles and MapObjects_QueueSpritesInRect use the
 * original 64x64 OBJ plus the original tileset's OBJ palette. */
static int volcano_obj_load(void)
{
 if(volcano_obj_loaded)return 1;
 const char *root=getenv("AWDS_FILES");
 if(!root)root="extract/files";
 port_file_register(volcano_obj_tiles,sizeof(volcano_obj_tiles));
 if(File_UnpackTo(volcano_obj_tiles,"/bmap/0a4")!=sizeof(volcano_obj_tiles))return 0;
 for(unsigned i=0;i<2;++i){
  char path[1024];
  if(snprintf(path,sizeof(path),"%s/bmap/%s",root,i?"0af":"0ae")>=(int)sizeof(path))return 0;
  FILE *file=fopen(path,"rb");
  if(!file)return 0;
  size_t size=fread(volcano_obj_palettes[i],1,32,file);
  fclose(file);
  if(size!=32)return 0;
 }
 return volcano_obj_loaded=1;
}

static int append_volcano_sprites(PortSprite *sprites,int count,int scroll_x,int scroll_y)
{
 for(const MapObject *object=MAP_STATE->objects;object->kind;++object){
  if(object->kind!=MAP_OBJECT_VOLCANO)continue;
  int x=object->x*16-scroll_x,y=object->y*16-scroll_y;
  if(x<=-64 || x>=256 || y<=-64 || y>=192)continue;
  if(count>=PORT_MAX_SPRITES || !volcano_obj_load())return -1;
  unsigned tileset=(MAP_STATE->unk_1c4->tileset&3)/2;
  sprites[count++]=(PortSprite){
   .tiles=volcano_obj_tiles,.palette=volcano_obj_palettes[tileset],
   .tile_size=sizeof(volcano_obj_tiles),.palette_size=32,
   .x=x,.y=y,.width=64,.height=64,.tile_row_stride=8,.bpp=4,.priority=3,
  };
 }
 return count;
}

/* Retail Map_LoadExtraObjTiles loads the map header's 0a5/0a6 file
 * for the 64x64 blocked object, using the tileset's OBJ palette row 8. */
static int append_blocked_sprites(PortSprite *sprites,int count,int scroll_x,int scroll_y)
{
 static u8 tiles[2][2048],palettes[4][32];
 static unsigned loaded,palette_loaded;
 static const char *names[]={"/bmap/0a5","/bmap/0a6"};
 static const char *palette_names[]={"0aa","0ad","0ab","0ac"};
 unsigned id=MAP_STATE->unk_1c4->mapId,ts=MAP_STATE->unk_1c4->tileset&3;
 if(id>=MAP_COUNT || MAP_STATE->gameMode!=GAME_MODE_SURVIVAL)return count;
 const char *name=Ov000_gMapHeaders[id].extraObjTileFile;
 if(!name)return count;
 unsigned art=!strcmp(name,"0a5")?0:!strcmp(name,"0a6")?1:2;
 if(art>=2)return count;
 for(const MapObject *object=MAP_STATE->objects;object->kind;++object){
  if(object->kind!=MAP_OBJECT_BLOCKED)continue;
  int x=object->x*16-scroll_x,y=object->y*16-scroll_y;
  if(x<=-64 || x>=256 || y<=-64 || y>=192)continue;
  if(count>=PORT_MAX_SPRITES)return -1;
  if(!(loaded&(1u<<art))){
   port_file_register(tiles[art],sizeof(tiles[art]));
   if(File_UnpackTo(tiles[art],names[art])!=sizeof(tiles[art]))return -1;
   loaded|=1u<<art;
  }
  if(!(palette_loaded&(1u<<ts))){
   char path[1024];const char *root=getenv("AWDS_FILES");if(!root)root="extract/files";
   if(snprintf(path,sizeof(path),"%s/bmap/%s",root,palette_names[ts])>=(int)sizeof(path))return -1;
   FILE *file=fopen(path,"rb");if(!file)return -1;
   size_t size=fread(palettes[ts],1,32,file);fclose(file);
   if(size!=32)return -1;
   palette_loaded|=1u<<ts;
  }
  sprites[count++]=(PortSprite){.tiles=tiles[art],.palette=palettes[ts],.tile_size=2048,.palette_size=32,
   .x=x,.y=y,.width=64,.height=64,.tile_row_stride=8,.bpp=4,.priority=3};
 }
 return count;
}
/* MapView_QueueTileSprites uses OBJ palette row 8 and the facing bits
 * for Mini Cannons. Keep the 2D renderer's native OBJ layout separate from
 * the camera renderer's linear /bmap/015 and /bmap/016 textures. */
static int append_minicannon_sprites(PortSprite *sprites,int count,int scroll_x,int scroll_y)
{
 static const unsigned first_tiles[]={24,32,8,16};
 static const char *palette_names[]={"0aa","0ad","0ab","0ac"};
 unsigned tileset=MAP_STATE->unk_1c4->tileset&3;
 for(unsigned y=0;y<MAP_STATE->unk_1c4->mapHeight;++y)for(unsigned x=0;x<MAP_STATE->unk_1c4->mapWidth;++x){
  u8 tile=MAP_STATE->mapTiles->tiles[MAP_STATE->mapTiles->rowStart[y]+x];
  if(MAP_TILE_TERRAIN(tile)!=TERRAIN_MINICANNON)continue;
  int px=(int)x*16-scroll_x,py=(int)y*16-scroll_y-16;
  if(px<=-16 || px>=256 || py<=-32 || py>=192)continue;
  if(count>=PORT_MAX_SPRITES)return -1;
  Unk_02080440_50 *hooks=data_027c027c->unk_50[data_027c0284];
  unsigned alternate=hooks && hooks->unk_5c && hooks->unk_5c()==1;
  if(!(minicannon_obj_loaded&(1u<<alternate))){
   port_file_register(minicannon_obj_tiles[alternate],sizeof(minicannon_obj_tiles[alternate]));
   if(File_UnpackTo(minicannon_obj_tiles[alternate],alternate?"/bmap/0a2":"/bmap/0a1")!=sizeof(minicannon_obj_tiles[alternate]))return -1;
   minicannon_obj_loaded|=1u<<alternate;
  }
  if(!(minicannon_palette_loaded&(1u<<tileset))){
   char path[1024];const char *root=getenv("AWDS_FILES");
   if(!root)root="extract/files";
   if(snprintf(path,sizeof(path),"%s/bmap/%s",root,palette_names[tileset])>=(int)sizeof(path))return -1;
   FILE *file=fopen(path,"rb");if(!file)return -1;
   size_t size=fread(minicannon_obj_palettes[tileset],1,32,file);fclose(file);
   if(size!=32)return -1;
   minicannon_palette_loaded|=1u<<tileset;
  }
  unsigned facing=MAP_TILE_OWNER(tile);if(facing>=4)facing=0;
  sprites[count++]=(PortSprite){
   .tiles=minicannon_obj_tiles[alternate]+first_tiles[facing]*32,
   .palette=minicannon_obj_palettes[tileset],.tile_size=8*32,.palette_size=32,
   .x=px,.y=py,.width=16,.height=32,.tile_row_stride=2,.bpp=4,.priority=3,
  };
 }
 return count;
}

int port_map_view_draw(unsigned tile_x,unsigned tile_y,uint32_t *pixels) {
 bind_map_view();
 PortBackground backgrounds[4]={{0}};
 PortSprite sprites[PORT_MAX_SPRITES];int sprite_count;
 unsigned row,column;
 if(tile_x>=MAP_STATE->unk_1c4->mapWidth || tile_y>=MAP_STATE->unk_1c4->mapHeight) return -1;
 if(map_palette_prepare())return -1;
 memset(view_ground,0,sizeof(view_ground)); memset(view_overhang,0,sizeof(view_overhang));
 memset(view_units,0,sizeof(view_units));
 MAP_STATE->unk_1c4->unk_26=(s16)tile_x; MAP_STATE->unk_1c4->unk_28=(s16)tile_y;
 for(row=0;row<13;++row) for(column=0;column<17;++column) MapView_DrawUnitTile((int)(tile_x+column),(int)(tile_y+row));
 for(row=0;row<13;++row) MapBg_DrawTileRow(0,(int)row,(int)tile_x,(int)(tile_y+row));
 if(port_map_animation_ground_tiles(view_tiles,sizeof(view_tiles),view_ground,tile_x,tile_y))return -1;
 backgrounds[3]=(PortBackground){view_tiles,(u8*)view_ground,view_palette,sizeof(view_tiles),sizeof(view_ground),sizeof(view_palette),0,0,1,3,4,64,32};
 backgrounds[2]=backgrounds[3]; backgrounds[2].map=(u8*)view_overhang; backgrounds[2].priority=2;
 backgrounds[1]=backgrounds[3]; backgrounds[1].tiles=view_unit_tiles;backgrounds[1].tile_size=sizeof(view_unit_tiles);backgrounds[1].map=(u8*)view_units;backgrounds[1].priority=0;
 sprite_count=port_unit_animation_sprites(tile_x,tile_y,view_units,sprites);
 if(sprite_count<0)return -1;
 sprite_count=append_volcano_sprites(sprites,sprite_count,(int)tile_x*16,(int)tile_y*16);
 if(sprite_count<0)return -1;
 sprite_count=append_blocked_sprites(sprites,sprite_count,(int)tile_x*16,(int)tile_y*16);
 if(sprite_count<0)return -1;
 sprite_count=append_minicannon_sprites(sprites,sprite_count,(int)tile_x*16,(int)tile_y*16);
 if(sprite_count<0 || port_compose(backgrounds,sprites,(size_t)sprite_count,0xff000000,pixels,&work))return -1;
#ifdef AWDS_RETAIL_AI_INTEGRATION
 return PortVolcano_DrawOther(pixels,(int)tile_x*16,(int)tile_y*16);
#else
 return 0;
#endif
}

void Mem_CopyAuto(const void *source,void *destination,u32 size) {
 uintptr_t offset=(uintptr_t)destination-(uintptr_t)view_unit_tiles;
 if(offset>sizeof(view_unit_tiles) || size>sizeof(view_unit_tiles)-offset) { port_task_fault("unregistered unit graphics destination");return; }
 memcpy(destination,source,size);
}
void Palette_Load(const void *source,u32 offset,u32 size) {
 if(offset>sizeof(view_palette) || size>sizeof(view_palette)-offset) { port_task_fault("invalid map BG view_palette range");return; }
 memcpy(view_palette+offset,source,size);
}

/* Original fixed-point camera matrices with host rasterization of map quads. */
static const u16 *const camera_palettes = art_data_02157ae4_u16;
static const u8 (*const camera_kinds)[2] = art_data_02157b24_u8_2;
static u8 camera_flat[0x1480],camera_palette[512],cloud_image[4096],cloud_palette[32];
static unsigned cloud_pixels;
unsigned port_map_cloud_pixels(void){return cloud_pixels;}
extern u16 gMountainCellVariants[];
extern u16 gArmyPalettes[][16];
int Unit3d_GetTextureOffset(int,int);
void port_feedback_editor_cursor(uint32_t *,unsigned,int,int,int);
BOOL UnitSlot_IsVisible(int);
static unsigned camera_scroll,camera_scroll_x;
static unsigned camera_scale=1;
static int camera_editor_scene;
static double camera_depth[768*576],sample_depth;
void port_map_camera_follow(int centre){port_camera_follow(centre);}
unsigned port_map_camera_scroll_x(void){return camera_scroll_x;}
unsigned port_map_camera_scroll_y(void){return camera_scroll;}
static int camera_floor(double value){if(value < -1000000)return -1000000;if(value>1000000)return 1000000;int whole=(int)value;return whole-(value<whole);}
static u32 camera_colour(const u8 *pal,unsigned index){
 unsigned c=pal[index*2]|pal[index*2+1]<<8;
 unsigned r=c&31,g=(c>>5)&31,b=(c>>10)&31;
 return 0xff000000|(((r<<3)|(r>>2))<<16)|(((g<<3)|(g>>2))<<8)|((b<<3)|(b>>2));
}
int port_map_camera_init(void){
 char path[1024];FILE *file;const char *root=getenv("AWDS_FILES");
 port_camera_reset();
 if(!root)root="extract/files";
 port_file_register(camera_flat,sizeof(camera_flat));File_UnpackTo(camera_flat,land_flat[MAP_STATE->unk_1c4->tileset&3]);
 if(snprintf(path,sizeof(path),"%s%s",root,grand_bolt_primary()?"/bmap/014":land_pal[MAP_STATE->unk_1c4->tileset&3])>=(int)sizeof(path))return -1;
 file=fopen(path,"rb");if(!file)return -1;
 if(fread(camera_palette,1,sizeof(camera_palette),file)!=sizeof(camera_palette)){fclose(file);return -1;}
 fclose(file);
 port_file_register(cloud_image,sizeof(cloud_image));if(File_UnpackTo(cloud_image,"/bmap/02b")!=sizeof(cloud_image))return -1;
 if(snprintf(path,sizeof(path),"%s/bmap/02c",root)>=(int)sizeof(path))return -1;
 file=fopen(path,"rb");if(!file)return -1;
 if(fread(cloud_palette,1,sizeof(cloud_palette),file)!=sizeof(cloud_palette)){fclose(file);return -1;}
 fclose(file);return port_weather_init();
}
static void camera_point(float x,float y,int *sx,int *sy,unsigned scale){
 PortCameraVertex p;port_camera_project(x,y,0,&p);*sx=camera_floor(p.x*scale);*sy=camera_floor(p.y*scale);
}
void port_map_camera_point(float x,float y,int *sx,int *sy){camera_point(x,y,sx,sy,1);}
static const u16 *const fog_owner_cells = art_gOwnerCellCodes_u16;
static unsigned camera_cell(unsigned x,unsigned y){
 unsigned at=MAP_STATE->mapTiles->rowStart[y]+x,cell=MAP_STATE->mapTiles->mapCells[at];
 if((MAP_STATE->unk_1c4->fog || MAP_STATE->unk_1c4->weather==WEATHER_RAIN) && !MAP_STATE->mapTiles->unk_2338[at] && MAP_TILE_TERRAIN(MAP_STATE->mapTiles->tiles[at])!=TERRAIN_HQ){unsigned i;for(i=0;i+1<sizeof(art_gOwnerCellCodes_u16)/sizeof(fog_owner_cells[0]);++i)if(fog_owner_cells[i]==cell){cell=fog_owner_cells[i/5*5];break;}}
 if(MAP_TILE_TERRAIN(MAP_STATE->mapTiles->tiles[at])==TERRAIN_MOUNTAIN)
  cell=gMountainCellVariants[(y*2+((y>>3)+(x>>2)+x))&15];
 return cell;
}
static unsigned camera_model(unsigned x,unsigned y){return port_map_ground_model(camera_cell(x,y));}
static unsigned camera_index(const u8 *image,unsigned x,unsigned y){return (image[y*8+x/2]>>((x&1)*4))&15;}
static const u8 *camera_image(unsigned graphic){
 if(graphic<79)return port_map_animation_tall()+graphic*256;
 if(graphic<120)return camera_flat+(graphic-79)*128;
 if(graphic<219)return port_map_animation_terrain()+(graphic-120)*128;
 return camera_flat;
}
typedef struct CameraQuad {PortCameraClipVertex vertices[PORT_CAMERA_CLIP_VERTICES];unsigned count;} CameraQuad;
static int quad_bounds(const PortCameraVertex q[4],CameraQuad *polygon,int *left,int *top,int *right,int *bottom){
 polygon->count=port_camera_clip_quad(q,polygon->vertices);if(polygon->count<3)return 0;
 double l=polygon->vertices[0].p.x,r=l,t=polygon->vertices[0].p.y,b=t;
 for(unsigned i=1;i<polygon->count;++i){const PortCameraVertex *p=&polygon->vertices[i].p;if(p->x<l)l=p->x;if(p->x>r)r=p->x;if(p->y<t)t=p->y;if(p->y>b)b=p->y;}
 *left=camera_floor(l*camera_scale);*top=camera_floor(t*camera_scale);*right=camera_floor(r*camera_scale)+1;*bottom=camera_floor(b*camera_scale)+1;
 if(*left<0)*left=0;
 if(*top<0)*top=0;
 if(*right>(int)(256*camera_scale))*right=256*camera_scale;
 if(*bottom>(int)(192*camera_scale))*bottom=192*camera_scale;
 return *left<*right && *top<*bottom;
}
static int quad_uv(const CameraQuad *polygon,int x,int y,double *u,double *v){
 double sx=(double)x/camera_scale,sy=(double)y/camera_scale;
 for(unsigned k=1;k+1<polygon->count;++k){const PortCameraClipVertex *a=&polygon->vertices[0],*b=&polygon->vertices[k],*c=&polygon->vertices[k+1];
  double d=(b->p.y-c->p.y)*(a->p.x-c->p.x)+(c->p.x-b->p.x)*(a->p.y-c->p.y);
  if(d==0)continue;
  double l=((b->p.y-c->p.y)*(sx-c->p.x)+(c->p.x-b->p.x)*(sy-c->p.y))/d,m=((c->p.y-a->p.y)*(sx-c->p.x)+(a->p.x-c->p.x)*(sy-c->p.y))/d,n=1-l-m;
  if(l<0 || m<0 || n<0)continue;
  double w=l/a->p.w+m/b->p.w+n/c->p.w;
  sample_depth=1/w;
  *u=(l*a->u/a->p.w+m*b->u/b->p.w+n*c->u/c->p.w)/w;
  *v=(l*a->v/a->p.w+m*b->v/b->p.w+n*c->v/c->p.w)/w;
  return *u>=0 && *u<1 && *v>=0 && *v<1;
 }
 return 0;
}
static void camera_billboard(u32 *pixels,double wx,double wy,const u8 *image,unsigned image_width,unsigned image_height,const u8 *pal,int mirror,int tall_terrain){
 PortCameraVertex q[4];CameraQuad polygon;int l,t,r,b;
 port_camera_quad(wx,wy,16,tall_terrain?32:16,tall_terrain,q);
 if(!quad_bounds(q,&polygon,&l,&t,&r,&b))return;
 for(int y=t;y<b;++y)for(int x=l;x<r;++x){double u,v;unsigned ix,iy,index;if(!quad_uv(&polygon,x,y,&u,&v))continue;
  ix=u*image_width;iy=v*image_height;if(mirror)ix=image_width-1-ix;
  index=(image[iy*(image_width/2)+ix/2]>>((ix&1)*4))&15;
  if(index && sample_depth>0 && sample_depth<=camera_depth[y*256*camera_scale+x]){pixels[y*256*camera_scale+x]=camera_colour(pal,index);camera_depth[y*256*camera_scale+x]=sample_depth;}
 }
}
/* SpriteCells_Draw3d places these quads in the world XY plane. The
 * right edge extends four GX units past the texture. */
static void camera_world_cell(u32 *pixels,int x,int y,unsigned width,unsigned height,
                              double z,double lower_edge,unsigned flip,const u8 *image,const u8 *palette)
{
 PortCameraVertex vertices[4];
 CameraQuad polygon;
 int left,top,right,bottom;
 double edge_x=x+width+0.125,edge_y=y+height+lower_edge;
 port_camera_project(edge_x,edge_y,z,&vertices[0]);
 port_camera_project(edge_x,y,z,&vertices[1]);
 port_camera_project(x,y,z,&vertices[2]);
 port_camera_project(x,edge_y,z,&vertices[3]);
 if(!quad_bounds(vertices,&polygon,&left,&top,&right,&bottom))return;
 for(int py=top;py<bottom;++py)for(int px=left;px<right;++px){
  double u,v;
  if(!quad_uv(&polygon,px,py,&u,&v))continue;
  unsigned sx=u*width,sy=v*height;
  if(flip&0x1000)sx=width-1-sx;
  if(flip&0x2000)sy=height-1-sy;
  unsigned ink=(image[sy*(width/2)+sx/2]>>((sx&1)*4))&15;
  if(ink)pixels[py*256*camera_scale+px]=camera_colour(palette,ink);
 }
}
void port_map_camera_effect_cell(u32 *pixels,int x,int y,unsigned width,unsigned height,
                                 unsigned flip,const u8 *image,const u8 *palette)
{
 camera_world_cell(pixels,x,y,width,height,0.25,0,flip,image,palette);
}

void port_map_camera_airborne_cell(u32 *pixels,int x,int y,unsigned width,unsigned height,
                                   int altitude,unsigned flip,const u8 *image,const u8 *palette)
{
 camera_world_cell(pixels,x,y-altitude,width,height,altitude,0,flip,image,palette);
}

static int camera_moving_pose(u32 *pixels,MapUnit *unit,unsigned owner,int direction,unsigned clock,int retail,double wx,double wy){
 static u32 temporary[256*192];PortCameraVertex q[4];CameraQuad polygon;int l,t,r,b;
 memset(temporary,0,sizeof(temporary));
 if((retail?port_map_moving_draw_retail:port_map_moving_draw)(temporary,unit->type,MAP_STATE->players[owner].armyStyle,(unsigned)direction,128,128,clock))return -1;
 port_camera_quad(wx,wy,48,48,0,q);if(!quad_bounds(q,&polygon,&l,&t,&r,&b))return 0;
 for(int y=t;y<b;++y)for(int x=l;x<r;++x){double u,v;unsigned sx,sy;u32 c;if(!quad_uv(&polygon,x,y,&u,&v))continue;sx=104+(unsigned)(u*48);sy=80+(unsigned)(v*48);c=temporary[sy*256+sx];if(c && sample_depth>0 && sample_depth<=camera_depth[y*256*camera_scale+x]){pixels[y*256*camera_scale+x]=c;camera_depth[y*256*camera_scale+x]=sample_depth;}}
 return 0;
}
/* Reuse the earlier BG metatiles, including their per-character palettes,
 * with the current camera. Their view_overhang and base form one upright picture. */
static void camera_unit_badge(u32 *pixels,int cx,int bottom,int offset,const u8 *pal){
 const u8 *image=port_map_animation_marks();unsigned x,y;
 if(offset<0 || offset>2912-32)return;
 for(y=0;y<8*camera_scale;++y)for(x=0;x<8*camera_scale;++x){unsigned sx=x/camera_scale,sy=y/camera_scale,index=image[offset+sy*4+sx/2]>>((sx&1)*4)&15;int px=cx-4*(int)camera_scale+(int)x,py=bottom-8*(int)camera_scale+(int)y;
  if(index && px>=0 && px<(int)(256*camera_scale) && py>=0 && py<(int)(192*camera_scale))pixels[py*256*camera_scale+px]=camera_colour(pal,index);
 }
}
static void camera_unit_marks(u32 *pixels,MapUnit *unit,unsigned owner,double wx,double wy){
 int cx,bottom;
 int KeyIcon_GetTextureOffset(u32);int Digit3d_GetTextureOffset(int,u32);BOOL UnitType_HidesCargo(int,int,int);
 unsigned flags=0,hp=(unit->hp+9)/10,maxFuel=Ov000_gUnitStats[unit->type].fuel,maxAmmo=Ov000_gUnitStats[unit->type].ammo;
 const u8 *pal=(const u8 *)gArmyPalettes[MAP_STATE->players[owner].armyColour+((unit->flags&MAP_UNIT_WAITED)?4:-1)];
 if(maxFuel && unit->fuel<=maxFuel/2)flags|=UNIT_MARK_LOW_FUEL;
 if(maxAmmo && unit->ammo<=maxAmmo/2)flags|=UNIT_MARK_LOW_AMMO;
 if(unit->flags&MAP_UNIT_PARALYSED)flags|=UNIT_MARK_PARALYSED;
 if(unit->flags&MAP_UNIT_DIVED)flags|=UNIT_MARK_DIVED;
 if(unit->captureProgress)flags|=UNIT_MARK_CAPTURING;
 if(unit->cargo[0])flags|=UNIT_MARK_CARRYING;
 if(UnitType_HidesCargo(unit->type,MAP_STATE->currentPlayer,owner))flags|=UNIT_MARK_HIDDEN_CARGO;
 if(!(MAP_STATE->players[owner].visionGrids&2) && CheckSkillsEquipped(MAP_STATE->players[owner].skills[0],SKILL_HIDDEN_HP))flags|=UNIT_MARK_HIDDEN_HP;
 camera_point(wx-4,wy,&cx,&bottom,camera_scale);
 camera_unit_badge(pixels,cx,bottom,KeyIcon_GetTextureOffset(flags),pal);
 if((flags&UNIT_MARK_HIDDEN_HP) || (hp>0 && hp<10)){camera_point(wx+4,wy,&cx,&bottom,camera_scale);camera_unit_badge(pixels,cx,bottom,Digit3d_GetTextureOffset(hp,flags),pal);}
}
static void camera_bg_billboard(u32 *pixels,unsigned cell,double wx,double wy){
 PortCameraVertex q[4];CameraQuad polygon;int l,t,r,b;port_camera_quad(wx,wy,16,32,1,q);
 if(!quad_bounds(q,&polygon,&l,&t,&r,&b))return;
 for(int py=t;py<b;++py)for(int px=l;px<r;++px){double u,v;unsigned x,y;
  if(!quad_uv(&polygon,px,py,&u,&v))continue;
  x=u*16;y=v*32;
  const u16 *entries=(y<16?gMapCellOverhangTiles:gMapCellGroundTiles)+cell*4;
  unsigned entry=entries[((y&15)/8)*2+x/8],tx=x&7,ty=y&7,index,bank=(entry>>12)+2;
  if(entry&0x400)tx=7-tx;
  if(entry&0x800)ty=7-ty;
  if(bank>=16)continue;
  index=(view_tiles[(entry&1023)*32+ty*4+tx/2]>>((tx&1)*4))&15;
  if(index && sample_depth>0 && sample_depth<=camera_depth[py*256*camera_scale+px]){pixels[py*256*camera_scale+px]=camera_colour(view_palette+bank*32,index);camera_depth[py*256*camera_scale+px]=sample_depth;}
 }
}
void port_map_camera_outline(u32 *pixels,unsigned x,unsigned y,u32 colour){
 int ax,ay,bx,by,cx,cy,dx,dy,i;
 camera_point(x*16,y*16,&ax,&ay,camera_scale);camera_point(x*16+16,y*16,&bx,&by,camera_scale);
 camera_point(x*16,y*16+16,&cx,&cy,camera_scale);camera_point(x*16+16,y*16+16,&dx,&dy,camera_scale);
 for(i=0;i<=bx-ax;++i)if(ax+i>=0 && ax+i<(int)(256*camera_scale) && ay>=0 && ay<(int)(192*camera_scale))pixels[ay*256*camera_scale+ax+i]=colour;
 for(i=0;i<=dx-cx;++i)if(cx+i>=0 && cx+i<(int)(256*camera_scale) && cy>=0 && cy<(int)(192*camera_scale))pixels[cy*256*camera_scale+cx+i]=colour;
 for(i=0;i<=cy-ay;++i){
  int left=ax+(cx-ax)*i/(cy-ay?cy-ay:1),right=bx+(dx-bx)*i/(cy-ay?cy-ay:1),py=ay+i;
  if(py>=0 && py<(int)(192*camera_scale)){if(left>=0 && left<(int)(256*camera_scale))pixels[py*256*camera_scale+left]=colour;if(right>=0 && right<(int)(256*camera_scale))pixels[py*256*camera_scale+right]=colour;}
 }
}
/* Map3d_DrawScrollingQuad uses a camera-centred plane at Z=0x300,
 * with four vertices spanning [-4096,4096] and UVs spanning 0..2048
 * in DS 12.4 texture coordinates (two repeats of the 64x64 texture).
 * Intersect the screen ray with that plane, not the map ground.  Keep
 * the original camera-preset-relative texture matrix translation, in
 * 1/16 texel units, including the fractional part of the frame drift.
 * Modulate texture and polygon alpha, then blend at DS RGB6 precision. */
static void camera_clouds(u32 *pixels){
 unsigned x,y,frame;int MainLoop_GetFrameCount(void);extern int gCameraPresetIndex;
 const Camera *camera=port_camera_data();const MtxFx44 *m=&camera->mtx44;
 const CameraPreset *preset=&gCameraPresets[gCameraPresetIndex];
 const double centre_x=camera->x/32.0,centre_y=-camera->y/32.0;
 double origin[4],horiz[4],vert[4];
 cloud_pixels=0;
 if(MAP_STATE->unk_1c4->weather!=WEATHER_CLEAR || (MAP_STATE->unk_1c4->tileset&0x7f))return;
 frame=((unsigned)MainLoop_GetFrameCount()&0x7ff)>>1;
 double du=((double)frame+camera_floor((camera->x-preset->x-0x200)/4.0))/16.0;
 double dv=(camera_floor((preset->y-camera->y)/4.0)-(double)frame)/16.0;
 /* Project local map-pixel coordinates at the height of the cloud quad.
  * Solve the two homogeneous screen equations for its local X and Y. */
 for(unsigned j=0;j<4;++j){
  horiz[j]=m->m[0][j]/128.0;vert[j]=-m->m[1][j]/128.0;
  origin[j]=centre_x*horiz[j]+centre_y*vert[j]+768.0*m->m[2][j]/4096.0+m->m[3][j];
 }
 for(y=0;y<192*camera_scale;++y)for(x=0;x<256*camera_scale;++x){
  double u=(double)x/(128*camera_scale)-1,v=1-(double)y/(96*camera_scale);
  double a=horiz[0]-u*horiz[3],b=vert[0]-u*vert[3],c=horiz[1]-v*horiz[3],d=vert[1]-v*vert[3];
  double e=u*origin[3]-origin[0],f=v*origin[3]-origin[1],det=a*d-b*c;
  if(det==0)continue;
  double lx=(e*d-b*f)/det,ly=(a*f-e*c)/det;
  if(lx< -128 || lx>128.125 || ly< -128 || ly>128.125 || origin[3]+horiz[3]*lx+vert[3]*ly<=0)continue;
  unsigned tx=(unsigned)camera_floor(lx/2+64+du)&63,ty=(unsigned)camera_floor(ly/2+64+dv)&63;
  unsigned texel=cloud_image[ty*64+tx],ta=texel>>3,index=texel&7,alpha,at=y*256*camera_scale+x,c0;
  u32 before=pixels[at],after=0xff000000;unsigned shift;
  if(!ta || !index)continue;
  alpha=((ta+1)*9-1)>>5;if(!alpha)continue;
  c0=camera_colour(cloud_palette,index);
  /* DS translucent blending uses (alpha+1)/32, not alpha/31. */
  for(shift=0;shift<24;shift+=8){
   unsigned dst8=(before>>shift)&255,src8=(c0>>shift)&255;
   unsigned dst5=dst8>>3,src5=src8>>3;
   /* DS texture RGB5 expands to RGB6 as 2*n+1 for nonzero n.
    * Range overlays can already contain blended colours; approximate those
    * at their nearest RGB6 level instead of requantizing to RGB5. */
   unsigned dst=dst8==((dst5<<3)|(dst5>>2))?2*dst5+(dst5!=0):(dst8*63+127)/255;
   unsigned src=2*src5+(src5!=0);
   unsigned mixed=(dst*(31-alpha)+src*(alpha+1))>>5;
   after|=((mixed<<2)|(mixed>>4))<<shift;
  }
  pixels[at]=after;cloud_pixels+=after!=before;
 }
}
int MainLoop_GetFrameCount(void);
static const u8 *camera_unit_palette(unsigned owner,unsigned flags,u8 palette[32])
{
 const u16 *const power_colours = art_data_02139450_u16;
 unsigned army=MAP_STATE->players[owner].armyColour;
 const u8 *base=(const u8 *)gArmyPalettes[army+((flags&MAP_UNIT_WAITED)?4:-1)];
 if (camera_editor_scene || !MAP_STATE->players[owner].front.powerState ||
     (flags&MAP_UNIT_WAITED)) return base;
 memcpy(palette,base,32);
 unsigned step=((unsigned)MainLoop_GetFrameCount()>>2)&15;
 unsigned colour=power_colours[step];
 palette[30]=colour;
 palette[31]=colour>>8;
 return palette;
}

static int recap_camera;
static int recap_camera_x,recap_camera_y,recap_camera_z;
static int camera_draw(unsigned scroll,u32 *pixels,unsigned output_scale,int current){
 unsigned sx,sy,x,y,pass;u8 animated_palette[512];
 unsigned limit=MAP_STATE->unk_1c4->mapHeight>port_camera_view_height()?MAP_STATE->unk_1c4->mapHeight-port_camera_view_height():0;
 camera_scroll=scroll>limit?limit:scroll;camera_scale=output_scale;
 camera_scroll_x=MAP_STATE->unk_1c4->scrollX>0?MAP_STATE->unk_1c4->scrollX/16:0;
 if(recap_camera)port_camera_prepare_recap(recap_camera_x,recap_camera_y,recap_camera_z);
 else port_camera_prepare(current?-1:(int)camera_scroll*16);
 if(map_palette_prepare())return -1;
 if(!camera_editor_scene)port_feedback_prepare();
 memcpy(animated_palette,camera_palette,sizeof(animated_palette));
 /* Cycle the same colour entries as the original map texture view_palette. */
 {u8 bg[512]={0};memcpy(bg+64,camera_palette,448);port_map_animation_palette(bg,sizeof(bg));memcpy(animated_palette,bg+64,448);}
 for(sy=0;sy<192*camera_scale;++sy)for(sx=0;sx<256*camera_scale;++sx){
  double gx,gy;port_camera_ground((double)sx/camera_scale,(double)sy/camera_scale,&gx,&gy);
  int wx=camera_floor(gx),wy=camera_floor(gy);
  unsigned border=port_map_border_kind(),graphic=border?79:120,model=graphic,tile=border?TERRAIN_PLAIN:TERRAIN_SEA,px=((unsigned)wx&15),py=((unsigned)wy&15);
  {const MtxFx44 *m=&port_camera_data()->mtx44;camera_depth[sy*256*camera_scale+sx]=gx*m->m[0][3]/128-gy*m->m[1][3]/128+m->m[3][3];}
  if(wx>=0 && wy>=0 && wx<MAP_STATE->unk_1c4->mapWidth*16 && wy<MAP_STATE->unk_1c4->mapHeight*16){
   unsigned at=MAP_STATE->mapTiles->rowStart[wy/16]+wx/16;
   model=camera_model(wx/16,wy/16);graphic=model&0x3fff;tile=MAP_STATE->mapTiles->tiles[at];
   /* Tall pictures stand on plain view_ground, using its view_palette for the floor. */
   if(graphic<79){graphic=79;tile=TERRAIN_PLAIN;}
   /* Original view_ground vertices span 516 fx view_units for 16 texture texels. */
   px=(unsigned)((gx-(wx/16)*16)*16/16.125);py=(unsigned)((gy-(wy/16)*16)*16/16.125);
   if(model&PORT_MAP_MODEL_FLIP_X)px=15-px;
   if(model&PORT_MAP_MODEL_FLIP_Y)py=15-py;
  }
  pixels[sy*256*camera_scale+sx]=camera_colour(animated_palette+((wx<0 || wy<0 || wx>=MAP_STATE->unk_1c4->mapWidth*16 || wy>=MAP_STATE->unk_1c4->mapHeight*16)?(border?14:15):camera_palettes[MAP_TILE_TERRAIN(tile)])*32,camera_index(camera_image(graphic),px,py));
 }
 for(pass=0;pass<2;++pass){
  if(pass==1)for(sy=0;sy<192*camera_scale;++sy)for(sx=0;sx<256*camera_scale;++sx){
   double gx,gy;port_camera_ground((double)sx/camera_scale,(double)sy/camera_scale,&gx,&gy);
   int wx=camera_floor(gx),wy=camera_floor(gy);
   unsigned pixel=sy*256*camera_scale+sx;
   if(!camera_editor_scene)pixels[pixel]=port_feedback_ground(wx,wy,pixels[pixel]);
   if((MAP_STATE->unk_1c4->fog || MAP_STATE->unk_1c4->weather==WEATHER_RAIN) && wx>=0 && wy>=0 && wx<MAP_STATE->unk_1c4->mapWidth*16 && wy<MAP_STATE->unk_1c4->mapHeight*16 && !MAP_STATE->mapTiles->unk_2338[MAP_STATE->mapTiles->rowStart[wy/16]+wx/16])pixels[pixel]=0xff000000|((pixels[pixel]&0x00fefefe)>>1);
  }
 if(pass==1 && !camera_editor_scene)camera_clouds(pixels);
 /* The tilted plane exposes columns outside the nominal scroll rectangle.
  * Submit all map anchors; the billboard clips to the screen. This also keeps
  * moving view_units visible when their logical origin is outside the viewport. */
 for(y=0;y<MAP_STATE->unk_1c4->mapHeight;++y)for(x=0;x<MAP_STATE->unk_1c4->mapWidth;++x){
  unsigned at=MAP_STATE->mapTiles->rowStart[y]+x,graphic=camera_model(x,y)&0x3fff;
  unsigned slot=MAP_STATE->mapTiles->unk_508[at];int cx,bottom;
  camera_point(x*16+8,y*16+16,&cx,&bottom,camera_scale);
  if(pass==0 && graphic<79 && camera_kinds[graphic][0]<2){
   unsigned terrain=MAP_TILE_TERRAIN(MAP_STATE->mapTiles->tiles[at]);
   if(terrain==TERRAIN_MINICANNON){
    /* Retail Map3d_DrawMapTile draws this as an unowned tall texture.
     * The BG metatile contains only its ground; it cannot supply the cannon.
     * The original cell-model table selects the facing-specific picture. */
    camera_billboard(pixels,x*16+8,y*16+16,camera_image(graphic),16,32,
                     animated_palette+camera_palettes[terrain]*32,0,1);
   }else camera_bg_billboard(pixels,camera_cell(x,y),x*16+8,y*16+16);
  }
  if(pass==0 && graphic<79 && camera_kinds[graphic][0]==2){
   unsigned terrain=MAP_TILE_TERRAIN(MAP_STATE->mapTiles->tiles[at]);
   int blocked=MAP_STATE->gameMode==GAME_MODE_SURVIVAL && terrain==TERRAIN_BLOCKED;
   const MapObject *object=(terrain==TERRAIN_VOLCANO || blocked)?Map_FindObjectCovering(x,y):NULL;
   if(object && ((terrain==TERRAIN_VOLCANO && object->kind==MAP_OBJECT_VOLCANO) ||
                 (blocked && object->kind==MAP_OBJECT_BLOCKED))){
    /* MapTile3d_DrawQuadA: 64x64 with a four-GX-unit extension on both axes. */
    camera_world_cell(pixels,(int)x*16-16,(int)y*16-32,64,64,0.25,0.125,0,
                      camera_image(graphic),animated_palette+camera_palettes[terrain]*32);
   }
  }
  if(pass==1 && slot && UnitSlot_IsVisible(slot) && MAP_STATE->mapTiles->unk_2338[at]){
   MapUnit *unit=&MAP_STATE->units[slot];unsigned owner=(slot>>6)+1;int offset=Unit3d_GetTextureOffset(owner,unit->type),mirror=owner==1 || owner==3;
   const u8 *unit_image=port_map_animation_units();double ux=unit->x*16+8,uy=unit->y*16+16;
   if(unit->flags&MAP_UNIT_LOCKED)continue;
   if(offset<0 || offset>0x4400-512)return -1;
   {float mx,my;if(!camera_editor_scene && port_battle_motion_position(slot,&mx,&my)){
    int facing=port_battle_motion_facing(slot);if(facing)mirror=facing>0;
    ux=mx*16+8;uy=my*16+16;camera_point(ux,uy,&cx,&bottom,camera_scale);
    if(port_battle_motion_active()){
     int retail=0;
#ifdef AWDS_RETAIL_AI_INTEGRATION
     retail=MAP_STATE->players[MAP_STATE->currentPlayer].controller==PLAYER_CONTROLLER_AI;
#endif
     if(camera_moving_pose(pixels,unit,owner,port_battle_motion_direction(slot),port_battle_motion_clock(),retail,ux,uy))return -1;
    continue;}
   }}
   {unsigned direction,clock;if(!camera_editor_scene && port_battle_selected_pose(slot,&direction,&clock)){
    if(camera_moving_pose(pixels,unit,owner,(int)direction,clock,1,ux,uy))return -1;
    if(!camera_editor_scene)camera_unit_marks(pixels,unit,owner,ux,uy);
    continue;
   }}
   unit_image+=offset;
   u8 power_palette[32];
   camera_billboard(pixels,ux,uy,unit_image,32,32,
                    camera_unit_palette(owner,unit->flags,power_palette),mirror,0);
   if(!camera_editor_scene)camera_unit_marks(pixels,unit,owner,ux,uy);
  }
 }
 }
#ifdef AWDS_RETAIL_AI_INTEGRATION
 for(unsigned i=0;i<2;++i){unsigned type,owner,direction,clock;int px,py;
  if(!camera_editor_scene && PortRetailAi_CargoPose(i,&type,&owner,&px,&py,&direction,&clock)){
   MapUnit shown={.type=type};
   if(camera_moving_pose(pixels,&shown,owner,(int)direction,clock,1,px+8,py+16))return -1;
  }
 }
#endif
 if(!camera_editor_scene)port_weather_draw(pixels,camera_scale,MAP_STATE->unk_1c4->scrollX,current?MAP_STATE->unk_1c4->scrollY:(int)camera_scroll*16);
 return 0;
}

int port_map_camera_draw(unsigned scroll,u32 *pixels){return camera_draw(scroll,pixels,1,0);}
int port_map_camera_draw_hd(unsigned scroll,u32 *pixels){return camera_draw(scroll,pixels,3,0);}

int port_map_camera_draw_current(u32 *pixels){return camera_draw(MAP_STATE->unk_1c4->scrollY/16,pixels,1,1);}

unsigned port_map_border_kind(void){unsigned id=MAP_STATE->unk_1c4->mapId;return id<MAP_COUNT && (Ov000_gMapHeaders[id].unk_18>>8)==1;}


/* Battle rendering and editor rendering share the graphics cache. The editor
 * keeps it until exit, just as a battle keeps it until the next map load. */
static int editor_graphics_ready;
static unsigned editor_graphics_map;
static u8 editor_graphics_armies[5];
static int editor_scroll_x,editor_scroll_y,editor_cursor_x,editor_cursor_y;
static unsigned editor_view_tick,editor_view_width,editor_view_height;
static int editor_view_ready;
void port_map_editor_reset_view(void)
{
 editor_view_ready=0;
 editor_scroll_x=editor_scroll_y=0;
}

static void editor_close_graphics(void)
{
 if(!editor_graphics_ready)return;
 extern Camera data_022a7d5c;
 extern int gCameraPresetIndex;
 Camera camera=data_022a7d5c;
 int preset=gCameraPresetIndex;
 Unk_02080440_1c4 header=*MAP_STATE->unk_1c4;
 Unk_027c0280 graphics=*data_027c0280;
 editor_graphics_ready=0;
 port_map_view_init();
 gCameraPresetIndex=preset;
 data_022a7d5c=camera;
 *MAP_STATE->unk_1c4=header;
 *data_027c0280=graphics;
}

void port_map_editor_close(void){port_map_editor_reset_view();editor_close_graphics();}
void port_map_editor_suspend(void){editor_close_graphics();}

/* Render an editor draft through the existing terrain and camera pipeline.
 * The editor supplies its own map and unit storage so previews cannot edit
 * the battle that was active before the Design Room opened. */
static int private_map_draw(const u16 *codes, const u8 *terrain, const u8 *placements,
                         unsigned width, unsigned height, const u8 armies[5],
                         unsigned cursor_x, unsigned cursor_y, unsigned tick, int erase,
                         u32 *pixels,unsigned map_id)
{
 if(!width || !height || width>40 || height>40 || width*height>0x508)return -1;
 for(unsigned i=0;i<5;++i)if(armies[i]>5)return -1;
 static Unk_02080440_48 editor;
 static Unk_02080440_1c4 editor_header;
 static u8 editor_tiles[sizeof(MapTiles)+80];
 static MapUnit editor_units[MAP_UNIT_COUNT];
 Unk_02080440_48 *saved_state=MAP_STATE;
 extern Camera data_022a7d5c;
 Camera saved_camera=data_022a7d5c;
 Unk_02080440_1c4 saved_header=*saved_state->unk_1c4;
 extern int gCameraPresetIndex;
 int saved_preset=gCameraPresetIndex;
 Unk_027c0280 saved_gfx=*data_027c0280;
 editor=*saved_state;
 editor_header=*saved_state->unk_1c4;
 editor.unk_1c4=&editor_header;
 memset(editor_tiles,0,sizeof(editor_tiles));
 memset(editor_units,0,sizeof(editor_units));
 editor.mapTiles=(MapTiles *)editor_tiles;
 editor.units=editor_units;
 memcpy(editor.playerSlots,saved_state->players,sizeof(editor.playerSlots));
 editor.players=editor.playerSlots;
 editor_header.mapWidth=width;
 editor_header.mapHeight=height;
 editor_header.mapId=map_id;
 editor_header.tileset=map_id==4?0:Ov000_gMapHeaders[map_id].tileset;
 editor_header.fog=0;
 editor_header.weather=0;
 editor_header.scrollX=editor_scroll_x;
 editor_header.scrollY=editor_scroll_y;
 editor.cursorX=cursor_x;
 editor.cursorY=cursor_y;
 editor.currentPlayer=1;
 memset(editor.objects,0,sizeof(editor.objects));
 unsigned unit_count[4]={0};
 for(unsigned player=1;player<5;++player){
  editor.players[player].armyColour=armies[player]?armies[player]:player;
  editor.players[player].armyStyle=editor.players[player].armyColour;
 }
 for(unsigned y=0;y<height;++y){
  editor.mapTiles->rowStart[y]=y*width;
  for(unsigned x=0;x<width;++x){
   unsigned at=y*width+x,unit=placements?placements[at]:0,owner=unit>>6,type=unit&63;
   editor.mapTiles->tiles[at]=terrain[at];
   editor.mapTiles->mapCells[at]=codes[at];
   editor.mapTiles->unk_2338[at]=1;
   editor.mapTiles->inSight[at]=1;
   if(!unit || owner>=4 || type>=UNIT_TYPE_COUNT || unit_count[owner]>=50)continue;
   unsigned slot=owner*64+ ++unit_count[owner];
   editor.units[slot]=(MapUnit){.type=type,.x=x,.y=y,.hp=100};
   editor.mapTiles->unitAt[at]=slot;
   editor.mapTiles->unk_508[at]=slot;
  }
 }
 data_027c027c->unk_48[data_027c0284]=&editor;
 int result=0;
 if(!editor_graphics_ready || editor_graphics_map!=map_id ||
    memcmp(editor_graphics_armies,armies,sizeof(editor_graphics_armies))){
  editor_graphics_ready=0;
  port_diagnostic("Design Room: initializing map renderer (%ux%u)",width,height);
  result=port_map_view_init();
  port_diagnostic("Design Room: map renderer initialization returned %d",result);
  if(!result){
   memcpy(editor_graphics_armies,armies,sizeof(editor_graphics_armies));
   editor_graphics_map=map_id;
   editor_graphics_ready=1;
  }
 }
 if(!result){
  if(!recap_camera)port_camera_preset(1);
  if(!editor_view_ready || width!=editor_view_width || height!=editor_view_height){
   editor_view_ready=1;
   editor_view_width=width;editor_view_height=height;
   editor_cursor_x=(int)cursor_x*16;editor_cursor_y=(int)cursor_y*16;
   editor_scroll_x=editor_scroll_y=0;
   editor_view_tick=tick-1;
  }
  if(editor_view_tick!=tick){
   editor_view_tick=tick;
   editor_scroll_x=port_design_scroll_axis(editor_scroll_x,cursor_x,width,port_camera_view_width());
   editor_scroll_y=port_design_scroll_axis(editor_scroll_y,cursor_y,height,port_camera_view_height());
   editor_cursor_x=port_design_cursor_axis(editor_cursor_x,(int)cursor_x*16);
   editor_cursor_y=port_design_cursor_axis(editor_cursor_y,(int)cursor_y*16);
  }
  editor_header.scrollX=editor_scroll_x;editor_header.scrollY=editor_scroll_y;
  port_map_animation_tick(tick);
  camera_editor_scene=1;
  result=port_map_camera_draw_current(pixels);
  if(!result && !recap_camera)port_feedback_editor_cursor(pixels,tick,editor_cursor_x,editor_cursor_y,erase);
  /* The DS 3D engine expands nonzero RGB5 components to odd RGB6 levels. */
  if(!result)for(unsigned i=0;i<256*192;++i){
   u32 converted=0xff000000;
   for(unsigned shift=0;shift<24;shift+=8){
    unsigned channel=(pixels[i]>>shift&255)>>3;
    unsigned level=channel*2+(channel!=0);
    converted|=((level<<2)|(level>>4))<<shift;
   }
   pixels[i]=converted;
  }
  camera_editor_scene=0;
 }
 data_027c027c->unk_48[data_027c0284]=saved_state;
 /* Logical battle state is restored each frame. Graphics are restored once
  * on editor exit, before a battle or another map renderer takes ownership. */
 gCameraPresetIndex=saved_preset;
 data_022a7d5c=saved_camera;
 *saved_state->unk_1c4=saved_header;
 *data_027c0280=saved_gfx;
 return result;
}

int port_map_editor_draw(const u16 *codes,const u8 *terrain,const u8 *placements,unsigned width,unsigned height,const u8 armies[5],unsigned cursor_x,unsigned cursor_y,unsigned tick,int erase,u32 *pixels){
 return private_map_draw(codes,terrain,placements,width,height,armies,cursor_x,cursor_y,tick,erase,pixels,4);
}
/* No units or cursor: the original recap loads only map terrain. */
int port_map_recap_draw(const u16 *codes,const u8 *terrain,unsigned width,unsigned height,const u8 armies[5],unsigned map_id,int x,int y,int z,unsigned tick,u32 *pixels){
 if(map_id<MAP_CAMPAIGN_FIRST || map_id>=MAP_COUNT)return -1;
 recap_camera=1;recap_camera_x=x;recap_camera_y=y;recap_camera_z=z;
 int result=private_map_draw(codes,terrain,NULL,width,height,armies,0,0,tick,0,pixels,map_id);
 recap_camera=0;return result;
}
