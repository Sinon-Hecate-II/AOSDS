/* Survival course and record viewer. Merely viewing records never replaces a run. */
int Survival_GetModeBudget(int mode);
int Survival_GetMapCount(int mode);
int Survival_GetMapId(int mode,int index);
int Survival_GetRecordIndex(int mode,int index);
int Survival_GetGrade(int mode,u32 value);
int SurvivalRecord_GetRankIcon(int mode);
static unsigned survival_base,survival_row,survival_cursor,survival_wall_origin;
static int survival_ready,survival_records,survival_notice;
static u8 survival_labels[2048],survival_palette[32],survival_panel[28*8*2],survival_ranks[2432],survival_strip[10304],survival_record_label[512],survival_strip_palettes[8*32],survival_cycle[32];
static u8 survival_tiles[PORT_MAP_MAX_CELLS];
static u8 survival_grade_art[4][2048],survival_grade_pal[4][32];
static VersusMap survival_preview;
static unsigned survival_mode(void){return survival_base+3*survival_row;}
unsigned port_front_survival_mode(void){return survival_mode();}
unsigned port_front_survival_records(void){return survival_records;}
static unsigned survival_rows(void){static const unsigned flags[]={47,49,48};return 1+!!GameFlag_IsSet(flags[survival_base]);}
static unsigned survival_count(void){unsigned mode=survival_mode(),n=Survival_GetMapCount(mode);if(mode>=3 && gPlayRecords.survivalRecords[mode].value<n)n=gPlayRecords.survivalRecords[mode].value;return n;}
unsigned port_front_survival_map(void){return survival_count()?Survival_GetMapId(survival_mode(),survival_cursor):0;}
static int survival_load(void){
 if(survival_ready)return 0;
 u8 *res=NULL;size_t n,written,used;
 if(read_file("ohashi/res_survival",&res,&n))return -1;
 int ok=n>=0xf9a+sizeof(survival_panel) && res[0xf98]==27 && res[0xf99]==7 &&
 !port_lz77(res,n,survival_labels,sizeof(survival_labels),&written,&used) && written==sizeof(survival_labels) &&
 !port_lz77(res+0x2dc,n-0x2dc,survival_strip,sizeof(survival_strip),&written,&used) && written==sizeof(survival_strip) &&
 !port_lz77(res+0x234,n-0x234,survival_record_label,sizeof(survival_record_label),&written,&used) && written==sizeof(survival_record_label);
 if(ok){memcpy(survival_palette,res+0xe58,32);memcpy(survival_panel,res+0xf9a,sizeof(survival_panel));memcpy(survival_strip_palettes,res+0xe58,sizeof(survival_strip_palettes));memcpy(survival_cycle,res+0xf78,32);}
 free(res);if(!ok || load("icon/res_icon1_cg_E",survival_ranks,sizeof(survival_ranks),0))return -1;
 if(read_file("ohashi/res_result_obj",&res,&n))return -1;
 static const unsigned offsets[]={0,0x56c,0x9e4,0xd54};
 ok=n>=0x15ac;
 for(unsigned i=0;ok && i<4;++i){
  ok=!port_lz77(res+offsets[i],n-offsets[i],survival_grade_art[i],sizeof(survival_grade_art[i]),&written,&used) && written==sizeof(survival_grade_art[i]);
  if(ok)memcpy(survival_grade_pal[i],res+0x152c+i*32,32);
 }
 free(res);if(!ok)return -1;
 survival_ready=1;return 0;
}
static int survival_open(unsigned base){
 if(base>2 || survival_load())return -1;
 survival_base=base;survival_row=survival_cursor=0;survival_records=survival_notice=0;screen=PORT_FRONT_SURVIVAL;return 0;
}
static void survival_leave(void){screen=PORT_FRONT_MODES;build_page(9);}
void port_front_survival_return(void){screen=PORT_FRONT_SURVIVAL;survival_notice=survival_records=0;block_confirm=1;}
/* Exiting a live Survival map returns to retail Battle Menu, not the course browser. */
void port_front_survival_exit(void){survival_notice=survival_records=0;cursors[0]=3;port_front_resume();}
static int survival_resume_front(void){
 int resume=port_survival_resume();if(!resume)return 0;
 unsigned mode=port_survival_course_mode();if(survival_open(mode%3)){port_survival_abandon();return 0;}
 survival_row=mode/3;
 if(resume==2){port_battle_save_select(PORT_SUSPEND_SURVIVAL);launch_pending=PORT_FRONT_LAUNCH_CONTINUE;}
 else {survival_notice=2;survival_wall_origin=frame;}
 return 1;
}
void port_front_survival_summary(void){unsigned mode=port_survival_summary()->mode;if(survival_open(mode%3)){port_task_fault("Survival summary artwork unavailable");return;}survival_row=mode/3;survival_notice=3;survival_wall_origin=frame;block_confirm=1;}
void port_front_survival_next(void){screen=PORT_FRONT_SURVIVAL;survival_notice=2;survival_records=0;survival_wall_origin=frame;block_confirm=1;}
static void survival_confirm(void){
 if(survival_notice==2){sound_se(0x10006);launch_pending=PORT_FRONT_LAUNCH_SURVIVAL;}
 else if(port_survival_start(survival_mode()))launch_pending=PORT_FRONT_LAUNCH_SURVIVAL;
 survival_notice=0;
}
static void survival_keys(unsigned pressed,unsigned repeat){
 if(survival_notice==3){if(pressed&(PAD_BUTTON_A|PAD_BUTTON_B))port_front_survival_return();return;}
 /* Retail Menu_DismissOnPress advances the next-mission page on A/B/Start. */
 if(survival_notice==2){if(pressed&(PAD_BUTTON_A|PAD_BUTTON_B|PAD_BUTTON_START))survival_confirm();return;}
 if(survival_notice){if(pressed&PAD_BUTTON_A)survival_confirm();else if(pressed&PAD_BUTTON_B)survival_notice=0;return;}
 if(pressed&PAD_BUTTON_B){if(survival_records){survival_records=0;return;}survival_leave();return;}
 if(survival_records){unsigned n=survival_count();if(n && (repeat&PAD_KEY_RIGHT) && survival_cursor+1<n)++survival_cursor;if((repeat&PAD_KEY_LEFT) && survival_cursor)--survival_cursor;return;}
 if((repeat&(PAD_KEY_UP|PAD_KEY_DOWN)) && survival_rows()==2)survival_row^=1;
 if(pressed&PAD_BUTTON_R){survival_cursor=0;survival_records=1;return;}
 if(pressed&PAD_BUTTON_A)survival_notice=1; /* do not overwrite existing run */
}
static void survival_click(int x,int y){
 if(survival_notice==3){if(x>=224 && y>=160)port_front_survival_return();return;}
 if(survival_notice==2){if(x>=224 && y>=160)survival_confirm();return;}
 if(survival_notice){if(y>=120 && y<152 && x>=40 && x<128)survival_confirm();else if(y>=120 && y<152 && x>=128 && x<216)survival_notice=0;return;}
 if(x>=224 && y>=160){if(survival_records)survival_records=0;else survival_leave();return;}
 if(!survival_records && x>=224 && y>=128){survival_cursor=0;survival_records=1;return;}
 if(!survival_records && x>=0 && x<224 && y>=32 && y<32+(int)survival_rows()*64){unsigned row=(y-32)/64;if(row==survival_row)survival_notice=1;else survival_row=row;}
}
static void survival_panel_draw(u32 *p,int x,int y){
 /* Bg_PutTileBlock stores rows bottom first; render the same 28x8 tile block. */
 for(unsigned row=0;row<8;++row)for(unsigned col=0;col<28;++col){unsigned at=((7-row)*28+col)*2,tile=survival_panel[at]|survival_panel[at+1]<<8;
 if(tile && (tile&1023)*32+32<=sizeof(map_frame_tiles))sprite(p,x+col*8,y+row*8,8,8,map_frame_tiles+(tile&1023)*32,ui_palette);}
}
static void survival_value(char *text,size_t n,unsigned mode,unsigned value){
 if(mode%3==0)snprintf(text,n,"%u:%02u",value/3600,value/60%60);
 else if(mode%3==1)snprintf(text,n,"%uG",value);
 else snprintf(text,n,"%u",value);
}
static void survival_rank(u32 *p,int x,int y,unsigned mode){
 unsigned id=85+SurvivalRecord_GetRankIcon(mode),offset=0;
 for(unsigned i=75;i<id;++i)offset+=selector_icon_sizes[i][0]*selector_icon_sizes[i][1]*32;
 if(offset+128<=sizeof(survival_ranks))sprite(p,x,y,16,16,survival_ranks+offset,factory_icon_palettes[1]);
}
static void survival_course(u32 *p,int x,int y,unsigned mode){
 const SurvivalRecord *r=&gPlayRecords.survivalRecords[mode];unsigned budget=Survival_GetModeBudget(mode);
 survival_panel_draw(p,x,y);
 for(unsigned i=0;i<4;++i)sprite(p,x+48+i*32,y+6,32,16,survival_labels+(mode>=3?1024:0)+i*256,survival_palette);
 char text[40];if(mode<3)snprintf(text,sizeof(text),"%d Maps",Survival_GetMapCount(mode));else snprintf(text,sizeof(text),"Infinite");
 selector_map_name(p,x+8,y+24,76,text,0);
 static const char *budget_labels[]={"Time","Funds","Turns"},*record_labels[]={"Time used","Spent","Turns used"};
 selector_map_name(p,x+96,y+24,64,budget_labels[mode%3],0);survival_value(text,sizeof(text),mode,budget);selector_map_name(p,x+144,y+24,72,text,0);
 selector_map_name(p,x+96,y+40,64,mode>=3?"Maps clrd.":record_labels[mode%3],0);
 if(r->co){if(mode>=3)snprintf(text,sizeof(text),"%u Maps",r->value);else survival_value(text,sizeof(text),mode,r->value<=budget?budget-r->value:0);selector_map_name(p,x+144,y+40,64,text,0);survival_rank(p,x+200,y+40,mode);war_face(p,x+8,y+40,r->co,0);if(r->tagCo)war_face(p,x+40,y+40,r->tagCo,1);}
 else selector_map_name(p,x+184,y+40,32,"----",0);
}
static void survival_draw_preview(u32 *p,const VersusMap *m){
 /* Same ROM tile/palette mapping used by the map selector, without its
  * unrelated property totals and Versus title. */
 int ox=(256-(int)m->width*4)/2,oy=16+(160-(int)m->height*4)/2;
 for(unsigned ty=0;ty<m->height;++ty)for(unsigned tx=0;tx<m->width;++tx){
 unsigned tile=m->tiles[ty*m->width+tx],terrain=tile&31,owner=tile>>5,base=mini_terrain[terrain];
 if(terrain==21||terrain==26||terrain==28)owner=0;
 if(terrain==9&&ty>0){unsigned above=m->tiles[(ty-1)*m->width+tx]&31;if(above==26||above==29)base=31;}
 if(base+owner>=ARRAY_COUNT(art_data_021587e0_u16))continue;
 for(unsigned y=0;y<4;++y)for(unsigned x=0;x<4;++x){unsigned at=mini_offsets[base+owner]+y*2;if(at>=ARRAY_COUNT(art_data_02149080_u16))continue;unsigned ink=(mini_pictures[at]>>(x*4))&15;int px=ox+tx*4+x,py=oy+ty*4+y;if(ink&&px>=0&&px<256&&py>=16&&py<176)p[py*256+px]=colour((const u8*)mini_palette,ink);}
 }
}
static void survival_map_value(char *text,size_t n,unsigned mode,unsigned index,unsigned cos[2]){
 cos[0]=cos[1]=0;
 unsigned i=Survival_GetRecordIndex(mode,index);if(i>=SURVIVAL_RECORD_COUNT){snprintf(text,n,"----");return;}
 const SurvivalRecordFunds *record=&gPlayRecords.survivalMaps[i];u32 packed[3];memcpy(packed,record,sizeof(packed));unsigned co=0,value=0;
 if(mode%3==0){co=(packed[1]>>10)&31;cos[1]=(packed[1]>>15)&31;value=gPlayRecords.survivalBestTimes[i];if(co)snprintf(text,n,"%u:%02u",value/60,value%60);}
 else if(mode%3==1){co=packed[2]&31;cos[1]=(packed[2]>>5)&31;value=packed[0]&0xffffff;if(co)snprintf(text,n,"%uG",value);}
 else {co=(packed[1]>>20)&31;cos[1]=(packed[1]>>25)&31;value=packed[1]&1023;if(co)snprintf(text,n,"%u Days",value);}
 cos[0]=co;if(!co){cos[1]=0;snprintf(text,n,"----");}
}
/* Reuse the original mode font and numbered map-strip cells for the
 * between-map screen. The next mission is determined by the saved course,
 * never by the independently browsed record cursor. */
