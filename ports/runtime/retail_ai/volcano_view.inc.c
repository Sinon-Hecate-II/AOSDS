/* TileListTask_PlayEffect selects the linear 3D or tiled 2D pair.
 * TileStrikeTask then uses the original falling and impact animation. */
#ifdef AWDS_NATIVE
extern u8 port_direct_data_021488c4[1576];
#define volcano_plume_3d port_direct_data_021488c4
#else
_Alignas(2) static const u8 volcano_plume_3d[]={
#include "data/main/data_021488c4.inc.c"
};
#endif
#ifdef AWDS_NATIVE
extern u8 port_direct_data_021480e0[2020];
#define volcano_plume_2d port_direct_data_021480e0
#else
_Alignas(2) static const u8 volcano_plume_2d[]={
#include "data/main/data_021480e0.inc.c"
};
#endif
#ifdef AWDS_NATIVE
extern u8 port_direct_data_02148eec[404];
#define volcano_strike port_direct_data_02148eec
#else
_Alignas(2) static const u8 volcano_strike[]={
#include "data/main/data_02148eec.inc.c"
};
#endif
typedef struct VolcanoStrike {
 SpriteAnim animation;
 int x,y,altitude;
} VolcanoStrike;
typedef enum VolcanoFocus {
 VOLCANO_FOCUS_INACTIVE,
 VOLCANO_FOCUS_REQUESTED,
 VOLCANO_FOCUS_SCROLLING,
} VolcanoFocus;

typedef struct VolcanoEffect {
 SpriteAnim plume;
 VolcanoStrike strikes[4];
 const TilePointU16 *target;
 int x,y,wait;
 unsigned view;
 VolcanoFocus focus;
} VolcanoEffect;

static VolcanoEffect volcano_effects[2];
static u8 volcano_textures[2][2][0x12e0],volcano_palettes[1024];
static unsigned volcano_sizes[2][2];
static int volcano_assets_ready;

static int load_volcano_effects(void)
{
 static const char *const files[2][2]={
  {"/bmap/07a","/bmap/078"},{"/bmap/07b","/bmap/079"},
 };
 if(volcano_assets_ready)return 1;
 u32 File_UnpackTo(void *,const char *);
 for(unsigned view=0;view<2;++view)for(unsigned effect=0;effect<2;++effect){
  u8 *texture=volcano_textures[view][effect];
  port_file_register(texture,sizeof(volcano_textures[view][effect]));
  volcano_sizes[view][effect]=File_UnpackTo(texture,files[view][effect]);
  if(!volcano_sizes[view][effect])return 0;
 }
 PortCapture_ChangeDir("bmap");
 PortCapture_ReadAt(palettes+672,"07c",0,32);
 memcpy(volcano_palettes+672,palettes+672,32);
 return volcano_assets_ready=!PortTask_IsHalted();
}

void PortVolcano_Reset(void)
{
 memset(volcano_effects,0,sizeof(volcano_effects));
}

int PortVolcano_Pending(void)
{
 for(unsigned front=0;front<ARRAY_COUNT(volcano_effects);++front)
  if(volcano_effects[front].plume.data || volcano_effects[front].target ||
     volcano_effects[front].wait || volcano_effects[front].focus)return 1;
 return 0;
}

void PortVolcano_Start(unsigned front,int x,int y,const TilePointU16 *targets)
{
 if(front>=ARRAY_COUNT(volcano_effects) || !load_volcano_effects()){
  port_task_fault("volcano effect assets unavailable");
  return;
 }
 VolcanoEffect *effect=&volcano_effects[front];
 unsigned view=front!=(unsigned)data_027c0284;
 *effect=(VolcanoEffect){
  .x=x*16+32,.y=y*16+8,.target=targets,.view=view,
  .focus=VOLCANO_FOCUS_REQUESTED,
 };
}

static int focus_volcano(unsigned front,int x,int y,int centre)
{
 if(front==(unsigned)data_027c0284)return port_camera_scroll_tile(x,y,centre);
 /* The other view uses a tile-aligned BG. Apply its scroll target without
  * sharing the active field's animated camera state. */
 BOOL MapView_FindScroll(int *,int *,BOOL);
 unsigned active=data_027c0284;
 data_027c0284=front;
 if(MapView_FindScroll(&x,&y,centre)){
  MAP_STATE->unk_1c4->scrollX=x*16;
  MAP_STATE->unk_1c4->scrollY=y*16;
 }
 data_027c0284=active;
 return 1;
}

