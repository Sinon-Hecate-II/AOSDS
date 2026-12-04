/* Project original 32x32 unit textures onto a 16x16 host map tile.
 * data_0215785c's unit quad has the same width as a 16px terrain quad and
 * half the height of data_021578ec's 32px tall quad. Nearest sampling is an
 * orthographic approximation, not DS perspective/GX emulation. */
#include "task_runtime.h"
#include "unit_animation_view.h"
#include "map_animation.h"
#include "game/map_unit.h"
#include "game/vision.h"
static u8 tiled[34*128];
extern u16 gArmyPalettes[][16];
extern u16 gUnitIconTileBase[];
int Unit3d_GetTextureOffset(int,int);
int Player_GetUnitIconTile(int,int);
BOOL UnitSlot_IsVisible(int);
int port_unit_animation_sprites(unsigned view_x,unsigned view_y,u16 *badge_map,PortSprite *sprites) {
 const u8 *linear=port_map_animation_units();
 unsigned block,x,y,count=0;
 for(block=0;block<34;++block) for(y=0;y<16;++y) for(x=0;x<16;x+=2) {
  unsigned to=block*128+((y/8)*2+x/8)*32+(y&7)*4+(x&7)/2;
  unsigned from=block*512+y*32+x;
  tiled[to]=(u8)((linear[from]&15)|((linear[from+1]&15)<<4));
 }
 for(y=view_y;y<view_y+13 && y<MAP_STATE->unk_1c4->mapHeight;++y)
  for(x=view_x;x<view_x+17 && x<MAP_STATE->unk_1c4->mapWidth;++x) {
   unsigned at=MAP_STATE->mapTiles->rowStart[y]+x,slot=MAP_STATE->mapTiles->unk_508[at];
   unsigned owner,base,offset,row,col,i;
   int texture;
   MapUnit *unit;
   if(!slot || !MAP_STATE->mapTiles->unk_2338[at] || !UnitSlot_IsVisible((int)slot)) continue;
   unit=&MAP_STATE->units[slot];if(unit->flags&MAP_UNIT_LOCKED)continue;
   if(count==PORT_MAX_SPRITES)return -1;
   owner=(slot>>6)+1;
   texture=Unit3d_GetTextureOffset((int)owner,unit->type);
   if(texture<0 || (unsigned)texture>0x4400-512 || texture%512) return -1;
   base=(gUnitIconTileBase[0]&1023)+Player_GetUnitIconTile((int)owner,unit->type);
   row=y-view_y;col=x-view_x;
   offset=(row&15)*64+(col&15)*2+((col&16)?1024:0);
   /* Retain badges/digits but remove the static icon's four characters. */
   { const unsigned corners[]={0,1,32,33};
    for(i=0;i<4;++i) {
     unsigned character=badge_map[offset+corners[i]]&1023;
     if(character>=base && character<base+4)badge_map[offset+corners[i]]=0;
    }
   }
   sprites[count++]=(PortSprite){tiled+texture/4,(const u8 *)gArmyPalettes,128,320,
    (int)col*16,(int)row*16,16,16,2,4,
    MAP_STATE->players[owner].armyColour+((unit->flags&MAP_UNIT_WAITED)?4:-1),
    owner==1 || owner==3,0,1};
  }
 return (int)count;
}
