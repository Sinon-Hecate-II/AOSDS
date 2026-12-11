#include "native_battle_art.h"
#include "native_data.h"
#include "native_presentation.h"
#include "game/visual_mode.h"
/* Host presentation of original title/mode resources. Main-menu pages use
 * the same physical bottom-screen layout regardless of host display mode.
 * Original menu pages, label quad producer, keyboard handler and help lookup
 * remain in use. Full original boot/overlay and mode lifecycles are separate. */
#include "task_runtime.h"
#include "frontend.h"
#include "game/Unk_02290118.h"
#include "game/unlocks.h"
#include "game/map_header.h"
#include "retail_save.h"
#include "boot_sequence.h"
#include "title_entry.h"
#include "battle_save.h"
#include "battle_state.h"
#include "game/terrain.h"
#include "design_terrain.h"
#include "camera_state.h"
#include "game/unit_stats.h"
#include "battle_actions.h"
#include "campaign_battle.h"
#include "campaign_dialogue_skip.h"
#include "map_view.h"
#include "unit_audio.h"
#include "native_audio.h"
#include "game/math.h"
#include "host_input.h"
#include "battle_menu.h"
#include "game/main_menu.h"
#include "game/unlocks.h"
#include "game/wallpaper_task.h"
#include "game/map_data.h"
#include "game/menu_button.h"
#include "game/keypad.h"
#include "game/save_progress.h"
#include "video.h"
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include "native_map_data.h"
enum { VERSUS_LIST_COUNT=7, VERSUS_DESIGN_LIST=6 };
static VersusMap versus_maps[PORT_VERSUS_CATALOG_COUNT+LINK_DESIGN_MAPS_PER_PLAYER];
static unsigned versus_visible_count;
static int versus_ds,setup_blocked;
static unsigned ds_first_map,ds_first_choice;
static unsigned versus_choice,versus_playlist,versus_saved[VERSUS_LIST_COUNT];
static unsigned map_page_size(void);
/* Single-screen viewport coordinates (DS logical pixels). Keep rendering and
 * hit testing on the same grid; the dual-screen selector stays 3 x 9. */
enum {
 SINGLE_MAP_ROWS = 5,
 SINGLE_MAP_LIST_X = 6, SINGLE_MAP_LIST_Y = 84,
 SINGLE_MAP_ROW_WIDTH = 84, SINGLE_MAP_ROW_HEIGHT = 19,
 SINGLE_MAP_TRACK_X = 92, SINGLE_MAP_TRACK_WIDTH = 7,
 SINGLE_MAP_FRAME_Y = 76, SINGLE_MAP_FRAME_ROWS = 14,
 SINGLE_MAP_CATEGORY_Y = 40, SINGLE_MAP_CATEGORY_HEIGHT = 32,
 SINGLE_MAP_LIST_WIDTH = 104
};
/* Relative to the current category, never an absolute catalogue index. */
static unsigned single_map_first;
static unsigned single_map_visible_start(void);
static void single_map_scroll_begin(int y);
static void single_map_scroll_to(int y);
#define VERSUS_MAP_COUNT versus_visible_count
static unsigned versus_category(unsigned list){return list==VERSUS_DESIGN_LIST?MAP_CASE_DESIGN:list+2;}
static unsigned versus_list(unsigned category){return category==MAP_CASE_DESIGN?VERSUS_DESIGN_LIST:category-2;}
static void versus_mode(int ds){
 port_custom_maps_refresh();
 versus_ds=ds;ds_first_map=ds_first_choice=0;setup_blocked=0;versus_visible_count=0;
 for(unsigned i=0;i<PORT_VERSUS_CATALOG_COUNT;++i){
  const VersusMap *m=&port_versus_catalog[i];
  if(!ds || (m->players==2 && m->category>=2 && m->category<=6))versus_maps[versus_visible_count++]=*m;
 }
 for(unsigned slot=0;slot<LINK_DESIGN_MAPS_PER_PLAYER;++slot){
  VersusMap m;
  if(port_custom_map_preview(MAP_CUSTOM_FIRST+slot,&m) && (!ds || m.players==2))
   versus_maps[versus_visible_count++]=m;
 }
 versus_choice=versus_playlist=single_map_first=0;memset(versus_saved,0,sizeof(versus_saved));
}
static unsigned versus_start(void){unsigned i;for(i=0;i<VERSUS_MAP_COUNT;++i)if(versus_maps[i].category==versus_category(versus_playlist))return i;return 0;}
static unsigned versus_count(void){unsigned i,count=0;for(i=0;i<VERSUS_MAP_COUNT;++i)count+=versus_maps[i].category==versus_category(versus_playlist);return count;}
static unsigned versus_neighbor(unsigned list,int right){
 for(unsigned step=0;step<VERSUS_LIST_COUNT;++step){list=(list+(right?1:VERSUS_LIST_COUNT-1))%VERSUS_LIST_COUNT;for(unsigned i=0;i<VERSUS_MAP_COUNT;++i)if(versus_maps[i].category==versus_category(list))return list;}
 return versus_playlist;
}
static void versus_cycle(int right){
 versus_saved[versus_playlist]=versus_choice-versus_start();
 versus_playlist=versus_neighbor(versus_playlist,right);
 versus_choice=versus_start()+versus_saved[versus_playlist];
 single_map_first=0;
}


static MainMenuPage page;
static MainMenuPage *page_pointer=&page;
MainMenuPage **data_0229c71c=&page_pointer;
SaveGameFlagsMid gGameFlagsMid;
u8 gGameFlagsHigh[8];
Unk_0229e148 data_0229e148;
static int screen,loaded,draw_failed,block_confirm,launch_pending;
static unsigned campaign_phase,campaign_mission;
static unsigned campaign_music(void);
int Shop_HardCampaign(u32);
static int hard_shop;
static unsigned frame,notice_page,wallpaper_origin,opening;
static int intro_translate,intro_scale=4096;
static unsigned band_scroll,band_timer,band_step,band_picture;
static u8 band_tiles[2048];
int port_front_opening(void){return opening!=0;}
static int intro_enabled,boot_presented;
static unsigned intro_steps=1;
/* The SDL host can catch up missed presentation frames without changing
 * the deterministic one-step default used by renderer tests. */
void port_front_intro_steps(unsigned count){intro_steps=count;}
static int title_entry_engaged,title_entry_skipped;
static unsigned title_entry_age;
static int title_entry_active(void);
void port_front_intro_enable(int enabled){intro_enabled=enabled!=0;}
int port_front_intro_active(void){return port_boot_sequence_active();}
int port_front_intro_frame(void){return boot_presented || port_boot_sequence_active();}
static u32 sound_room_music(void);
u32 port_front_music(void){if(screen==PORT_FRONT_SOUND_ROOM)return sound_room_music();if(screen==PORT_FRONT_SHOP)return 12;if(screen==PORT_FRONT_DESIGN)return 0x34;if(screen==PORT_FRONT_CAMPAIGN)return campaign_phase<3?51:campaign_music();if(screen==PORT_FRONT_TITLE && title_entry_engaged && title_entry_age>=PORT_TITLE_IDLE_LIMIT && !port_boot_sequence_active())return UINT32_MAX;if(screen==PORT_FRONT_TITLE && title_entry_engaged && !title_entry_skipped && title_entry_age<215 && !port_boot_sequence_active())return 41;return port_boot_sequence_active()?port_boot_sequence_music():screen==PORT_FRONT_TITLE?66:7;}
static int dual_layout;
/* Main-menu pages always occupy the retail physical lower screen. The
 * display mode changes presentation only, never these menu coordinates. */
enum { MENU_SCREEN_CENTER_Y = 96 };
static int menu_row_y(unsigned row){return MENU_SCREEN_CENTER_Y-((int)page.entryCount+1)*12+16+(int)row*24;}
static unsigned map_page_size(void){return dual_layout?27:SINGLE_MAP_ROWS;}
void port_front_dual(int enabled){dual_layout=enabled!=0;}
/* The combined single-screen map selector already displays both sets of
 * information. Its interactive lower view must remain visible. */
