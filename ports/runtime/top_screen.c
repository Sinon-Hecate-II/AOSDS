#include "native_battle_art.h"
/* Highlighted tile/unit INTEL on the original 256x192 upper display. */
#include "task_runtime.h"
#include "battle_menu.h"
#include "battle_actions.h"
#include "top_screen.h"
#include "battle_state.h"
#include "power_state.h"
#include "game/co_data.h"
#include "game/unit_stats.h"
#include "game/terrain.h"
#include "video.h"
#include "host_files.h"
#include <stdio.h>
#include <string.h>
const void *Text_Get(u32);
const u8 *port_terrain_photo(unsigned,unsigned,unsigned *,const u8 **);
int IncreaseFunds(int,int);
BOOL UnitSlot_IsVisible(u16);
void port_battle_unit_intel(uint32_t *,MapUnit *,unsigned);
static u32 ink(const u8 *p,unsigned i){unsigned v=p[i*2]|p[i*2+1]<<8;return 0xff000000|((v&31)*255/31<<16)|((v>>5&31)*255/31<<8)|((v>>10&31)*255/31);}
void port_front_icon(u32 *,unsigned,int,int);
void port_front_terrain_repair_icon(u32 *,unsigned,int,int);
void port_battle_co_portrait(u32 *,unsigned,int,int);
int port_front_battle_background(u32 *,unsigned);
u32 MainLoop_GetFrameCount(void);
int DoubleTerrainStars(int,int,int);
static void box(u32 *p,int x,int y,int w,int h,u32 colour){int i,j;for(j=y;j<y+h;++j)for(i=x;i<x+w;++i)p[j*256+i]=colour;}
static void draw_day_glyph(u32 *pixels,const u8 *tiles,const u8 *palette,
                           unsigned glyph,int x)
{
 const u8 *image=tiles+glyph*256;
 for(unsigned y=0;y<32;++y){
  for(unsigned dx=0;dx<16;++dx){
   int px=x+(int)dx;
   unsigned at=(y/8*2+dx/8)*32+(y&7)*4+(dx&7)/2;
   unsigned index=(image[at]>>((dx&1)*4))&15;
   if(index && px>=0 && px<256)pixels[y*256+px]=ink(palette,index);
  }
 }
}

void port_battle_draw_day_counter(u32 *pixels)
{
 static u8 tiles[14*256];
 const u8 *const palette = art_data_02138c68_u8;
 static int ready;
 u32 File_UnpackTo(void *,const char *);
 if(!ready){
  port_file_register(tiles,sizeof(tiles));
  if(File_UnpackTo(tiles,"/national/000")!=sizeof(tiles))return;
  ready=1;
 }

 /* NumberSprite_PutLabelBeforeNumber uses a 15-pixel digit advance. */
 unsigned day=MAP_STATE->day;
 if(!day)day=1;
 int x=238;
 do{
  draw_day_glyph(pixels,tiles,palette,day%10,x);
  day/=10;
  x-=15;
 }while(day);
 draw_day_glyph(pixels,tiles,palette,11,x-7);
 draw_day_glyph(pixels,tiles,palette,12,x+9);
}

