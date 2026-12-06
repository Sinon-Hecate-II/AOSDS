#include "game/predeployed_unit.h"
/* Campaign front: original assets, narration ids, world coordinates and briefing.
 * Battle execution is delegated to campaign_battle.c. */
static int campaign_hard,hard_picker;
static int hard_list_open, campaign_picker_info;
static unsigned campaign_picker_info_page,campaign_picker_info_slot;
static int campaign_picker_keys(unsigned pressed,unsigned repeat);
static int campaign_picker_pointer(int x,int y);
static int campaign_picker_draw(u32 *p,int top);
static void campaign_picker_begin(void);
static unsigned hard_list_slot,hard_list_anchor,hard_list_before;
static int picker_cursor_x,picker_cursor_y,picker_cursor_ready;
static unsigned hard_picks[CO_COUNT];
static const u8 *const hard_co_order = art_data_0215abe4_u8;
int port_front_campaign_hard(void){return campaign_hard;}

static unsigned campaign_phase,campaign_age,campaign_page,campaign_pages,campaign_line,campaign_map_age,campaign_mission;
static int campaign_x=56,campaign_y=48,campaign_ready;
static unsigned campaign_unlocked, campaign_pick_slot;
static u8 campaign_choices[8],hard_picker_original[8];
static int campaign_unlock_all;

void port_front_campaign_unlock_all(int enabled)
{
 campaign_unlock_all = enabled;
}

static int campaign_mission_available(unsigned mission)
{
 unsigned map = PORT_CAMPAIGN_FIRST + mission;
 if (!port_campaign_map(map)) return 0;
 if (campaign_unlock_all) return port_campaign_playable(map);
 if (mission >= PORT_CAMPAIGN_LAB_FIRST_INDEX)
  return port_campaign_lab_unlocked(mission) && port_campaign_playable(map);
 if (mission != campaign_unlocked) return mission < campaign_unlocked;
 unsigned pending = port_campaign_pending_lab(mission);
 return pending == mission || !port_campaign_playable(PORT_CAMPAIGN_FIRST + pending);
}

static unsigned campaign_cycle_mission(int direction)
{
 const unsigned count = PORT_CAMPAIGN_LAB_LAST - PORT_CAMPAIGN_FIRST + 1;
 unsigned mission = campaign_mission;
 for (unsigned tried = 0; tried < count; ++tried) {
  mission = direction > 0 ? (mission + 1) % count : (mission + count - 1) % count;
  if (campaign_mission_available(mission)) return mission;
 }
 return campaign_mission;
}

/* The original title uses the next record's number. Place the optional
 * battles in story order so their catalog slots never appear as numbers. */
static unsigned campaign_display_number(void)
{
 unsigned story = port_campaign_story_after_lab(campaign_mission);
 unsigned number = story + 1;
 unsigned cleared = port_campaign_progress_done();
 for (unsigned lab = PORT_CAMPAIGN_LAB_FIRST_INDEX;
      lab < PORT_CAMPAIGN_LAB_FIRST_INDEX + PORT_CAMPAIGN_LAB_COUNT; ++lab) {
  if (lab != campaign_mission && port_campaign_story_after_lab(lab) <= story &&
      (cleared & (1u << lab))) ++number;
 }
 return number;
}

enum {CAMPAIGN_FORCE_RANK_PHASE=10,CAMPAIGN_MAP_READY=128,CAMPAIGN_WIPE_END=352};
static unsigned campaign_scroll_frame=60,campaign_world_age,campaign_wipe;
static int campaign_from_x,campaign_from_y,campaign_to_x,campaign_to_y;
int CampaignMap_CenterScrollX(int);int func_0204ec34(int);int Math_EaseInOut(int,int,int,int);
static void campaign_scroll_to_mission(void){campaign_from_x=campaign_x;campaign_from_y=campaign_y;campaign_to_x=CampaignMap_CenterScrollX(campaign_missions[campaign_mission].x);campaign_to_y=func_0204ec34(campaign_missions[campaign_mission].y);campaign_scroll_frame=0;campaign_map_age=0;}
static void campaign_reset_choices(void);

static void campaign_select_mission(unsigned mission)
{
 if (mission == campaign_mission) return;
 campaign_mission = mission;
 campaign_reset_choices();
 campaign_scroll_to_mission();
}

static const unsigned *campaign_co_choices(void)
{
 return campaign_hard?hard_picks:campaign_picks[campaign_mission];
}

static unsigned campaign_header_co(unsigned slot)
{
 if(campaign_hard && slot/2+1<port_battle_map_players(PORT_CAMPAIGN_FIRST+campaign_mission))
  return CO_PLAYER_PICKS;
 return campaign_header_cos[campaign_mission][slot / 2][slot % 2];
}

static int campaign_choice_taken(unsigned slot, unsigned co)
{
 for (unsigned other = 0; other < 8; ++other) {
  if(campaign_hard && other/2!=slot/2)continue;
  unsigned fixed = campaign_header_co(other);
  if (fixed == co || (other < slot && fixed == CO_PLAYER_PICKS &&
                      campaign_co_choices()[campaign_choices[other]] == co))
   return 1;
 }
 return 0;
}

static void campaign_reset_choices(void)
{
 if(campaign_hard){
  unsigned count=0;
  for(unsigned i=0;i<ARRAY_COUNT(art_data_0215abe4_u8) && hard_co_order[i];++i){
   unsigned co=hard_co_order[i];
   if(co<CO_COUNT && gPlayRecords.coRecords[co].available)hard_picks[count++]=co;
  }
  if(count<2){hard_picks[0]=CO_JAKE;hard_picks[1]=CO_RACHEL;count=2;}
  hard_picks[count]=0;
 }
 campaign_pick_slot = 0;
 for (unsigned slot = 0; slot < 8; ++slot) {
  campaign_choices[slot] = 0;
  if (campaign_header_co(slot) != CO_PLAYER_PICKS) continue;
  const unsigned *picks = campaign_co_choices();
  if(campaign_hard){
   unsigned saved=data_02290118.coPicksMode0[slot/2+1][slot%2]&CO_ID_MASK;
   for(unsigned i=0;i<CO_COUNT && picks[i];++i)
    if(picks[i]==saved && !campaign_choice_taken(slot,saved)){campaign_choices[slot]=i;break;}
  }
  while (picks[campaign_choices[slot]] &&
         campaign_choice_taken(slot, picks[campaign_choices[slot]]))
   ++campaign_choices[slot];
 }
}

static unsigned campaign_next_pick(unsigned start)
{
 while (start < 8 && campaign_header_co(start) != CO_PLAYER_PICKS) ++start;
 return start;
}

static void campaign_entry_begin(void);
static int campaign_launch(void){if(!port_campaign_playable(PORT_CAMPAIGN_FIRST+campaign_mission)){campaign_phase=8;return 0;}campaign_phase=9;campaign_entry_begin();return 0;}
static void campaign_wipe_draw(u32 *p){unsigned w=(unsigned)Math_Ease(4,0,256,campaign_wipe,CAMPAIGN_WIPE_END),h=(unsigned)Math_Ease(4,0,192,campaign_wipe,CAMPAIGN_WIPE_END);if(w==256)w=255;for(unsigned y=0;y<192;++y)for(unsigned x=0;x<256;++x)if(campaign_wipe>=CAMPAIGN_WIPE_END || (x<w && y<h) || (x>=256-w && y>=192-h))p[y*256+x]=0xff000000;}
static int campaign_event_open;
static int campaign_ending_dialogue_active;
static unsigned campaign_event_position=1,campaign_event_army=1;
static char campaign_text_pages[64][512];
static u16 campaign_text_times[64][512];
static unsigned campaign_visible(void){unsigned n=0;while(campaign_text_pages[campaign_page][n] && campaign_text_times[campaign_page][n]<=campaign_age)++n;return n;}
/* TextPrinter_Update plays this SE for every emitted glyph, including spaces,
 * but not newline/control bytes. Only the owning lower-screen clock emits it. */
