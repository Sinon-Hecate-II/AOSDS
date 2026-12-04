/* First native cut-in: original crest, full OBJ portrait and break-font glyphs.
 * Retail Super/Tag multi-layer transitions remain a separate presentation pass. */
#include "video.h"
#include "host_files.h"
#include "game/keypad.h"
static int present_enabled,present_on;
static unsigned present_frame,present_last,present_count,present_width,present_length,present_co,present_tag;
static u8 present_tiles[2048],present_map[2048],present_portrait[16384],present_glyphs[32][512];
static unsigned present_portrait_size,present_valid[32];
static int present_x[32];
static const u8 *present_palette,*present_font_palette;
int Math_Ease(int,int,int,int,int);
const void *Text_Get(u32);
u32 Co_GetTagPowerNameId(int,int);
u32 File_UnpackTo(void *,const char *);
static void transition_reset(void);
static void swap_view_reset(void);
static int swap_view_draw(u32 *);
static void swap_view_input(unsigned);
static int power_field_draw(u32 *);
static int power_field_pending(void);
static void power_field_reset(void);
void port_power_present_reset(void){present_on=0;present_frame=0;swap_view_reset();power_field_reset();transition_reset();}
void port_power_present_enable(int enabled){present_enabled=enabled!=0;if(!enabled)port_power_present_reset();}
int port_power_present_active(void){return present_on || port_power_swap_active() || power_field_pending();}
static int transition_load(void);
static void present_load_letters(const u8 *text,int wide)
{
 const u8 *font,*offsets;
 size_t written,used;
 unsigned i;
 present_count=present_width=0;
 font=wide?power_tag_font:power_break_font;offsets=wide?power_tag_font_offsets:power_font_offsets;
 present_font_palette=font+(wide?0x2310:0x1624);
 while(*text && present_count<32){unsigned ch=*text++,glyph=0,width=15,n=present_count++;
  while(power_alphabet[glyph] && power_alphabet[glyph]!=ch)++glyph;
  present_valid[n]=0;present_x[n]=present_width;
  if(!power_alphabet[glyph])continue;
  if(ch==' ')width=4;else if(ch=='-')width=10;else if(ch=='\''||ch=='i'||ch=='l'||ch==0xed)width=8;else if(ch=='I'||ch=='j'||ch==0xef)width=12;
  if(wide){width+=2;if(ch=='W')width+=4;}
  present_x[n]-=((wide?32:16)-(int)width)/2;present_width+=width;
  i=offsets[glyph*2]|offsets[glyph*2+1]<<8;
  if(i<(wide?sizeof(power_tag_font):sizeof(power_break_font)) && !port_lz77(font+i,(wide?sizeof(power_tag_font):sizeof(power_break_font))-i,present_glyphs[n],512,&written,&used))present_valid[n]=1;
 }
}
void port_power_present_start(void){
 Player *p=&MAP_STATE->players[MAP_STATE->currentPlayer];const u8 *text;size_t written,used;unsigned map_offset;
 char path[80];
 if(!present_enabled)return;
 present_tag=p->tagPowerHalf!=0;present_co=p->front.id&CO_ID_MASK;
 if(!present_co || !*power_portrait_files[present_co])return;
 present_frame=present_count=present_width=0;present_last=0xffff;
 map_offset=gCoTable[present_co].nation==NATION_BLACK_HOLE?0x418:0x2d8;
 memset(present_map,0,sizeof(present_map));
 if(port_lz77(power_break_resource,sizeof(power_break_resource),present_tiles,sizeof(present_tiles),&written,&used) || written!=2048 || port_lz77(power_break_resource+map_offset,sizeof(power_break_resource)-map_offset,present_map,sizeof(present_map),&written,&used) || written!=1536)return;
 present_palette=power_break_resource+0x8e0+((p->armyColour?p->armyColour:MAP_STATE->currentPlayer)-1)%5*32;
 snprintf(path,sizeof(path),"/syogun/%s",power_portrait_files[present_co]);port_file_register(present_portrait,sizeof(present_portrait));present_portrait_size=File_UnpackTo(present_portrait,path);
 if(!present_portrait_size || present_portrait_size>sizeof(present_portrait))return;
 text=Text_Get(present_tag?Co_GetTagPowerNameId(present_co,p->back.id&CO_ID_MASK):gCoTable[present_co].blocks[p->front.powerState].name.id);
 present_load_letters(text,present_tag);
 present_length=present_count*3+8;present_on=1;
 if(transition_load()){present_on=0;port_task_fault("power transition resource decode failed");}
}
static void present_letter_scaled(u32 *pixels,unsigned n,int scale,int height_scale,int x,int y){
 unsigned dx,dy,src_width=present_tag?32:16,w=src_width*scale/256,h=32*height_scale/256;
 for(dy=0;dy<h;++dy)for(dx=0;dx<w;++dx){unsigned sx=dx*256/scale,sy=dy*256/height_scale,at=((sy/8)*(src_width/8)+sx/8)*32+(sy&7)*4+(sx&7)/2,ink=present_glyphs[n][at]>>((sx&1)*4)&15;int px=x+(int)dx-((int)w-(int)src_width)/2,py=y+(int)dy-((int)h-32)/2;
  if(ink && px>=0&&px<256&&py>=0&&py<192)pixels[py*256+px]=colour(present_font_palette,ink);
 }
}
static void present_letter(u32 *pixels,unsigned n,int scale,int x,int y){
 present_letter_scaled(pixels,n,scale,scale,x,y);
}
#include "power_transition_view.inc.c"
#include "co_swap_view.inc.c"
#include "power_field_view.inc.c"
static void transition_reset(void){transition_kind=transition_upper_ready=transition_snapshot_valid=transition_upper_snapshot_valid=0;}
int port_power_present_draw(u32 *pixels){
 unsigned i,hold=present_count<16?(16-present_count)*6:0,total=present_length*2+hold,phase=present_frame;int slide;
 if (port_power_swap_active()) return swap_view_draw(pixels);
 if (!present_on) return power_field_pending()?power_field_draw(pixels):0;
 transition_last_frame=present_frame;
 if(transition_kind>=2){int result=transition_kind==2?transition_super(pixels,present_frame):transition_tag(pixels,present_frame,0);if(result<0)return result;if(transition_kind==3 && transition_dual){if(transition_tag(transition_upper,present_frame,1)<0)return -1;transition_upper_ready=1;}if(++present_frame>=transition_total)present_on=0;return 1;}
 if(port_text_bg(present_tiles,sizeof(present_tiles),present_map,sizeof(present_map),present_palette,32,4,32,32,present_frame*24,0,pixels))return -1;
 for(i=0;i<256*192;++i)if(!pixels[i])pixels[i]=colour(present_palette,0);
 slide=phase<present_length?Math_Ease(4,128,0,phase,present_length):phase<present_length+hold?0:Math_Ease(1,0,-240,phase-present_length-hold,present_length);
 piece(pixels,present_portrait,present_portrait_size,port_co_palettes[present_co],power_portrait_oam,0,184+slide,128);
 for(i=0;i<present_count;++i){int age,scale=256;if(!present_valid[i])continue;
  if(phase<present_length){age=(int)phase-(int)i*3;if(age<0)continue;if(age<8)scale=Math_Ease(4,512,256,age,8);}
  else if(phase>=present_length+hold){age=(int)(phase-present_length-hold)-(int)i*3;if(age>=8)continue;if(age>=0)scale=Math_Ease(1,256,512,age,8);}
  present_letter(pixels,i,scale,present_x[i],80);
 }
 if(++present_frame>=total)present_on=0;
 return 1;
}
void port_power_present_input(unsigned held)
{
 if (port_power_swap_active()) { swap_view_input(held); return; }
 unsigned pressed=held&~present_last;
 present_last=held;
 if (present_on && present_frame>12 &&
     (pressed&(PAD_BUTTON_A|PAD_BUTTON_B|PAD_BUTTON_START))) {
  present_on=0;
  transition_upper_ready=0;
 }
}
