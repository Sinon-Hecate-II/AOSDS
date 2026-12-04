#include "native_battle_art.h"
/* Native adapter for original cursor frame lists, arrow cells and range art. */
#include "task_runtime.h"
#include "move_route.h"
#include "battle_actions.h"
#include "battle_menu.h"
#include "production.h"
#include "map_view.h"
#include "campaign_battle.h"
#include "game/player.h"
#ifdef AWDS_RETAIL_AI_INTEGRATION
#include "retail_ai/retail_ai_host.h"
#include "retail_ai/capture_view.h"
#endif
#include <stddef.h>
#include "host_files.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static const u16 *const cursor_pulse = art_data_02139308_u16;
static const u8 *const cursor_file = art_data_0213a7d0_u8;
/* Match Map3d_LoadTextures: 027/028 cursor, 029/02a route arrows. */
static u8 cursor_tiles[0x1000],cursor_palette[32],arrow_tiles[0xa00],arrow_palette[32];
static const u16 (*const arrow_cells)[5] = art_gMovePathArrowCells_u16_5;
int port_feedback_init(void){
 const char *root=getenv("AWDS_FILES");char path[1024];FILE *file;unsigned i;
 const char *names[]={"028","02a"};u8 *palettes[]={cursor_palette,arrow_palette};
 u32 File_UnpackTo(void *,const char *);
 if(!root)root="extract/files";
 port_file_register(cursor_tiles,sizeof(cursor_tiles));File_UnpackTo(cursor_tiles,"/bmap/027");
 port_file_register(arrow_tiles,sizeof(arrow_tiles));File_UnpackTo(arrow_tiles,"/bmap/029");
 for(i=0;i<2;++i){
  if(snprintf(path,sizeof(path),"%s/bmap/%s",root,names[i])>=(int)sizeof(path))return -1;
  file=fopen(path,"rb");if(!file)return -1;
  if(fread(palettes[i],1,32,file)!=32){fclose(file);return -1;}fclose(file);
 }
 return PortTask_IsHalted()?-1:0;
}
/* Map3d_InitScreen enables highlight shading. The four vertex intensities
 * come from ShimmerLevels_Update, not the 2D BG range-tile palette cycle. */