int port_front_screen_swap_allowed(void){return dual_layout || (screen!=PORT_FRONT_MAPS && screen!=PORT_FRONT_WAR_ROOM);}
static void versus_page(int next){
 unsigned size=map_page_size(),count=versus_count(),pages=(count+size-1)/size,row=versus_choice-versus_start();
 if(!count)return;
 unsigned page=(row/size+(next?1:pages-1))%pages,index=page*size+row%size;
 if(index>=count)index=count-1;
 versus_choice=versus_start()+index;
}
static void setup_validate_teams(void);static void setup_begin_cos(void);static int setup_click(int,int);static int setup_input(void);static void setup_change(int);static int setup_next(void);
static int setup_enabled=1;
static unsigned setup_co[4]={CO_JAKE,CO_SASHA,CO_JAVIER,CO_GRIMM},setup_partner[4]={CO_RACHEL,CO_COLIN,CO_EAGLE,CO_SENSEI},setup_cpu[4]={0,1,1,1},setup_team[4]={0,1,2,3},setup_row,setup_funds=1000,setup_visual=1,setup_fog,setup_weather,setup_land,setup_days,setup_goal,setup_powers=1,setup_ai=AI_BEHAVIOUR_GENERAL;
void port_front_setup_enable(int value){setup_enabled=value;}
static int setup_open(void){if(!setup_enabled && !versus_ds)return 1;screen=PORT_FRONT_CO_SETUP;setup_row=0;setup_goal=0;setup_visual=gPlayRecords.visualMode<=VISUAL_D?gPlayRecords.visualMode:VISUAL_A;setup_validate_teams();setup_begin_cos();return 0;}
static int versus_pick(void){
 if(versus_ds && !ds_first_map){ds_first_map=versus_maps[versus_choice].id;ds_first_choice=versus_choice;versus_choice=versus_playlist=single_map_first=0;memset(versus_saved,0,sizeof(versus_saved));return 0;}
 return setup_open();
}
static void versus_back(void){
 if(versus_ds && ds_first_map){ds_first_map=0;versus_choice=ds_first_choice;versus_playlist=versus_list(versus_maps[versus_choice].category);}
 else screen=PORT_FRONT_START_VERSUS;
}
static int versus_input(void){
 unsigned start,count,row;
 if(gKeypad->pressed&PAD_BUTTON_B){versus_back();return 0;}
 if(gKeypad->pressed&PAD_BUTTON_L){versus_cycle(0);return 0;}
 if(gKeypad->pressed&PAD_BUTTON_R){versus_cycle(1);return 0;}
 start=versus_start();count=versus_count();row=versus_choice-start;
 if(!count)return 0;
 if(map_page_size()==27){
  unsigned base=row/27*27,within=row%27,col=within/9,r=within%9,available=count-base,cols,rows;
  if(available>27)available=27;
  cols=(available+8)/9;
  if(gKeypad->repeat&PAD_KEY_RIGHT)col=(col+1)%cols;
  if(gKeypad->repeat&PAD_KEY_LEFT)col=(col+cols-1)%cols;
  rows=available-col*9;if(rows>9)rows=9;if(r>=rows)r=rows-1;
  if(gKeypad->repeat&PAD_KEY_DOWN)r=(r+1)%rows;
  if(gKeypad->repeat&PAD_KEY_UP)r=(r+rows-1)%rows;
  versus_choice=start+base+col*9+r;
  if(gKeypad->pressed&PAD_BUTTON_X)versus_page(1);
  if(gKeypad->pressed&PAD_BUTTON_Y)versus_page(0);
 }else{
  if(gKeypad->repeat&PAD_KEY_DOWN)row=(row+1)%count;
  if(gKeypad->repeat&PAD_KEY_UP)row=(row+count-1)%count;
  if(gKeypad->pressed&PAD_KEY_RIGHT)row=(row+SINGLE_MAP_ROWS)%count;
  if(gKeypad->pressed&PAD_KEY_LEFT)row=(row+count-(SINGLE_MAP_ROWS%count))%count;
  versus_choice=start+row;
  if(gKeypad->pressed&PAD_BUTTON_X)versus_page(1);
  if(gKeypad->pressed&PAD_BUTTON_Y)versus_page(0);
  single_map_visible_start();
 }
 return (gKeypad->pressed&PAD_BUTTON_A)?versus_pick():0;
}
static u32 help_id;
static u8 cursors[14];
static const char *notice_title;
static u32 title_background[256*192],wall[256*192],scratch[256*192];
static u8 labels[0x1a300],palettes[19*32],menu_resource[1116];
static u8 logo[32768],logo_palette[512],prompt_tiles[8192],prompt_map[2048],prompt_palette[32],copyright_tiles[2048],copyright_palette[32];
static u32 *draw_pixels;
void MainMenu_BuildPage0(void);
void MainMenu_BuildPage1(void);
void MainMenu_BuildPage2(void);
void MainMenu_BuildPage3(void);
void MainMenu_BuildPage4(void);
void MainMenu_BuildPage5(void);
void MainMenu_BuildPage6(void);
void MainMenu_BuildPage7(void);
void MainMenu_BuildPage8(void);
void MainMenu_BuildPage9(void);
void MainMenu_BuildPage10(void);
void MainMenu_BuildPage13(void);
void MainMenu_HandleKeys(MenuButton *);
void MainMenu_DrawPage(void);
void MainMenu_ShowHelpText(void);
void MainMenu_Init(void);
const void *Text_Get(u32);
static int read_file(const char *name,u8 **data,size_t *size){
 const char *root=getenv("AWDS_FILES");char path[1024];FILE *file;long length;
 if(!root)root="extract/files";
 if(snprintf(path,sizeof(path),"%s/%s",root,name)>=(int)sizeof(path))return -1;
 file=fopen(path,"rb");if(!file)return -1;
 if(fseek(file,0,SEEK_END) || (length=ftell(file))<=0 || length>2097152 || fseek(file,0,SEEK_SET)){fclose(file);return -1;}
 *data=malloc((size_t)length);if(!*data){fclose(file);return -1;}
 if(fread(*data,1,(size_t)length,file)!=(size_t)length){free(*data);*data=NULL;fclose(file);return -1;}
 fclose(file);*size=(size_t)length;return 0;
}
static int load(const char *name,u8 *destination,size_t capacity,int compressed){
 u8 *data=NULL;size_t size=0,written,used;int result=-1;
 if(read_file(name,&data,&size)){
  port_diagnostic("Asset read failed: %s",name);
  return -1;
 }
 if(compressed){result=port_lz77(data,size,destination,capacity,&written,&used);if(!result && written!=capacity)result=-1;}
 else if(size==capacity){memcpy(destination,data,size);result=0;}
 if(result)port_diagnostic("Asset data invalid: %s",name);
 free(data);return result;
}
static u32 colour(const u8 *palette,unsigned i){
 unsigned v=palette[i*2]|(palette[i*2+1]<<8),r=v&31,g=(v>>5)&31,b=(v>>10)&31;
 return 0xff000000|((r*255/31)<<16)|((g*255/31)<<8)|(b*255/31);
}
static int load_bg(const char *tiles_path,const char *map_path,const char *palette_path,unsigned w,unsigned h,size_t ts,size_t ps,u32 *out){
 u8 *tiles=malloc(ts),*map=malloc(w*h*2),*palette=malloc(ps);int result=-1;
 if(!tiles || !map || !palette)goto done;
 if(load(tiles_path,tiles,ts,1) || load(map_path,map,w*h*2,1) || load(palette_path,palette,ps,0))goto done;
 result=port_text_bg(tiles,ts,map,w*h*2,palette,ps,4,(int)w,(int)h,0,0,out);
 done:free(tiles);free(map);free(palette);return result;
}
typedef struct FrontBg {u8 tiles[61440],map[4096],palette[512];size_t ts,ps;unsigned width,bpp,height;} FrontBg;
static FrontBg title_layers[4],wall_layers[3];
static unsigned wallpaper_selection,wallpaper_phase_offset;
static int wallpaper_read(unsigned id,FrontBg *background);
static u8 tp_icons[4096],tp_icons2[2048],ui_palette[32];
static u8 mode_letters[7168],mode_ends[4096],mode_palettes[64],medal_tiles[128],medal_panel[2048],medal_palettes[64];
static const u8 *const mode_widths = art_data_02159814_u8;
static int bg_load(FrontBg *bg,const char *tiles,const char *map,const char *pal,size_t ts,size_t ps,unsigned width){
 bg->ts=ts;bg->ps=ps;bg->width=width;bg->bpp=4;
 return load(tiles,bg->tiles,ts,1) || load(map,bg->map,width*32*2,1) || load(pal,bg->palette,ps,0);
}
static int bg_draw(FrontBg *bg,unsigned x,u32 *pixels){return port_text_bg(bg->tiles,bg->ts,bg->map,bg->width*64,bg->palette,bg->ps,(int)bg->bpp,(int)bg->width,32,x,0,pixels);}
static u32 wrap_pixels[256*192];
/* Only 320 columns of the far title BG's 512-pixel map are painted. */
static int title_bg_draw(FrontBg *bg,unsigned scroll,unsigned period,u32 *pixels){
 unsigned y,start;scroll%=period;
 if(bg_draw(bg,scroll,pixels))return -1;
 start=period-scroll;
 if(start<256){if(bg_draw(bg,0,wrap_pixels))return -1;for(y=0;y<192;++y)memcpy(pixels+y*256+start,wrap_pixels+y*256,(256-start)*sizeof(u32));}
 return 0;
}
static const u8 *const common_controls_packed = art_data_ov000_022cf9b0_u8;
static const u8 *const common_palette = art_data_02138c68_u8;
static u8 common_controls[2560];
static int map_skin_load(void);
static int extra_resources(void){
 u8 *data=NULL;size_t size,written,used;
 if(map_skin_load() || port_lz77(common_controls_packed,sizeof(art_data_ov000_022cf9b0_u8),common_controls,sizeof(common_controls),&written,&used) || written!=sizeof(common_controls))return -1;
 if(load("ohashi/res_tpicon_lang_E",tp_icons,sizeof(tp_icons),1) || load("ohashi/res_tpicon2_lang_E",tp_icons2,sizeof(tp_icons2),1) || load("bmap/0a0",ui_palette,32,0))return -1;
 if(bg_load(&title_layers[0],"rikiishi/0ba","rikiishi/0bc","rikiishi/0bb",26624,256,64) ||
    bg_load(&title_layers[1],"rikiishi/0bd","rikiishi/0bf","rikiishi/0be",8192,32,32) ||
    bg_load(&title_layers[2],"rikiishi/0c0","rikiishi/0c2","rikiishi/0c1",27648,256,64) ||
    bg_load(&title_layers[3],"rikiishi/0c3","rikiishi/0c5","rikiishi/0c4",17408,32,32))return -1;
 if(read_file("ohashi/res_wall_base",&data,&size))return -1;
 if(size<0x1ab0){free(data);return -1;}
 {unsigned i;const unsigned offsets[2][2]={{0,0x984},{0xd70,0x169c}};
  for(i=0;i<2;++i){FrontBg *b=&wall_layers[i];b->ts=8192;b->ps=32;b->width=64;b->bpp=4;
   if(port_lz77(data+offsets[i][0],size-offsets[i][0],b->tiles,sizeof(b->tiles),&written,&used) || written!=8192 ||
      port_lz77(data+offsets[i][1],size-offsets[i][1],b->map,sizeof(b->map),&written,&used) || written!=4096){free(data);return -1;}
   memcpy(b->palette,data+0x1a90,32);
  }
 }free(data);data=NULL;
 wallpaper_selection=port_front_wallpaper_load();
 wallpaper_phase_offset=0;
 if(wallpaper_selection>=WALLPAPER_COUNT || wallpaper_read(wallpaper_selection,&wall_layers[2])){
  wallpaper_selection=0;
  if(wallpaper_read(0,&wall_layers[2]))return -1;
 }
 if(read_file("ohashi/res_modefont",&data,&size))return -1;
 if(size<0x1034 || port_lz77(data,size,mode_letters,sizeof(mode_letters),&written,&used) || written!=sizeof(mode_letters) ||
    port_lz77(data+0x954,size-0x954,mode_ends,sizeof(mode_ends),&written,&used) || written!=sizeof(mode_ends)){free(data);return -1;}
 memcpy(mode_palettes,data+0xff4,64);free(data);data=NULL;
 if(read_file("ohashi/res_history_medal",&data,&size))return -1;
 if(size<0x474 || port_lz77(data,size,medal_tiles,sizeof(medal_tiles),&written,&used) || written!=sizeof(medal_tiles) ||
    port_lz77(data+0x314,size-0x314,medal_panel,sizeof(medal_panel),&written,&used) || written!=sizeof(medal_panel)){free(data);return -1;}
 memcpy(medal_palettes,data+0x2b4,32);memcpy(medal_palettes+32,data+0x454,32);free(data);return 0;
}
/* 1D OBJ character layout used by the original mode font and medal cells. */
static void sprite(u32 *pixels,int x,int y,unsigned w,unsigned h,const u8 *tiles,const u8 *pal){
 unsigned dx,dy;for(dy=0;dy<h;++dy)for(dx=0;dx<w;++dx){
  int px=x+(int)dx,py=y+(int)dy;unsigned at=((dy/8)*(w/8)+dx/8)*32+(dy&7)*4+(dx&7)/2;
  unsigned ink=tiles[at]>>((dx&1)*4)&15;
  if(ink && px>=0 && px<256 && py>=0 && py<192)pixels[py*256+px]=colour(pal,ink);
 }
}
/* Icon 335 is four 1D OBJ cells, as in data_027c01dc. */
static void setup_frame(u32 *pixels,int x,int y)
{
 const u8 *palette;
 const u8 *port_front_co_frame_tiles(const u8 **palette_out);
 const u8 *tiles=port_front_co_frame_tiles(&palette);
 sprite(pixels,x,y,32,32,tiles,palette);
 sprite(pixels,x+32,y,16,32,tiles+16*32,palette);
 sprite(pixels,x,y+32,32,16,tiles+24*32,palette);
 sprite(pixels,x+32,y+32,16,16,tiles+32*32,palette);
}
/* Monochrome cursor corners match the retail rectangle; avoid interpreting
 * the TP label sheet as complete cursor cells. */