static void campaign_text_age(unsigned age){
 unsigned before=campaign_visible();campaign_age=age;unsigned after=campaign_visible();
 if(campaign_phase==5 || campaign_phase==6 || campaign_event_open || campaign_ending_dialogue_active){
  void Sound_PlaySe(u32);for(unsigned i=before;i<after;++i)if((u8)campaign_text_pages[campaign_page][i]>=32)Sound_PlaySe(0x10003);
 }
}
static unsigned campaign_text_end(void){unsigned n=(unsigned)strlen(campaign_text_pages[campaign_page]);return n?campaign_text_times[campaign_page][n-1]:0;}
unsigned port_front_campaign_text_visible(void){return campaign_visible();}
static u32 campaign_world[512*256],campaign_picture[256*192],campaign_overlay[256*192];
static void campaign_fill(u32 *p,int x,int y,int w,int h,u32 c){for(int j=y;j<y+h;++j)for(int i=x;i<x+w;++i)if(i>=0&&i<256&&j>=0&&j<192)p[j*256+i]=c;}
static void campaign_text(u32 id){
 const u8 *p=Text_Get(id);extern u8 Ov000_gGlyphWidths[];unsigned page=0,n=0,width=0,rows=0,guard=0,speed=2,tick=1;
 memset(campaign_text_pages,0,sizeof(campaign_text_pages));memset(campaign_text_times,0,sizeof(campaign_text_times));
 while(*p && guard++<16384 && page<63){unsigned ch=*p++;
  if(ch==11){if(*p>=16 && *p<=25)speed=*p-16;if(*p)++p;continue;}
  if(ch==9 || ch==10){if(*p)++p;continue;}
  if(ch==12 || ch==15){campaign_text_pages[page][n]=0;++page;n=width=rows=0;tick=1;continue;}
  if(ch==14){if(speed)tick+=10;continue;}
  if(ch>=16 && ch<32)continue;
  if(ch!=13 && ch<32)continue;
  unsigned cw=ch==13?0:Ov000_gGlyphWidths[ch]+1;
  unsigned limit=(campaign_phase==5 || campaign_phase==6 || campaign_event_open || campaign_ending_dialogue_active)?192u:236u,word=0,reserve=0;
  if(ch>32 && (!n || campaign_text_pages[page][n-1]==' ' || campaign_text_pages[page][n-1]=='\r')){
   const u8 *end=p;word=cw;while(*end>32){word+=Ov000_gGlyphWidths[*end]+1;++end;}while(*end==' ')++end;
   if(!*end || *end==12 || *end==15)reserve=1;
  }
  int word_wrap=width && word && (width+word>limit || (reserve && ((width+word-1)/8)*8+16>limit));
  if(ch==13 || word_wrap || width+cw>limit){
   if(++rows>=((campaign_phase==5 || campaign_phase==6 || campaign_event_open || campaign_ending_dialogue_active)?2u:7u) || n>470){campaign_text_pages[page][n]=0;++page;n=width=rows=0;tick=1;if(page>=63)break;}
   else {tick+=speed;campaign_text_times[page][n]=(u16)tick;campaign_text_pages[page][n++]='\r';width=0;}
   if(ch==13)continue;
  }
  if(!width && ch==32)continue;
  tick+=speed;campaign_text_times[page][n]=(u16)tick;campaign_text_pages[page][n++]=(char)ch;width+=cw;
 }
 campaign_text_pages[page][n]=0;
 /* TextPrinter's trailing WAIT/CLEAR does not create another printable page. */
 unsigned used=0;for(unsigned i=0;i<=page && i<64;++i){const char *s=campaign_text_pages[i];unsigned ink=0;for(;*s;++s)if((u8)*s>32)ink=1;if(ink){if(used!=i){memcpy(campaign_text_pages[used],campaign_text_pages[i],sizeof(campaign_text_pages[used]));memcpy(campaign_text_times[used],campaign_text_times[i],sizeof(campaign_text_times[used]));}++used;}}
 campaign_pages=used?used:1;campaign_page=0;campaign_age=0;
}
static int campaign_blob_bg(const char *path,size_t map_offset,const u8 *palette,u32 *out,unsigned sx,unsigned sy,int second){
 u8 *raw=NULL;size_t len,used,written;u8 tiles[32768],map[4096]={0};
 if(read_file(path,&raw,&len))return -1;
 if(map_offset>=len || port_lz77(raw,len,tiles,sizeof(tiles),&written,&used)){free(raw);return -1;}
 size_t ts=written;
 if(port_lz77(raw+map_offset,len-map_offset,map+second*2048,2048,&written,&used)){free(raw);return -1;}
 free(raw);for(unsigned i=0;i<1024;++i){unsigned at=second*2048+i*2,e=(map[at]|map[at+1]<<8)+0x3000;map[at]=e;map[at+1]=e>>8;}
 return port_text_bg(tiles,ts,map,sizeof(map),palette,512,4,64,32,sx,sy,out);
}
static int campaign_load_world(void){
 u8 *res=NULL,pal[512]={0};size_t size;
 if(campaign_ready)return 0;
 if(read_file("ohashi/res_gmap",&res,&size))return -1;
 if(size<0x3c48){free(res);return -1;}memcpy(pal+0x60,res+0x3b08,0x140);free(res);
 for(unsigned yy=0;yy<2;++yy)for(unsigned xx=0;xx<2;++xx){unsigned sx=xx*256,sy=yy*64;
  if(campaign_blob_bg("ohashi/res_gmap_map2",0x4c7c,pal,campaign_overlay,sx,sy,1) || campaign_blob_bg("ohashi/res_gmap_map1",0x53bc,pal,scratch,sx,sy,0))return -1;
  for(unsigned y=0;y<192;++y)for(unsigned x=0;x<256;++x){u32 c=scratch[y*256+x];if(!c)c=campaign_overlay[y*256+x];campaign_world[(y+sy)*512+x+sx]=c?c:0xff7bbdd6;}
 }
 campaign_ready=1;return 0;
}
typedef struct {u8 tiles[32768],map[4096],pal[512];unsigned ts,bpp;} CampaignPictureLayer;
static CampaignPictureLayer campaign_layers[3];static unsigned campaign_layer_count;
static int campaign_picture_layer(unsigned layer,const char *tile,const char *map,const char *pal,unsigned ts,unsigned ps,unsigned bpp){
 CampaignPictureLayer *bg=&campaign_layers[layer];memset(bg,0,sizeof(*bg));bg->ts=ts;bg->bpp=bpp;
 if(load(tile,bg->tiles,ts,1) || load(map,bg->map,2048,1) || load(pal,bg->pal,512,0))return -1;
 if(ps<512)memset(bg->pal+ps,0,512-ps);
 return 0;
}
static int campaign_prologue_picture(void){
 campaign_layer_count=campaign_phase<2?2:1;
 if(campaign_phase==0)return campaign_picture_layer(0,"rikiishi/000","rikiishi/001","rikiishi/004",32768,512,4) || campaign_picture_layer(1,"rikiishi/002","rikiishi/003","rikiishi/004",16384,512,4);
 if(campaign_phase==1)return campaign_picture_layer(0,"rikiishi/005","rikiishi/006","rikiishi/009",24576,448,4) || campaign_picture_layer(1,"rikiishi/007","rikiishi/008","rikiishi/009",12288,448,4);
 return campaign_picture_layer(0,"rikiishi/00d","rikiishi/00e","rikiishi/00f",32768,512,8);
}
static int campaign_picture_draw(u32 *out){
 memset(out,0,256*192*sizeof(*out));unsigned scroll=campaign_age>500?192:campaign_age*192/500;
 for(unsigned left=campaign_layer_count;left>0;--left){unsigned i=left-1;CampaignPictureLayer *bg=&campaign_layers[i];
  unsigned y=campaign_phase==0?scroll+(i?256:0):0;
  if(port_text_bg(bg->tiles,bg->ts,bg->map,sizeof(bg->map),bg->pal,sizeof(bg->pal),bg->bpp,32,64,0,y,campaign_overlay))return -1;
  for(unsigned k=0;k<256*192;++k)if(campaign_overlay[k])out[k]=campaign_overlay[k];
 }
 for(unsigned k=0;k<256*192;++k)if(!out[k])out[k]=0xff000000;
 return 0;
}
static void campaign_draw_text(u32 *, int, u32);
#include "frontend_campaign_ending.inc.c"