static const u8 (*const shimmer)[128] = art_shimmer;
static const u16 *const range_toon = art_gMap3dToonTable_u16;
u32 port_feedback_range_colour(u32 under,unsigned frame,unsigned px,unsigned py,int in_range){
 unsigned step=(frame&127)>>1;
 /* Quad order: top-right, bottom-right, bottom-left, top-left. */
 unsigned v0=shimmer[0][step],v1=shimmer[1][step],v2=shimmer[2][step],v3=shimmer[3][step];
 unsigned level=px+py>=16?(v0*(16-py)+v1*(px+py-16)+v2*(16-px))/16:(v0*px+v2*py+v3*(16-px-py))/16;
 unsigned toon=in_range?range_toon[level]:0;u32 out=0xff000000;
 for(unsigned c=0;c<3;++c){unsigned shift=c*8,tex=(under>>shift)&255,add=(toon>>(c==0?10:c==1?5:0))&31;
  unsigned value=in_range?(tex*level+add*255)/31:tex*23/31;if(value>255)value=255;out|=value<<shift;
 }return out;
}
static unsigned feedback_frame,route_count,drop_directions;
static int drop_active,drop_x,drop_y;
static unsigned route_x[PORT_ROUTE_CAPACITY],route_y[PORT_ROUTE_CAPACITY];
int MainLoop_GetFrameCount(void);
static u32 colour(unsigned c){return 0xff000000|((c&31)*255/31<<16)|(((c>>5)&31)*255/31<<8)|((c>>10)&31)*255/31;}
static unsigned direction(unsigned from,unsigned to){
 if(route_x[to]>route_x[from])return 1;
 if(route_y[to]>route_y[from])return 2;
 if(route_x[to]<route_x[from])return 3;
 if(route_y[to]<route_y[from])return 4;
 return 0;
}
void port_feedback_prepare(void){
 const unsigned *xs,*ys;unsigned i;
 feedback_frame=(unsigned)MainLoop_GetFrameCount();route_count=0;
 /* Unload has its own adjacent range. Keep the movement cost map intact
  * for the transport's pending move and for returning to its action menu. */
 drop_active=port_battle_unload_range(&drop_x,&drop_y,&drop_directions);
 if(drop_active)return;
 if(!port_battle_move_selection_active() || port_menu_active() || port_battle_motion_active())return;
 route_count=port_battle_route(MAP_STATE->cursorX,MAP_STATE->cursorY,&xs,&ys);
 for(i=0;i<route_count;++i){route_x[i]=xs[i];route_y[i]=ys[i];}
}
uint32_t port_feedback_ground(int x,int y,uint32_t under){
 unsigned tx,ty,px,py,i;
 if(x<0 || y<0 || x>=MAP_STATE->unk_1c4->mapWidth*16 || y>=MAP_STATE->unk_1c4->mapHeight*16)return under;
 tx=(unsigned)x/16;ty=(unsigned)y/16;px=(unsigned)x&15;py=(unsigned)y&15;
 if(drop_active){
  int dx=(int)tx-drop_x,dy=(int)ty-drop_y;
  unsigned bit=0;
  if(!dx && dy==-1)bit=PORT_DROP_UP;
  if(!dx && dy==1)bit=PORT_DROP_DOWN;
  if(!dy && dx==-1)bit=PORT_DROP_LEFT;
  if(!dy && dx==1)bit=PORT_DROP_RIGHT;
  return port_feedback_range_colour(under,feedback_frame,px,py,(drop_directions&bit)!=0);
 }
 if((port_battle_move_selection_active() || port_battle_range_preview_active()) &&
    !port_battle_motion_active()){
  int cost=MAP_STATE->rangeMap[ty][tx];
  under=port_feedback_range_colour(under,feedback_frame,px,py,cost>=0);
 }
 for(i=0;route_count>1 && i<route_count;++i)if(tx==route_x[i] && ty==route_y[i]){
  unsigned next=i+1<route_count?direction(i,i+1):0,prev=i?direction(i,i-1):0;
  unsigned offset=arrow_cells[next][prev]*32+py*8+px/2,index;
  if(offset>=sizeof(arrow_tiles))break;
  index=(arrow_tiles[offset]>>((px&1)*4))&15;
  if(index)under=colour(arrow_palette[index*2]|arrow_palette[index*2+1]<<8);
  break;
 }
 return under;
}
static unsigned half(unsigned offset){return cursor_file[offset]|cursor_file[offset+1]<<8;}
static void feedback_cursor_at(uint32_t *pixels,unsigned frame,unsigned style,int world_x,int world_y){
 static const unsigned sizes[3][4][2]={{{8,8},{16,16},{32,32},{64,64}},{{16,8},{32,8},{32,16},{64,32}},{{8,16},{8,32},{16,32},{32,64}}};
 
 unsigned table=half(2),entry=table+half(table+style*2),end=entry,total=0,time,cell,index,count,i;
 if(port_battle_motion_active())return;
 while(end+3<sizeof(art_data_0213a7d0_u8) && half(end)){total+=half(end);end+=4;}
 if(!total)return;
 time=frame%total;
 while(entry<end && time>half(entry)){time-=half(entry);entry+=4;}
 index=half(entry+2);cell=half(0);cell+=half(cell+index*2);count=half(cell);cell+=2;
 for(i=0;i<count && cell+5<sizeof(art_data_0213a7d0_u8);++i,cell+=6){
  unsigned a=half(cell),b=half(cell+2),c=half(cell+4),shape=a>>14,size=b>>14,w,h,x,y;
  int ox=(int)(b&511),oy=(int)(a&255);
  if(shape>=3)continue;
  if(ox>=256)ox-=512;
  if(oy>=128)oy-=256;
  w=sizes[shape][size][0];h=sizes[shape][size][1];
  for(y=0;y<h;++y)for(x=0;x<w;++x){
   unsigned sx=(b&0x1000)?w-1-x:x,sy=(b&0x2000)?h-1-y:y;
   unsigned offset=(c&1023)*32+sy*w/2+sx/2,ink;int px,py;
   if(offset>=sizeof(cursor_tiles))continue;
   ink=(cursor_tiles[offset]>>((sx&1)*4))&15;if(!ink)continue;
   port_map_camera_point(world_x+ox+(int)x,world_y+oy+(int)y,&px,&py);
   if(px<0 || px>=256 || py<0 || py>=192)continue;
   pixels[py*256+px]=colour(ink==4?cursor_pulse[(frame>>2)&15]:(cursor_palette[ink*2]|cursor_palette[ink*2+1]<<8));
  }
 }
}

/* Ov006_CheckToolAtCursor selects style 1 normally, 5 for the erase tool.
 * MapCursor_GetAnimation selects the corner variant; SpriteCells_Draw3d
 * uses textured world-plane quads, not separately projected texels. */