static void survival_next_heading(u32 *p){
 const char *text=Text_Get(0x7d00000f);unsigned width=0,n=0;
 for(;text[n] && n<40;++n){unsigned c=(unsigned char)text[n],g=c=='*'?26:c=='-'?27:c>='A'&&c<='Z'?c-'A':28;width+=g<28?mode_widths[g]:16;}
 if(n)width-=(n-1)*2;int x=128-(int)width/2;
 for(unsigned i=0;i<n;++i){unsigned c=(unsigned char)text[i],g=c=='*'?26:c=='-'?27:c>='A'&&c<='Z'?c-'A':28;
  if(g<28)sprite(p,x,48,16,32,mode_letters+g*256,mode_palettes);x+=(g<28?mode_widths[g]:16)-2;
 }
}
/* Icon 203 is a 48x16 composite OBJ: retail data_027c00b8
 * queues a 32x16 cell and a 16x16 cell, not a 6-tile-wide bitmap. */
static void survival_enemy_label(u32 *p,int y){
 unsigned offset=0;
 for(unsigned i=102;i<203;++i)offset+=selector_icon_sizes[i][0]*selector_icon_sizes[i][1]*32;
 if(offset+384<=sizeof(map_icon_bank)){
  sprite(p,0,y,32,16,map_icon_bank+offset,factory_icon_palettes[4]);
  sprite(p,32,y,16,16,map_icon_bank+offset+256,factory_icon_palettes[4]);
 }
}
/* SurvivalProgress_Init calls Wallpaper_LoadBoth, not Wallpaper_LoadSelected.
 * Use the single scrolling wallpaper and a local animation epoch. */