static unsigned campaign_music(void){if(campaign_phase>=CAMPAIGN_EPILOGUE)return ending_music();if(campaign_phase==7 || campaign_phase==CAMPAIGN_FORCE_RANK_PHASE)return PORT_MUSIC_CO_SELECT;if(campaign_phase==9)return campaign_mission<=8?43:49;return campaign_phase==5?campaign_briefing[campaign_front_missions[campaign_mission].first+campaign_line].song:campaign_phase==6?25:6;}
static CampaignDialogue campaign_event_line;
static const CampaignDialogue *campaign_current_dialogue(void){if(campaign_event_open)return &campaign_event_line;return campaign_phase==6?&campaign_terms[campaign_mission]:&campaign_briefing[campaign_front_missions[campaign_mission].first+campaign_line];}
static void campaign_draw_text(u32*,int,u32);
static void campaign_cells(u32 *p,const u8 *tiles,unsigned size,const u8 *pal,const u8 *cells,unsigned base,int x,int y,unsigned scale,int flip){
 static const u8 widths[3][4]={{8,16,32,64},{16,32,32,64},{8,8,16,32}},heights[3][4]={{8,16,32,64},{8,8,16,32},{16,32,32,64}};
 unsigned count=cells[0]|cells[1]<<8;
 for(unsigned i=0;i<count;++i){const u8 *c=cells+2+i*6;unsigned a=c[0]|c[1]<<8,b=c[2]|c[3]<<8,tile=(c[4]|c[5]<<8)&1023,shape=a>>14,sz=b>>14;if(shape>2)continue;
  int ox=b&511,oy=a&255;if(ox>=256)ox-=512;if(oy>=128)oy-=256;
  unsigned w=widths[shape][sz],h=heights[shape][sz],sh=(h*scale+255)/256;
  for(unsigned dy=0;dy<sh;++dy)for(unsigned dx=0;dx<w;++dx){unsigned sx=b&0x1000?w-1-dx:dx,sy=dy*256/scale;if(a&0x2000)sy=h-1-sy;
   unsigned at=(base+tile+sy/8*(w/8)+sx/8)*32+(sy&7)*4+(sx&7)/2;int px=flip?x-ox-1-(int)dx:x+ox+(int)dx,py=y+oy*(int)scale/256+(int)dy;
   if(at<size && px>=0 && px<256 && py>=0 && py<192){unsigned ink=(tiles[at]>>((sx&1)*4))&15;if(ink)p[py*256+px]=colour(pal,ink);}
  }
 }
}
#include "frontend_campaign_entry.inc.c"
#include "campaign_effects.inc.c"
static int campaign_map_art(u32 *p){
 for(unsigned y=0;y<192;++y)for(unsigned x=0;x<256;++x)p[y*256+x]=campaign_world[(y+campaign_y)*512+x+campaign_x];
 for(unsigned i=0;i<sizeof(campaign_missions)/sizeof(campaign_missions[0]);++i){int dx=(int)campaign_missions[i].x-campaign_x,dy=(int)campaign_missions[i].y-campaign_y;if(dx< -16 || dy< -16 || dx>=256 || dy>=192)continue;
  if(campaign_done_mask&(1u<<i))campaign_cells(p,campaign_marker_tiles,sizeof(campaign_marker_tiles),campaign_marker_palette,campaign_flag_cells,16+((campaign_world_age/8)&3)*4,dx,dy,256,0);
  else if ((i == campaign_mission && (!campaign_return_stage || campaign_return_stage >= 8)) ||
           (i != campaign_mission && port_campaign_lab_unlocked(i)))campaign_cells(p,campaign_marker_tiles,sizeof(campaign_marker_tiles),campaign_marker_palette,campaign_flag_cells,((campaign_world_age/8)&3)*4,dx,dy,256,0);
 }
 campaign_fx_draw(p,0);
 if(port_text_bg(campaign_cloud_tiles,sizeof(campaign_cloud_tiles),campaign_cloud_map,sizeof(campaign_cloud_map),campaign_cloud_palette,sizeof(campaign_cloud_palette),4,64,32,(campaign_x-campaign_world_age/4)&255,0,campaign_overlay))return -1;
 {
  for(unsigned i=0;i<256*192;++i)if(campaign_overlay[i]){u32 a=p[i],b=campaign_overlay[i];unsigned r=(a>>16&255)+(b>>16&255)*5/16,g=(a>>8&255)+(b>>8&255)*5/16,v=(a&255)+(b&255)*5/16;p[i]=0xff000000|((r>255?255:r)<<16)|((g>255?255:g)<<8)|(v>255?255:v);}
 }
 int mx=(int)campaign_missions[campaign_mission].x-campaign_x,my=(int)campaign_missions[campaign_mission].y-campaign_y;
 campaign_fx_draw(p,1);
 if(campaign_return_stage){campaign_return_callout(p);return 0;}
 if(campaign_scroll_frame>=60 && campaign_map_age<96){unsigned t=campaign_map_age,step=t<=17?(t?t-1:0):t<79?16:95-t;unsigned scale=(unsigned)Math_Ease(0,2,256,step,16);
  int cy=my<32?my+16-((256-(int)scale)/16):my-32+((256-(int)scale)/16);
  campaign_cells(p,campaign_marker_tiles,sizeof(campaign_marker_tiles),campaign_marker_palette+32,campaign_callout_cells,my<32?136:112,mx-16,cy,scale,0);
 }else if(campaign_scroll_frame>=60){
  int side=(int)campaign_missions[campaign_mission].x-CampaignMap_CenterScrollX(campaign_missions[campaign_mission].x)>120;
  int slide=campaign_map_age<112?Math_Ease(4,side?-256:256,0,campaign_map_age-95,16):0;
  int anchor=mx+slide,left=anchor+(side?-80:16),tens=anchor+(side?-24:72),ones=anchor+(side?-16:80);unsigned number=campaign_display_number();
  campaign_cells(p,campaign_marker_tiles,sizeof(campaign_marker_tiles),campaign_marker_palette,campaign_tag_cells,side?200:160,left,my-8,256,0);
  campaign_cells(p,campaign_marker_tiles,sizeof(campaign_marker_tiles),campaign_marker_palette,campaign_digit_cells,240+(number/10)*2,tens,my,256,0);
  campaign_cells(p,campaign_marker_tiles,sizeof(campaign_marker_tiles),campaign_marker_palette,campaign_digit_cells,240+(number%10)*2,ones,my,256,0);
 }
 return 0;
}
static int campaign_top_panel(u32 *p){
 if(map_background(p,1))return -1;
 mode_heading(p,0x7d000014);
 if(port_text_bg(campaign_panel_tiles,sizeof(campaign_panel_tiles),campaign_panel_map,sizeof(campaign_panel_map),campaign_panel_palette,sizeof(campaign_panel_palette),4,32,32,0,0,campaign_overlay))return -1;
 for(unsigned i=0;i<256*192;++i)if(campaign_overlay[i])p[i]=campaign_overlay[i];
 port_ui_text(p,104,56,(const char*)Text_Get(0x41000000),0xff101010);
 u8 rank_palette[32];memcpy(rank_palette,campaign_rank_palette,32);memcpy(rank_palette+24,campaign_rank_blink+((campaign_map_age>>2)&15)*2,2);
 for(unsigned i=0;i<3;++i){unsigned off=0,id=188+i;for(unsigned j=102;j<id;++j)off+=selector_icon_sizes[j][0]*selector_icon_sizes[j][1]*32;sprite(p,24,80+(int)i*24,selector_icon_sizes[id][0]*8,selector_icon_sizes[id][1]*8,map_icon_bank+off,rank_palette);}
 char number[3];snprintf(number,sizeof(number),"%02u",campaign_display_number());port_ui_text(p,16,168,number,0xff101010);clipped_name(p,32,168,144,(const char*)Text_Get(campaign_front_missions[campaign_mission].name),0xff101010);
 const u8 *const co_order = art_data_021687c4_u8;
 unsigned top_cos[3]={0};
 for(unsigned i=0;i<ARRAY_COUNT(art_data_021687c4_u8);++i){
  unsigned co=co_order[i];
  for(unsigned row=0;row<3;++row){
   if(data_02290118.coScore[co]<=data_02290118.coScore[top_cos[row]])continue;
   for(unsigned tail=2;tail>row;--tail)top_cos[tail]=top_cos[tail-1];
   top_cos[row]=co;
   break;
  }
 }
 for(unsigned row=0;row<3;++row){
  unsigned co=top_cos[row];
  if(!co)continue;
  int y=80+(int)row*24;
  campaign_cells(p,campaign_small_faces[co],384,campaign_face_palettes[co],
                 campaign_small_cells,0,64,y,256,0);
  clipped_name(p,88,y,100,Text_Get(gCoTable[co].name.id),0xff101010);
  char score[12];
  snprintf(score,sizeof(score),"%u",data_02290118.coScore[co]);
  port_ui_text(p,196,y,score,0xff101010);
 }
 campaign_cells(p,campaign_small_faces[campaign_front_missions[campaign_mission].enemy],384,campaign_face_palettes[campaign_front_missions[campaign_mission].enemy],campaign_small_cells,0,208,168,256,1);
 return 0;
}
static void campaign_dialogue_cursor(int *x,int *y,int *end){
 extern u8 Ov000_gGlyphWidths[];unsigned line=0,width=0;const u8 *s=(const u8*)campaign_text_pages[campaign_page];for(;*s;++s){if(*s==13){++line;width=0;}else width+=Ov000_gGlyphWidths[*s]+1;}
 if(width)--width;
 int left=campaign_current_dialogue()->army==5?8:56;*end=left+(int)width;*x=left+(int)(width/8)*8+8;*y=(campaign_current_dialogue()->screen?144:0)+16+(int)line*16;
}
void port_front_event_layout(int *text_x,int *end_x,int *cursor_x,int *cursor_y,unsigned *pages){*text_x=campaign_current_dialogue()->army==5?8:56;campaign_dialogue_cursor(cursor_x,cursor_y,end_x);*pages=campaign_pages;}
int port_front_draw_dialogue_portrait(u32 *pixels,unsigned picture,int window_y,int right)
{
 unsigned co=picture&CO_ID_MASK,mood=(picture>>8)&3;
 static u8 face[1152];
 static unsigned loaded=~0u;
 if(!co)return 0;
 if(co>=ARRAY_COUNT(campaign_face_files) || mood>=3)return -1;
 if(loaded!=picture){
  char path[64];
  snprintf(path,sizeof(path),"syogun/%s",campaign_face_files[co][mood]);
  if(load(path,face,sizeof(face),1))return -1;
  loaded=picture;
 }
 const u8 *palette=picture&CO_CLONE?campaign_clone_palettes[co]:campaign_face_palettes[co];
 campaign_cells(pixels,face,sizeof(face),palette,campaign_dialogue_cells,0,
                right?232:24,window_y,256,right);
 return 0;
}

