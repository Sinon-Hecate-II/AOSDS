/* Total-rank presentation following the original screen task sequence. */
#include "campaign_rank_timeline.h"
static u8 ending_rank_stamp[256],ending_rank_stamp_pal[32];
static u8 ending_rank_tp[768],ending_rank_tp_pal[32];
static u8 ending_rank_blink[32];
static u8 ending_rank_cos[3];
static unsigned ending_rank_average,ending_rank_wall_flag;
static int ending_rank_save_failed;
static void campaign_cells(u32 *,const u8 *,unsigned,const u8 *,const u8 *,unsigned,int,int,unsigned,int);
static int ending_rank_layer(unsigned layer,const char *path,unsigned tiles,unsigned map,unsigned pal,unsigned pal_size){
 u8 *raw=NULL;size_t len,n,used;
 CampaignPictureLayer *bg=&ending_layers[layer];memset(bg,0,sizeof(*bg));bg->bpp=4;
 if(read_file(path,&raw,&len))return 0;
 int ok=tiles<len&&map<len&&pal<=len&&pal_size<=len-pal&&
  !port_lz77(raw+tiles,len-tiles,bg->tiles,sizeof(bg->tiles),&n,&used);
 if(ok){bg->ts=n;ok=!port_lz77(raw+map,len-map,bg->map,sizeof(bg->map),&n,&used)&&n==1536;}
 if(ok)memcpy(bg->pal,raw+pal,pal_size);
 free(raw);return ok;
}
static int ending_rank_objects(void){
 u8 *raw=NULL;size_t len,n,used;
 if(read_file("ohashi/res_result_obj",&raw,&len))return 0;
 int ok=len>=0x14ec && !port_lz77(raw+0xfb4,len-0xfb4,ending_rank_stamp,sizeof(ending_rank_stamp),&n,&used)&&n==sizeof(ending_rank_stamp);
 if(ok)memcpy(ending_rank_stamp_pal,raw+0x14cc,32);
 free(raw);if(!ok || read_file("ohashi/res_totalrank",&raw,&len))return 0;
 ok=len>=0x434 && !port_lz77(raw+0x2d0,len-0x2d0,ending_rank_tp,sizeof(ending_rank_tp),&n,&used)&&n==sizeof(ending_rank_tp);
 if(ok)memcpy(ending_rank_tp_pal,raw+0x414,32);
 free(raw);if(!ok || read_file("ohashi/res_icon_blink",&raw,&len))return 0;
 ok=len>=sizeof(ending_rank_blink);if(ok)memcpy(ending_rank_blink,raw,sizeof(ending_rank_blink));
 free(raw);return ok;
}
static int ending_begin_rank(void){
 static const unsigned offsets[3][3]={{0x4314,0x49cc,0x9a14},{0x3400,0x3a8c,0x7864},{0x3628,0x3c40,0x84b0}};
 static const unsigned palettes_at[3]={0xa0d0,0x7edc,0x8b68};
 unsigned wall=campaign_hard?2:GameFlag_IsSet(60)?0:1;
 char path[64];snprintf(path,sizeof(path),"ohashi/res_totalrank_wall%u",wall+1);
 if(!recap_load_art() || !ending_rank_objects() || !ending_rank_layer(0,path,offsets[wall][1],offsets[wall][2],palettes_at[wall],320) ||
    !ending_rank_layer(1,path,0,offsets[wall][0],palettes_at[wall],320) ||
    !ending_rank_layer(2,"ohashi/res_totalrank",0,0x1d8,0x2b0,32) ||
    !ending_rank_layer(3,"ohashi/res_totalrank_lang_E",0,0x10d0,0x13c0,32)){
  port_diagnostic("Campaign total-rank art unavailable");return 0;
 }
 /* Physical upper screen is SECOND_MAP; lower is MAIN_MAP. */
 unsigned total=0,count=0;
 while(count<28 && data_02290118.records[count].days){total+=data_02290118.records[count].score;++count;}
 ending_rank_average=count?total/count:0;
 u8 available[CO_COUNT];
 for(unsigned co=0;co<CO_COUNT;++co)available[co]=gPlayRecords.coRecords[co].available;
 campaign_rank_pick(ending_rank_cos,art_data_021687c4_u8,ARRAY_COUNT(art_data_021687c4_u8),
                    data_02290118.coScore,available,CO_COUNT,data_02290118.unk_08);
 ending_rank_wall_flag=campaign_hard?0:wall?62:61;
 ending_rank_save_failed=0;ending_frame=0;campaign_phase=CAMPAIGN_TOTAL_RANK;
 return 1;
}
/* The DS BG scroll sign is opposite the visible displacement. Render the
 * 32x24 source map first, then clip the translated layer to the LCD. */