static int survival_wall_at(u32 *p,int upper,unsigned age){
 unsigned scroll=(age/2+(upper?0:192))%320;
 if(port_text_bg(map_wall.tiles,map_wall.ts,map_wall.map,sizeof(map_wall.map),map_wall.palette,32,4,32,64,0,scroll,p))return -1;
 for(unsigned i=0;i<256*192;++i)if(!p[i])p[i]=colour(map_wall.palette,0);
 return 0;
}
static int survival_progress_wall(u32 *p,int upper){return survival_wall_at(p,upper,frame>=survival_wall_origin?frame-survival_wall_origin:0);}
int port_front_survival_intro_wall(u32 *p,unsigned age){return survival_wall_at(p,1,age);}
static int survival_draw_next(u32 *p,int upper){
 unsigned mode=port_survival_course_mode(),index=port_survival_map_index(),id=port_survival_current_map(),count=Survival_GetMapCount(mode);
 if(!count || !id)return -1;
 if(upper){
  static const u32 heading[]={0x7d00000c,0x7d00000e,0x7d00000d};static const char *labels[]={"Time left","Funds left","Turns left"};char text[32];
  mode_heading(p,heading[mode%3]);survival_next_heading(p);
  extra_bar(p,68,116,120,24);selector_map_name(p,72,122,64,labels[mode%3],0);
  survival_value(text,sizeof(text),mode,port_survival_remaining());selector_map_name(p,144,122,44,text,0);return 0;
 }
 unsigned n=index+1<count?index+1:count,selected=index%count,pages=index/count+1;
 u8 pal[32];memcpy(pal,survival_strip_palettes+((pages-1)%8)*32,32);memcpy(pal+24,survival_cycle+((frame>>2)&15)*2,2);
 for(unsigned i=0;i<n;++i){int x=i*16+(i>selected?16:0);if(i==selected)sprite(p,x,0,32,32,survival_strip+(2+i*16)*32,pal);else sprite(p,x,8,16,16,survival_strip+(0x172-128+i*4)*32,pal);if(i+1<n)sprite(p,x+(i==selected?29:13),16,8,8,survival_strip,pal);}
 if(pages>1){char text[16];snprintf(text,sizeof(text),"x%u",pages);selector_map_name(p,220,10,36,text,0);}
 if(port_survival_preview(id,&survival_preview,survival_tiles,sizeof(survival_tiles))){
  survival_draw_preview(p,&survival_preview);extra_bar(p,92,164,72,24);selector_map_name(p,96,170,68,Text_Get(survival_preview.name),0);
  survival_enemy_label(p,192-survival_preview.players*16);
  for(unsigned i=2;i<=survival_preview.players&&i<=4;++i)for(unsigned j=0;j<2;++j)war_face(p,j*32,176-(i-2)*16,port_survival_enemy_co(id,i,j),j&1);
 }
 result_next_button(p);return 0;
}
/* Original CoRankScreen_Init and Survival_DrawRunSummary use the mode
 * heading, scrolling wallpaper, budget and either amount used (completed
 * Basic) or maps cleared. Native presentation keeps the committed snapshot
 * separate from the record browser and never awards experience again. */
