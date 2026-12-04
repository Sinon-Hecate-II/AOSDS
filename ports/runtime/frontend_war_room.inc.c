/* War Room map-selection adapter. The original lists use case 7, split by
 * player count or variantMapIds[0]; record table is the independent substrip.
 * Keep this independent of Versus selections and rules. */
#include "game/icon.h"
#include "game/war_room_records.h"
static const VersusMap *war_maps[4][WAR_ROOM_MAP_COUNT];
static unsigned war_counts[4],war_positions[4],war_list,war_table;
static int war_ready,war_notice;
static u8 war_bg_map[2048],war_bars[12288],war_bar_pal[32],war_rank_icons[2432];
static int war_load(void){
 u8 *res=NULL,*lang=NULL;size_t rs=0,ls=0,written,used;int result=-1;
 if(war_ready)return 0;
 if(load("icon/res_icon1_cg_E",war_rank_icons,sizeof(war_rank_icons),0))return -1;
 if(read_file("ohashi/res_mapselect",&res,&rs)||read_file("ohashi/res_mapselect_lang_E",&lang,&ls))goto done;
 if(rs<=0x1f8||ls<=0x770)goto done;
 if(port_lz77(res+0x1f8,rs-0x1f8,war_bg_map,sizeof(war_bg_map),&written,&used)||written!=1536)goto done;
 if(port_lz77(lang+0x770,ls-0x770,war_bars,sizeof(war_bars),&written,&used)||written!=sizeof(war_bars))goto done;
 memcpy(war_bar_pal,res+0x1d8,32);war_ready=1;result=0;
 done:free(res);free(lang);return result;
}
static const VersusMap *war_selected(void){return war_maps[war_list][war_positions[war_list]];}
static int war_unlocked(unsigned id){
 /* SaveGameFlagsMid contains retail map flags at byte 10. A native fresh
  * profile has no populated map flags; use the original shop's initial set. */
 unsigned have=0;for(unsigned i=0;i<(MAP_COUNT+7)/8;++i)have|=gGameFlagsMid.value[10+i];
 return have?!!(gGameFlagsMid.value[10+id/8]&(1u<<(id%8))):id<169;
}
static int war_open(void){
 if(war_load())return -1;
 memset(war_counts,0,sizeof(war_counts));memset(war_positions,0,sizeof(war_positions));
 for(unsigned i=0;i<PORT_VERSUS_CATALOG_COUNT;++i){
  const VersusMap *m=&port_versus_catalog[i];const MapHeader *h=&Ov000_gMapHeaders[m->id];
  if(h->mapCase!=MAP_CASE_WAR_ROOM||m->id<WAR_ROOM_FIRST_MAP||m->id>=WAR_ROOM_FIRST_MAP+WAR_ROOM_MAP_COUNT||m->players<2||m->players>4)continue;
  unsigned list=h->variantMapIds[0]?3:m->players-2;
  if(war_counts[list]>=WAR_ROOM_MAP_COUNT)return -1;
  war_maps[list][war_counts[list]++]=m;
 }
 for(unsigned i=0;i<4;++i)if(!war_counts[i])return -1;
 war_list=war_table=0;war_notice=0;map_origin=frame;screen=PORT_FRONT_WAR_ROOM;return 0;
}
unsigned port_front_war_map(void){const VersusMap *m=war_selected();return m?m->id:0;}
unsigned port_front_war_list(void){return war_list;}
unsigned port_front_war_table(void){return war_table;}
unsigned port_front_war_count(void){return war_counts[war_list];}
unsigned port_front_war_position(void){return war_positions[war_list];}
static void war_page(int delta){
 unsigned *p=&war_positions[war_list],count=war_counts[war_list],pages=(count+6)/7;
 unsigned next=((*p/7+pages+delta)%pages)*7+*p%7;
 *p=next<count?next:count-1;
}
static void war_row(int delta){
 unsigned *p=&war_positions[war_list],base=*p/7*7,n=war_counts[war_list]-base;
 if(n>7)n=7;*p=base+(*p-base+n+delta)%n;
}
static void war_confirm(void){
 const VersusMap *m=war_selected();
 if(!war_unlocked(m->id))return;
 if(Ov000_gMapHeaders[m->id].variantMapIds[0]){
#ifndef AWDS_RETAIL_AI_INTEGRATION
  war_notice=1;return;
#else
  if(!dual_layout || !port_war_second_map(m->id)){war_notice=1;return;}
#endif
 }
 launch_pending=PORT_FRONT_LAUNCH_WAR_ROOM;
}
void port_front_war_return(void){
 if(!war_counts[0] && war_open()){screen=PORT_FRONT_MODES;build_page(2);return;}
 war_notice=0;screen=PORT_FRONT_WAR_ROOM;block_confirm=1;port_input_init();
}
void port_front_war_save_choice(u32 *p,int no){
 const char *choices=Text_Get(0xc00002ae);
 if(choices)port_ui_text(p,64,168,choices,0xff101010);
 int MainLoop_GetFrameCount(void);unsigned t=(unsigned)MainLoop_GetFrameCount()%46,step=t<12?0:t<18?1:t<40?2:1;
 sprite(p,64+no*32,168,8,16,campaign_cursor_tiles+(3+step*2)*32,ui_palette);
}
static void war_leave(void){war_notice=0;screen=PORT_FRONT_MODES;build_page(2);}
static void war_keys(unsigned pressed,unsigned repeat){
 if(war_notice){if(pressed&(PAD_BUTTON_A|PAD_BUTTON_B))war_notice=0;return;}
 if(pressed&PAD_BUTTON_B){war_leave();return;}
 if((repeat&(PAD_BUTTON_L|PAD_BUTTON_R))==PAD_BUTTON_L){war_list=(war_list+3)%4;return;}
 if((repeat&(PAD_BUTTON_L|PAD_BUTTON_R))==PAD_BUTTON_R){war_list=(war_list+1)%4;return;}
 if(repeat&PAD_KEY_LEFT)war_table=(war_table+3)%4;
 if(repeat&PAD_KEY_RIGHT)war_table=(war_table+1)%4;
 if(repeat&PAD_KEY_UP)war_row(-1);
 if(repeat&PAD_KEY_DOWN)war_row(1);
 if(pressed&PAD_BUTTON_X)war_page(1);
 if(pressed&PAD_BUTTON_Y)war_page(-1);
 if(pressed&PAD_BUTTON_A)war_confirm();
}
static void war_click(int x,int y){
 if(x<0||x>=256||y<0||y>=192)return;
 if(war_notice){war_notice=0;return;}
 if(x>=224&&y>=96){if(y>=160)war_leave();else war_page(y>=128?1:-1);return;}
 if((x>=32&&x<64)||(x>=192&&x<224)){
  int delta=x<64?3:1;
  if(y<32){war_list=(war_list+delta)%4;return;}
  if(y<64){war_table=(war_table+delta)%4;return;}
 }
 if(x>=132&&x<224&&y>=70&&y<182){
  unsigned index=war_positions[war_list]/7*7+(unsigned)(y-70)/16;
  if(index<war_counts[war_list]){if(index==war_positions[war_list])war_confirm();else war_positions[war_list]=index;}
 }
}
static void war_strip(u32 *p,int centre,int y,unsigned art){
 for(unsigned i=0;i<4;++i)sprite(p,centre-64+i*32,y,32,16,war_bars+art*1024+i*256,war_bar_pal);
}
static void war_face(u32 *p,int x,int y,unsigned co,int flip){
 const u8 *port_co_small_face(unsigned);extern u8 port_co_palettes[CO_COUNT][32];
 if(!co||co>=CO_COUNT)return;
 const u8 *face=port_co_small_face(co);
 const u8 *pal=port_co_palettes[co];
 if(!flip){sprite(p,x,y,32,16,face,pal);sprite(p,x+32,y,16,16,face+256,pal);}
 else for(unsigned dy=0;dy<16;++dy)for(unsigned dx=0;dx<48;++dx){
  unsigned sx=47-dx,w=sx<32?32:16,offset=sx<32?0:256;sx%=32;
  unsigned at=offset+((dy/8)*(w/8)+sx/8)*32+(dy&7)*4+(sx&7)/2;
  unsigned ink=face[at]>>((sx&1)*4)&15;int px=x+(int)dx,py=y+(int)dy;
  if(ink&&px>=0&&px<256&&py>=0&&py<192)p[py*256+px]=colour(pal,ink);
 }
}
static const WarRoomRecord *war_record(unsigned id,unsigned place){return &gPlayRecords.warRoomRecords[war_table][id-WAR_ROOM_FIRST_MAP][place];}
static void war_rank(u32 *p,int x,int y,unsigned score){
 unsigned id=85+(score>=280?3:score>=250?2:score>=200?1:0),offset=0;
 for(unsigned i=75;i<id;++i)offset+=selector_icon_sizes[i][0]*selector_icon_sizes[i][1]*32;
 if(offset+128<=sizeof(war_rank_icons))sprite(p,x,y,16,16,war_rank_icons+offset,factory_icon_palettes[1]);
}
static void war_number(u32 *p,int x,int y,unsigned n){
 do{selector_icon(p,x,y,ICON_DIGITS_OUTLINED+n%10);x-=8;n/=10;}while(n);
}
static int war_draw(u32 *p,int upper){
 const VersusMap *m=war_selected();unsigned position=war_positions[war_list],base=position/7*7;
 if(upper){
  if(map_selector_preview(p,m,war_unlocked(m->id)))return -1;
  unsigned offset=0;for(unsigned i=102;i<203;++i)offset+=selector_icon_sizes[i][0]*selector_icon_sizes[i][1]*32;
  sprite(p,208,192-(int)m->players*16,32,16,map_icon_bank+offset,(const u8*)selector_icon_palette);
  sprite(p,240,192-(int)m->players*16,16,8,map_icon_bank+offset+256,(const u8*)selector_icon_palette);
  if(war_unlocked(m->id))for(unsigned i=2;i<=m->players;++i)for(unsigned j=0;j<2;++j)
   war_face(p,208-(int)j*32,176-(int)(i-2)*16,Ov000_gMapHeaders[m->id].co[i][j],1);
  return 0;
 }
 if(map_background(p,0)||port_text_bg(map_frame_tiles,sizeof(map_frame_tiles),war_bg_map,sizeof(war_bg_map),ui_palette,32,4,32,32,0,0,scratch))return -1;
 for(unsigned i=0;i<256*192;++i)if(scratch[i])p[i]=scratch[i];
 for(int i=-1;i<=1;++i){war_strip(p,128+i*128,8,(war_list+i+4)%4);war_strip(p,128+i*128,40,(war_table+i+4)%4+4+(war_list==3?4:0));}
 sprite(p,32,0,32,32,tp_icons+3*512,common_palette);sprite(p,192,0,32,32,tp_icons+4*512,common_palette);
 sprite(p,32,32,32,32,map_tp3+2560,common_palette);sprite(p,192,32,32,32,map_tp3+3072,common_palette);
 selector_icon(p,64,72,ICON_DAY_LABEL);selector_icon(p,96,72,ICON_PTS_LABEL);
 for(unsigned i=0;i<3;++i){const WarRoomRecord *r=war_record(m->id,i);int y=80+i*32;
  selector_icon(p,8,y,ICON_PLACES+i);
  if(r->days){war_face(p,8,y+16,r->frontCo,0);war_face(p,40,y+16,r->backCo,0);war_number(p,80,y+8,r->days);war_number(p,112,y+8,r->score);}
 }
 for(unsigned i=0;i<7&&base+i<war_counts[war_list];++i){const VersusMap *item=war_maps[war_list][base+i];
  selector_map_name(p,136,72+i*16,72,war_unlocked(item->id)?(const char*)Text_Get(item->name):"? ? ? ? ? ?",!(gGameFlagsMid.value[0x34+item->id/8]&(1u<<(item->id%8))));
  const WarRoomRecord *best=war_record(item->id,0);if(best->days)war_rank(p,208,72+i*16,best->score);
 }
 int y=68+(position-base)*16;
 corner(p,132,y,0,0);corner(p,196,y,1,0);corner(p,132,y+16,0,1);corner(p,196,y+16,1,1);
 selector_number(p,200,64,base/7+1,150);selector_icon(p,208,64,162);selector_number(p,216,64,(war_counts[war_list]+6)/7,150);
 sprite(p,224,96,32,32,map_tp3+512,common_palette);sprite(p,224,128,32,32,map_tp3+1024,common_palette);back_button(p);
 if(war_notice){selector_window(p,24,64,26,7);selector_map_name(p,32,76,192,"Linked battles require dual screens.",0);selector_map_name(p,32,100,192,"Press A or B to return.",0);}
 return 0;
}

