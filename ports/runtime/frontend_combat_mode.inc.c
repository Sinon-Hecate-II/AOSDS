/* Standalone Combat setup and dedicated first-stage arena; no turn-based
 * battle state or save mutations. */
#include "combat_mode_setup.h"
#include "combat_arena.h"
static int ca_begin(void);
static void ca_keys(unsigned,unsigned,unsigned);
static void ca_click(int,int);
static int ca_draw(u32 *,int);
enum CmPage { CM_CO_PICK, CM_SHOP, CM_MANUAL, CM_PREVIEW, CM_ARENA };
static enum CmPage cm_page;
static PortCombatSetup cm_setup;
static PortCombatMap cm_map;
static unsigned cm_difficulty,cm_shop_kind,cm_return_page,cm_stage;
static uint32_t cm_dead;
static int cm_result_saved;
static int cm_menu_loaded,cm_manual_loaded,cm_map_error;
static u8 cm_top_map[2048],cm_shop_map[2048],cm_co_map[2048];
static u8 cm_co_tiles[1408],cm_co_palette[32],cm_unit_icons[640],cm_unit_palette[32];
static u8 cm_shop_art[8704],cm_shop_pal[96],cm_star[32],cm_power_icon[128],cm_icon_pal[32];
static u8 cm_manual_icons[640],cm_manual_palette[32],cm_terrain[1024];
static const unsigned cm_cos[]={CO_ANDY,CO_MAX,CO_SAMI,CO_FLAK,CO_LASH,CO_ADDER,CO_HAWKE};
static const u32 cm_unit_text[]={0xc0000001,0xc0000005,0xc0000004,0xc0000007};
static unsigned cm_unlocks(void){unsigned mask=0;for(unsigned i=0;i<4;++i)if(GameFlag_IsSet(50+i))mask|=1u<<i;return mask;}
static const char *cm_text(u32 id,const char *fallback){const char *s=Text_Get(id);return s?s:fallback;}
static int cm_unpack(const u8 *src,size_t len,size_t off,u8 *dst,size_t cap,size_t expect){size_t n,used;if(off>=len)return -1;memset(dst,0,cap);return port_lz77(src+off,len-off,dst,cap,&n,&used)||n!=expect?-1:0;}
static int cm_load_menu(void){
 if(cm_menu_loaded)return 0;u8 *res=NULL;size_t len;
 if(read_file("combat_st/res_cmmenu",&res,&len))return -1;
 int fail=len<0x18bc||cm_unpack(res,len,0,cm_top_map,sizeof(cm_top_map),1536)||cm_unpack(res,len,0xdc,cm_shop_map,sizeof(cm_shop_map),1536)||cm_unpack(res,len,0x1774,cm_co_map,sizeof(cm_co_map),1536)||cm_unpack(res,len,0x12cc,cm_unit_icons,sizeof(cm_unit_icons),sizeof(cm_unit_icons))||cm_unpack(res,len,0x1cc,cm_shop_art,sizeof(cm_shop_art),sizeof(cm_shop_art));
 if(!fail){memcpy(cm_co_palette,res+0x189c,32);memcpy(cm_unit_palette,res+0x16d4,32);memcpy(cm_shop_pal,res+0x14f4,96);}free(res);
 if(fail||load("combat_st/res_cmmenu_lang_E",cm_co_tiles,sizeof(cm_co_tiles),1))return -1;/* Original icon bank zero: icons 19 (power) and 61 (rating star). */
 u8 *icons=NULL;size_t iconlen;if(read_file("icon/res_icon0_cg_E",&icons,&iconlen))return -1;
 if(iconlen<10592){free(icons);return -1;}memcpy(cm_power_icon,icons+2432,128);memcpy(cm_star,icons+10560,32);free(icons);
 if(read_file("icon/res_icon_cl",&icons,&iconlen))return -1;if(iconlen<32){free(icons);return -1;}memcpy(cm_icon_pal,icons,32);free(icons);
 cm_menu_loaded=1;return 0;
}
static int cm_open(unsigned difficulty,unsigned return_page){if(difficulty>2||cm_load_menu())return -1;port_cm_reset(&cm_setup);cm_page=CM_CO_PICK;cm_shop_kind=0;cm_difficulty=difficulty;cm_stage=0;cm_dead=0;cm_result_saved=0;cm_return_page=return_page;cm_map_error=0;screen=PORT_FRONT_COMBAT;return 0;}
static int cm_manual_open(void){
 if(!cm_manual_loaded){u8 *res=NULL;size_t len;if(read_file("combat_st/res_cmmanual",&res,&len))return -1;int fail=len<0x204||cm_unpack(res,len,0,cm_manual_icons,sizeof(cm_manual_icons),sizeof(cm_manual_icons));if(!fail)memcpy(cm_manual_palette,res+0x1e4,32);free(res);if(fail)return -1;cm_manual_loaded=1;}
 cm_return_page=5;cm_page=CM_MANUAL;screen=PORT_FRONT_COMBAT;return 0;
}
static void cm_leave(void){screen=PORT_FRONT_MODES;build_page(cm_return_page);}
static int cm_load_map(unsigned index){
 u8 *raw=NULL,decoded[2+2*PORT_CM_MAP_CAPACITY];size_t len,n,used;char path[40];if(index>=PORT_CM_MAP_COUNT)return -1;
 snprintf(path,sizeof(path),"combat/%03x",index);if(read_file(path,&raw,&len))return -1;
 int fail=port_lz77(raw,len,decoded,sizeof(decoded),&n,&used)||!port_cm_map_decode(&cm_map,decoded,n);free(raw);
 if(fail||load("combat/res_combat_pnl",cm_terrain,sizeof(cm_terrain),1))return -1;
 for(unsigned i=0;i<(unsigned)cm_map.width*cm_map.height;++i)if(cm_map.cells[i]>=sizeof(cm_terrain))return -1;return 0;
}
static void cm_finish(void){if(!port_cm_ready(&cm_setup))return;cm_map_error=cm_load_map(cm_stage)!=0;if(cm_map_error){port_diagnostic("Combat map resources unavailable");return;}if(ca_begin()){cm_map_error=1;port_diagnostic("Combat arena resources unavailable; rerun ROM setup");return;}cm_result_saved=0;cm_page=CM_ARENA;}
static int cm_can_resume(void){u8 raw[24];return port_combat_checkpoint_read(raw);}
static int cm_resume(void){
 u8 raw[24];if(!port_combat_checkpoint_read(raw)||cm_load_menu()||!port_cm_checkpoint_decode(&cm_setup,&cm_stage,&cm_difficulty,&cm_dead,raw))return 0;
 cm_return_page=5;cm_map_error=0;cm_page=CM_SHOP;cm_finish();if(cm_page!=CM_ARENA)return 0;screen=PORT_FRONT_COMBAT;return 1;
}
static void cm_back(void){if(cm_page==CM_PREVIEW){cm_page=CM_SHOP;return;}if(cm_page==CM_SHOP){if(!port_cm_refund(&cm_setup))cm_page=CM_CO_PICK;cm_map_error=0;return;}cm_leave();}
static void cm_keys(unsigned pressed,unsigned repeat){
 if(cm_page==CM_ARENA){ca_keys(pressed,repeat,gKeypad->held);return;}
 if(cm_page==CM_MANUAL){if(pressed&(PAD_BUTTON_A|PAD_BUTTON_B|PAD_BUTTON_START))cm_leave();return;}
 if(pressed&PAD_BUTTON_B){cm_back();return;}
 if(cm_page==CM_PREVIEW){if(pressed&PAD_BUTTON_A)cm_back();return;}
 if(cm_page==CM_CO_PICK){unsigned mask=cm_unlocks();if(repeat&PAD_KEY_LEFT)port_cm_move(&cm_setup,mask,PORT_CM_LEFT);if(repeat&PAD_KEY_RIGHT)port_cm_move(&cm_setup,mask,PORT_CM_RIGHT);if(repeat&PAD_KEY_UP)port_cm_move(&cm_setup,mask,PORT_CM_UP);if(repeat&PAD_KEY_DOWN)port_cm_move(&cm_setup,mask,PORT_CM_DOWN);if(pressed&(PAD_BUTTON_A|PAD_BUTTON_START)){cm_page=CM_SHOP;cm_shop_kind=0;}return;}
 if(repeat&PAD_KEY_UP)cm_shop_kind=(cm_shop_kind+3)%4;if(repeat&PAD_KEY_DOWN)cm_shop_kind=(cm_shop_kind+1)%4;
 if(pressed&PAD_BUTTON_A)port_cm_buy(&cm_setup,cm_shop_kind);else if(pressed&PAD_BUTTON_START)cm_finish();
}
static void cm_click(int x,int y){
 if(x<0||x>=256||y<0||y>=192)return;if(cm_page==CM_ARENA){ca_click(x,y);return;}if(x>=224&&y>=160){cm_back();return;}
 if(cm_page==CM_MANUAL||cm_page==CM_PREVIEW)return;
 if(cm_page==CM_CO_PICK){if(x>=224&&y>=128&&y<160){cm_page=CM_SHOP;cm_shop_kind=0;return;}if(x>=48&&x<216&&y>=64&&y<136){unsigned slot=(unsigned)(y-64)/24*3+(unsigned)(x-48)/56;if(port_cm_co_available(cm_unlocks(),slot)){if(cm_setup.co_slot==slot){cm_page=CM_SHOP;cm_shop_kind=0;}else port_cm_select(&cm_setup,cm_unlocks(),slot);}}return;}
 if(x>=224&&y>=128&&y<160){cm_finish();return;}
 if(x>=216&&x<252&&y>=88&&y<108){port_cm_refund(&cm_setup);return;}
 if(x>=8&&x<120&&y>=24&&y<88){cm_shop_kind=(unsigned)(y-24)/16;port_cm_buy(&cm_setup,cm_shop_kind);}
}
static int cm_layer(u32 *p,const u8 *tiles,size_t ts,const u8 *map,const u8 *pal){if(port_text_bg(tiles,ts,map,2048,pal,32,4,32,32,0,0,scratch))return -1;for(unsigned i=0;i<256*192;++i)if(scratch[i])p[i]=scratch[i];return 0;}
static void cm_lines(u32 *p,int x,int y,unsigned width,unsigned rows,const char *s){if(!s)return;char line[128];unsigned n=0;while(*s&&rows){unsigned ch=(u8)*s++;if(ch==13){line[n]=0;selector_map_name(p,x,y,width,line,0);y+=16;--rows;n=0;}else if(ch>=32&&n+1<sizeof(line))line[n++]=(char)ch;}if(rows&&n){line[n]=0;selector_map_name(p,x,y,width,line,0);}}
static void cm_face(u32 *p,unsigned slot,int x,int y,int locked){unsigned co=cm_cos[slot],variant=gPlayRecords.coRecords[co].pictureVariant,palette=gPlayRecords.coRecords[co].paletteVariant;if(variant>1)variant=0;if(palette>7)palette=0;static const u8 black[32]={0};const u8 *face=co_info_faces[co][variant],*pal=locked?black:port_co_mood_palettes[co][palette];sprite(p,x,y,32,16,face,pal);sprite(p,x+32,y,16,16,face+256,pal);}
static void cm_unit_icon(u32 *p,int x,int y,unsigned kind){if(kind>=4)return;unsigned index=(kind==0&&cm_setup.co_slot>=3)?4:kind;sprite(p,x,y,16,16,cm_unit_icons+128*index,cm_unit_palette);}
static void cm_cursor(u32 *p,int x,int y,int w,int h){corner(p,x-3,y-3,0,0);corner(p,x+w-5,y-3,1,0);corner(p,x-3,y+h-5,0,1);corner(p,x+w-5,y+h-5,1,1);}
static int cm_draw_manual(u32 *p,int upper){
 if(upper){mode_heading(p,0x7d000013);selector_window(p,0,48,32,12);selector_window(p,0,144,32,6);cm_lines(p,8,56,240,5,Text_Get(0x43000000));cm_lines(p,8,152,240,2,Text_Get(0x43000001));return 0;}
 selector_window(p,0,0,32,24);cm_lines(p,8,8,240,6,Text_Get(0x43000002));for(unsigned i=0;i<5;++i){sprite(p,8,104+i*16,16,16,cm_manual_icons+128*i,cm_manual_palette);cm_lines(p,24,104+i*16,200,1,Text_Get(0x43000003+i));}back_button(p);return 0;
}
static void cm_draw_preview_map(u32 *p){
 int ox=(256-cm_map.width*4)/2,oy=96-cm_map.height*2;
 for(unsigned y=0;y<cm_map.height;++y)for(unsigned x=0;x<cm_map.width;++x){unsigned code=cm_terrain[cm_map.cells[y*cm_map.width+x]],terrain=code&31,owner=code>>5,base=mini_terrain[terrain];if(terrain==21||terrain==26){base=25;owner=0;}else if(terrain==25){base=owner=0;}if(base+owner>=ARRAY_COUNT(art_data_021587e0_u16))continue;unsigned at=mini_offsets[base+owner];if(at+6>=ARRAY_COUNT(art_data_02149080_u16))continue;
 for(unsigned py=0;py<4;++py)for(unsigned px=0;px<4;++px){unsigned ink=(mini_pictures[at+py*2]>>(px*4))&15;int dx=ox+(int)(x*4+px),dy=oy+(int)(y*4+py);if(ink&&dx>=0&&dx<256&&dy>=0&&dy<192)p[dy*256+dx]=colour((const u8*)mini_palette,ink);}}
}
static void cm_draw_roster(u32 *p,int x,int y){for(unsigned i=0;i<cm_setup.count;++i){unsigned kind=0;while(kind<4&&port_cm_unit_tiles[kind]!=cm_setup.cells[i])++kind;cm_unit_icon(p,x+(int)(i%4)*24,y+(int)(i/4)*16,kind);}}
/* Original OAM geometry for the seven shop pictures. Tiles are read from
 * res_cmmenu at runtime. Entries are {attr0,attr1,attr2}, as in data_021617ec..90. */