static void summary(u32 *pixels){
 const s32 (*const positions)[5] = art_data_ov000_0234eb84_s32_5;
 unsigned p;int fog=MAP_STATE->unk_1c4->fog || MAP_STATE->unk_1c4->weather==WEATHER_RAIN;
 /* PlayerPanels_Refresh uses column 14 and the two-player rows 6 and 12. */
 {unsigned n=MAP_STATE->unk_1c4->playerCount;int top=positions[n][1]*8+4,bottom=positions[n][n]*8+44;box(pixels,112,top,64,bottom-top,0xfff8fbfa);box(pixels,112,top,64,2,0xffed3039);box(pixels,112,bottom-2,64,2,0xff424ee9);}
 for(p=1;p<=MAP_STATE->unk_1c4->playerCount;++p){
  unsigned i,units=0,properties=0,base=(p-1)*64;int y=positions[MAP_STATE->unk_1c4->playerCount][p]*8;
  int concealed=fog && !(MAP_STATE->players[p].visionGrids&2);
  if(!MAP_STATE->players[p].controller || MAP_STATE->players[p].defeated)continue;
  for(i=base+1;i<base+51;++i)if(MAP_STATE->units[i].type)++units;
  for(i=0;i<(unsigned)MAP_STATE->unk_1c4->mapHeight;++i){unsigned x;for(x=0;x<(unsigned)MAP_STATE->unk_1c4->mapWidth;++x){unsigned t=MAP_STATE->mapTiles->tiles[MAP_STATE->mapTiles->rowStart[i]+x],k=MAP_TILE_TERRAIN(t);if(MAP_TILE_OWNER(t)==p && (k==6||k==8||k==10||k==11||k==14||k==20||k==22))++properties;}}
  port_power_draw_army_icon(pixels,p,0,120,y+8);
  port_power_draw_army_icon(pixels,p,2,120,y+24);
  port_power_draw_army_icon(pixels,p,1,152,y+16);
  port_power_draw_upper_number(pixels,units,144,y+8);
  if(concealed && !MAP_STATE->propertyGoal)port_ui_text(pixels,144,y+24,"?",0xff141b16);else port_power_draw_upper_number(pixels,properties,144,y+24);
  box(pixels,116,y+40,56,2,0xffe8f1f0);
  port_power_draw_upper_hud(pixels,p,192,y+4,concealed);
 }
}
static void survival_budget_draw(u32 *pixels){
 if(MAP_STATE->gameMode!=GAME_MODE_SURVIVAL || !port_survival_active())return;
 char text[40];unsigned mode=port_survival_course_mode(),left=port_survival_remaining();
 if(mode%3==0)snprintf(text,sizeof(text),"Time %u:%02u",left/3600,left/60%60);
 else if(mode%3==1)return; /* Money is already shown in the original CO funds panel. */
 else snprintf(text,sizeof(text),"Turns %u",left);
 box(pixels,112,176,144,16,0xfff8fbfa);port_ui_text(pixels,116,178,text,0xff141b16);
}
void port_battle_draw_top(uint32_t *pixels){
 const int *const move_types = art_Ov000_gTerrainPanelMoveTypes_int;
 const int (*const move_icon_pos)[2] = art_Ov000_gTerrainPanelIconPos_int_2;
 const int *const move_cost_pos = art_Ov000_gTerrainPanelCostPos_int;
 static const u8 move_icons[]={30,31,29,28,33,32,34,35,36};
 static const u8 repair[]={1,16,21};
 unsigned x,y,at,tile,terrain,slot,owner,size,n=0;
 static u8 photo[4096];
 size_t written,used;
 const u8 *picture,*palette;
 int Text_GetPrintWidth(const void *);
 BOOL GameFlag_IsSet(int);
 if(port_front_battle_background(pixels,MainLoop_GetFrameCount()))
  box(pixels,0,0,256,192,0xfff8f4da);

 slot=port_battle_selected_unit_slot();
 if(slot){
  MapUnit *unit=&MAP_STATE->units[slot];
  char health[16];
  port_battle_unit_intel(pixels,unit,(slot>>6)+1);
  snprintf(health,sizeof(health),"HP %u/10",((unsigned)unit->hp+9)/10);
  port_ui_text(pixels,8,8,health,0xff141b16);
  port_battle_draw_day_counter(pixels);survival_budget_draw(pixels);
  return;
 }

 if(MAP_STATE->cursorX<0 || MAP_STATE->cursorY<0 ||
    MAP_STATE->cursorX>=MAP_STATE->unk_1c4->mapWidth ||
    MAP_STATE->cursorY>=MAP_STATE->unk_1c4->mapHeight)return;
 at=MAP_STATE->mapTiles->rowStart[MAP_STATE->cursorY]+MAP_STATE->cursorX;
 tile=MAP_STATE->mapTiles->tiles[at];
 terrain=MAP_TILE_TERRAIN(tile);
 TerrainStats *stats=&Ov000_gTerrainStats[terrain];
 slot=MAP_STATE->mapTiles->unk_508[at];
 int visible=MAP_STATE->mapTiles->unk_2338[at];
 if(!visible || (slot && !UnitSlot_IsVisible((u16)slot)))slot=0;
 if((MAP_STATE->unk_1c4->fog || MAP_STATE->unk_1c4->weather==WEATHER_RAIN) &&
    !visible && terrain!=TERRAIN_HQ)tile&=31;

 port_battle_draw_terrain_frame(pixels);
 const char *name=stats->name.id?Text_Get(stats->name.id):"Unknown";
 port_ui_text(pixels,((84-Text_GetPrintWidth(name)/2)/8)*8,8,name,0xff141b16);
 owner=MAP_TILE_OWNER(tile);
 picture=port_terrain_photo(terrain,owner?MAP_STATE->players[owner].armyStyle:0,&size,&palette);
 if(picture && palette && !port_lz77(picture,size,photo,sizeof(photo),&written,&used) && written>=1536){
  for(y=0;y<64;++y)for(x=0;x<48;++x){
   unsigned t=x<32?(y/8)*4+x/8:32+(y/8)*2+(x-32)/8;
   unsigned offset=t*32+(y&7)*4+(x&7)/2,index=(photo[offset]>>((x&1)*4))&15;
   pixels[(8+y)*256+6+x]=ink(palette,index);
  }
 }
 port_ui_text(pixels,56,24,Text_Get(0xc00000a6),0xff141b16);
 for(unsigned i=0;i<(unsigned)(DoubleTerrainStars(MAP_STATE->currentPlayer,0,terrain)/10) && i<4;++i)
  port_front_icon(pixels,61,72+i*8,24);
 port_front_icon(pixels,223,56,40);
 int funds=IncreaseFunds(owner,terrain);
 if(funds>0)port_power_draw_upper_number(pixels,(unsigned)funds,96,40);
 else port_ui_text(pixels,80,40,Text_Get(0xc00000af),0xff141b16);
 for(unsigned i=0;i<ARRAY_COUNT(repair);++i){
  if(Ov000_gUnitStats[repair[i]].repairTerrain[terrain]){
   port_front_terrain_repair_icon(pixels,224,56,56);
   port_front_terrain_repair_icon(pixels,48+i,80,56);
   break;
  }
 }

 Player *player=&MAP_STATE->players[MAP_STATE->currentPlayer];
 unsigned co=MAP_STATE->coEffectsOn?(player->front.id&CO_ID_MASK):0;
 const s8 (*cost)[32]=(const s8 (*)[32])gCoTable[co].blocks[player->front.powerState].movementCost[player->moveChart];
 for(unsigned i=0;cost && i<ARRAY_COUNT(art_Ov000_gTerrainPanelMoveTypes_int) && n<ARRAY_COUNT(art_Ov000_gTerrainPanelIconPos_int_2);++i){
  int move=move_types[i];
  if(cost[move][terrain]<0 || (move==8 && !GameFlag_IsSet(59)))continue;
  port_front_icon(pixels,move_icons[i],move_icon_pos[n][0]*8,move_icon_pos[n][1]*8);
  port_power_draw_upper_number(pixels,(unsigned)cost[move][terrain],move_cost_pos[n*2]*8,move_cost_pos[n*2+1]*8);
  ++n;
 }
 if(stats->description.id)port_battle_draw_terrain_description(pixels,Text_Get(stats->description.id));
 if(slot)port_battle_unit_intel(pixels,&MAP_STATE->units[slot],(slot>>6)+1);
 else summary(pixels);
 port_battle_draw_day_counter(pixels);survival_budget_draw(pixels);
}