#include "design_cursor_cells.h"
void port_feedback_editor_cursor(uint32_t *pixels,unsigned frame,int world_x,int world_y,int erase)
{
 int Screen_AddCornerIndex(int,int,int);
 world_x+=8;world_y+=8;
 unsigned style=Screen_AddCornerIndex(world_x,world_y,erase?8:0);
 size_t cell=0;
 unsigned count=port_design_cursor_frame(cursor_file,sizeof(art_data_0213a7d0_u8),style,frame,&cell);
 u8 palette[32];memcpy(palette,cursor_palette,sizeof(palette));
 unsigned pulse=cursor_pulse[(frame>>2)&15];palette[8]=pulse;palette[9]=pulse>>8;
 for(unsigned i=0;i<count;++i,cell+=6){
  PortDesignCursorPart part;
  if(!port_design_cursor_part(cursor_file+cell,sizeof(cursor_tiles),&part))continue;
  port_map_camera_effect_cell(pixels,world_x+part.x,world_y+part.y,part.width,part.height,part.flip,cursor_tiles+part.offset,palette);
 }
}

void port_feedback_cursor(uint32_t *pixels,unsigned frame)
{
 enum { TARGET_CURSOR_TRAVEL_FRAMES = 6 };
 static int was_targeting, source_x, source_y, target_x, target_y;
 static unsigned changed_at, last_frame;
 int x = MAP_STATE->cursorX * 16 + 8, y = MAP_STATE->cursorY * 16 + 8;
 int targeting = port_battle_targeting_active() && !port_campaign_check_pointer();
 if (targeting && was_targeting && frame - last_frame <= 1) {
  unsigned elapsed = frame - changed_at;
  int step = elapsed < TARGET_CURSOR_TRAVEL_FRAMES ? elapsed : TARGET_CURSOR_TRAVEL_FRAMES;
  int shown_x = source_x + (target_x - source_x) * step / TARGET_CURSOR_TRAVEL_FRAMES;
  int shown_y = source_y + (target_y - source_y) * step / TARGET_CURSOR_TRAVEL_FRAMES;
  if (x != target_x || y != target_y) {
   source_x = shown_x;
   source_y = shown_y;
   target_x = x;
   target_y = y;
   changed_at = frame;
  }
  x = shown_x;
  y = shown_y;
 } else {
  source_x = target_x = x;
  source_y = target_y = y;
  changed_at = frame;
 }
 was_targeting = targeting;
 last_frame = frame;
 if (port_campaign_check_pointer()) return;
 if(port_menu_delete_active()){
#ifdef AWDS_RETAIL_AI_INTEGRATION
  if(PortRetailAi_CaptureViewPending())return;
#endif
  /* Style 5 uses the same original hammer as Design Room erase. */
  port_feedback_editor_cursor(pixels,frame,x-8,y-8,1);return;
 }

 if (MAP_STATE->players[MAP_STATE->currentPlayer].controller==PLAYER_CONTROLLER_AI) {
  int attack=0,shown=-1;
#ifdef AWDS_RETAIL_AI_INTEGRATION
  shown=PortRetailAi_CursorPosition(&x,&y,&attack);
#endif
  if (shown<0)
   shown=MAP_STATE->mapTiles->unk_2338[MAP_TILE_INDEX(MAP_STATE->cursorX,MAP_STATE->cursorY)]!=0;
  if (shown) feedback_cursor_at(pixels,frame,attack?16:0,x,y);
  return;
 }

 PortCombatForecast forecast;
 int attack_cursor = targeting || port_battle_forecast(&forecast);
 unsigned style = attack_cursor ? 16 : 0;
 if (!style && !port_battle_selection_active() && !port_menu_active() &&
     port_production_available(MAP_STATE->cursorX,MAP_STATE->cursorY)) {
  int screen_x,screen_y;
  int Screen_AddCornerIndex(int x,int y,int base);
  port_map_camera_point(x,y,&screen_x,&screen_y);
  style = Screen_AddCornerIndex(screen_x,screen_y,4);
 }
 feedback_cursor_at(pixels,frame,style,x,y);
}
void port_feedback_marker_frame(uint32_t *pixels,unsigned frame,int x,int y,unsigned style){if(style==7){x+=8;y+=8;style=18;}else if(style==12 || style==13){x+=8;y+=16;style=style==12?20:19;}else if(style>=14 && style<=17)style+=7;else if(style==18 || style==19){x+=8;y+=8;style+=7;}feedback_cursor_at(pixels,frame,style,x,y);}
void port_feedback_marker(uint32_t *pixels,int x,int y,unsigned style){port_feedback_marker_frame(pixels,(unsigned)MainLoop_GetFrameCount(),x,y,style);}
