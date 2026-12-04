/* Read-only presentation of the selected retail campaign's mission records. */
enum { RECAP_WAIT=32, RECAP_PANEL=24, RECAP_HOLD=258, RECAP_FADE=24, RECAP_END_FADE=64 };
static MapRecord recap_records[28];
static unsigned recap_count,recap_index,recap_width,recap_height;
static u16 recap_codes[PORT_MAP_MAX_CELLS];
static u8 recap_terrain[PORT_MAP_MAX_CELLS],recap_armies[5],recap_tile_table[1024];
static u8 recap_ranks[4][2048],recap_rank_pal[4][32],recap_time_art[512],recap_time_pal[32];
static u8 recap_points[2560],recap_points_pal[64];
static u32 recap_panel[256*192];
static int recap_map_ready;
static void entry_cells(u32 *,const u8 *,unsigned,const u8 *,const u8 *,unsigned,int,int,unsigned,unsigned,int);
static unsigned entry_digit_width(unsigned);
static void ending_begin_credits(void);
static int ending_draw_layer(u32 *,unsigned);
static int recap_load_art(void){
 u8 *raw=NULL;size_t n,written,used;
 if(ending_load_layer(1,"rikiishi/013","rikiishi/014","rikiishi/015",24576,512) ||
    load("rikiishi/05c",recap_time_art,sizeof(recap_time_art),1) || load("rikiishi/05d",recap_time_pal,sizeof(recap_time_pal),0))return 0;
 if(read_file("ohashi/res_result_obj",&raw,&n))return 0;
 static const unsigned off[]={0,0x56c,0x9e4,0xd54};int ok=n>=0x15ac;
 for(unsigned i=0;i<4 && ok;++i){
  ok=!port_lz77(raw+off[i],n-off[i],recap_ranks[i],sizeof(recap_ranks[i]),&written,&used)&&written==sizeof(recap_ranks[i]);
  if(ok)memcpy(recap_rank_pal[i],raw+0x152c+i*32,32);
 }
 free(raw);if(!ok || read_file("ohashi/res_result_point_obj",&raw,&n))return 0;
 ok=n>=0x9e8 && !port_lz77(raw+0xfc,n-0xfc,recap_points,sizeof(recap_points),&written,&used)&&written==sizeof(recap_points);
 if(ok)memcpy(recap_points_pal,raw+0x9a8,64);
 free(raw);return ok;
}
static int recap_load_map(void){
 unsigned mission=recap_records[recap_index].mapIndex,id=PORT_CAMPAIGN_FIRST+mission;
 if(!port_campaign_recap_tiles(id,campaign_hard,recap_codes,&recap_width,&recap_height) ||
    load(mission==24?"bmap/002":"bmap/003",recap_tile_table,sizeof(recap_tile_table),1))return 0;
 for(unsigned i=0;i<recap_width*recap_height;++i)recap_terrain[i]=recap_tile_table[recap_codes[i]];
 recap_armies[0]=0;
 for(unsigned i=1;i<5;++i){unsigned co=Ov000_gMapHeaders[id].co[i][0]&PLAYER_CO_ID_MASK;
  unsigned army=co>0 && co<CO_COUNT?gCoTable[co].armyStyle+1:i;
  recap_armies[i]=army<=5?army:i;
 }
 return 1;
}
static void ending_begin_recap(void){
 recap_count=recap_index=0;recap_map_ready=0;
 /* Legacy native progress lacks day/score records; don't invent them. */
 if(port_retail_save_enabled())for(unsigned i=0;i<ARRAY_COUNT(recap_records);++i){
  MapRecord r=data_02290118.records[i];
  if(!r.days || r.mapIndex>=ARRAY_COUNT(campaign_front_missions))break;
  recap_records[recap_count++]=r;
 }
 if(!recap_count){ending_begin_credits();return;}
 if(!recap_load_art()){port_diagnostic("Campaign recap assets unavailable; continuing to credits");ending_begin_credits();return;}
 campaign_phase=CAMPAIGN_RECAP;ending_frame=0;port_audio_music_fade(-1,127,0);
 recap_map_ready=recap_load_map();
}
static unsigned recap_page_end(void){return RECAP_WAIT+3*RECAP_PANEL+RECAP_HOLD+RECAP_FADE;}
static void ending_advance_recap(void){
 if(++ending_frame<recap_page_end())return;
 if(recap_index+1<recap_count){++recap_index;ending_frame=0;recap_map_ready=recap_load_map();return;}
 ending_frame=0;campaign_phase=CAMPAIGN_RECAP_OUT;port_audio_music_fade(-1,0,RECAP_END_FADE);
}
static void recap_digits(u32 *p,unsigned value,int x,int y,unsigned pal){
 unsigned divisor=1000;
 for(unsigned i=0;i<4;++i,divisor/=10)if(value>=divisor || i==3)
  sprite(p,x-14+(int)i*14,y,16,16,recap_points+1024+(value/divisor%10)*128,recap_points_pal+pal*32);
}
static void recap_title(u32 *p,int slide){
 unsigned number=recap_index+1;int x=75-(number>=10?(int)(entry_digit_width(number/10)+1)/2:0);
 entry_cells(p,entry_obj,sizeof(entry_obj),entry_obj_palette,entry_label_cells,0,x,28+slide,256,256,0);x+=106;
 if(number>=10){entry_cells(p,entry_obj,sizeof(entry_obj),entry_obj_palette,entry_digit_cells,24+number/10*4,x,28+slide,256,256,0);x+=entry_digit_width(number/10)+1;}
 entry_cells(p,entry_obj,sizeof(entry_obj),entry_obj_palette,entry_digit_cells,24+number%10*4,x,28+slide,256,256,0);
 const u8 *name=Text_Get(Ov000_gMapHeaders[PORT_CAMPAIGN_FIRST+recap_records[recap_index].mapIndex].name.id);
 unsigned indices[64],count=0,total=0;
 for(;*name && count<ARRAY_COUNT(indices);++name){unsigned j=0;while(j<ARRAY_COUNT(entry_glyphs) && entry_glyphs[j].ch && entry_glyphs[j].ch!=*name)++j;if(j>=ARRAY_COUNT(entry_glyphs))break;indices[count++]=j;total+=entry_glyphs[j].width;}
 x=(256-(int)total)/2;
 for(unsigned i=0;i<count;++i){unsigned j=indices[i],w=entry_glyphs[j].width;entry_cells(p,entry_glyphs[j].tiles,512,entry_font_palette,entry_square_cells,0,x-(32-(int)w)/2,48+slide,256,256,0);x+=w;}
}
static void recap_blend(u32 *p,unsigned alpha){
 for(unsigned i=0;i<256*192;++i)if(recap_panel[i]){
  u32 out=0xff000000;
  for(unsigned shift=0;shift<=16;shift+=8)out|=((((recap_panel[i]>>shift&255)*alpha+(p[i]>>shift&255)*(16-alpha))/16)<<shift);
  p[i]=out;
 }
}
static int recap_draw(u32 *p,int top){
 unsigned age=ending_frame;int out=campaign_phase==CAMPAIGN_RECAP_OUT;
 if(out)age=recap_page_end()-RECAP_FADE;
 if(top){
  if(ending_draw_layer(p,1))return -1;
  for(unsigned i=0;i<3;++i){
   int a=(int)age-RECAP_WAIT-(int)i*RECAP_PANEL;
   if(a<=0)continue;if(a>RECAP_PANEL)a=RECAP_PANEL;
   unsigned alpha=a*16/RECAP_PANEL;int slide=Math_Ease(4,24,0,a,RECAP_PANEL);
   if(recap_index+1<recap_count && age>recap_page_end()-RECAP_FADE)alpha=alpha*(recap_page_end()-age)/RECAP_FADE;
   memset(recap_panel,0,sizeof(recap_panel));
   if(!i)recap_title(recap_panel,slide);
   else if(i==1){sprite(recap_panel,72,80+slide,32,16,recap_time_art,recap_time_pal);recap_digits(recap_panel,recap_records[recap_index].days,114,80+slide,1);sprite(recap_panel,168,80+slide,32,16,recap_time_art+256,recap_time_pal);}
   else {unsigned score=recap_records[recap_index].score,rank=score<200?3:score<250?2:score<280?1:0;
    sprite(recap_panel,16,136+slide,32,16,recap_points,recap_points_pal);
    sprite(recap_panel,48,136+slide,32,16,recap_points+256,recap_points_pal);
    sprite(recap_panel,80,136+slide,16,16,recap_points+512,recap_points_pal);
    recap_digits(recap_panel,score,100,136+slide,0);
    sprite(recap_panel,144,136+slide,32,16,recap_points+2304,recap_points_pal);
    sprite(recap_panel,176,112+slide,64,64,recap_ranks[rank],recap_rank_pal[rank]);
   }
   recap_blend(p,alpha);
  }
 }else if(recap_map_ready){
  static const int dx[]={0,300,-300,300,-300},dy[]={0,-300,-300,300,300};
  unsigned t=age>RECAP_WAIT?age-RECAP_WAIT:0;if(t>330)t=330;
  int x=(int)recap_width*50-800,y=600-(int)recap_height*50;
  x+=dx[recap_index%5]*(330-(int)t)/330;y+=dy[recap_index%5]*(330-(int)t)/330;
  if(port_map_recap_draw(recap_codes,recap_terrain,recap_width,recap_height,recap_armies,PORT_CAMPAIGN_FIRST+recap_records[recap_index].mapIndex,x,y,-300*(330-(int)t)/330,t,p))return -1;
  /* Approximation of the retail monochrome effect. */
  for(unsigned i=0;i<256*192;++i){u32 c=p[i];unsigned l=((c>>16&255)*30+(c>>8&255)*59+(c&255)*11)/100;unsigned q=l>>2,v=(q<<2)|(q>>4),b=q>>1;b=(b<<2)|(b>>4);p[i]=0xff000000|v<<16|v<<8|b;}
 }
 unsigned brightness=out?(ending_frame<RECAP_END_FADE?RECAP_END_FADE-ending_frame:0)*16/RECAP_END_FADE:16;
 if(!top && !out){if(age<RECAP_WAIT)brightness=0;else if(age<RECAP_WAIT+RECAP_FADE)brightness=(age-RECAP_WAIT)*16/RECAP_FADE;else if(recap_index+1<recap_count && age>recap_page_end()-RECAP_FADE)brightness=(recap_page_end()-age)*16/RECAP_FADE;}
 if(top && !out && recap_index==0 && age<RECAP_WAIT)brightness=age*16/RECAP_WAIT;
 if(brightness<16)for(unsigned i=0;i<256*192;++i){u32 c=p[i],v=0xff000000;for(unsigned s=0;s<=16;s+=8)v|=((c>>s&255)*brightness/16)<<s;p[i]=v;}
 return 0;
}