static void corner(u32 *pixels,int x,int y,int flipx,int flipy){
 unsigned part=(unsigned)flipy*2+(unsigned)flipx;
 sprite(pixels,x,y,8,8,common_controls+256+part*64,common_palette);
}
static void back_button(u32 *pixels){sprite(pixels,224,160,32,32,common_controls+512,common_palette);}
static int wallpaper(u32 *pixels,int upper){
 unsigned age=wallpaper_phase_offset+(frame>wallpaper_origin?frame-wallpaper_origin-1:0);
 unsigned i,step=(age/4)&127,phase=step>>4,b=phase<3?0:phase==3?step&15:phase<7?16:16-(step&15);
 unsigned scroll=age/8;
 if(bg_draw(&wall_layers[upper?0:1],(32+scroll)&63,pixels) || bg_draw(&wall_layers[2],64-(scroll&63),scratch))return -1;
 for(i=0;i<256*192;++i){u32 a=pixels[i]?pixels[i]:colour(wall_layers[upper?0:1].palette,0),c=scratch[i]?scratch[i]:colour(wall_layers[2].palette,0);unsigned r,g,v;
  r=(((a>>16)&255)*(16-b)+((c>>16)&255)*b)/16;g=(((a>>8)&255)*(16-b)+((c>>8)&255)*b)/16;v=((a&255)*(16-b)+(c&255)*b)/16;
  pixels[i]=0xff000000|(r<<16)|(g<<8)|v;
 }return 0;
}
static void mode_heading(u32 *pixels,u32 text_id){
 const char *text=(const char *)Text_Get(text_id);unsigned i,width=0;int x;
 for(i=0;text[i] && i<40;++i){unsigned ch=(unsigned char)text[i],glyph=ch=='*'?26:ch=='-'?27:ch>='A'&&ch<='Z'?ch-'A':ch>='a'&&ch<='z'?ch-'a':28;width+=glyph<28?mode_widths[glyph]:16;}
 if(i)width-=(i-1)*2;
 x=128-(int)width/2;sprite(pixels,x-42,0,64,64,mode_ends,mode_palettes+32);
 for(i=0;text[i] && i<40;++i){unsigned ch=(unsigned char)text[i],glyph=ch=='*'?26:ch=='-'?27:ch>='A'&&ch<='Z'?ch-'A':ch>='a'&&ch<='z'?ch-'a':28;
  if(glyph<28)sprite(pixels,x,16,16,32,mode_letters+glyph*256,mode_palettes);
  x+=(glyph<28?mode_widths[glyph]:16)-2;
 }sprite(pixels,x-19,0,64,64,mode_ends+2048,mode_palettes+32);
}
#include "frontend_map_skin.inc.c"
#include "frontend_single_map.inc.c"
#include "frontend_setup.inc.c"
#include "campaign_finale.h"
#include "frontend_campaign.inc.c"
#include "frontend_display.inc.c"
#include "frontend_design.inc.c"
#include "frontend_results.inc.c"
int port_front_two_maps(void){return versus_ds && screen!=PORT_FRONT_CAMPAIGN;}
unsigned port_front_first_map(void){return versus_ds?ds_first_map:0;}
unsigned port_front_second_map(void){return versus_ds && ds_first_map?versus_maps[versus_choice].id:0;}
unsigned port_front_map_count(void){return versus_visible_count;}
unsigned port_front_map_id(void){if(screen==PORT_FRONT_WAR_ROOM)return port_front_war_map();if(screen==PORT_FRONT_SURVIVAL)return port_survival_current_map();return screen==PORT_FRONT_CAMPAIGN?campaign_missions[campaign_mission].id:versus_maps[versus_choice].id;}
#include "frontend_title_entry.inc.c"
int port_front_title_entry_active(void){return title_entry_active();}
/* Draw the original lower-screen prompt at its retail position or shifted
 * down into the combined title composition. Transparent tiles stay intact. */
