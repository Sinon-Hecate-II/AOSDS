#include "native_battle_art.h"
/* Original field InfoPanel drawing with private bounded OBJ/window transport. */
#include "task_runtime.h"
#include "game/Unk_02088d04.h"
#include "game/info_panel.h"
#include "game/terrain.h"
#include "game/unit_stats.h"
#include "game/skills.h"
#include "game/math.h"
#include "battle_actions.h"
#include "move_route.h"
#include "battle_menu.h"
#include "map_animation.h"
#include "corner_panel.h"
#include <string.h>
static Unk_027c0280 corner_gfx;
static u8 corner_vram[32768],corner_palette[512];
static int corner_ready,corner_has_forecast;
static PortCombatForecast corner_forecast;
MapObject* Map_GetObjectAt(int,int);
MapObject* Map_FindObjectCovering(int,int);
typedef struct {u16 a,b,c;} CornerObj;
static CornerObj corner_queue[128];static unsigned corner_count;
/* Pointer-safe service declarations precede the original code's declarations. */
void NativeCorner_Oam_PutSprite(int,int,void*,int);
void NativeCorner_TransferQueue_Add(const void*,void*,u32);
void NativeCorner_Palette_Load(const void*,u32,u32);
void NativeCorner_SpriteFile_Queue(void*,int,int,int,int,int,int,int);
int NativeCorner_Map_GetDisplayTile(int,int);
u8 NativeCorner_Map_GetTileColour(int tile){return MAP_TILE_OWNER(tile)?MAP_STATE->players[MAP_TILE_OWNER(tile)].armyColour:0;}
u8* NativeCorner_Terrain_GetIconTiles(int);
u8* NativeCorner_Palette_GetBlock(int,int);
const void* NativeCorner_Terrain_GetPalette(int,int);
u8* NativeCorner_UnitType_GetPictureTiles(int);
void* NativeCorner_Task_FindByScript(void*);
void NativeCorner_InfoPanel_DrawDamageForecast(int,int,int);
void NativeCorner_func_020cb0cc(u16,u16);
void NativeCorner_func_020cb0f4(u16,u16);
#include "native-battle/corner_panel.inc"
static unsigned half(const void *p){const u8 *b=p;return b[0]|b[1]<<8;}
void NativeCorner_Oam_PutSprite(int x,int y,void *shape,int base){
 const u8 *cells=shape;unsigned count=half(cells);cells+=2;
 for(unsigned i=0;i<count;++i,cells+=6){if(corner_count>=128){port_task_fault("corner OAM queue exhausted");return;}
  unsigned a=half(cells),b=half(cells+2);corner_queue[corner_count++]=(CornerObj){((a|y)&0xff00)|((a+y)&255),((b|x)&0xfe00)|((b+x)&511),(u16)(half(cells+4)+base)};
 }
}
void NativeCorner_TransferQueue_Add(const void *src,void *dst,u32 size){
 uintptr_t at=(uintptr_t)dst-(uintptr_t)corner_vram;if(at>sizeof(corner_vram) || size>sizeof(corner_vram)-at){port_task_fault("corner OBJ transfer out of bounds");return;}memcpy(dst,src,size);
}
void NativeCorner_Palette_Load(const void *src,u32 offset,u32 size){if(offset<512 || offset+size>1024){port_task_fault("corner OBJ palette out of bounds");return;}memcpy(corner_palette+offset-512,src,size);}
void NativeCorner_SpriteFile_Queue(void *file,int animation,int time,int x,int y,int base,int tile,int list){
 (void)list;const u8 *b=file;unsigned table=half(b+2),step=table+half(b+table+animation*2),end=step,total=0;
 while(half(b+end)){total+=half(b+end);end+=4;if(end>sizeof(corner_icons_file)-4){port_task_fault("corner icon frame out of bounds");return;}}
 if(!total)return;
 time%=total;while(step<end && time>(int)half(b+step)){time-=half(b+step);step+=4;}
 unsigned cells=half(b),index=half(b+step+2);NativeCorner_Oam_PutSprite(x,y,(void*)(b+cells+half(b+cells+index*2)),base+tile);
}
u8* NativeCorner_Terrain_GetIconTiles(int terrain){return corner_terrain_labels+corner_terrain_indices[terrain*2]*256;}
u8* NativeCorner_UnitType_GetPictureTiles(int type){return corner_unit_labels+half(corner_unit_indices+type*2)*256;}
u8* NativeCorner_Palette_GetBlock(int terrain,int owner){if(terrain==8){unsigned style=MAP_STATE->players[owner].armyStyle;if(style<1 || style>5)style=1;return corner_army_tiles+(((owner-1)&1)+(style-1)*2)*256;}return corner_terrain_tiles+terrain*256;}
const void* NativeCorner_Terrain_GetPalette(int terrain,int army){extern s8 Ov000_gUrbanTerrain[];return corner_terrain_palettes+(Ov000_gUrbanTerrain[terrain] && army?army+6:corner_terrain_indices[terrain*2+1])*32;}
int NativeCorner_Map_GetDisplayTile(int x,int y){
 MapObject *object=Map_FindObjectCovering(x,y);if(object){int ox=0,oy=0;switch(object->kind){case MAP_OBJECT_BLACK_CANNON:case MAP_OBJECT_DEATHRAY:case MAP_OBJECT_BLACK_OBELISK:ox=oy=1;break;case MAP_OBJECT_VOLCANO:case MAP_OBJECT_BLOCKED:ox=1;oy=2;break;}x=object->x+ox;y=object->y+oy;}
 return MAP_STATE->mapTiles->tiles[MAP_STATE->mapTiles->rowStart[y]+x];
}
void* NativeCorner_Task_FindByScript(void *script){(void)script;return corner_has_forecast?&corner_forecast:NULL;}
void NativeCorner_InfoPanel_DrawDamageForecast(int x,int y,int side){int pulse=NativeCorner_Anim_GetPulseFrame();NativeCorner_func_020d2df0(x+data_0216635e[side][0]+27,y-20-pulse,corner_forecast.damage,0x70);}
void NativeCorner_func_020cb0cc(u16 x,u16 y){NativeCorner_Oam_PutSprite(x&511,y|0x400,data_02166310,28);}
void NativeCorner_func_020cb0f4(u16 x,u16 y){NativeCorner_Oam_PutSprite(x&511,y|0x400,data_02166320,0);}
void port_corner_panel_reset(void){corner_ready=0;}
static u32 colour(unsigned ink,unsigned bank){unsigned c=half(corner_palette+bank*32+ink*2);return 0xff000000|((c&31)*255/31<<16)|(((c>>5)&31)*255/31<<8)|((c>>10)&31)*255/31;}
static u32 darken(u32 c){return 0xff000000|((c>>16&255)*11/16<<16)|((c>>8&255)*11/16<<8)|(c&255)*11/16;}
static void raster(u32 *pixels,int masks){
 static const unsigned widths[3][4]={{8,16,32,64},{16,32,32,64},{8,8,16,32}},heights[3][4]={{8,16,32,64},{8,8,16,32},{16,32,32,64}};
 for(unsigned i=corner_count;i-->0;){CornerObj *q=&corner_queue[i];unsigned shape=q->a>>14,size=q->b>>14,mode=(q->a>>10)&3;if(shape>2 || (mode==2)!=masks)continue;unsigned w=widths[shape][size],h=heights[shape][size];int x=q->b&511,y=q->a&255;if(x>=256)x-=512;if(y>=192)y-=256;
  for(unsigned yy=0;yy<h;++yy)for(unsigned xx=0;xx<w;++xx){int px=x+xx,py=y+yy;if(px<0 || py<0 || px>=256 || py>=192)continue;unsigned sx=q->b&0x1000?w-1-xx:xx,sy=q->b&0x2000?h-1-yy:yy,at=((q->c&1023)+sy/8*(w/8)+sx/8)*32+(sy&7)*4+(sx&7)/2;if(at>=sizeof(corner_vram)){port_task_fault("corner OBJ raster out of bounds");return;}unsigned ink=corner_vram[at]>>((sx&1)*4)&15;if(ink)pixels[py*256+px]=masks?darken(pixels[py*256+px]):colour(ink,q->c>>12);
  }
 }
}
int port_corner_panel_draw(u32 *pixels){
 if (!MAP_STATE || port_battle_motion_active() ||
     (port_menu_active() && !port_menu_attack_confirmation_active())) return 0;
 unsigned x=MAP_STATE->cursorX,y=MAP_STATE->cursorY;if(x>=MAP_STATE->unk_1c4->mapWidth || y>=MAP_STATE->unk_1c4->mapHeight)return 0;
 if(!corner_ready){memset(corner_vram,0,sizeof(corner_vram));memcpy(corner_vram,corner_common,0x900);memcpy(corner_vram+0x63a0,corner_language,corner_language_size);memcpy(corner_vram+0x6c00,corner_small_font,sizeof(corner_small_font));memcpy(corner_vram+0xe00,corner_damage_tiles,corner_damage_size);memcpy(corner_palette+32,corner_label_palette,32);memcpy(corner_palette+480,corner_digit_palette,32);corner_gfx.objVram=corner_vram;MAP_STATE->infoPanelX=3;MAP_STATE->infoTileX=x;MAP_STATE->infoTileY=y;corner_ready=1;}
 corner_count=0;corner_has_forecast=MAP_STATE->mapTiles->unk_2338[MAP_STATE->mapTiles->rowStart[y]+x] && port_battle_forecast(&corner_forecast);
 /* Original cursor/forecast palette entry 4 follows the same red-white table. */
 {const u16 *pulse=art_data_02139308_u16;unsigned c=pulse[((unsigned)MainLoop_GetFrameCount()>>2)&15];corner_palette[40]=c;corner_palette[41]=c>>8;}
 /* The source cursor never exposes a fog-hidden unit. Native unitAt also
  * backs collision/AI logic, so mask only the two presentation entries. */
 BOOL UnitSlot_IsVisible(int);
 unsigned at0=MAP_STATE->mapTiles->rowStart[y]+x;
 unsigned ix=MAP_STATE->infoTileX,iy=MAP_STATE->infoTileY;
 if(ix>=MAP_STATE->unk_1c4->mapWidth || iy>=MAP_STATE->unk_1c4->mapHeight){ix=x;iy=y;MAP_STATE->infoTileX=x;MAP_STATE->infoTileY=y;}
 unsigned at1=MAP_STATE->mapTiles->rowStart[iy]+ix;u8 slot0=MAP_STATE->mapTiles->unitAt[at0],slot1=MAP_STATE->mapTiles->unitAt[at1];
 if(slot0 && (!UnitSlot_IsVisible(slot0) || !MAP_STATE->mapTiles->unk_2338[at0]))MAP_STATE->mapTiles->unitAt[at0]=0;
 if(slot1 && (!UnitSlot_IsVisible(slot1) || !MAP_STATE->mapTiles->unk_2338[at1]))MAP_STATE->mapTiles->unitAt[at1]=0;
 NativeCorner_InfoPanel_Draw();MAP_STATE->mapTiles->unitAt[at0]=slot0;MAP_STATE->mapTiles->unitAt[at1]=slot1;
 int left=corner_gfx.win0Left,right=corner_gfx.win0Right;if(!right && left)right=256;
 for(unsigned yy=corner_gfx.win0Top;yy<corner_gfx.win0Bottom && yy<192;++yy)for(int xx=left;xx<right;++xx)pixels[yy*256+xx]=darken(pixels[yy*256+xx]);
 raster(pixels,1);raster(pixels,0);return PortTask_IsHalted()?-1:0;
}
