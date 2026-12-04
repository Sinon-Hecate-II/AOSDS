/* Retail overlay 5 Color Edit. Grid and button coordinates are from
 * data_ov005_0236ac90 and data_ov005_0236ac24; original art is loaded locally. */
static const s8 design_co_grid[]={20,21,1,16,2,3,5,-1,4,6,17,22,9,10,18,23,7,8,19,24,26,13,27,15,12,14,25,11};
static const u8 dc_grid_y[]={8,24,56,88,120,152,168};
static const u8 dc_button_x[]={8,38,69,100,131,162,193,224,118},dc_button_y[]={70,62,56,53,53,56,62,70,120};
static unsigned dc_cell,dc_variant,dc_row_variant,dc_grid_row,dc_display_co,dc_slide;
static int dc_palette_mode,dc_error,dc_ready,dc_prompt,dc_yes;
static u32 dc_changed;
static u8 dc_grid_tiles[1024],dc_grid_map[2048],dc_grid_pal[160],dc_top_map[2048],dc_palette_tiles[8192],dc_palette_map[2048],dc_palette_pal[32],dc_buttons[4608],dc_buttons_pal[32],dc_button_cells[184];
/* Lower-screen continuation uses the second file in each retail picture
 * pair (27 names after the upper file) and the eight-cell layout at
 * data_02151d38. The upper and lower pictures are separate tile sets. */
static const u8 dc_lower_oam[]={8,0,0x80,0,0xb8,0xc1,0,0,0x80,0,0xf8,0xc1,0x40,0,0xc0,0,0xb8,0xc1,0x80,0,0xc0,0,0xf8,0xc1,0xc0,0,0x80,0x80,0x38,0x80,0,1,0xa0,0x80,0x38,0x80,8,1,0xc0,0x80,0x38,0x80,0x10,1,0xe0,0x80,0x38,0x80,0x18,1,0,0};
static u8 dc_lower_body[16384];static unsigned dc_lower_key,dc_lower_size;
static void dc_lower_portrait(u32 *p,unsigned co,int offset){
 unsigned pic=gPlayRecords.coRecords[co].pictureVariant,pal=gPlayRecords.coRecords[co].paletteVariant,key=co*2+pic+1;
 if(dc_lower_key!=key){char path[64],*end=NULL;unsigned long file=strtoul(co_info_body_files[co][pic],&end,16);u8 *raw=NULL;size_t size,n,used;dc_lower_key=dc_lower_size=0;
  if(end&&!*end&&file<0x51){snprintf(path,sizeof(path),"syogun/%03lx",file+27);if(!read_file(path,&raw,&size)){if(!port_lz77(raw,size,dc_lower_body,sizeof(dc_lower_body),&n,&used)){dc_lower_size=(unsigned)n;dc_lower_key=key;}free(raw);}}
 }
 if(dc_lower_size)campaign_cells(p,dc_lower_body,dc_lower_size,port_co_mood_palettes[co][pal],dc_lower_oam,0,200+offset,64,256,0);
}
static unsigned dc_co(void){return dc_cell<28?(unsigned)design_co_grid[dc_cell]:0;}
static int dc_available(unsigned cell){return cell<28&&design_co_grid[cell]>0&&shop_bit(48,(unsigned)design_co_grid[cell]);}
static void dc_se(u32 id){void Sound_PlaySe(u32);Sound_PlaySe(id);}
static int dc_rank_ready(void){return dc_co()&&port_campaign_skill_rank(dc_co())>=10;}
static void dc_select(unsigned cell,int remember){if(!dc_available(cell))return;if(cell!=dc_cell){dc_cell=cell;dc_se(0x10002);if(!dc_slide)dc_slide=20;}if(remember)dc_grid_row=cell/4;}
static int dc_open(void){
 if(!dc_ready){if(load("rikiishi/03a",dc_grid_tiles,sizeof(dc_grid_tiles),1)||load("rikiishi/03b",dc_grid_map,sizeof(dc_grid_map),1)||load("rikiishi/03c",dc_grid_pal,sizeof(dc_grid_pal),0)||load("rikiishi/03d",dc_top_map,sizeof(dc_top_map),1)||load("rikiishi/03e",dc_palette_tiles,sizeof(dc_palette_tiles),1)||load("rikiishi/03f",dc_palette_map,sizeof(dc_palette_map),1)||load("rikiishi/040",dc_palette_pal,sizeof(dc_palette_pal),0)||load("rikiishi/041",dc_buttons,sizeof(dc_buttons),1)||load("rikiishi/042",dc_button_cells,sizeof(dc_button_cells),0)||load("rikiishi/043",dc_buttons_pal,sizeof(dc_buttons_pal),0))return -1;dc_ready=1;}
 dc_cell=0;while(dc_cell<28&&!dc_available(dc_cell))++dc_cell;
 dc_grid_row=dc_cell/4;dc_display_co=dc_co();dc_slide=0;dc_variant=dc_row_variant=0;
 dc_changed=0;dc_prompt=dc_yes=dc_palette_mode=dc_error=0;screen=PORT_FRONT_DESIGN_CO;return 0;
}
static void dc_leave(void){dc_prompt=0;screen=PORT_FRONT_MODES;build_page(8);}
static void dc_save_answer(int yes){
 if(yes){if(!port_co_custom_progress_save(dc_changed)){dc_error=1;return;}}
 /* No retains the live appearance until the save is reloaded, just as retail. */
 dc_changed=0;dc_error=0;dc_se(yes?0x10006:0x10009);dc_leave();
}
static void dc_back(void){dc_se(0x10009);if(dc_prompt){dc_prompt=dc_error=0;return;}if(dc_palette_mode){dc_palette_mode=0;return;}if(dc_changed){dc_prompt=1;dc_yes=0;return;}dc_leave();}
static void dc_confirm(void){
 if(dc_prompt){dc_save_answer(dc_yes);return;}
 unsigned co=dc_co();if(!co)return;
 if(!dc_palette_mode){dc_palette_mode=1;dc_row_variant=dc_variant=gPlayRecords.coRecords[co].paletteVariant;dc_se(0x10006);return;}
 if(dc_variant==8){if(!dc_rank_ready())return;gPlayRecords.coRecords[co].pictureVariant^=1;}else gPlayRecords.coRecords[co].paletteVariant=dc_variant;
 dc_changed|=1u<<co;
 dc_se(0x10006);
}
/* When a horizontal target is locked, search vertically in that column,
 * then the next column. Keep the intended row for the next horizontal move. */