static int campaign_dialogue(u32 *p){
 const CampaignDialogue *dialogue=campaign_current_dialogue();
 unsigned army=dialogue->army;
 int window_y=dialogue->screen?144:0;
 port_front_draw_dialogue_frame(p,window_y);
 if(port_front_draw_dialogue_portrait(p,dialogue->picture,window_y,army==5))return -1;
 campaign_draw_text(p,window_y+8,0xff101010);
 if (campaign_event_open && campaign_event_line.text == 0x26000063 &&
     campaign_visible() >= strlen(campaign_text_pages[campaign_page])) {
  const char *options = Text_Get(0xc00002ae);
  const int choice = port_campaign_finale_choice(0);
  if (choice >= 0) {
   const int x = army == 5 ? 16 : 64;
   port_ui_text(p,x,window_y+24,options,0xff101010);
   port_ui_text(p,x+choice*32,window_y+24,">",0xff162221);
   return 0;
  }
 }
 if(campaign_visible()>=strlen(campaign_text_pages[campaign_page])){unsigned t=campaign_age%46,step=t<12?0:t<18?1:t<40?2:1;int x,y,end;campaign_dialogue_cursor(&x,&y,&end);sprite(p,x,y,8,8,campaign_cursor_tiles+step*32,ui_palette);}
 return 0;
}
static int campaign_begin(void){
 if(campaign_load_world())return -1;
 campaign_done_mask=port_campaign_progress_done();campaign_fx_reset();
 campaign_phase=campaign_line=campaign_map_age=campaign_mission=campaign_unlocked=0;campaign_x=56;campaign_y=48;campaign_scroll_frame=60;campaign_wipe=campaign_world_age=0;campaign_reset_choices();campaign_text(0x21000000);
 if (!port_campaign_progress_exists()) return campaign_prologue_picture();
 unsigned checkpoint = port_campaign_progress_mission();
 campaign_unlocked = checkpoint < PORT_CAMPAIGN_STORY_COUNT ? checkpoint : PORT_CAMPAIGN_STORY_COUNT - 1;
 unsigned pending = port_campaign_pending_lab(campaign_unlocked);
 campaign_mission = campaign_unlocked;
 if (pending != campaign_unlocked && port_campaign_playable(PORT_CAMPAIGN_FIRST + pending))
  campaign_mission = pending;
 if (campaign_unlock_all && !port_campaign_playable(PORT_CAMPAIGN_FIRST + campaign_mission))
  campaign_mission = campaign_cycle_mission(1);
 campaign_reset_choices();
 campaign_phase = 4;
 campaign_map_age = CAMPAIGN_MAP_READY;
 campaign_x = CampaignMap_CenterScrollX(campaign_missions[campaign_mission].x);
 campaign_y = func_0204ec34(campaign_missions[campaign_mission].y);
 return 0;
}
#include "frontend_force_rank.inc.c"
static unsigned campaign_force_rank_return_phase;

static unsigned campaign_force_rank_co(void)
{
 if (campaign_phase == 7) {
  return campaign_co_choices()[campaign_choices[campaign_pick_slot]];
 }
 /* The mission terms screen also gives access to the fixed lead CO. */
 unsigned lead = campaign_header_co(0);
 return lead == CO_PLAYER_PICKS ? CO_NONE : lead;
}

static int campaign_keys(u16 pressed,u16 repeat){
 if (campaign_phase >= CAMPAIGN_EPILOGUE) return ending_keys(pressed);
 if (campaign_phase == CAMPAIGN_FORCE_RANK_PHASE) {
  if (force_rank_input(pressed, repeat)) campaign_phase = campaign_force_rank_return_phase;
  return 0;
 }
 if (campaign_phase == 6 && (pressed & PAD_BUTTON_X)) {
  if (force_rank_open(campaign_force_rank_co())) {
   campaign_force_rank_return_phase = campaign_phase;
   campaign_phase = CAMPAIGN_FORCE_RANK_PHASE;
  }
  return 0;
 }
 if(campaign_phase==9){if(campaign_wipe>=CAMPAIGN_WIPE_END){campaign_phase=4;return 2;}if(campaign_entry_age>=32 && (pressed&(PAD_BUTTON_A|PAD_BUTTON_B)))campaign_entry_wiping=1;return 0;}
 if (campaign_phase == 4 && campaign_return_stage) {
  unsigned browse = PAD_KEY_LEFT | PAD_KEY_RIGHT | PAD_BUTTON_L | PAD_BUTTON_R;
  if (!(pressed & browse)) return pressed & PAD_BUTTON_B ? 1 : 0;
  campaign_fx_reset();
  port_audio_music_fade(-1,127,0);
 }
 if(campaign_phase!=7 && (pressed&PAD_BUTTON_B)){if(campaign_phase==5 || campaign_phase==6 || campaign_phase==7 || campaign_phase==8){campaign_pick_slot=0;campaign_phase=4;return 0;}return 1;}
 if(campaign_phase==8){if(pressed&PAD_BUTTON_A)campaign_phase=4;return 0;}
 if (campaign_phase == 7) {
  int result=campaign_picker_keys(pressed,repeat);
  if(result>0)return campaign_launch();
  if(result<0){campaign_phase=4;campaign_pick_slot=0;}
  return 0;
 }
 if (campaign_phase == 4) {
  unsigned left = PAD_KEY_LEFT | PAD_BUTTON_L, right = PAD_KEY_RIGHT | PAD_BUTTON_R;
  if (pressed & (left | right)) {
   campaign_select_mission(campaign_cycle_mission(pressed & right ? 1 : -1));
   return 0;
  }
  if(repeat&PAD_KEY_UP)campaign_y-=4;
  if(repeat&PAD_KEY_DOWN)campaign_y+=4;
  if(campaign_x<0)campaign_x=0;
  if(campaign_x>224)campaign_x=224;
  if(campaign_y<0)campaign_y=0;
  if(campaign_y>48)campaign_y=48;
 }
 /* CampaignMap_StartMissionScript starts the retail skip-permitting task
  * (func_02014c38). The native briefing is a flattened dialogue list;
  * advance only to the first protected line, or the separate Terms screen.
  * Never use this action to confirm CO deployment or launch a mission. */
 if(campaign_phase==5 && (pressed&PAD_BUTTON_START)){
  if(port_dialogue_protected(Text_Get(campaign_current_dialogue()->text)))return 0;
  do {
   if(++campaign_line>=campaign_front_missions[campaign_mission].count){
    campaign_phase=6;
    break;
   }
  }while(!port_dialogue_protected(Text_Get(campaign_current_dialogue()->text)));
  campaign_text(campaign_current_dialogue()->text);
  return 0;
 }
 if(!(pressed&PAD_BUTTON_A))return 0;
 if (campaign_phase == 4) {
  if (campaign_scroll_frame < 60) {
   campaign_scroll_frame = 60;
   campaign_x = campaign_to_x;
   campaign_y = campaign_to_y;
  }
  campaign_map_age = CAMPAIGN_MAP_READY;
  campaign_phase = campaign_front_missions[campaign_mission].count ? 5 : 6;
  campaign_line = 0;
  campaign_text(campaign_current_dialogue()->text);
  return 0;
 }
 unsigned length=(unsigned)strlen(campaign_text_pages[campaign_page]);
 if(campaign_visible()<length){campaign_text_age(campaign_text_end()+2);return 0;}
 if(++campaign_page<campaign_pages){campaign_age=0;return 0;}
 if(campaign_phase<2){++campaign_phase;campaign_text(0x21000000+campaign_phase);if(campaign_prologue_picture())port_task_fault("campaign narration picture unavailable");}
 else if(campaign_phase==2){campaign_phase=4;campaign_map_age=0;port_campaign_progress_started();}
 else if (campaign_phase == 6) {
  campaign_reset_choices();
  if(campaign_hard)return campaign_launch();
  campaign_pick_slot = campaign_next_pick(0);
  if (campaign_pick_slot == 8) return campaign_launch();
  campaign_phase = 7;
  campaign_picker_begin();
  return 0;
 }
 else if(++campaign_line<campaign_front_missions[campaign_mission].count)campaign_text(campaign_current_dialogue()->text);
 else {campaign_phase=6;campaign_text(campaign_current_dialogue()->text);}
 return 0;
}
static void campaign_draw_text(u32 *p,int y,u32 ink){
 const char *s=campaign_text_pages[campaign_page];unsigned visible=campaign_visible(),n=0;char row[128];int x=campaign_ending_dialogue_active?(campaign_ending_dialogue_active==5?8:56):(campaign_phase==5 || campaign_phase==6 || campaign_event_open)?(campaign_current_dialogue()->army==5?8:56):8;
 while(*s && visible){unsigned ch=(u8)*s++;--visible;if(ch==13){row[n]=0;port_ui_text(p,x,y,row,ink);y+=16;n=0;continue;}if(n<127)row[n++]=(char)ch;}
 row[n]=0;port_ui_text(p,x,y,row,ink);
}
static int campaign_click(int x, int y)
{
 if (campaign_phase >= CAMPAIGN_EPILOGUE) return ending_keys(PAD_BUTTON_A);
 if (x < 0 || x >= 256 || y < 0 || y >= 192) return 0;
 if (campaign_phase == CAMPAIGN_FORCE_RANK_PHASE) {
  if (force_rank_pointer(x,y)) campaign_phase = campaign_force_rank_return_phase;
  return 0;
 }
 if(campaign_phase==7){int result=campaign_picker_pointer(x,y);if(result>0)return campaign_launch();if(result<0)campaign_phase=4;return 0;}
 if(campaign_phase==6 && x>=152 && x<220 && y>=112 && y<136 && port_campaign_skill_rank(campaign_force_rank_co()))return campaign_keys(PAD_BUTTON_X,0);
 if (x >= 224 && y >= 160) return campaign_keys(PAD_BUTTON_B, 0);
 if (campaign_phase != 4 || (x >= 224 && y >= 128))
  return campaign_keys(PAD_BUTTON_A, 0);
 if (campaign_return_stage) return 0;

 unsigned nearest = CAMPAIGN_FRONT_SLOT_COUNT;
 int best = 13 * 13;
 for (unsigned mission = 0; mission < CAMPAIGN_FRONT_SLOT_COUNT; ++mission) {
  if (mission != campaign_mission &&
      (!campaign_mission_available(mission) ||
       (!(campaign_done_mask & (1u << mission)) && !port_campaign_lab_unlocked(mission)))) continue;
  int dx = x - ((int)campaign_missions[mission].x - campaign_x + 8);
  int dy = y - ((int)campaign_missions[mission].y - campaign_y + 8);
  int distance = dx * dx + dy * dy;
  if (distance < best) {
   nearest = mission;
   best = distance;
  }
 }
 if (nearest == campaign_mission) return campaign_keys(PAD_BUTTON_A, 0);
 if (nearest < CAMPAIGN_FRONT_SLOT_COUNT) campaign_select_mission(nearest);
 return 0;
}