static int title_prompt_draw(u32 *pixels,int offset){
 int x,y;
 if(port_text_bg(prompt_tiles,sizeof(prompt_tiles),prompt_map,sizeof(prompt_map),prompt_palette,sizeof(prompt_palette),4,32,32,0,0,scratch))return -1;
 for(y=0;y<192;++y){int py=y+offset;if(py<0 || py>=192)continue;
  for(x=0;x<256;++x)if(scratch[y*256+x])pixels[py*256+x]=scratch[y*256+x];
 }
 return 0;
}
static int title_draw(u32 *pixels,int upper){
 unsigned i,layer=upper?0:2;
 if(title_bg_draw(&title_layers[layer],frame/12,320,pixels) || title_bg_draw(&title_layers[layer+1],frame/6,256,scratch))return -1;
 for(i=0;i<256*192;++i){if(!pixels[i])pixels[i]=colour(title_layers[layer].palette,0);if(scratch[i]){
  u32 a=scratch[i],b=pixels[i];unsigned wa=upper?14:2,wb=upper?4:14,r,g,v;
  r=(((a>>16)&255)*wa+((b>>16)&255)*wb)/16;g=(((a>>8)&255)*wa+((b>>8)&255)*wb)/16;v=((a&255)*wa+(b&255)*wb)/16;
  if(r>255)r=255;
  if(g>255)g=255;
  if(v>255)v=255;
  pixels[i]=0xff000000|(r<<16)|(g<<8)|v;
 }}
 if(upper){
  title_entry_logo_at(pixels,48);
  if(!title_entry_engaged || title_entry_skipped || title_entry_age>=125)for(i=0;i<7;++i)sprite(pixels,16+(int)i*32,174,32,16,copyright_tiles+i*256,copyright_palette);
 }else if(!title_entry_engaged || title_entry_skipped || title_entry_age>=125){
  if(title_prompt_draw(pixels,0))return -1;
 }title_entry_white(pixels);title_idle_black(pixels);return 0;
}
void HelpText_Show(u32 id,int tile){(void)tile;help_id=id;}
void MainMenu_ShowRecordHelp(int value){(void)value;port_task_fault("record help page unavailable");}
void MainMenu_DrawRankIcon(int x,int y,int value){(void)x;(void)y;(void)value;port_task_fault("campaign rank page unavailable");}
static void menu_palette_tick(void)
{
 for(unsigned i=0;i<18;++i){
  unsigned colour_offset=0x1dc+page.palette*32+8;
  memcpy(palettes+i*32+22,menu_resource+colour_offset,2);
  if(i<9)memcpy(palettes+i*32+24,menu_resource+0x41c+((frame/4)&15)*2,2);
 }
}