static void tick_volcano(VolcanoEffect *effect,unsigned front)
{
 if(effect->focus){
  if(effect->focus==VOLCANO_FOCUS_REQUESTED){
   if(focus_volcano(front,effect->x/16-1,effect->y/16+2,1))
    effect->focus=VOLCANO_FOCUS_SCROLLING;
   return;
  }
  if(front==(unsigned)data_027c0284 && port_camera_busy())return;
  effect->focus=VOLCANO_FOCUS_INACTIVE;
  PortRetailAiSprite_Init(&effect->plume,effect->view?volcano_plume_2d:volcano_plume_3d,
                         1,SPRITE_ANIM_HALFWORD_FILE);
  port_unit_audio_effect(160);
  return;
 }
 for(unsigned i=0;i<ARRAY_COUNT(effect->strikes);++i){
  VolcanoStrike *strike=&effect->strikes[i];
  if(!strike->animation.data)continue;
  if(strike->altitude>0){
   strike->altitude-=10;
   if(!strike->altitude){
    PortRetailAiSprite_SetAnimation(&strike->animation,1);
    port_unit_audio_effect(159);
    if(front==(unsigned)data_027c0284)PortTile_Shake(0,8,NULL);
    continue;
   }
  }
  if(!PortRetailAiSprite_Advance(&strike->animation))strike->animation.data=NULL;
 }
 if(effect->plume.data){
  if(!PortRetailAiSprite_Advance(&effect->plume))effect->plume.data=NULL;
  return;
 }
 if(effect->wait && --effect->wait)return;
 if(!effect->target)return;
 if(effect->target->x==TILE_POINT_END){
  effect->target=NULL;
  effect->wait=40;
  return;
 }
 if(!focus_volcano(front,effect->target->x,effect->target->y,0))return;
 for(unsigned i=0;i<ARRAY_COUNT(effect->strikes);++i){
  VolcanoStrike *strike=&effect->strikes[i];
  if(strike->animation.data)continue;
  *strike=(VolcanoStrike){.x=effect->target->x*16+8,.y=effect->target->y*16+8,.altitude=100};
  PortRetailAiSprite_Init(&strike->animation,volcano_strike,1,SPRITE_ANIM_HALFWORD_FILE);
  ++effect->target;
  effect->wait=12;
  return;
 }
}

static int draw_volcano_sprite(u32 *pixels,const SpriteAnim *sprite,unsigned view,
                               unsigned kind,int x,int y,int altitude)
{
 if(!sprite->data || !sprite->cells)return 0;
 const u8 *texture=volcano_textures[view][kind];
 unsigned size=volcano_sizes[view][kind];
 if(view){
  if(x< -128 || x>=384 || y-altitude< -64 || y-altitude>=320)return 0;
  const Draw draw={sprite->cells,0x5000,x&511,(y-altitude)&255};
  return raster(pixels,&draw,texture,size,volcano_palettes);
 }
 const ProjectedEffect draw={sprite->cells,x,y};
 return raster_effect_cells(pixels,&draw,texture,size,volcano_palettes+672,altitude);
}

static int draw_volcano(u32 *pixels,unsigned front,unsigned view,int scroll_x,int scroll_y)
{
 const VolcanoEffect *effect=&volcano_effects[front];
 if(effect->view!=view)return 0;
 if(draw_volcano_sprite(pixels,&effect->plume,view,0,effect->x-scroll_x,effect->y-scroll_y,0))
  return -1;
 for(unsigned i=0;i<ARRAY_COUNT(effect->strikes);++i){
  const VolcanoStrike *strike=&effect->strikes[i];
  if(draw_volcano_sprite(pixels,&strike->animation,view,1,
                         strike->x-scroll_x,strike->y-scroll_y,strike->altitude))return -1;
 }
 return 0;
}

int PortVolcano_DrawOther(u32 *pixels,int scroll_x,int scroll_y)
{
 return draw_volcano(pixels,(unsigned)data_027c0284,1,scroll_x,scroll_y);
}