static int campaign_draw(u32 *p,int top){
 if (campaign_phase >= CAMPAIGN_EPILOGUE) return ending_draw(p,top);
 if (campaign_phase == CAMPAIGN_FORCE_RANK_PHASE) return force_rank_draw(p,top);
 if(!top)campaign_text_age(campaign_age+1);
 if(campaign_phase<3){
  if(top){if(campaign_picture_draw(campaign_picture))return -1;memcpy(p,campaign_picture,sizeof(campaign_picture));}
  else {campaign_fill(p,0,0,256,192,0xff000000);campaign_draw_text(p,32,0xffffffff);port_ui_text(p,176,175,"Z Next",0xffffffff);}
  return 0;
 }
 if(campaign_phase==9){if(!top)campaign_entry_tick();return campaign_entry_draw(p,top);}
 if(!top){++campaign_world_age;
  if(campaign_scroll_frame<60){++campaign_scroll_frame;campaign_x=Math_EaseInOut(campaign_from_x,campaign_to_x,campaign_scroll_frame,60);campaign_y=Math_EaseInOut(campaign_from_y,campaign_to_y,campaign_scroll_frame,60);}
  else if(!campaign_return_stage){++campaign_map_age;if(campaign_map_age==17)port_unit_audio_effect(71);}
  if(campaign_return_stage)campaign_return_tick();
  campaign_fx_tick();
  if(campaign_phase==9 && campaign_wipe<CAMPAIGN_WIPE_END)++campaign_wipe;
 }
 if(campaign_phase==7)return campaign_picker_draw(p,top);
 if(campaign_phase==8){if(top)return campaign_top_panel(p);if(map_background(p,1))return -1;selector_window(p,8,48,30,10);port_ui_text(p,16,64,"Two battlefields required.",0xff101010);port_ui_text(p,16,88,"Battle support unfinished.",0xff101010);back_button(p);return 0;}
 if(top){if(campaign_top_panel(p))return -1;if(campaign_phase==9){campaign_wipe_draw(p);return 0;}return 0;}
 if(campaign_map_art(p))return -1;
 if(campaign_phase==4 && !campaign_return_stage && campaign_map_age>=CAMPAIGN_MAP_READY){sprite(p,224,128,32,32,common_controls+1024,common_palette);back_button(p);}
 if(campaign_phase==9){campaign_wipe_draw(p);return 0;}
 if (campaign_phase == 5 || campaign_phase == 6) {
  int result = campaign_dialogue(p);
  if (!result && campaign_phase == 6 && port_campaign_skill_rank(campaign_force_rank_co())) {
   selector_window(p,152,112,8,3);
   port_ui_text(p,160,117,"C Skill",0xff162221);
  }
  return result;
 }
 return 0;
}

/* Battlefield dialogue uses a top or bottom window on the field screen. */
void port_front_event_context(unsigned position,unsigned army){campaign_event_position=position;campaign_event_army=army;}
void port_front_event_text(unsigned picture,unsigned text){campaign_event_line.screen=campaign_event_position;campaign_event_line.army=campaign_event_army;campaign_event_line.picture=picture;campaign_event_line.text=text;campaign_event_open=1;campaign_text(text);}
void port_front_event_close(void){campaign_event_open=0;campaign_event_position=campaign_event_army=1;}
int port_front_event_input(unsigned pressed){
 campaign_text_age(campaign_age+1);
 if (campaign_event_line.text == 0x26000063) port_campaign_finale_choice(pressed);
 if(!(pressed&PAD_BUTTON_A))return 0;
 unsigned length=(unsigned)strlen(campaign_text_pages[campaign_page]);
 if(campaign_visible()<length){campaign_text_age(campaign_text_end()+2);return 0;}
 if(campaign_page+1<campaign_pages){++campaign_page;campaign_age=0;return 0;}
 return 1;
}
int port_front_event_draw(u32 *pixels){return campaign_event_open?campaign_dialogue(pixels):0;}
void port_front_campaign_return(unsigned won)
{
 campaign_fx_reset();
 unsigned played = campaign_mission;
 unsigned next = played;
 unsigned already_cleared = campaign_done_mask & (1u << played);
 campaign_fx_state.playedMission = played;

 if (won) {
  port_campaign_progress_clear(played);
  campaign_done_mask |= 1u << played;
  if (played >= PORT_CAMPAIGN_LAB_FIRST_INDEX && !already_cleared) {
   next = port_campaign_story_after_lab(played);
  } else if (played == campaign_unlocked) {
   if (played + 1 < PORT_CAMPAIGN_STORY_COUNT) next = played + 1;
   campaign_unlocked = next;
   unsigned lab = port_campaign_lab_after(played);
   if (lab != played && !(campaign_done_mask & (1u << lab)) &&
       port_campaign_playable(PORT_CAMPAIGN_FIRST + lab)) next = lab;
  }
 }

 if (won && (next != played || played == campaign_unlocked)) {
  campaign_mission = next;
  campaign_reset_choices();
  if (campaign_unlock_all && !port_campaign_playable(PORT_CAMPAIGN_FIRST + campaign_mission))
   campaign_mission = campaign_cycle_mission(1);
  campaign_fx_state.mission = campaign_mission;
  campaign_x = CampaignMap_CenterScrollX(campaign_missions[played].x);
  campaign_y = func_0204ec34(campaign_missions[played].y);
  campaign_scroll_frame = 60;
  campaign_map_age = 0;
  campaign_return_stage = 1;
  campaign_return_age = 0;
 } else {
  campaign_scroll_to_mission();
 }
 campaign_phase = 4;
 screen = PORT_FRONT_CAMPAIGN;
 port_battle_cancel();
 if (won && played == PORT_CAMPAIGN_STORY_COUNT - 1) {
  campaign_return_stage = 0;
  ending_begin();
 }
}

void port_front_campaign_loaded(unsigned map)
{
 if (!port_campaign_map(map)) return;
 campaign_hard=data_02290118.hardMode;
 unsigned mission = map - PORT_CAMPAIGN_FIRST;
 if (campaign_mission != mission || campaign_hard) {
  campaign_mission = mission;
  campaign_reset_choices();
 }
 unsigned story = port_campaign_story_after_lab(mission);
 if (campaign_unlocked < story) campaign_unlocked = story;
 screen = PORT_FRONT_CAMPAIGN;
}

unsigned port_front_campaign_slot_co(unsigned player, unsigned row)
{
 unsigned slot = (player - 1) * 2 + row;
 unsigned co = campaign_header_co(slot);
 return co == CO_PLAYER_PICKS ? campaign_co_choices()[campaign_choices[slot]] : co;
}

unsigned port_front_campaign_co(void) { return port_front_campaign_slot_co(1, 0); }
unsigned port_front_campaign_partner(void) { return port_front_campaign_slot_co(1, 1); }

void port_front_campaign_restore_slot(unsigned player, unsigned row, unsigned co)
{
 unsigned slot = (player - 1) * 2 + row;
 if (campaign_header_co(slot) != CO_PLAYER_PICKS || (!co && (!campaign_hard || !row))) return;
 for (unsigned i = 0; i < CO_COUNT; ++i) {
  if (campaign_co_choices()[i] == (co & CO_ID_MASK)) {
   campaign_choices[slot] = i;
   return;
  }
  if(!campaign_co_choices()[i])break;
 }
}

void port_front_campaign_restore_co(unsigned co) { port_front_campaign_restore_slot(1, 0, co); }
void port_front_campaign_restore_partner(unsigned co) { port_front_campaign_restore_slot(1, 1, co); }

int port_front_campaign_preview(unsigned mission)
{
 if (!mission || mission > CAMPAIGN_FRONT_SLOT_COUNT ||
     !port_campaign_map(PORT_CAMPAIGN_FIRST + mission - 1) || campaign_begin()) return 0;
 campaign_mission = mission - 1;
 campaign_unlocked = port_campaign_story_after_lab(campaign_mission);
 campaign_reset_choices();
 campaign_phase = 4;
 campaign_map_age = CAMPAIGN_MAP_READY;
 campaign_x = CampaignMap_CenterScrollX(campaign_missions[campaign_mission].x);
 campaign_y = func_0204ec34(campaign_missions[campaign_mission].y);
 screen = PORT_FRONT_CAMPAIGN;
 return 1;
}