static void bind_buttons(void);
static void build_page(unsigned number);
#include "frontend_medals.inc.c"
#include "frontend_history.inc.c"
#include "frontend_war_room.inc.c"
#include "frontend_shop.inc.c"
#include "frontend_sound_room.inc.c"
#include "frontend_design_co.inc.c"
#include "frontend_survival.inc.c"
#include "frontend_combat_mode.inc.c"
#include "frontend_gallery.inc.c"
void MainMenu_StartPageFlip(int next,int slide);
#include "frontend_campaign_slots.inc.c"
static void build_page(unsigned number){
 switch(number){
 case 0:MainMenu_BuildPage0();break;
 case 1:MainMenu_BuildPage1();break;
 case 2:MainMenu_BuildPage2();break;
 case 3:MainMenu_BuildPage3();break;
 case 4:MainMenu_BuildPage4();break;
 case 5:MainMenu_BuildPage5();break;
 case 6:MainMenu_BuildPage6();break;
 case 7:MainMenu_BuildPage7();break;
 case 8:MainMenu_BuildPage8();break;
 case 9:MainMenu_BuildPage9();break;
 case 12: /* Retail Combat difficulty selector (func_020308c8). */
  data_021599d0->page=12;page.title=5;page.palette=3;page.entryCount=3;
  for(unsigned i=0;i<3;++i){page.entries[i].kind=25+i;page.entries[i].palette=3;page.entries[i].hidden=0;}
  break;
 case 13:MainMenu_BuildPage13();break;
 default:port_task_fault("unsupported native main-menu page");return;
 }
 if(number==1){
  campaign_slots_refresh();
  page.entries[0].hidden=campaign_occupied==(1u<<SAVE_PROFILE_COUNT)-1;
  page.entries[1].hidden=!campaign_occupied;
 }
 if(number==2)page.entries[1].hidden=!port_battle_save_map_for(PORT_SUSPEND_WAR_ROOM);
 if(number==3)page.entries[1].hidden=!port_battle_save_map_for(0);
 if(number==4)page.entries[1].hidden=!port_survival_can_resume();
 /* Retail Combat Continue is a validated between-stage checkpoint. */
 if(number==5)page.entries[1].hidden=!cm_can_resume();
 bind_buttons();
}
void MainMenu_StartPageFlip(int next,int slide){
 unsigned current=data_021599d0->page;
 cursors[current]=(u8)gMenuCursor->selectedId;
 data_021599d0->prevPage=current;data_021599d0->nextPage=next;
 data_021599d0->slide=slide;data_021599d0->flipFrames=16;
}
static const char *mode_name(unsigned p){static const char *names[]={"Select Mode","Campaign","War Room","Versus","Survival","Combat","Other Modes","Wireless","Design Room"};return p<9?names[p]:"Select Mode";}
static void confirm(MenuButton *button){
 unsigned p=data_021599d0->page,kind=page.entries[button->id].kind;
 cursors[p]=button->id;
 if(p==0){MainMenu_StartPageFlip((int)kind+1,1);return;}
 if(p==6 && (kind==7 || kind==10)){MainMenu_StartPageFlip(kind==7?7:8,1);return;}
 if((p==2 || p==3) && kind==12){
  int mode=p==2?PORT_SUSPEND_WAR_ROOM:PORT_SUSPEND_VERSUS;
  unsigned saved=port_battle_save_map_for(mode);
  if(saved){port_battle_save_select(mode);launch_pending=PORT_FRONT_LAUNCH_CONTINUE;return;}
  build_page(p);return;
 }
 if(p==1 && kind==11 && GameFlag_IsSet(0x20) && port_retail_save_enabled()){
  campaign_difficulty_open();
  return;
 }
 if(p==1 && (kind==11 || kind==12)){campaign_slots_open(kind==12,0);return;}
 if(p==5 && kind==11){if(GameFlag_IsSet(41))MainMenu_StartPageFlip(12,1);else if(cm_open(0,5))port_diagnostic("Combat resources unavailable");return;}
 if(p==5 && kind==12){if(!cm_resume())port_diagnostic("Combat checkpoint unavailable");return;}
 if(p==5 && kind==28){if(cm_manual_open())port_diagnostic("Combat manual resources unavailable");return;}
 if(p==12 && kind>=25 && kind<=27){if(cm_open(kind-25,12))port_diagnostic("Combat resources unavailable");return;}
 if(p==4 && kind==11){MainMenu_StartPageFlip(9,1);return;}
 if(p==4 && kind==12){if(!survival_resume_front())build_page(4);return;}
 if(p==9 && kind>=13 && kind<=15){static const unsigned modes[]={1,2,0};if(survival_open(modes[kind-13]))port_diagnostic("Survival resources unavailable");return;}
 if(p==2 && kind==11){if(war_open())port_diagnostic("War Room resources unavailable");return;}
 if(p==6 && kind==6){if(history_open())port_diagnostic("History resources unavailable");return;}
 if(p==6 && kind==5){if(shop_open())port_diagnostic("Shop resources unavailable");return;}
 if(p==6 && kind==9){if(gallery_open())port_diagnostic("Gallery resources unavailable");return;}
 if(p==6 && kind==8){if(sound_open())port_diagnostic("Sound Room resources unavailable");return;}
 if(p==8 && kind==16){if(dc_open())port_diagnostic("CO editor resources unavailable");return;}
 if(p==8 && kind==18){display_open();return;}
 if(p==3 && kind==11){notice_page=p;screen=PORT_FRONT_START_VERSUS;build_page(13);return;}
 if(p==8 && kind==17){design_open();screen=PORT_FRONT_DESIGN;return;}
 if(p==13){versus_mode(kind!=29);if(versus_ds){static const unsigned first[]={CO_JAKE,CO_SASHA},second[]={CO_RACHEL,CO_COLIN};for(unsigned i=0;i<2;++i){if(!setup_co[i])setup_co[i]=first[i];if(!setup_partner[i] || setup_partner[i]==setup_co[i]){setup_partner[i]=second[i];if(setup_partner[i]==setup_co[i])setup_partner[i]=setup_co[i]==CO_JAKE?CO_RACHEL:CO_JAKE;}}}screen=PORT_FRONT_MAPS;map_origin=frame;return;}
 if(p==6){static const char *names[]={"Battle Maps","History","Wireless","Sound Room","Gallery","Design Room"};notice_title=kind>=5 && kind<=10?names[kind-5]:mode_name(p);}
 else notice_title=mode_name(p);
 notice_page=p;screen=PORT_FRONT_NOTICE;
}
static void cancel(MenuButton *button){
 unsigned p=data_021599d0->page;cursors[p]=button->id;
 if(p==13){screen=PORT_FRONT_MODES;build_page(3);return;}
 if(p==9){MainMenu_StartPageFlip(4,0);return;}
 if(p==12){MainMenu_StartPageFlip(5,0);return;}
 if(p==0 || p==6){screen=PORT_FRONT_TITLE;if(intro_enabled){title_entry_begin(1);title_entry_age=25;}return;}
 MainMenu_StartPageFlip(p==7 || p==8?6:0,0);
}
static void bind_buttons(void){
 unsigned i,cursor=cursors[data_021599d0->page];
 memset(gMenuButtons,0,MENU_BUTTON_COUNT*sizeof(MenuButton));
 if(cursor>=page.entryCount || page.entries[cursor].hidden)cursor=0;
 for(i=0;i<page.entryCount;++i){gMenuButtons[i].id=(u8)i;gMenuButtons[i].active=!page.entries[i].hidden;gMenuButtons[i].onConfirm=confirm;gMenuButtons[i].onCancel=cancel;}
 while(page.entries[cursor].hidden && cursor+1<page.entryCount)++cursor;
 MenuButton_Select((int)cursor);MainMenu_ShowHelpText();
}
void port_front_resume(void){
 opening=0;intro_translate=0;intro_scale=4096;wallpaper_origin=frame;block_confirm=1;screen=PORT_FRONT_MODES;data_021599d0->flipFrames=0;build_page(0);port_input_init();
}
int port_front_init(void){
 if(!port_native_ui_load() || !port_native_presentation_load() || !port_versus_catalog_load())return -1;
 u8 *packed=NULL;size_t size=0,written=0,used=0;unsigned i;
 port_front_close();
 versus_mode(0);
 if(extra_resources())goto bad;
 if(load_bg("rikiishi/0c0","rikiishi/0c2","rikiishi/0c1",64,32,27648,256,title_background))goto bad;
 if(load_bg("rikiishi/0c3","rikiishi/0c5","rikiishi/0c4",32,32,17408,32,scratch))goto bad;
 /* Reframe the two-screen title into one view: sky above, original island
  * background below. Retain the original logo and start/copyright sprites. */
 {int y;unsigned x;
  for(y=191;y>=64;--y)memcpy(title_background+y*256,title_background+(y-64)*256,256*sizeof(u32));
  for(y=0;y<64;++y)for(x=0;x<256;++x){
   unsigned r=24+(unsigned)y*96/64,g=66+(unsigned)y*115/64,b=136+(unsigned)y*82/64;
   u32 cloud=scratch[y*256+x];
   if(cloud){r=(r*3+((cloud>>16)&255))/4;g=(g*3+((cloud>>8)&255))/4;b=(b*3+(cloud&255))/4;}
   title_background[y*256+x]=0xff000000|(r<<16)|(g<<8)|b;
  }
 }
 if(load("rikiishi/0c6",logo,sizeof(logo),1) || load("rikiishi/0c8",logo_palette,sizeof(logo_palette),0) ||
    load("rikiishi/0cd",prompt_tiles,sizeof(prompt_tiles),1) || load("rikiishi/0cf",prompt_map,sizeof(prompt_map),1) || load("rikiishi/0ce",prompt_palette,sizeof(prompt_palette),0) ||
    load("rikiishi/0d0",copyright_tiles,sizeof(copyright_tiles),1) || load("rikiishi/0d1",copyright_palette,sizeof(copyright_palette),0))goto bad;
 if(read_file("ohashi/res_modemenu_lang_E",&packed,&size))goto bad;
 if(size<0x5c98 || port_lz77(packed,size,labels,sizeof(labels),&written,&used) || written!=sizeof(labels)){free(packed);packed=NULL;goto bad;}
 memcpy(palettes+0x240,packed+0x5c78,32);
 free(packed);packed=NULL;
 if(load("ohashi/res_modemenu",menu_resource,sizeof(menu_resource),0))goto bad;
 memcpy(palettes,menu_resource+0x1dc,18*32);
 if(port_lz77(menu_resource,sizeof(menu_resource),band_tiles,sizeof(band_tiles),&written,&used) || written!=sizeof(band_tiles))goto bad;
 if(read_file("ohashi/res_wall_base",&packed,&size))goto bad;
 {
  u8 tiles[8192],map[4096],palette[32];
  if(size<0x1ab0 || port_lz77(packed+0xd70,size-0xd70,tiles,sizeof(tiles),&written,&used) || written!=sizeof(tiles) ||
     port_lz77(packed+0x169c,size-0x169c,map,sizeof(map),&written,&used) || written!=sizeof(map)){free(packed);packed=NULL;goto bad;}
  memcpy(palette,packed+0x1a90,32);
  if(port_text_bg(tiles,sizeof(tiles),map,sizeof(map),palette,sizeof(palette),4,64,32,0,0,wall)){free(packed);packed=NULL;goto bad;}
 }
 free(packed);packed=NULL;
 for(i=0;i<256*192;++i){if(!wall[i])wall[i]=0xfffff5d5;if(!title_background[i])title_background[i]=0xff70a8dc;}
 memset(cursors,0,sizeof(cursors));MainMenu_Init();data_021599d0->flipFrames=0;build_page(0);screen=PORT_FRONT_TITLE;frame=0;wallpaper_origin=0;loaded=1;block_confirm=0;if(intro_enabled && port_boot_sequence_begin()){port_task_fault(port_boot_sequence_error());return -1;}return 0;
 bad:free(packed);port_task_fault("title/menu asset missing or invalid");return -1;
}
void port_front_close(void){port_map_editor_close();if(campaign_return_stage)port_audio_music_fade(-1,127,0);campaign_return_stage=0;campaign_fx_draw_count=0;port_boot_sequence_close();intro_steps=1;boot_presented=0;title_entry_engaged=title_entry_skipped=0;title_entry_age=0;opening=0;intro_translate=0;intro_scale=4096;band_scroll=band_timer=band_step=band_picture=0;launch_pending=0;loaded=0;screen=PORT_FRONT_TITLE;frame=0;memset(cursors,0,sizeof(cursors));}
int port_front_screen(void){return screen;}
unsigned port_front_campaign_mission(void){return campaign_mission;}
unsigned port_front_campaign_phase(void){return campaign_phase;}
unsigned port_front_campaign_text_id(void){return campaign_phase>=CAMPAIGN_EPILOGUE?ending_text_id():campaign_phase<3?0x21000000+campaign_phase:(campaign_phase==5 || campaign_phase==6)?campaign_current_dialogue()->text:0;}
unsigned port_front_page(void){return data_021599d0->page;}
unsigned port_front_selection(void){return gMenuCursor->selectedId;}
static int design_front_action(int action)
{
 if(action==DESIGN_PLAY){
  design_stroke_active=0;design_transition=0;
  port_map_editor_suspend();
  return PORT_FRONT_LAUNCH_DESIGN;
 }
 if(action==DESIGN_LEAVE){
  port_map_editor_close();
  screen=PORT_FRONT_MODES;
  build_page(8);
 }
 return 0;
}