static const u16 cm_shop_cells[8][5][3]={
 {{0x0010,0x8008,0x0000}},{{0x0010,0x8008,0x0094}},
 {{0x0010,0x8000,0x20a4},{0x8010,0x8020,0x20b4},{0x4030,0x8000,0x20bc},{0x0030,0x4020,0x20c4}},
 {{0x0010,0x8004,0x10c8},{0x8010,0x8024,0x10d8},{0x4030,0x8004,0x10e0},{0x0030,0x4024,0x10e8}},
 {{0x0010,0x8000,0x10ec},{0x8010,0x8020,0x10fc},{0x4030,0x8000,0x1104},{0x0030,0x4020,0x110c}},
 {{0x8006,0x8015,0x0010},{0x0010,0x8000,0x2018},{0x8010,0x8020,0x2028},{0x4030,0x8000,0x2030},{0x0030,0x4020,0x2038}},
 {{0x800b,0x8017,0x003c},{0x0010,0x8004,0x1044},{0x8010,0x8024,0x1054},{0x4030,0x8004,0x105c},{0x0030,0x4024,0x1064}},
 {{0x8009,0x8020,0x0068},{0x0010,0x8000,0x1070},{0x8010,0x8020,0x1080},{0x4030,0x8000,0x1088},{0x0030,0x4020,0x1090}}};