unsigned port_front_campaign_transition(void){if(campaign_phase==9)return (campaign_entry_wiping?0:(campaign_entry_age<CAMPAIGN_ENTRY_HOLD_END?CAMPAIGN_ENTRY_HOLD_END-campaign_entry_age:0))+(CAMPAIGN_WIPE_END-campaign_wipe+29)/30+1;if(campaign_phase==4 && campaign_return_stage)return 1;if(campaign_phase==4)return (60-campaign_scroll_frame)+(campaign_map_age<CAMPAIGN_MAP_READY?CAMPAIGN_MAP_READY-campaign_map_age:0);return 0;}

void port_front_campaign_view(int *x,int *y){*x=campaign_x;*y=campaign_y;}

/* Retail uses two fixed list tables; normal campaign does not use the global
 * unlock roster. Positions (including holes) match data_0215abcc. */
static const u8 normal_co_order[20]={CO_JAKE,CO_RACHEL,CO_MAX,CO_SAMI,CO_COLIN,CO_SASHA,CO_GRIT,0xff,CO_JESS,CO_JAVIER,CO_EAGLE,0xff,CO_SENSEI,CO_GRIMM,CO_SONJA,0xff,CO_HAWKE,CO_LASH,CO_NONE,0xff};
static unsigned picker_rows(void){return campaign_hard?7:5;}
static unsigned picker_pitch(void){return campaign_hard?16:24;}
static unsigned picker_list_co(unsigned i){return campaign_hard?hard_co_order[i]:normal_co_order[i];}
static unsigned picker_tag_rows(void){return campaign_hard || campaign_header_co(1)!=CO_NONE?2:1;}
static unsigned hard_picker_columns(void){unsigned n=port_battle_map_players(PORT_CAMPAIGN_FIRST+campaign_mission);return n>1 && n<=5?n-1:0;}
static int picker_locked(unsigned slot){return !campaign_hard && campaign_header_co(slot)!=CO_PLAYER_PICKS;}
static int hard_pick_index(unsigned co){const unsigned *picks=campaign_co_choices();for(unsigned i=0;i<CO_COUNT;++i){if(picks[i]==co)return (int)i;if(!picks[i])break;}return -1;}
static unsigned hard_picker_co(unsigned slot){unsigned co=campaign_header_co(slot);return co==CO_PLAYER_PICKS?campaign_co_choices()[campaign_choices[slot]]:co;}
static unsigned hard_slot_of(unsigned co){for(unsigned i=0;i<picker_rows()*4;++i)if(picker_list_co(i)==co)return i;return campaign_hard?27:18;}
static int hard_slot_available(unsigned slot){return slot<picker_rows()*4 && picker_list_co(slot)!=0xff && hard_pick_index(picker_list_co(slot))>=0;}
static void hard_list_preview(unsigned slot){if(!hard_slot_available(slot))return;hard_list_slot=slot;campaign_choices[campaign_pick_slot]=(u8)hard_pick_index(picker_list_co(slot));port_unit_audio_effect(0x10002);}
static void hard_list_begin(void){if(picker_locked(campaign_pick_slot)){port_unit_audio_effect(0x10009);return;}hard_list_before=campaign_choices[campaign_pick_slot];hard_list_slot=hard_list_anchor=hard_slot_of(hard_picker_co(campaign_pick_slot));hard_list_open=1;port_unit_audio_effect(0x10006);}
static void hard_list_move(int dx,int dy){int row=(int)hard_list_slot/4,col=(int)hard_list_slot%4,rows=(int)picker_rows();if(dy){for(int i=0;i<rows;++i){row=(row+rows+dy)%rows;unsigned slot=(unsigned)(row*4+col);if(hard_slot_available(slot)){hard_list_preview(slot);hard_list_anchor=slot;return;}}}else if(dx){int anchor=(int)hard_list_anchor/4;for(unsigned i=0;i<4;++i){col=(col+4+dx)%4;for(int r=anchor;r>=0 && r<rows;r+=dx){unsigned slot=(unsigned)(r*4+col);if(hard_slot_available(slot)){hard_list_preview(slot);return;}}for(int r=anchor-dx;r>=0 && r<rows;r-=dx){unsigned slot=(unsigned)(r*4+col);if(hard_slot_available(slot)){hard_list_preview(slot);return;}}}}}
static int hard_empty_allowed(unsigned slot){return (slot&1) && !port_battle_campaign_second_map(PORT_CAMPAIGN_FIRST+campaign_mission);}
static void hard_list_accept(void){unsigned co=hard_picker_co(campaign_pick_slot);if(!co && !hard_empty_allowed(campaign_pick_slot)){port_unit_audio_effect(0x10009);return;}for(unsigned i=0;i<hard_picker_columns()*2;++i){if(i==campaign_pick_slot || i%2>=picker_tag_rows() || !co || hard_picker_co(i)!=co)continue;if(picker_locked(i) || (!campaign_co_choices()[hard_list_before] && !hard_empty_allowed(i))){port_unit_audio_effect(0x10009);return;}campaign_choices[i]=(u8)hard_list_before;break;}hard_list_open=0;port_unit_audio_effect(0x10006);}
static void hard_list_cancel(void){campaign_choices[campaign_pick_slot]=(u8)hard_list_before;hard_list_open=0;port_unit_audio_effect(0x10009);}
static void campaign_picker_begin(void){campaign_pick_slot=0;memcpy(hard_picker_original,campaign_choices,sizeof(campaign_choices));hard_list_open=campaign_picker_info=picker_cursor_ready=0;}
int port_front_hard_picker_open(void){if(!campaign_hard || !hard_picker_columns())return 0;campaign_picker_begin();hard_picker=1;campaign_phase=7;return 1;}
int port_front_hard_picker_active(void){return hard_picker;}
static int hard_picker_cancel(void){memcpy(campaign_choices,hard_picker_original,sizeof(campaign_choices));hard_picker=hard_list_open=campaign_picker_info=0;campaign_phase=4;return -1;}
static int hard_picker_accept(void){for(unsigned i=0;i<hard_picker_columns()*2;++i)if(i%2<picker_tag_rows() && !picker_locked(i) && !hard_picker_co(i) && !hard_empty_allowed(i))return 0;hard_picker=hard_list_open=campaign_picker_info=0;campaign_phase=4;if(campaign_hard)for(unsigned i=0;i<hard_picker_columns()*2;++i)data_02290118.coPicksMode0[i/2+1][i%2]=(u8)hard_picker_co(i);port_unit_audio_effect(0x10006);return 1;}
static void campaign_picker_open_info(void){if(!hard_picker_co(campaign_pick_slot)){port_unit_audio_effect(0x10009);return;}campaign_picker_info=1;campaign_picker_info_page=0;campaign_picker_info_slot=campaign_pick_slot;port_unit_audio_effect(0x10006);}
/* The information screen includes the enemy as well as deployment cells. */
static unsigned campaign_info_count(void){unsigned n=port_battle_map_players(PORT_CAMPAIGN_FIRST+campaign_mission);return n<=4?n:4;}
static unsigned campaign_info_co(unsigned slot){const MapHeader *h=&Ov000_gMapHeaders[PORT_CAMPAIGN_FIRST+campaign_mission];if(slot/2<hard_picker_columns())return slot%2<picker_tag_rows()?hard_picker_co(slot)&CO_ID_MASK:0;unsigned co=h->co[slot/2+1][slot%2]&CO_ID_MASK;return co<CO_COUNT?co:0;}
static void campaign_info_move(int dir){unsigned count=campaign_info_count()*2;if(!count)return;for(unsigned i=0;i<count;++i){campaign_picker_info_slot=(campaign_picker_info_slot+count+dir)%count;if(campaign_info_co(campaign_picker_info_slot))break;}port_unit_audio_effect(0x10002);}
static int campaign_picker_keys(unsigned pressed,unsigned repeat){
 if(campaign_picker_info){if(pressed&PAD_BUTTON_B)campaign_picker_info=0;else if(repeat&PAD_KEY_LEFT)campaign_info_move(-1);else if(repeat&PAD_KEY_RIGHT)campaign_info_move(1);else if((repeat&PAD_KEY_UP)&&campaign_picker_info_page) --campaign_picker_info_page;else if((repeat&PAD_KEY_DOWN)&&campaign_picker_info_page<3)++campaign_picker_info_page;return 0;}
 if(pressed&PAD_BUTTON_R){campaign_picker_open_info();return 0;}
 if(pressed&PAD_BUTTON_X){if(!GameFlag_IsSet(0x27))return 0;if(force_rank_open(hard_picker_co(campaign_pick_slot)&CO_ID_MASK)){campaign_force_rank_return_phase=7;campaign_phase=CAMPAIGN_FORCE_RANK_PHASE;}else port_unit_audio_effect(0x10009);return 0;}
 if(hard_list_open){if(pressed&PAD_BUTTON_B){hard_list_cancel();return 0;}if(repeat&PAD_KEY_LEFT)hard_list_move(-1,0);if(repeat&PAD_KEY_RIGHT)hard_list_move(1,0);if(repeat&PAD_KEY_UP)hard_list_move(0,-1);if(repeat&PAD_KEY_DOWN)hard_list_move(0,1);if(pressed&PAD_BUTTON_A)hard_list_accept();return 0;}
 if(pressed&PAD_BUTTON_B)return hard_picker_cancel();unsigned columns=hard_picker_columns(),row=campaign_pick_slot&1,col=campaign_pick_slot/2;if(!columns)return 0;if(picker_tag_rows()==2 && (repeat&(PAD_KEY_UP|PAD_KEY_DOWN)))row^=1;if(repeat&PAD_KEY_LEFT)col=(col+columns-1)%columns;if(repeat&PAD_KEY_RIGHT)col=(col+1)%columns;if(campaign_pick_slot!=col*2+row){campaign_pick_slot=col*2+row;port_unit_audio_effect(0x10002);}if(pressed&PAD_BUTTON_START)return hard_picker_accept();if(pressed&PAD_BUTTON_A)hard_list_begin();return 0;
}
int port_front_hard_picker_input(u16 held){if(!hard_picker)return 0;port_input_update(held);unsigned pressed=gKeypad->pressed,repeat=gKeypad->repeat;if(campaign_phase==CAMPAIGN_FORCE_RANK_PHASE){if(force_rank_input(pressed,repeat))campaign_phase=7;return 0;}return campaign_picker_keys(pressed,repeat);}
static int hard_picker_column_x(unsigned column)
{
 unsigned columns=hard_picker_columns();
 return (int)(column*10+(columns==1?12:columns==2?7:2))*8;
}
/* Original localized CO-list layer and player-column frames. No ROM art is
 * embedded in the source; the launcher extracts these exact resources. */