int port_front_input(u16 held){
 unsigned previous;
 if(block_confirm){if(held&(PAD_BUTTON_A|PAD_BUTTON_B|PAD_BUTTON_START))held=0;else block_confirm=0;}
 if(screen!=PORT_FRONT_DESIGN && screen!=PORT_FRONT_COMBAT && (held&PAD_BUTTON_START))held|=PAD_BUTTON_A;
 port_input_update(held);
 if(screen==PORT_FRONT_GALLERY){gallery_keys(gKeypad->pressed,gKeypad->held);return 0;}
 if(screen==PORT_FRONT_COMBAT){cm_keys(gKeypad->pressed,gKeypad->repeat);return 0;}
 if(screen==PORT_FRONT_SURVIVAL){survival_keys(gKeypad->pressed,gKeypad->repeat);int launch=launch_pending;launch_pending=0;return launch;}
 if(screen==PORT_FRONT_SOUND_ROOM){sound_keys(gKeypad->pressed,gKeypad->repeat);return 0;}
 if(screen==PORT_FRONT_DESIGN_CO){dc_keys(gKeypad->pressed,gKeypad->repeat);return 0;}
 if(screen==PORT_FRONT_SHOP){shop_keys(gKeypad->pressed,gKeypad->repeat);return 0;}
 if(screen==PORT_FRONT_WAR_ROOM){war_keys(gKeypad->pressed,gKeypad->repeat);int launch=launch_pending;launch_pending=0;return launch;}
 if(screen==PORT_FRONT_HISTORY){history_keys(gKeypad->pressed,gKeypad->repeat);return 0;}
 if(screen==PORT_FRONT_DISPLAY){display_keys(gKeypad->pressed,gKeypad->repeat);return 0;}
 if(screen==PORT_FRONT_CAMPAIGN_DIFFICULTY)return campaign_difficulty_keys(gKeypad->pressed);
 if(screen==PORT_FRONT_CAMPAIGN_SLOTS)return campaign_slots_keys(gKeypad->pressed,gKeypad->repeat);
 if(screen==PORT_FRONT_DESIGN)
  return design_front_action(design_input(gKeypad->pressed,gKeypad->repeat));
 if(screen==PORT_FRONT_CAMPAIGN){int action=campaign_keys(gKeypad->pressed,gKeypad->repeat);if(action==2)return 3;if(action){if(campaign_return_stage)port_audio_music_fade(-1,127,0);campaign_return_stage=0;campaign_fx_draw_count=0;screen=PORT_FRONT_MODES;build_page(action==4?0:1);}return 0;}
 if(port_boot_sequence_active()){port_boot_sequence_input(gKeypad->pressed&(PAD_BUTTON_A|PAD_BUTTON_START),0);return 0;}
 if(screen==PORT_FRONT_TITLE && title_entry_active()){block_confirm=1;return 0;}
 if(screen==PORT_FRONT_CO_SETUP || screen==PORT_FRONT_RULES)return setup_input();
 if(screen==PORT_FRONT_MAPS)return versus_input();
 if(screen==PORT_FRONT_TITLE){if(gKeypad->pressed&PAD_BUTTON_A){wallpaper_origin=frame;screen=PORT_FRONT_MODES;opening=1;band_scroll=band_timer=band_step=0;build_page(0);}return 0;}
 if(screen==PORT_FRONT_NOTICE){
  if(hard_shop && (gKeypad->pressed&PAD_BUTTON_A)){port_campaign_buy_hard();return 0;}
  if(gKeypad->pressed&PAD_BUTTON_B)hard_shop=0;
  if(gKeypad->pressed&PAD_BUTTON_B){screen=notice_page==13?PORT_FRONT_START_VERSUS:PORT_FRONT_MODES;build_page(notice_page);return 0;}
  if(gKeypad->pressed&PAD_BUTTON_A){screen=notice_page==13?PORT_FRONT_START_VERSUS:PORT_FRONT_MODES;build_page(notice_page);}return 0;
 }
 if(opening || data_021599d0->flipFrames)return 0;
 previous=gMenuCursor->selectedId;
 if(gMenuCursor->selected)MainMenu_HandleKeys(gMenuCursor->selected);
 if(previous!=gMenuCursor->selectedId){cursors[data_021599d0->page]=(u8)gMenuCursor->selectedId;MainMenu_ShowHelpText();}
 {int launch=launch_pending;launch_pending=0;return launch;}
}
/* Original page producer emits linear 4bpp texture quads. Retain its atlas
 * offsets and palette banks; place the menu into a single host view. */