static void cm_shop_picture(u32 *p){
 static const u8 ids[2][4]={{0,5,6,7},{1,2,3,4}},counts[]={1,1,4,4,4,5,5,5};
 static const u8 widths[3][4]={{8,16,32,64},{16,32,32,64},{8,8,16,32}}, heights[3][4]={{8,16,32,64},{8,8,16,32},{16,32,32,64}};
 unsigned id=ids[cm_setup.co_slot>=3][cm_shop_kind];
 for(unsigned i=counts[id];i-- >0;){const u16 *c=cm_shop_cells[id][i];unsigned shape=c[0]>>14,sz=c[1]>>14,tile=c[2]&1023,pal=c[2]>>12,w=widths[shape][sz],h=heights[shape][sz];
 if(pal<3&&(tile*32+w*h/2)<=sizeof(cm_shop_art))sprite(p,8+(c[1]&511),88+(c[0]&255),w,h,cm_shop_art+tile*32,cm_shop_pal+pal*32);}
}
static void cm_name(u32 *p,unsigned co,int x,int y){campaign_cells(p,co_info_names[co],384,co_info_name_palette,co_info_name_oam,0,x,y,256,0);}
static void cm_right_number(u32 *p,int x,int y,unsigned value,int grey){char text[12];snprintf(text,sizeof(text),"%u",value);int w=8*(int)strlen(text);selector_map_name(p,x-w,y,w+2,text,grey);}
static void cm_help_band(u32 *p,const char *text){shop_box(p,0,176,256,16,0xff000000);port_ui_text(p,0,179,text,0xffffffff);}
static void cm_roster_dots(u32 *p){for(unsigned i=0;i<20;++i){int x=136+(i%4)*24,y=32+(i/4)*16;for(int dy=-7;dy<=7;++dy)for(int dx=-7;dx<=7;++dx)if(dx*dx+dy*dy<=49)p[(y+dy)*256+x+dx]=0xffe7efef;}}
#include "frontend_combat_arena.inc.c"
static int cm_draw(u32 *p,int upper){
 if(cm_page==CM_ARENA)return ca_draw(p,upper);
 if(wallpaper(p,upper))return -1;if(cm_page==CM_MANUAL)return cm_draw_manual(p,upper);unsigned co=cm_cos[cm_setup.co_slot];
 if(cm_page==CM_PREVIEW){if(upper){mode_heading(p,0x7d000013);cm_draw_preview_map(p);selector_window(p,64,144,16,4);selector_map_name(p,72,152,112,"Stage 1 - map 000",0);selector_map_name(p,8,56,120,cm_difficulty==0?"Normal":cm_difficulty==1?"Hard":"Brutal",0);return 0;}
 selector_window(p,0,8,32,22);selector_map_name(p,8,16,240,"Combat deployment preview",0);cm_face(p,cm_setup.co_slot,16,40,0);cm_draw_roster(p,120,40);char summary[64];snprintf(summary,sizeof(summary),"Units: %u   Surplus: %u",cm_setup.count,cm_setup.funds);selector_map_name(p,8,124,240,summary,0);selector_map_name(p,8,144,240,"Real-time arena not enabled yet.",0);selector_map_name(p,8,160,206,"A/B: Return to shop",0);back_button(p);return 0;}
 if(upper){mode_heading(p,0x7d000013);if(cm_layer(p,map_frame_tiles,sizeof(map_frame_tiles),cm_top_map,ui_palette))return -1;/* Load the shared body cache, then draw the original left-facing placement. */ if(extra_co_body_key!=co*2+1){char path[64];u8 *data=NULL;size_t len,written,used;snprintf(path,sizeof(path),"syogun/%s",co_info_body_files[co][0]);extra_co_body_size=extra_co_body_key=0;if(!read_file(path,&data,&len)){if(!port_lz77(data,len,extra_co_body,sizeof(extra_co_body),&written,&used)){extra_co_body_size=(unsigned)written;extra_co_body_key=co*2+1;}free(data);}}if(extra_co_body_size)campaign_cells(p,extra_co_body,extra_co_body_size,port_co_mood_palettes[co][0],co_info_body_oam,0,72,136,256,1);extra_bar(p,132,84,120,88);shop_box(p,134,100,116,4,0xffd9e1e6);cm_name(p,co,168,88);sprite(p,136,104,16,16,cm_power_icon,cm_icon_pal);cm_lines(p,152,104,100,1,cm_text(gCoTable[co].blocks[POWER_CO].name.id,"CO Power"));cm_lines(p,136,120,116,3,Text_Get(0x44000003+cm_setup.co_slot));cm_help_band(p,cm_page==CM_CO_PICK?"Select a CO.":"Select units.");return 0;}
 if(cm_page==CM_CO_PICK){if(cm_layer(p,cm_co_tiles,sizeof(cm_co_tiles),cm_co_map,cm_co_palette))return -1;unsigned mask=cm_unlocks();for(unsigned i=0;i<PORT_CM_CO_COUNT;++i){int x=48+(int)(i%3)*56,y=64+(int)(i/3)*24;shop_box(p,x-1,y-1,50,18,0xff202020);shop_box(p,x,y,48,16,0xfffafafa);cm_face(p,i,x,y,!port_cm_co_available(mask,i));if(i==cm_setup.co_slot)cm_cursor(p,x,y,48,16);}sprite(p,224,128,32,32,common_controls+1024,common_palette);back_button(p);return 0;}
 if(cm_layer(p,map_frame_tiles,sizeof(map_frame_tiles),cm_shop_map,ui_palette))return -1;
 selector_map_name(p,8,8,64,cm_text(0x44000002,"Surplus"),0);cm_right_number(p,112,8,cm_setup.funds,0);cm_name(p,co,140,8);cm_face(p,cm_setup.co_slot,200,8,0);
 for(unsigned i=0;i<4;++i){int y=24+i*16,grey=!port_cm_can_buy(&cm_setup,i);cm_unit_icon(p,7,y,i);selector_map_name(p,24,y,64,cm_text(cm_unit_text[i],"Unit"),grey);cm_right_number(p,112,y,port_cm_prices[i],grey);if(i==cm_shop_kind)cm_cursor(p,8,y,108,16);}
 cm_roster_dots(p);cm_draw_roster(p,127,24);cm_shop_picture(p);
 static const char *stats[]={"Attack","Rapid","Move","Capt."};static const u8 ratings[4][4]={{2,2,1,3},{1,3,3,2},{2,2,2,1},{3,1,1,1}};
 for(unsigned i=0;i<4;++i){selector_map_name(p,56,88+i*16,32,stats[i],0);for(unsigned j=0;j<ratings[cm_shop_kind][i];++j)sprite(p,88+j*8,92+i*16,8,8,cm_star,cm_icon_pal);}
 cm_lines(p,8,152,108,2,Text_Get(0x4400000a+cm_shop_kind));
 sprite(p,216,88,32,32,tp_icons+7*512,common_palette);if(port_cm_ready(&cm_setup))sprite(p,224,128,32,32,tp_icons+5*512,common_palette);if(cm_map_error)cm_help_band(p,"Combat map unavailable.");back_button(p);return 0;
}