static u8 hard_selector_tiles[4096],hard_selector_map[2048],normal_selector_map[2048],hard_selector_resource[1602];
static u8 picker_obj[2048];
static int hard_selector_ready;
static int hard_selector_load(void)
{
 if(hard_selector_ready)return 0;
 u8 *data=NULL;size_t n,written,used;
 if(load("ohashi/res_syogunselect_lang_E",hard_selector_tiles,sizeof(hard_selector_tiles),1))return -1;
 if(read_file("ohashi/res_syogunselect",&data,&n))return -1;
 if(n!=sizeof(hard_selector_resource) || port_lz77(data+0x3a0,n-0x3a0,hard_selector_map,sizeof(hard_selector_map),&written,&used) || written!=1536){free(data);return -1;}
 if(port_lz77(data+0x224,n-0x224,normal_selector_map,sizeof(normal_selector_map),&written,&used) || written!=1536 || port_lz77(data,n,picker_obj,sizeof(picker_obj),&written,&used)){free(data);return -1;}
 memcpy(hard_selector_resource,data,n);free(data);hard_selector_ready=1;return 0;
}
static void hard_picker_face(u32 *p,int x,int y,unsigned co,int available)
{
 if(!co || co>=CO_COUNT)return;
 unsigned variant=gPlayRecords.coRecords[co].pictureVariant,palette=gPlayRecords.coRecords[co].paletteVariant;
 static const u8 blank[32]={0};
 const u8 *face=co_info_faces[co][variant<2?variant:0],*pal=available?port_co_mood_palettes[co][palette<8?palette:0]:blank;
 sprite(p,x,y,32,16,face,pal);sprite(p,x+32,y,16,16,face+256,pal);
}
/* Retail cursor shake table and half-distance easing. Static overview
 * rectangle while the list is open does not shake. */
static void hard_picker_cursor(u32 *p,int x,int y,int moving){
 static const u8 shake[16]={0,0,1,1,2,2,3,3,3,3,2,2,1,1,0,0};int d=0;if(moving){if(!picker_cursor_ready){picker_cursor_x=x;picker_cursor_y=y;picker_cursor_ready=1;}picker_cursor_x=abs(x-picker_cursor_x)<=1?x:picker_cursor_x+(x-picker_cursor_x)/2;picker_cursor_y=abs(y-picker_cursor_y)<=1?y:picker_cursor_y+(y-picker_cursor_y)/2;x=picker_cursor_x;y=picker_cursor_y;d=(frame&0x30)?0:shake[frame&15];}
 corner(p,x-4+d,y-4+d,0,0);corner(p,x+44-d,y-4+d,1,0);corner(p,x-4+d,y+12-d,0,1);corner(p,x+44-d,y+12-d,1,1);
}
/* Retail CoSelectScreen_DrawSkillSlots writes a BG 2x2 block for every
 * slot, even when it is unavailable. Tile 5 erases the unused positions;
 * tiles 21..24 are the original empty-slot circle. The equipped icon is a
 * separate transparent OBJ, not a replacement for the background. */
static void campaign_picker_skill_strip(u32 *p,unsigned co,int x)
{
 unsigned id=co&CO_ID_MASK;
 int present=id>CO_NONE && id<CO_COUNT;
 int enabled=present && !(co&CO_CLONE) && GameFlag_IsSet(0x27);
 extern int Co_GetRank(u32 co);
 unsigned rank=present?(unsigned)Co_GetRank(co):0;
 unsigned slots=enabled?port_campaign_skill_slots(rank):0;
 ForceRankSet set={0};
 if(present){
  selector_icon(p,x+8,152,ICON_RANK_LABEL);
  if(rank==100)selector_icon(p,x+40,152,213);
  else if(rank>=10){unsigned tens=rank/10;selector_icon(p,x+40,152,ICON_DIGITS+tens);selector_icon(p,x+40+(tens<=3?7:8),152,ICON_DIGITS+rank%10);}
  else selector_icon(p,x+40,152,ICON_DIGITS+rank);
 }
 if(enabled)port_skill_read_for(id,PORT_CAMPAIGN_SKILL_SET,set);
 for(unsigned i=0;i<FORCE_RANK_SLOT_COUNT;++i){
  int px=x+i*16;
  for(unsigned tile=0;tile<4;++tile){unsigned index=i<slots?21+tile:5;sprite(p,px+(tile&1)*8,168+(tile/2)*8,8,8,map_frame_tiles+index*32,ui_palette);}
  if(i<slots && set[i]>=SKILL_RANK_BRUISER && set[i]<SKILL_ID_COUNT)force_rank_icon(p,set[i],px,168);
 }
}
/* 16x8 player view, matching MapPreview_DrawPlayerViews. Load original
 * terrain/deployments independently of the live battle state. */