void Gx_DrawTexturedQuadFormat(int x,int y,int z,int size_s,int size_t,int format,u32 address,u32 palette,int flip_x,int flip_y){
 unsigned w,h,dx,dy;int top;
 if(!draw_pixels){port_task_fault("menu quad outside native render pass");return;}
 (void)z;
 if(format!=3 || size_s<0 || size_s>4 || size_t<0 || size_t>4 || palette>=sizeof(palettes) || palette%32){draw_failed=1;return;}
 w=8u<<size_s;h=8u<<size_t;
 if(address>sizeof(labels) || w*h/2>sizeof(labels)-address){draw_failed=1;return;}
 top=MENU_SCREEN_CENTER_Y;
 for(dy=0;dy<h;++dy)for(dx=0;dx<w;++dx){
  int px=x+128+(int)dx,py=top+y+(int)dy;
  py=96+(py-96)*intro_scale/4096+intro_translate;
  unsigned sx=flip_x?w-1-dx:dx,sy=flip_y?h-1-dy:dy,index=(labels[address+(sy*w+sx)/2]>>((sx&1)*4))&15;
  if(data_021599d0->flipFrames){
   int phase=data_021599d0->flipFrames,fold=phase>8?phase-8:8-phase;
   if(!fold)continue;
   if(data_021599d0->slide>=2)px=128+(px-128)*fold/8;
   else py=90+(py-90)*fold/8;
  }
  if(index && px>=0 && px<256 && py>=0 && py<192)draw_pixels[py*256+px]=colour(palettes+palette,index);
 }
}
static void text_center(u32 *pixels,int y,const char *text){
 unsigned width=0,i;extern u8 Ov000_gGlyphWidths[];
 for(i=0;text[i] && i<80;++i)width+=Ov000_gGlyphWidths[(u8)text[i]]+1;
 port_ui_text(pixels,width<256?(256-(int)width)/2:8,y,text,0xffffffff);
}
static void help_at(u32 *pixels,int y){
 const u8 *p=Text_Get(help_id);char line[64];unsigned used=0,width=0,lines=0;extern u8 Ov000_gGlyphWidths[];
 unsigned guard;
 for(guard=0;*p && guard<256 && lines<(page.entryCount==6?1u:2u);++guard){
  unsigned ch=*p++,cw;
  if(ch==13){line[used]=0;port_ui_text(pixels,8,y,line,0xffffffff);y+=13;used=width=0;++lines;continue;}
  if(ch<32)continue;
  cw=Ov000_gGlyphWidths[ch]+1;
  if(width+cw>240 || used==62){line[used]=0;port_ui_text(pixels,8,y,line,0xffffffff);y+=13;used=width=0;++lines;if(lines==(page.entryCount==6?1u:2u))break;}
  line[used++]=(char)ch;width+=cw;
 }
 if(used && lines<(page.entryCount==6?1u:2u)){line[used]=0;port_ui_text(pixels,8,y,line,0xffffffff);}
}
#include "frontend_opening.inc.c"
int port_front_draw(u32 *pixels){
 unsigned i,x,y;
 if(!loaded)return -1;
 ++frame;draw_failed=0;boot_presented=0;
 if(screen==PORT_FRONT_GALLERY)return gallery_draw(pixels,0);
 if(screen==PORT_FRONT_COMBAT)return cm_draw(pixels,0);
 if(screen==PORT_FRONT_SURVIVAL)return survival_draw(pixels,0);
 if(screen==PORT_FRONT_SOUND_ROOM)return sound_draw(pixels,0);
 if(screen==PORT_FRONT_DESIGN_CO)return dc_draw(pixels,0);
 if(screen==PORT_FRONT_SHOP)return shop_draw(pixels,0);
 if(screen==PORT_FRONT_WAR_ROOM)return war_draw(pixels,0);
 if(screen==PORT_FRONT_HISTORY)return history_draw(pixels,0);
 if(screen==PORT_FRONT_DISPLAY)return display_draw(pixels,0);
 if(screen==PORT_FRONT_CAMPAIGN_DIFFICULTY)return campaign_difficulty_draw(pixels,0);
 if(screen==PORT_FRONT_CAMPAIGN_SLOTS)return campaign_slots_draw(pixels,0);
 if(screen==PORT_FRONT_DESIGN)return design_draw(pixels,0);
 if(screen==PORT_FRONT_CAMPAIGN)return campaign_draw(pixels,0);
 if(port_boot_sequence_active()){unsigned steps=intro_steps;intro_steps=1;boot_presented=1;while(steps && port_boot_sequence_active()){--steps;if(port_boot_sequence_step()){port_task_fault(port_boot_sequence_error());return -1;}}if(!port_boot_sequence_active()){block_confirm=1;frame=wallpaper_origin=0;title_entry_begin(port_boot_sequence_skipped());title_entry_advance(steps);}return port_boot_sequence_draw(pixels,0);}
 if(screen==PORT_FRONT_TITLE && title_entry_engaged){
  title_entry_advance(intro_steps);intro_steps=1;
  if(title_entry_age>=PORT_TITLE_REPLAY_AGE){
   /* Replay the complete OV004 boot sequence, not a new frontend/save session. */
   title_entry_engaged=title_entry_skipped=0;title_entry_age=0;
   frame=wallpaper_origin=0;block_confirm=1;
   if(port_boot_sequence_begin()){port_task_fault(port_boot_sequence_error());return -1;}
   boot_presented=1;return port_boot_sequence_draw(pixels,0);
  }
 }
 if(screen==PORT_FRONT_CO_SETUP || screen==PORT_FRONT_RULES)return setup_draw(pixels,0);
 if(screen==PORT_FRONT_MAPS)return dual_layout?map_selector_bottom(pixels):single_map_draw(pixels);
 if(screen==PORT_FRONT_TITLE){
  if(dual_layout)return title_draw(pixels,0);
  memcpy(pixels,title_background,sizeof(title_background));
  if(title_bg_draw(&title_layers[2],frame/12,320,scratch))return -1;
  for(y=64;y<192;++y)for(x=0;x<256;++x)if(scratch[(y-64)*256+x])pixels[y*256+x]=scratch[(y-64)*256+x];
  /* Reframe the original flying logo and white flash into the existing
   * one-screen title composition. Prompt/copyright appear only after flight. */
  title_entry_logo_at(pixels,4);
  if(!title_entry_engaged || title_entry_skipped || title_entry_age>=125){
  /* Match the always-visible retail prompt, below the one-screen logo. */
  if(title_prompt_draw(pixels,32))return -1;
  for(y=0;y<16;++y)for(x=0;x<224;++x){unsigned piece=x/128,local=x%128,at=piece*1024+(local/32)*256+(local%32/8)*32+(y/8)*128+(y&7)*4+(local&7)/2,index;
   if(at>=sizeof(copyright_tiles))continue;
   index=(copyright_tiles[at]>>((local&1)*4))&15;
   if(index)pixels[(y+174)*256+x+16]=colour(copyright_palette,index);
  }
  }
  title_entry_white(pixels);title_idle_black(pixels);return 0;
 }
 if(wallpaper(pixels,0))return -1;
 cursor_band_step();
 if(opening_draw(pixels))return draw_failed?-1:0;
 draw_pixels=pixels;
 menu_palette_tick();
 cursor_band_draw(pixels);
 MainMenu_DrawPage();
 if(data_021599d0->flipFrames){
  --data_021599d0->flipFrames;
  if(data_021599d0->flipFrames==8){
   if(data_021599d0->nextPage==10)campaign_slots_build();
   else build_page(data_021599d0->nextPage);
  }
 }else{
  int row=menu_row_y(gMenuCursor->selectedId);
  corner(pixels,36,row-4,0,0);corner(pixels,212,row-4,1,0);corner(pixels,36,row+20,0,1);corner(pixels,212,row+20,1,1);
 }
 if(screen==PORT_FRONT_MODES || screen==PORT_FRONT_START_VERSUS){sprite(pixels,224,128,32,32,tp_icons2+1024,common_palette);back_button(pixels);}
 if(screen==PORT_FRONT_NOTICE && hard_shop){
  selector_window(pixels,24,48,26,11);
  int state=Shop_HardCampaign(0x20);
  port_ui_text(pixels,32,56,Text_Get(0xc0000192),0xff162221);
  char balance[32];
  snprintf(balance,sizeof(balance),"%u / 1000",gPlayRecords.points);
  port_ui_text(pixels,32,80,balance,0xff162221);
  if(state==SHOP_ITEM_BOUGHT)port_ui_text(pixels,32,104,"Purchased",0xff162221);
  else if(state==SHOP_ITEM_LOCKED)port_ui_text(pixels,32,104,"Clear Normal Campaign",0xff162221);
  else if(gPlayRecords.points<1000)port_ui_text(pixels,32,104,"Not enough points",0xff162221);
  else sprite(pixels,224,128,32,32,common_controls+1024,common_palette);
  back_button(pixels);
 }else if(screen==PORT_FRONT_NOTICE){
  for(y=48;y<142;++y)for(x=16;x<240;++x)pixels[y*256+x]=(y==48 || y==141 || x==16 || x==239)?0xffffffff:0xff203048;
  text_center(pixels,56,notice_title);text_center(pixels,80,"Not available yet.");text_center(pixels,110,"Z / X Back");
 }
 draw_pixels=NULL;return draw_failed?-1:0;
}

static int versus_pointer_index(int x,int y)
{
 unsigned index;
 if(dual_layout){
  if(x<0 || x>=216 || y<40 || y>=184)return -1;
  index=((versus_choice-versus_start())/27)*27+(unsigned)(x/72)*9+(unsigned)(y-40)/16;
 }else{
  if(x<SINGLE_MAP_LIST_X || x>=SINGLE_MAP_LIST_X+SINGLE_MAP_ROW_WIDTH ||
     y<SINGLE_MAP_LIST_Y || y>=SINGLE_MAP_LIST_Y+SINGLE_MAP_ROWS*SINGLE_MAP_ROW_HEIGHT)return -1;
  index=single_map_visible_start()+(unsigned)(y-SINGLE_MAP_LIST_Y)/SINGLE_MAP_ROW_HEIGHT;
 }
 return index<versus_count()?(int)(versus_start()+index):-1;
}