static int survival_draw_summary(u32 *p,int upper){
 const PortSurvivalSummary *s=port_survival_summary();
 if(s->mode>=6)return -1;
 static const u32 headings[]={0x7d00000c,0x7d00000e,0x7d00000d};
 static const u32 budget_text[]={0x79000005,0x7900000b,0x79000008};
 static const u32 used_text[]={0x79000006,0x7900000c,0x79000009};
 char text[48];
 if(upper){
  mode_heading(p,headings[s->mode%3]);
  design_striped_window(p,8,80,30,10);
  if(s->mode<3)snprintf(text,sizeof(text),"%d Maps",Survival_GetMapCount(s->mode));else snprintf(text,sizeof(text),"%s",Text_Get(0x79000002));
  selector_map_name(p,16,88,64,text,0);
  selector_map_name(p,64,88,96,Text_Get(budget_text[s->mode%3]),0);
  survival_value(text,sizeof(text),s->mode,s->budget);selector_map_name(p,152,88,88,text,0);
  selector_map_name(p,64,104,96,Text_Get(s->completed?used_text[s->mode%3]:0x7900000e),0);
  if(s->completed)survival_value(text,sizeof(text),s->mode,s->budget-s->left);else snprintf(text,sizeof(text),"%u",s->maps);
  selector_map_name(p,152,104,88,text,0);
  selector_map_name(p,16,128,112,"Experience",0);snprintf(text,sizeof(text),"%u",s->gain);selector_map_name(p,152,128,64,text,0);
  unsigned grade=s->grade>=2 && s->grade<=5?5-s->grade:3;
  sprite(p,184,128,64,64,survival_grade_art[grade],survival_grade_pal[grade]);
  return 0;
 }
 for(unsigned i=0;i<2;++i){
  unsigned co=s->co[i];if(!co || co>=CO_COUNT)continue;
  int x=8+i*128;design_striped_window(p,x,48,15,12);war_face(p,x+8,56,co,i);
  selector_map_name(p,x+8,76,104,Text_Get(gCoTable[co].name.id),0);
  snprintf(text,sizeof(text),"EXP +%u",s->experience_after[i]-s->experience_before[i]);selector_map_name(p,x+8,88,104,text,0);
  snprintf(text,sizeof(text),"%u > %u",s->experience_before[i],s->experience_after[i]);selector_map_name(p,x+8,104,104,text,0);
  int ExperienceToRank(int);unsigned old=ExperienceToRank(s->experience_before[i]),rank=ExperienceToRank(s->experience_after[i]);
  snprintf(text,sizeof(text),"Rank %u%s",rank,rank>old?" UP!":"");selector_map_name(p,x+8,120,104,text,0);
 }
 result_next_button(p);return 0;
}
static int survival_draw(u32 *p,int upper){
 static const u32 heading[]={0x7d00000c,0x7d00000e,0x7d00000d};
 if(survival_notice==3){if(survival_progress_wall(p,upper))return -1;return survival_draw_summary(p,upper);}
 if(survival_notice==2){if(survival_progress_wall(p,upper))return -1;return survival_draw_next(p,upper);}
 if(wallpaper(p,upper))return -1;
 if(upper){mode_heading(p,heading[survival_base]);if(survival_records)survival_course(p,16,80,survival_mode());return 0;}
 if(!survival_records){
 for(unsigned r=0;r<survival_rows();++r)survival_course(p,0,32+r*64,survival_base+r*3);
 int y=32+survival_row*64;corner(p,0,y,0,0);corner(p,216,y,1,0);corner(p,0,y+56,0,1);corner(p,216,y+56,1,1);
 sprite(p,224,128,32,32,tp_icons,common_palette);back_button(p);
 if(survival_notice){selector_window(p,24,48,26,14);
 selector_map_name(p,32,64,192,"Start a new Survival run?",0);selector_map_name(p,32,80,192,"Saving or finishing a map",0);selector_map_name(p,32,96,192,"replaces the previous run.",0);
 selector_map_name(p,48,128,80,"A: Start",0);selector_map_name(p,136,128,80,"B: Cancel",0);}
 return 0;}
 unsigned n=survival_count(),mode=survival_mode(),id=port_front_survival_map();
 unsigned total=mode<3?n:gPlayRecords.survivalRecords[mode].value,pages=n&&total?(total-1)/n+1:1;
 u8 strip_pal[2][32];memcpy(strip_pal[0],survival_strip_palettes+(pages>1?(pages-2)%8:0)*32,32);memcpy(strip_pal[1],survival_strip_palettes+(pages>1?(pages-1)%8:0)*32,32);
 for(unsigned i=0;i<2;++i)memcpy(strip_pal[i]+24,survival_cycle+((frame>>2)&15)*2,2);
 for(unsigned i=0;i<n;++i){int x=i*16+(i>survival_cursor?16:0),selected=i==survival_cursor;const u8 *pal=strip_pal[pages>1&&i<total%n];
 if(selected)sprite(p,x,0,32,32,survival_strip+(2+i*16)*32,pal);else sprite(p,x,8,16,16,survival_strip+(0x172-128+i*4)*32,pal);
 if(i+1<n)sprite(p,x+(selected?29:13),16,8,8,survival_strip,strip_pal[pages>1&&i<(total-1)%n]);}
 if(pages>1){unsigned page=pages;int x=220;selector_map_name(p,x,10,32,"x",0);do{x-=8;sprite(p,x,10,8,16,survival_strip+(0x1ae - 128+(page%10)*2)*32,strip_pal[0]);page/=10;}while(page);}

 if(id&&port_survival_preview(id,&survival_preview,survival_tiles,sizeof(survival_tiles))){
 survival_draw_preview(p,&survival_preview);design_striped_window(p,96,144,16,6);
 for(unsigned i=0;i<2;++i)sprite(p,104+i*32,136,32,16,survival_record_label+i*256,survival_palette);
 selector_map_name(p,104,152,64,Text_Get(survival_preview.name),0);char text[32];unsigned cos[2];survival_map_value(text,sizeof(text),mode,survival_cursor,cos);
 selector_map_name(p,128,168,48,text,0);if(cos[0])war_face(p,168,152,cos[0],0);if(cos[1])war_face(p,168,168,cos[1],1);
 /* The original icon uses bank 4, not the generic selector palette. */
 survival_enemy_label(p,192-survival_preview.players*16);
 for(unsigned i=2;i<=survival_preview.players&&i<=4;++i)for(unsigned j=0;j<2;++j)war_face(p,j*32,176-(i-2)*16,port_survival_enemy_co(id,i,j),j&1);
 }else{design_striped_window(p,96,144,16,6);selector_map_name(p,104,152,112,"----",0);}
 back_button(p);return 0;
}