static void dc_move(int dx,int dy){
 if(dc_cell>=28||(!dx&&!dy))return;
 unsigned row=dc_cell/4,col=dc_cell%4;
 if(dy)row=(row+7+dy)%7;
 if(dx){row=dc_grid_row;col=(col+4+dx)%4;}
 unsigned cell=row*4+col;if(dc_available(cell)){dc_select(cell,dy!=0);return;}
 int step=(dy>0||dx>0)?1:-1,cs=dx>0?1:-1;
 for(unsigned i=0;i<4;++i){for(unsigned j=0;j<7;++j){row=(row+7+step)%7;cell=row*4+col;if(dc_available(cell)){dc_select(cell,dy!=0);return;}}col=(col+4+cs)%4;}
}
static void dc_keys(unsigned pressed,unsigned repeat){
 if(pressed&PAD_BUTTON_B){dc_back();return;}if(pressed&PAD_BUTTON_A){dc_confirm();return;}
 if(dc_prompt){if(repeat&(PAD_KEY_LEFT|PAD_KEY_RIGHT)){dc_yes=!dc_yes;dc_se(0x10002);}return;}
 if(dc_cell>=28)return;
 int dx=repeat&PAD_KEY_LEFT?-1:repeat&PAD_KEY_RIGHT?1:0,dy=repeat&PAD_KEY_UP?-1:repeat&PAD_KEY_DOWN?1:0;
 if(!dc_palette_mode){dc_move(dx,dy);return;}
 unsigned old=dc_variant;
 if(dy&&dc_rank_ready()){if(dy>0&&dc_variant<8)dc_variant=8;else if(dy<0&&dc_variant==8)dc_variant=dc_row_variant;}
 else if(dx&&dc_variant<8)dc_variant=dc_row_variant=(dc_variant+8+dx)%8;
 if(old!=dc_variant)dc_se(0x10002);
}
static void dc_click(int x,int y){
 if(dc_prompt){if(y>=160&&x>=148&&x<218)dc_save_answer(x<184);return;}
 if(x>=224&&y>=160){dc_back();return;}if(dc_cell>=28)return;
 if(!dc_palette_mode){if(x<4||x>=204)return;for(unsigned row=0;row<7;++row)if(y>=dc_grid_y[row]&&y<dc_grid_y[row]+16){unsigned col=x<8?0:(unsigned)(x-8)/48;if(col>=4)return;unsigned cell=row*4+col;if(dc_available(cell)){dc_select(cell,1);dc_confirm();}return;}}
 else for(unsigned i=0;i<9;++i){if(i==8&&!dc_rank_ready())continue;if(x>=dc_button_x[i]-3&&x<dc_button_x[i]+25&&y>=dc_button_y[i]-3&&y<dc_button_y[i]+25){dc_variant=i;if(i<8)dc_row_variant=i;dc_confirm();return;}}
}
static void dc_layer(u32 *p,const u8 *tiles,size_t ts,const u8 *map,const u8 *pal,size_t ps,int scroll){if(!port_text_bg(tiles,ts,map,2048,pal,ps,4,32,32,0,scroll,scratch))for(unsigned i=0;i<256*192;++i)if(scratch[i])p[i]=scratch[i];}
static void dc_cursor(u32 *p,int x,int y,int w,int h){corner(p,x,y,0,0);corner(p,x+w-8,y,1,0);corner(p,x,y+h-8,0,1);corner(p,x+w-8,y+h-8,1,1);}
static void dc_draw_button(u32 *p,unsigned i){
 unsigned off=4+dc_button_cells[4+i*2]+256u*dc_button_cells[5+i*2];
 if(off+8<=sizeof(dc_button_cells)&&dc_button_cells[off]==1)campaign_cells(p,dc_buttons,sizeof(dc_buttons),dc_buttons_pal,dc_button_cells+off,0,dc_button_x[i]+12,dc_button_y[i]+12,256,0);
 if(dc_variant==i)dc_cursor(p,dc_button_x[i]-4,dc_button_y[i]-4,32,32);
}
static int dc_draw(u32 *p,int upper){
 if(!upper&&dc_slide){--dc_slide;if(dc_slide==12)dc_display_co=dc_co();if(!dc_slide&&dc_display_co!=dc_co())dc_slide=20;}
 if(wallpaper(p,upper))return -1;
 unsigned co=dc_display_co;int offset=dc_slide>=12?(20-(int)dc_slide)*18:dc_slide>8?144:(int)dc_slide*18;
 if(upper){mode_heading(p,0x7d000002);if(co)extra_co_portrait_at(p,co,gPlayRecords.coRecords[co].pictureVariant,gPlayRecords.coRecords[co].paletteVariant,200+offset,128);
  dc_layer(p,map_frame_tiles,sizeof(map_frame_tiles),dc_top_map,ui_palette,32,0);
  if(dc_co()){unsigned row=dc_cell/4,id=row<2?75:row>=5?79:74+row;const FactoryIcon *icon=&factory_icons[id];if(icon->tiles)sprite(p,8,144,icon->width,icon->height,icon->tiles,factory_icon_palettes[icon->bank]);campaign_cells(p,co_info_names[dc_co()],384,co_info_name_palette,co_info_name_oam,0,40,144,256,0);}
  extra_help(p,dc_error?"Could not save change.":dc_prompt?"Save current data?":!dc_co()?"Purchase CO colors in Battle Maps.":dc_palette_mode?(dc_variant==8?"Change picture.":"Select color."):"Select CO.");return 0;
 }
 if(co)dc_lower_portrait(p,co,offset);
 if(!dc_palette_mode){dc_layer(p,dc_grid_tiles,sizeof(dc_grid_tiles),dc_grid_map,dc_grid_pal,sizeof(dc_grid_pal),0);
  static const u8 black[32]={0};for(unsigned i=0;i<28;++i)if(design_co_grid[i]>0){unsigned id=(unsigned)design_co_grid[i];int x=8+48*(i%4),y=dc_grid_y[i/4];const u8 *face=co_info_faces[id][gPlayRecords.coRecords[id].pictureVariant],*pal=dc_available(i)?port_co_mood_palettes[id][gPlayRecords.coRecords[id].paletteVariant]:black;sprite(p,x,y,32,16,face,pal);sprite(p,x+32,y,16,16,face+256,pal);}
  if(dc_co())dc_cursor(p,4+48*(dc_cell%4),dc_grid_y[dc_cell/4]-4,56,24);
 }else{dc_layer(p,dc_palette_tiles,sizeof(dc_palette_tiles),dc_palette_map,dc_palette_pal,sizeof(dc_palette_pal),232);for(unsigned i=0;i<8;++i)dc_draw_button(p,i);if(dc_rank_ready())dc_draw_button(p,8);}
 back_button(p);
 if(dc_prompt){port_front_draw_dialogue_frame(p,144);port_front_draw_dialogue_portrait(p,CO_RACHEL,144,0);selector_map_name(p,56,152,192,dc_error?"Could not save. Try again?":"Save current data",0);selector_map_name(p,56,168,100,"over existing data?",0);selector_map_name(p,160,168,32,"Yes",0);selector_map_name(p,192,168,32,"No",0);dc_cursor(p,dc_yes?154:186,164,36,24);}
 return 0;
}
unsigned port_front_design_co_id(void){return dc_co();}
unsigned port_front_design_co_variant(void){return dc_variant;}
int port_front_design_co_palette(void){return dc_palette_mode;}
int port_front_design_co_save_prompt(void){return dc_prompt;}