int port_front_click(int x,int y){
 if(screen==PORT_FRONT_GALLERY){gallery_click(x,y);return 0;}
 if(screen==PORT_FRONT_COMBAT){cm_click(x,y);return 0;}
 if(screen==PORT_FRONT_SURVIVAL){survival_click(x,y);int launch=launch_pending;launch_pending=0;return launch;}
 if(screen==PORT_FRONT_SOUND_ROOM){sound_click(x,y);return 0;}
 if(screen==PORT_FRONT_DESIGN_CO){dc_click(x,y);return 0;}
 if(screen==PORT_FRONT_SHOP){shop_click(x,y);return 0;}
 if(screen==PORT_FRONT_WAR_ROOM){war_click(x,y);int launch=launch_pending;launch_pending=0;return launch;}
 if(screen==PORT_FRONT_HISTORY){history_click(x,y);return 0;}
 if(screen==PORT_FRONT_DISPLAY){display_click(x,y);return 0;}
 if(screen==PORT_FRONT_CAMPAIGN_DIFFICULTY)return campaign_difficulty_click(x,y);
 if(screen==PORT_FRONT_CAMPAIGN_SLOTS)return campaign_slots_click(x,y);
 if(screen==PORT_FRONT_DESIGN)return design_front_action(design_click(x,y));
 if(screen==PORT_FRONT_CAMPAIGN){int action=campaign_click(x,y);if(action==2)return 3;if(action){screen=PORT_FRONT_MODES;build_page(action==4?0:1);}return 0;}
 unsigned row;
 if(port_boot_sequence_active()){port_boot_sequence_input(0,1);return 0;}
 if(title_entry_active())return 0;
 if(!loaded || opening)return 0;
 if(x<0 || x>=256 || y<0 || y>=192)return 0;
 if(screen==PORT_FRONT_CO_SETUP || screen==PORT_FRONT_RULES)return setup_click(x,y);
 if(screen==PORT_FRONT_MAPS && dual_layout){
  if(y<32 && x>=32 && x<64){versus_cycle(0);return 0;}
  if(y<32 && x>=192 && x<224){versus_cycle(1);return 0;}
  if(x>=224 && y>=96){if(y<128)versus_page(0);else if(y<160)versus_page(1);else versus_back();return 0;}
 }
 if(screen==PORT_FRONT_MAPS && !dual_layout){
  if(y>=SINGLE_MAP_CATEGORY_Y && y<SINGLE_MAP_CATEGORY_Y+SINGLE_MAP_CATEGORY_HEIGHT){
   if(x<20){versus_cycle(0);return 0;}
   if(x>=SINGLE_MAP_LIST_WIDTH-20 && x<SINGLE_MAP_LIST_WIDTH){versus_cycle(1);return 0;}
  }
  if(x>=224 && y>=160){versus_back();return 0;}
  if(single_map_track_hit(x,y)){single_map_scroll_begin(y);return 0;}
 }
 if(screen==PORT_FRONT_MAPS){
  int index=versus_pointer_index(x,y);
  if(index>=0){if((unsigned)index==versus_choice)return versus_pick();versus_choice=(unsigned)index;}
  return 0;
 }
 if(screen==PORT_FRONT_TITLE){wallpaper_origin=frame;screen=PORT_FRONT_MODES;opening=1;band_scroll=band_timer=band_step=0;build_page(0);return 0;}

 if(screen==PORT_FRONT_NOTICE && hard_shop){
  if(x>=224 && y>=160)port_front_input(PAD_BUTTON_B);
  else if(x>=24 && x<232 && y>=48 && y<136)port_campaign_buy_hard();
  return 0;
 }
 if(screen==PORT_FRONT_NOTICE){
  if(y<104 || y>142)return 0;
  if(screen==PORT_FRONT_START_VERSUS && x<128){screen=PORT_FRONT_MAPS;return 0;}
  screen=notice_page==13?PORT_FRONT_START_VERSUS:PORT_FRONT_MODES;build_page(notice_page);return 0;
 }
 if(data_021599d0->flipFrames)return 0;
 if(x>=224 && y>=128){if(y>=160){cancel(gMenuCursor->selected);}else MainMenu_StartPageFlip(data_021599d0->page>=6 && data_021599d0->page<=8?0:6,3);return 0;}
 if(x<29 || x>226)return 0;
 for(row=0;row<page.entryCount;++row){
  int top=menu_row_y(row);
  int height=24;
  if(y>=top && y<top+height && !page.entries[row].hidden && gMenuButtons[row].active){MenuButton *b=MenuButton_Select((int)row);MainMenu_ShowHelpText();confirm(b);{int launch=launch_pending;launch_pending=0;return launch;}}
 }
 return 0;
}

int port_front_pointer(const PortPointerEvent *event)
{
 static int list_press=-1,confirm_on_release,scroll_drag,war_press=-1,war_confirm_release;
 int x=event->x,y=event->y;
 if(screen==PORT_FRONT_GALLERY){gallery_pointer(event);return 0;}
 if(event->phase==PORT_POINTER_PRESS){
  list_press=war_press=-1;scroll_drag=0;
  if(screen==PORT_FRONT_WAR_ROOM && !dual_layout && !war_notice){
   if(x>=WAR_RECORD_X && x<WAR_RECORD_X+WAR_RECORD_W && y>=WAR_RECORD_Y)return port_front_click(x,y);
   if(single_map_track_hit(x,y)){scroll_drag=2;war_scroll_begin(y);return 0;}
   int index=war_pointer_index(x,y);
   if(index>=0){war_press=index;war_confirm_release=(unsigned)index==war_positions[war_list];war_positions[war_list]=(unsigned)index;return 0;}
  }
  if(screen==PORT_FRONT_MAPS && !dual_layout && single_map_track_hit(x,y)){
   scroll_drag=1;single_map_scroll_begin(y);return 0;
  }
  if(screen==PORT_FRONT_MAPS){
   int index=versus_pointer_index(x,y);
   if(index>=0){
    list_press=index;
    confirm_on_release=(unsigned)index==versus_choice;
    versus_choice=(unsigned)index;
    return 0;
   }
  }
  return port_front_click(x,y);
 }

 if(scroll_drag){
  if(scroll_drag==1 && screen==PORT_FRONT_MAPS && !dual_layout && event->phase!=PORT_POINTER_CANCEL)
   single_map_scroll_to(y);
  if(scroll_drag==2 && screen==PORT_FRONT_WAR_ROOM && !dual_layout && !war_notice && event->phase!=PORT_POINTER_CANCEL)
   war_scroll_to(y);
  if(event->phase!=PORT_POINTER_DRAG)scroll_drag=0;
  return 0;
 }
 if(screen==PORT_FRONT_DESIGN && design_stroke_active){
  if(event->phase!=PORT_POINTER_CANCEL && !design_intro && design_panel==DESIGN_PANEL_NONE)
   design_stroke(x,y);
  if(event->phase!=PORT_POINTER_DRAG)design_stroke_active=0;
 }
 if(screen==PORT_FRONT_WAR_ROOM && !dual_layout && !war_notice && war_press>=0 && event->phase!=PORT_POINTER_CANCEL){
  int index=war_pointer_index(x,y);
  if(index!=war_press)war_confirm_release=0;
  if(index>=0)war_positions[war_list]=(unsigned)index;
  if(event->phase==PORT_POINTER_RELEASE && war_confirm_release){
   war_press=-1;war_confirm();int launch=launch_pending;launch_pending=0;return launch;
  }
 }
 if(event->phase!=PORT_POINTER_DRAG)war_press=-1;
 if(screen==PORT_FRONT_MAPS && list_press>=0 && event->phase!=PORT_POINTER_CANCEL){
  int index=versus_pointer_index(x,y);
  if(index!=list_press)confirm_on_release=0;
  if(index>=0)versus_choice=(unsigned)index;
  if(event->phase==PORT_POINTER_RELEASE && confirm_on_release){
   list_press=-1;
   return versus_pick();
  }
 }
 if(event->phase!=PORT_POINTER_DRAG)list_press=-1;
 return 0;
}

/* Upper display uses the existing original wallpaper and selected-map data. */
int port_front_draw_top(u32 *pixels){
 if(boot_presented || port_boot_sequence_active())return port_boot_sequence_draw(pixels,1);
 unsigned x,y;
 if(!loaded)return -1;
 if(screen==PORT_FRONT_GALLERY)return gallery_draw(pixels,1);
 if(screen==PORT_FRONT_COMBAT)return cm_draw(pixels,1);
 if(screen==PORT_FRONT_SURVIVAL)return survival_draw(pixels,1);
 if(screen==PORT_FRONT_SOUND_ROOM)return sound_draw(pixels,1);
 if(screen==PORT_FRONT_DESIGN_CO)return dc_draw(pixels,1);
 if(screen==PORT_FRONT_SHOP)return shop_draw(pixels,1);
 if(screen==PORT_FRONT_WAR_ROOM)return war_draw(pixels,1);
 if(screen==PORT_FRONT_HISTORY)return history_draw(pixels,1);
 if(screen==PORT_FRONT_DISPLAY)return display_draw(pixels,1);
 if(screen==PORT_FRONT_CAMPAIGN_DIFFICULTY)return campaign_difficulty_draw(pixels,1);
 if(screen==PORT_FRONT_CAMPAIGN_SLOTS)return campaign_slots_draw(pixels,1);
 if(screen==PORT_FRONT_DESIGN)return design_draw(pixels,1);
 if(screen==PORT_FRONT_CAMPAIGN)return campaign_draw(pixels,1);
 if(screen==PORT_FRONT_TITLE)return title_draw(pixels,1);
 if(screen==PORT_FRONT_CO_SETUP || screen==PORT_FRONT_RULES)return setup_draw(pixels,1);
 /* Retain the original upper map preview for dual rendering and diagnostics.
  * The host disallows swapping to it in the combined single-screen selector. */
 if(screen==PORT_FRONT_MAPS)return map_selector_top(pixels);
 if(wallpaper(pixels,1))return -1;
 mode_heading(pixels,0x7d00000a);
 front_draw_medals(pixels);
 for(y=176;y<192;++y)for(x=0;x<256;++x)pixels[y*256+x]=0xff000000;
 help_at(pixels,179);
 return 0;
}