/* Original CO grid order, separate from the campaign choices and Versus. */
static unsigned war_pick,war_pick_row,war_draft[2];
static int war_picker,war_skills;
static unsigned war_co_at(unsigned slot){return slot<28?hard_co_order[slot]:0;}
static int war_co_pickable(unsigned slot){unsigned co=war_co_at(slot);return port_war_co_available(co) && (!war_pick_row || co!=war_draft[0]);}
static void war_pick_seek(unsigned co){
 for(unsigned i=0;i<28;++i)if(war_co_at(i)==co && war_co_pickable(i)){war_pick=i;return;}
 for(unsigned i=0;i<28;++i)if(war_co_pickable(i)){war_pick=i;return;}
}
int port_front_war_picker_open(void){
 if(!port_war_setup_active())return 0;
 war_picker=1;war_skills=0;war_pick_row=0;
 war_draft[0]=MAP_STATE->players[1].front.id;war_draft[1]=port_war_setup_partner();
 war_pick_seek(war_draft[0]?war_draft[0]:CO_JAKE);return 1;
}
int port_front_war_picker_active(void){return war_picker;}
static int war_pick_accept(void){
 if(!war_co_pickable(war_pick))return 0;
 war_draft[war_pick_row]=war_co_at(war_pick);
 if((port_war_requires_partner() || MAP_STATE->gameMode==GAME_MODE_SURVIVAL) && !war_pick_row){war_pick_row=1;war_pick_seek(war_draft[1]);return 0;}
 if(!port_war_choose_cos(war_draft[0],(port_war_requires_partner() || MAP_STATE->gameMode==GAME_MODE_SURVIVAL)?war_draft[1]:0))return 0;
 war_picker=0;return 1;
}
static void war_pick_move(int delta){
 unsigned next=war_pick;
 for(unsigned i=0;i<28;++i){next=(next+28+delta)%28;if(war_co_pickable(next)){war_pick=next;return;}}
}
int port_front_war_picker_input(u16 held){
 port_input_update(held);unsigned pressed=gKeypad->pressed,repeat=gKeypad->repeat;
 if(war_skills){if(force_rank_input(pressed,repeat))war_skills=0;return 0;}
 if(pressed&PAD_BUTTON_B){if(war_pick_row){if(MAP_STATE->gameMode==GAME_MODE_SURVIVAL && port_war_choose_cos(war_draft[0],0)){war_picker=0;return 1;}war_pick_row=0;war_pick_seek(war_draft[0]);return 0;}war_picker=0;return -1;}
 if((pressed&PAD_BUTTON_X) && (MAP_STATE->unk_59&1) && war_co_pickable(war_pick)){war_skills=force_rank_open_for(war_co_at(war_pick),PORT_WAR_SKILL_SET);return 0;}
 if(repeat&PAD_KEY_LEFT)war_pick_move(-1);
 if(repeat&PAD_KEY_RIGHT)war_pick_move(1);
 if(repeat&PAD_KEY_UP)war_pick_move(-4);
 if(repeat&PAD_KEY_DOWN)war_pick_move(4);
 if(pressed&(PAD_BUTTON_A|PAD_BUTTON_START))return war_pick_accept();
 return 0;
}
int port_front_war_picker_click(int x,int y){
 if(war_skills){if(force_rank_pointer(x,y))war_skills=0;return 0;}
 if(x>=224 && y>=160){if(war_pick_row){if(MAP_STATE->gameMode==GAME_MODE_SURVIVAL && port_war_choose_cos(war_draft[0],0)){war_picker=0;return 1;}war_pick_row=0;war_pick_seek(war_draft[0]);return 0;}war_picker=0;return -1;}
 if(x>=224 && y>=128 && (MAP_STATE->unk_59&1)){war_skills=force_rank_open_for(war_co_at(war_pick),PORT_WAR_SKILL_SET);return 0;}
 if(x>=8 && x<224 && y>=72 && y<184){unsigned slot=(y-72)/16*4+(x-8)/56;if(war_co_pickable(slot)){war_pick=slot;return war_pick_accept();}}
 return 0;
}
int port_front_war_picker_draw(u32 *p,int top){
 if(war_skills)return force_rank_draw(p,top);
 if(map_background(p,1))return -1;
 unsigned co=war_co_at(war_pick);
 if(top){mode_heading(p,0x7d000004);selector_window(p,48,72,20,12);setup_medium(p,co,64,88);clipped_name(p,104,94,94,Text_Get(gCoTable[co].name.id),0xff162221);char text[32];snprintf(text,sizeof(text),"Rank %u",port_campaign_skill_rank(co));port_ui_text(p,104,113,text,0xff162221);return 0;}
 selector_window(p,0,64,29,16);
 for(unsigned i=0;i<28;++i){unsigned c=war_co_at(i);if(!war_co_pickable(i))continue;int x=8+i%4*56,y=72+i/4*16;war_face(p,x,y,c,0);if(i==war_pick){corner(p,x-3,y-2,0,0);corner(p,x+35,y-2,1,0);corner(p,x-3,y+12,0,1);corner(p,x+35,y+12,1,1);}}
 port_ui_text(p,16,16,war_pick_row?(MAP_STATE->gameMode==GAME_MODE_SURVIVAL?"Partner (B: solo)":"Choose partner"):"Choose CO",0xff162221);
 if(war_draft[0])war_face(p,80,32,war_draft[0],0);
 if(war_draft[1])war_face(p,136,32,war_draft[1],0);
 if((MAP_STATE->unk_59&1) && port_campaign_skill_rank(co))port_ui_text(p,224,140,"Skills",0xff162221);
 back_button(p);return 0;
}