static int ending_rank_shift(u32 *p,unsigned layer,int dx,int dy,unsigned alpha){
 const CampaignPictureLayer *art=&ending_layers[layer];
 if(port_text_bg(art->tiles,art->ts,art->map,2048,art->pal,sizeof(art->pal),4,32,32,0,0,campaign_overlay))return -1;
 for(int y=0;y<192;++y)for(int x=0;x<256;++x){
  int sx=x-dx,sy=y-dy;if(sx<0||sx>=256||sy<0||sy>=192)continue;
  u32 src=campaign_overlay[sy*256+sx];if(!src)continue;
  unsigned i=y*256+x;
  if(alpha==16)p[i]=src;
  else if(alpha){u32 dst=p[i],out=0xff000000;for(unsigned shift=0;shift<=16;shift+=8)out|=((((src>>shift)&255)*alpha+((dst>>shift)&255)*(16-alpha))/16)<<shift;p[i]=out;}
 }
 return 0;
}
static void ending_rank_stamp_draw(u32 *p,int x,int y,unsigned scale){
 unsigned w=32*scale/256,h=16*scale/256;
 if(!w||!h)return;
 for(unsigned dy=0;dy<h;++dy)for(unsigned dx=0;dx<w;++dx){
  unsigned sx=dx*32/w,sy=dy*16/h;
  unsigned at=((sy/8)*4+sx/8)*32+(sy&7)*4+(sx&7)/2;
  unsigned ink=(ending_rank_stamp[at]>>((sx&1)*4))&15;
  int px=x-(int)w/2+(int)dx,py=y-(int)h/2+(int)dy;
  if(ink&&px>=0&&px<256&&py>=0&&py<192)p[py*256+px]=colour(ending_rank_stamp_pal,ink);
 }
}
static int ending_rank_draw(u32 *p,int top){
 campaign_fill(p,0,0,256,192,0xff000000);
 if(ending_draw_layer(p,top?1:0))return -1;
 unsigned f=ending_frame;
 if(top && f>=RANK_FADE_END){
  unsigned age=campaign_rank_age(f,RANK_FADE_END,64);
  int dy=-Math_Ease(4,-48,0,age,64);
  unsigned alpha=Math_Ease(0,0,16,age,64);
  if(ending_rank_shift(p,3,0,dy,alpha))return -1;
  if(f>=RANK_TITLE_END){
   unsigned slide=campaign_rank_age(f,RANK_TITLE_END,32);
   int dx=-Math_Ease(4,192,0,slide,32);
   if(ending_rank_shift(p,2,dx,0,16))return -1;
   unsigned rank=ending_rank_average<200?3:ending_rank_average<250?2:ending_rank_average<280?1:0;
   /* Original rank picture and results group slide as one. */
   sprite(p,176-dx,120,64,64,recap_ranks[rank],recap_rank_pal[rank]);
   /* TP label is a three-cell 48x32 group. Keep cells in ROM order. */
   sprite(p,160-dx,104,32,32,ending_rank_tp,ending_rank_tp_pal);
   sprite(p,192-dx,104,16,32,ending_rank_tp+512,ending_rank_tp_pal);
   port_ui_text(p,8+dx,112,(const char*)Text_Get(0x41000002),0xff101010);
   u8 rank_palette[32];memcpy(rank_palette,campaign_rank_palette,32);
   memcpy(rank_palette+24,ending_rank_blink+((f>>2)&15)*2,2);
   for(unsigned i=0;i<3;++i){
    unsigned co=ending_rank_cos[i],off=0,id=188+i;
    int y=128+i*16;
    for(unsigned j=102;j<id;++j)off+=selector_icon_sizes[j][0]*selector_icon_sizes[j][1]*32;
    unsigned w=selector_icon_sizes[id][0]*8,h=selector_icon_sizes[id][1]*8;
    if(off+w*h/2<=sizeof(map_icon_bank))sprite(p,8+dx,y,w,h,map_icon_bank+off,rank_palette);
    if(!co)continue;
    char score[12];snprintf(score,sizeof(score),"%u",data_02290118.coScore[co]);
    campaign_cells(p,campaign_small_faces[co],384,campaign_face_palettes[co],campaign_small_cells,0,56+dx,y+16,256,0);
    clipped_name(p,80+dx,y+1,48,Text_Get(gCoTable[co].name.id),0xff101010);
    /* Right-align digits before the original suffix. */
    unsigned width=0;extern u8 Ov000_gGlyphWidths[];
    for(unsigned j=0;score[j];++j)width+=Ov000_gGlyphWidths[(u8)score[j]]+1;
    port_ui_text(p,144+dx-(int)width,y,score,0xff101010);
    port_ui_text(p,144+dx,y,Text_Get(0x41000001),0xff101010);
   }
   if(f>=RANK_PANEL_END){
    unsigned scale=256;int x=222,y=144;
    if(f<RANK_ZOOM_END)scale=Math_Ease(0,512,256,f-RANK_PANEL_END+1,4);
    else if(f<RANK_SHAKE_END){static const int shake[8][2]={{2,-2},{-2,2},{2,2},{-2,-2},{2,0},{0,-2},{-2,0},{0,2}};x+=shake[f-RANK_ZOOM_END][0];y+=shake[f-RANK_ZOOM_END][1];}
    ending_rank_stamp_draw(p,x+16,y+8,scale);
   }
   if(f>=RANK_SHAKE_END)port_ui_text(p,8,184,"A: Continue",0xffffffff);
  }
 }
 if(f<RANK_FADE_END){unsigned light=f/4;for(unsigned i=0;i<256*192;++i){u32 c=p[i];p[i]=0xff000000|((((c>>16)&255)*light/16)<<16)|((((c>>8)&255)*light/16)<<8)|((c&255)*light/16);}}
 if(!top){
  if(ending_rank_save_failed)port_ui_text(p,8,176,"Save failed. Press A to retry.",0xffffffff);
  if(ending_frame<RANK_SHAKE_END){
   ++ending_frame;
   if(ending_frame==RANK_PANEL_END){void Sound_PlaySe(u32);unsigned rank=ending_rank_average<200?3:ending_rank_average<250?2:ending_rank_average<280?1:0;Sound_PlaySe(77+rank);}
  }
 }
 return 0;
}