static u16 picker_codes[PORT_MAP_MAX_CELLS];
static u8 picker_terrain[PORT_MAP_MAX_CELLS],picker_units[PORT_MAP_MAX_CELLS];
static unsigned picker_map_key,picker_w,picker_h;
static int picker_load_preview(void){unsigned id=PORT_CAMPAIGN_FIRST+campaign_mission,key=id*2+!!campaign_hard;if(picker_map_key==key)return 1;u8 conversion[1024];if(!port_campaign_recap_tiles(id,campaign_hard,picker_codes,&picker_w,&picker_h)||load(campaign_mission==24?"bmap/002":"bmap/003",conversion,sizeof(conversion),1))return 0;for(unsigned i=0;i<picker_w*picker_h;++i)picker_terrain[i]=conversion[picker_codes[i]];memset(picker_units,0,sizeof(picker_units));const MapHeader *h=&Ov000_gMapHeaders[id];const PredeployedUnit *u=campaign_hard?h->hardUnits:h->units;unsigned owner=0;if(u)for(unsigned i=0;i<256;++i,++u){if(u->x==PREDEPLOYED_END)break;if(u->x==PREDEPLOYED_ARMY){owner=u->y;continue;}if(owner<5 && u->x<picker_w && u->y<picker_h && !(u->flags&MAP_UNIT_CARRIED))picker_units[u->y*picker_w+u->x]=owner;}picker_map_key=key;return 1;}
static void hard_picker_minimap(u32 *p){if(!picker_load_preview())return;unsigned player=campaign_pick_slot/2+1,id=PORT_CAMPAIGN_FIRST+campaign_mission;const MapHeader *h=&Ov000_gMapHeaders[id];int cx=picker_w/2,cy=picker_h/2;for(unsigned y=0;y<picker_h;++y)for(unsigned x=0;x<picker_w;++x){unsigned t=picker_terrain[y*picker_w+x];if(MAP_TILE_TERRAIN(t)==TERRAIN_HQ && MAP_TILE_OWNER(t)==player){cx=x;cy=y;}}if(player==1 && id==MAP_JAKES_TRIAL && !campaign_hard){cx=6;cy=7;}else if(player==2 && id==MAP_VERDANT_HILLS){cx=8;cy=18;}else if(player==2 && id==MAP_MUCK_AMOK){cx=7;cy=9;}else if(player==2 && id==MAP_DARK_AMBITION){cx=1;cy=1;}else if(player==3 && id==MAP_DARK_AMBITION){cx=1;cy=16;}int sx=cx-8,sy=cy-4;if(sx>(int)picker_w-16)sx=(int)picker_w-16;if(sy>(int)picker_h-8)sy=(int)picker_h-8;if(sx<0)sx=0;if(sy<0)sy=0;
 for(int y=0;y<8;++y)for(int x=0;x<16;++x){int mx=sx+x,my=sy+y;if(mx>=(int)picker_w || my>=(int)picker_h)continue;unsigned index=my*picker_w+mx,tile=picker_terrain[index],terrain=MAP_TILE_TERRAIN(tile),owner=MAP_TILE_OWNER(tile),army=owner<5?h->army[owner]:0,base=mini_terrain[terrain];if(terrain==TERRAIN_MINICANNON||terrain==TERRAIN_BLACK_CANNON||terrain==TERRAIN_VOLCANO)army=0;if(terrain==TERRAIN_OBJECT_PART && my>0){unsigned above=MAP_TILE_TERRAIN(picker_terrain[index-picker_w]);if(above==TERRAIN_BLACK_CANNON||above==TERRAIN_BLACK_OBELISK)base=31;}if(base+army>=ARRAY_COUNT(art_data_021587e0_u16))continue;unsigned at=mini_offsets[base+army],unit=picker_units[index],unit_army=unit<5?h->army[unit]:0;unsigned dot=unit_army && 18+unit_army<ARRAY_COUNT(art_data_021587e0_u16)?mini_offsets[18+unit_army]:0;for(unsigned py=0;py<4;++py){if(at+py*2>=ARRAY_COUNT(art_data_02149080_u16))continue;unsigned bits=mini_pictures[at+py*2];if(unit && dot+py*2<ARRAY_COUNT(art_data_02139d90_u16)&&(frame&32))bits=(bits&art_gMapPreviewUnitMask_u16[py])|art_data_02139d90_u16[dot+py*2];for(unsigned px=0;px<4;++px){unsigned ink=bits>>(px*4)&15;p[(152+y*4+py)*256+96+x*4+px]=colour((const u8*)mini_palette,ink);}}}
}
static int campaign_picker_draw(u32 *p,int top)
{
 if(campaign_phase==CAMPAIGN_FORCE_RANK_PHASE)return force_rank_draw(p,top);
 if(campaign_picker_info){u8 cos[8]={0},armies[4]={0};unsigned count=campaign_info_count();for(unsigned i=0;i<count;++i){cos[2*i]=campaign_info_co(2*i);cos[2*i+1]=campaign_info_co(2*i+1);armies[i]=Ov000_gMapHeaders[PORT_CAMPAIGN_FIRST+campaign_mission].army[i+1];}return port_menu_co_preview_draw(p,top,campaign_info_co(campaign_picker_info_slot),campaign_picker_info_page,campaign_picker_info_slot,count,cos,armies);}
 if(bg_draw(&wall_layers[2],64-((frame/8)&63),p))return -1;
 unsigned columns=hard_picker_columns(),col=campaign_pick_slot/2;
 if(top){
  mode_heading(p,0x7d000004);
  for(unsigned row=0;row<picker_tag_rows();++row){unsigned co=hard_picker_co(col*2+row)&CO_ID_MASK;if(co && co<CO_COUNT){unsigned v=gPlayRecords.coRecords[co].pictureVariant,c=gPlayRecords.coRecords[co].paletteVariant;extra_co_portrait_at_flip(p,co,v<2?v:0,c<8?c:0,row?200:56,128,!row);}}
  selector_window(p,24,144,26,6);
  campaign_picker_skill_strip(p,hard_picker_co(col*2),32);campaign_picker_skill_strip(p,picker_tag_rows()==2?hard_picker_co(col*2+1):CO_NONE,160);
  port_front_icon(p,74+col+1,112,136);hard_picker_minimap(p);return 0;
 }
 if(hard_selector_load())return -1;
 u8 map[2048];memcpy(map,campaign_hard?hard_selector_map:normal_selector_map,sizeof(map));
 for(unsigned c=0;c<columns;++c){const u8 *b=hard_selector_resource+(picker_tag_rows()==2?0x57c:0x5f0);unsigned tx=(unsigned)hard_picker_column_x(c)/8,ty=picker_tag_rows()==2?0:1;
  for(unsigned y=0;y<=b[1];++y)for(unsigned x=0;x<=b[0];++x){unsigned at=2+(y*(b[0]+1)+x)*2,e=b[at]|b[at+1]<<8;
   if(y<2 && (x==3 || x==4))e+=c*4;
   e+=(c<3?c:2)*0x1000;unsigned pos=((y+ty)*32+tx+x)*2;map[pos]=(u8)e;map[pos+1]=(u8)(e>>8);
  }
 }
 if(port_text_bg(hard_selector_tiles,sizeof(hard_selector_tiles),map,sizeof(map),hard_selector_resource+0x51c,96,4,32,32,0,0,scratch))return -1;
 for(unsigned i=0;i<256*192;++i)if(scratch[i])p[i]=scratch[i];
 for(unsigned i=0;i<picker_rows()*4;++i){unsigned co=picker_list_co(i);if(co==0xff)continue;int x=8+(int)(i%4)*56,y=72+(int)(i/4)*picker_pitch();
  if(co==CO_NONE){sprite(p,x,y,32,16,picker_obj,hard_selector_resource+0x204);sprite(p,x+32,y,16,16,picker_obj+256,hard_selector_resource+0x204);}
  else hard_picker_face(p,x,y,co,hard_slot_available(i));
  campaign_fill(p,x-1,y-1,50,1,0xff202020);campaign_fill(p,x-1,y+15,50,1,0xff202020);
  campaign_fill(p,x-1,y,1,16,0xff202020);campaign_fill(p,x+48,y,1,16,0xff202020);
 }
 for(unsigned c=0;c<columns;++c)for(unsigned row=0;row<picker_tag_rows();++row){unsigned slot=c*2+row,co=hard_picker_co(slot)&CO_ID_MASK;int x=hard_picker_column_x(c)+8,y=(picker_tag_rows()==2?16:24)+(int)row*16;
  if(co && co<CO_COUNT)campaign_cells(p,co_info_names[co],384,co_info_name_palette,co_info_name_oam,0,x,y,256,0);
  if(picker_locked(slot))port_ui_text(p,x+42,y,"*",0xffd42828);
  if(co && (!hard_list_open || slot!=campaign_pick_slot || !(frame&32))){unsigned i=hard_slot_of(co);int mx=8+(int)(i%4)*56+32,my=72+(int)(i/4)*picker_pitch();sprite(p,mx,my,16,16,picker_obj+(12+slot*4)*32,hard_selector_resource+0x204);}
  if(slot==campaign_pick_slot && !hard_list_open)hard_picker_cursor(p,x,y,1);
 }
 if(hard_list_open){hard_picker_cursor(p,hard_picker_column_x(col)+8,(picker_tag_rows()==2?16:24)+(int)(campaign_pick_slot&1)*16,0);hard_picker_cursor(p,8+(int)(hard_list_slot%4)*56,72+(int)(hard_list_slot/4)*picker_pitch(),1);}
 /* The four side controls stay outside the last CO column. */
 if(!hard_list_open){sprite(p,224,64,32,32,tp_icons+5*512,common_palette);}
 if(GameFlag_IsSet(39))sprite(p,224,96,32,32,tp_icons+512,common_palette);
 sprite(p,224,128,32,32,tp_icons,common_palette);back_button(p);return 0;
}
int port_front_hard_picker_draw(u32 *p,int top){if(!top)++frame;return campaign_picker_draw(p,top);}
static int campaign_picker_pointer(int x,int y)
{
 if(campaign_picker_info){if(x>=224 && y>=160)campaign_picker_info=0;else if(y>=176 && campaign_picker_info_page<3)++campaign_picker_info_page;else if(y<40 && campaign_picker_info_page)--campaign_picker_info_page;return 0;}
 if(campaign_phase==CAMPAIGN_FORCE_RANK_PHASE){if(force_rank_pointer(x,y))campaign_phase=7;return 0;}
 if(x<0 || x>=256 || y<0 || y>=192)return 0;
 if(x>=224){
  if(y>=160){if(hard_list_open){hard_list_cancel();return 0;}return hard_picker_cancel();}
  if(y>=128 && y<160){campaign_picker_open_info();return 0;}
  if(y>=96 && y<128){if(GameFlag_IsSet(0x27) && force_rank_open(hard_picker_co(campaign_pick_slot)&CO_ID_MASK)){campaign_force_rank_return_phase=7;campaign_phase=CAMPAIGN_FORCE_RANK_PHASE;}return 0;}
  if(y>=64 && y<96 && !hard_list_open)return hard_picker_accept();
  return 0;
 }
 if(hard_list_open && x>=8 && y>=72 && y<192){unsigned slot=(unsigned)(y-72)/picker_pitch()*4+(unsigned)(x-8)/56;
  if((y-72)%picker_pitch()<16 && (x-8)%56<48 && hard_slot_available(slot)){hard_list_preview(slot);hard_list_accept();}return 0;}
 int row_y=picker_tag_rows()==2?16:24;if(!hard_list_open && y>=row_y && y<row_y+(int)picker_tag_rows()*16){for(unsigned c=0;c<hard_picker_columns();++c){int left=hard_picker_column_x(c)+8;if(x>=left && x<left+48){campaign_pick_slot=c*2+(unsigned)(y-row_y)/16;hard_list_begin();return 0;}}}
 return 0;
}

int port_front_hard_picker_click(int x,int y){return hard_picker?campaign_picker_pointer(x,y):0;}
