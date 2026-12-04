/* Unit_PlayDiveEffect and SpriteAnim3dTask_Update native transport.
 * Asset choice, visibility and script lifetime follow the original source.
 * Host billboard projection still needs retail GX/frame comparison. */
#include "retail_ai_host.h"
#include "sprite_view.h"
#include "dive_view.h"
#include "host_files.h"
#include "unit_audio.h"
#include "task_runtime.h"
#include "game/unit_stats.h"
#include <stdio.h>
#include <stdlib.h>
#ifdef AWDS_NATIVE
extern u8 port_direct_gSubDiveAnim[220];
#define sub_anim port_direct_gSubDiveAnim
#else
static const u8 sub_anim[]={
#include "data/main/gSubDiveAnim.inc.c"
};
#endif
#ifdef AWDS_NATIVE
extern u8 port_direct_gStealthHideAnim[1644];
#define stealth_anim port_direct_gStealthHideAnim
#else
static const u8 stealth_anim[]={
#include "data/main/gStealthHideAnim.inc.c"
};
#endif
static u8 tiles[2][16384],palettes[2][32];
static unsigned ready,active,kind;
static int tile_x,tile_y;
static SpriteAnim sprite;
void PortRetailAi_DiveViewReset(void){active=0;sprite.data=NULL;}
int PortRetailAi_DiveViewReady(void){return ready!=0;}
int PortRetailAi_DiveViewInit(void){
 const char *root=getenv("AWDS_FILES");char path[1024];unsigned i;
 u32 File_UnpackTo(void*,const char*);
 if(ready)return 1;
 if(!root)root="extract/files";
 for(i=0;i<2;++i){
  FILE *f;size_t n;
  port_file_register(tiles[i],sizeof(tiles[i]));
  if(!File_UnpackTo(tiles[i],i?"/bmap/075":"/bmap/072"))return 0;
  if(snprintf(path,sizeof(path),"%s/bmap/%s",root,i?"077":"074")>=(int)sizeof(path))return 0;
  f=fopen(path,"rb");if(!f)return 0;
  n=fread(palettes[i],1,32,f);fclose(f);if(n!=32)return 0;
 }
 ready=!PortTask_IsHalted();return ready;
}
int PortRetailAi_DiveViewStart(int unitType,int emerge){
 int dx,dy;
 if(active || !ready)return 0;
 tile_x=MAP_STATE->actingUnitDestX;tile_y=MAP_STATE->actingUnitDestY;
 if(!(MAP_STATE->players[MAP_STATE->currentPlayer].visionGrids&2) &&
    !MAP_STATE->mapTiles->unk_2338[MAP_TILE_INDEX(tile_x,tile_y)])return 1;
 dx=tile_x-(MAP_STATE->unk_1c4->scrollX>>4);
 dy=tile_y-(MAP_STATE->unk_1c4->scrollY>>4);
 if(dx<0 || dx>15 || dy<0 || dy>11)return 1;
 port_unit_audio_effect(emerge?158:157);
 kind=unitType==UNIT_SUB?0:1;
 PortRetailAiSprite_Init(&sprite,kind?stealth_anim:sub_anim,0,SPRITE_ANIM_HALFWORD_FILE|SPRITE_ANIM_ALT_REGISTER);
 PortRetailAiSprite_SetAnimation(&sprite,kind?0:!!emerge);
 active=1;return 1;
}
int PortRetailAi_DiveViewPending(void){return active!=0;}
int PortRetailAi_DiveViewDraw(u32 *pixels){
 const u8 *file=kind?stealth_anim:sub_anim;
 unsigned size=kind?sizeof(stealth_anim):sizeof(sub_anim);
 if(!active)return 0;
 if(PortRetailAiSprite_Draw(pixels,&sprite,file,size,tiles[kind],sizeof(tiles[kind]),palettes[kind],tile_x*16+8,tile_y*16+8,256)<0)return -1;
 /* Original task draws first, advances, then destroys only when FREE clears
  * the slot. A STOP command deliberately does not release the action. */
 PortRetailAiSprite_Advance(&sprite);
 if(!sprite.data)active=0;
 return 0;
}
