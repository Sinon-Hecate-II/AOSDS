/* Software composition of original Super/Tag resources and task phase timing. */
#include <stdlib.h>
#include "native_presentation.h"
#include "game/rng.h"
typedef struct PresentBg {u8 tiles[65536],map[4096],palette[512];unsigned ts,ps,w,h,bpp;} PresentBg;
static PresentBg transition_bg[7];
static u32 transition_obj_layer[256*192],transition_frame_layer[256*192],transition_layer[256*192],transition_upper[256*192],transition_snapshot[256*192],transition_upper_snapshot[256*192];
static int transition_snapshot_valid,transition_upper_snapshot_valid,transition_upper_ready,transition_dual=1;
static unsigned transition_kind,transition_partner,transition_total,transition_last_frame;
static u8 transition_partner_picture[16384],transition_lower[2][16384],transition_caps[2][768],transition_edge[4096],transition_gauge[4096];
static u8 transition_spark_tiles[512],transition_spark_styles[3][2][36];
static unsigned transition_partner_size,transition_lower_size[2],transition_gauge_size,transition_edge_size;
static u8 *transition_read(const char *name,unsigned size){
 char path[1024];const char *root=getenv("AWDS_FILES");FILE *f;u8 *data;
 if(!root)root="extract/files";
 if(snprintf(path,sizeof(path),"%s%s",root,name)>=(int)sizeof(path))return NULL;
 f=fopen(path,"rb");if(!f)return NULL;data=malloc(size);
 if(!data || fread(data,1,size,f)!=size){free(data);fclose(f);return NULL;}
 fclose(f);return data;
}
u8 Co_GetTagFirepower(int,int);
static unsigned transition_u16(const u8 *p){return p[0]|p[1]<<8;}
static int transition_bg_load(PresentBg *bg,const u8 *src,unsigned size,unsigned to,unsigned mo,unsigned po,unsigned ps,unsigned w,unsigned h,unsigned bpp){
 size_t n,used;
 if(to>=size || mo>=size || po+ps>size || ps>sizeof(bg->palette))return -1;
 memset(bg,0,sizeof(*bg));
 if(port_lz77(src+to,size-to,bg->tiles,sizeof(bg->tiles),&n,&used))return -1;
 bg->ts=n;
 if(port_lz77(src+mo,size-mo,bg->map,sizeof(bg->map),&n,&used) || n>w*h*2)return -1;
 memcpy(bg->palette,src+po,ps);bg->ps=ps;bg->w=w;bg->h=h;bg->bpp=bpp;return 0;
}
static int transition_background(PresentBg *bg,unsigned sx,unsigned sy,u32 *pixels){return port_text_bg(bg->tiles,bg->ts,bg->map,sizeof(bg->map),bg->palette,bg->ps,bg->bpp,bg->w,bg->h,sx,sy,pixels);}
static u32 transition_mix(u32 a,u32 b,unsigned aw,unsigned bw){
 unsigned r=((a>>16&255)*aw+(b>>16&255)*bw)/16,g=((a>>8&255)*aw+(b>>8&255)*bw)/16,v=((a&255)*aw+(b&255)*bw)/16;
 return 0xff000000|(r>255?255:r)<<16|(g>255?255:g)<<8|(v>255?255:v);
}
u32 port_power_tag_pixel(u32 bg3,u32 bg2,u32 obj,u32 bg1,unsigned alpha,unsigned bottom){
 if(bg1)return (obj || bg2)?bg1:transition_mix(bg1,bg3,alpha,bottom);
 if(obj)return obj;
 return bg2?transition_mix(bg2,bg3,alpha,bottom):bg3;
}
static void transition_overlay(u32 *pixels,unsigned alpha,unsigned bottom){for(unsigned i=0;i<256*192;++i)if(transition_layer[i])pixels[i]=transition_mix(transition_layer[i],pixels[i],alpha,bottom);}
static void transition_brightness(u32 *pixels,int level){for(unsigned i=0;i<256*192;++i)pixels[i]=level<0?transition_mix(pixels[i],0xff000000,16+level,-level):transition_mix(pixels[i],0xffffffff,16-level,level);}
static void transition_map(u32 *pixels){if(transition_snapshot_valid)memcpy(pixels,transition_snapshot,sizeof(transition_snapshot));else for(unsigned i=0;i<256*192;++i)pixels[i]=0xff203040;}
static void transition_map_screen(u32 *pixels,int upper){if(upper && transition_upper_snapshot_valid)memcpy(pixels,transition_upper_snapshot,sizeof(transition_upper_snapshot));else transition_map(pixels);}
void port_power_present_capture_upper(const u32 *pixels){memcpy(transition_upper_snapshot,pixels,sizeof(transition_upper_snapshot));transition_upper_snapshot_valid=1;}
void port_power_present_capture_map(const u32 *pixels){memcpy(transition_snapshot,pixels,sizeof(transition_snapshot));transition_snapshot_valid=1;}
void port_power_present_dual(int dual){transition_dual=dual!=0;}
int port_power_present_draw_upper(u32 *pixels){if(!transition_upper_ready)return 0;memcpy(pixels,transition_upper,sizeof(transition_upper));transition_upper_ready=0;return 1;}
/* Sprite_QueueGroup mirrors both cell positions and cell texels. */
static void transition_piece_scaled(u32 *pixels,const u8 *tiles,unsigned size,const u8 *pal,const u8 *oam,unsigned base,int x,int y,int mirror,int flip_y,unsigned scale){
 static const u8 widths[3][4]={{8,16,32,64},{16,32,32,64},{8,8,16,32}},heights[3][4]={{8,16,32,64},{8,8,16,32},{16,32,32,64}};
 unsigned count=transition_u16(oam);
 for(unsigned i=0;i<count;++i){unsigned a=transition_u16(oam+2+i*6),b=transition_u16(oam+4+i*6),c=transition_u16(oam+6+i*6),shape=a>>14,sz=b>>14,w,h;int ox=b&511,oy=a&255;
  if(shape>2)continue;
  if(ox>=256)ox-=512;
  if(oy>=128)oy-=256;
  w=widths[shape][sz];h=heights[shape][sz];
  for(unsigned dy=0;dy<h*scale/256;++dy)for(unsigned dx=0;dx<w*scale/256;++dx){unsigned ux=dx*256/scale,uy=dy*256/scale,sx=b&0x1000?w-1-ux:ux,sy=b&0x2000?h-1-uy:uy,at=(base+(c&1023)+(sy/8)*(w/8)+sx/8)*32+(sy&7)*4+(sx&7)/2,ink;int px=x+(mirror?-ox*(int)scale/256-(int)dx-1:ox*(int)scale/256+(int)dx),py=y+(flip_y?-oy*(int)scale/256-(int)dy-1:oy*(int)scale/256+(int)dy);
   if(at>=size||px<0||px>=256||py<0||py>=192)continue;
   ink=tiles[at]>>((sx&1)*4)&15;if(ink)pixels[py*256+px]=colour(pal,ink);
  }
 }
}
static void transition_piece(u32 *pixels,const u8 *tiles,unsigned size,const u8 *pal,const u8 *oam,unsigned base,int x,int y,int mirror,int flip_y){transition_piece_scaled(pixels,tiles,size,pal,oam,base,x,y,mirror,flip_y,256);}
/* Bounded version of SpriteFile_GetCells: preserves STOP/FREE/LOOP semantics. */
static const u8 *transition_cells(const u8 *file,unsigned size,unsigned anim,unsigned time){
 unsigned cells,table,at,first,last=0,elapsed=0,steps=0;
 if(size<4)return NULL;
 cells=transition_u16(file);table=transition_u16(file+2);if(table+anim*2+2>size || cells>=size)return NULL;
 at=table+transition_u16(file+table+anim*2);first=at;
 while(at+4<=size && ++steps<512){unsigned n=transition_u16(file+at),v=transition_u16(file+at+2);
  if(!n){if(v==1)return NULL;if(v==255 && elapsed){time%=elapsed;at=first;elapsed=0;continue;}break;}
  last=v;if(time<elapsed+n)break;elapsed+=n;at+=4;
 }
 if(at+4<=size && transition_u16(file+at))last=transition_u16(file+at+2);
 if(cells+last*2+2>size)return NULL;
 at=cells+transition_u16(file+cells+last*2);if(at+2>size)return NULL;
 if(transition_u16(file+at)&0x8000)at+=((transition_u16(file+at)&0x7fff)*3+1)*2;
 if(at+2>size || at+2+transition_u16(file+at)*6>size)return NULL;
 return file+at;
}
static void transition_letters(u32 *pixels,unsigned frame,unsigned stagger,int y,int stretch,int hold){
 for(unsigned i=0;i<present_count;++i){int age=(int)frame-(int)i*(int)stagger,scale=256;if(!present_valid[i] || (!hold && age<0))continue;
  if(!hold && age<8 && !stretch){if(!age)port_unit_audio_effect(present_tag?187:186);scale=Math_Ease(4,512,256,age,8);}
  if(stretch && !hold && age<24){unsigned sw=32,dh=(unsigned)Math_Ease(4,16,256,age,24)*32/256;int x=present_x[i]+((256-(int)present_width)/2);
   if(!dh)dh=1;
   for(unsigned dy=0;dy<dh;++dy)for(unsigned dx=0;dx<sw;++dx){unsigned sy=dy*32/dh,at=((sy/8)*4+dx/8)*32+(sy&7)*4+(dx&7)/2,ink=present_glyphs[i][at]>>((dx&1)*4)&15;int px=x+dx,py=y+(32-(int)dh)/2+dy;if(ink&&px>=0&&px<256&&py>=0&&py<192)pixels[py*256+px]=colour(present_font_palette,ink);}
  }else present_letter(pixels,i,scale,present_x[i]+((256-(int)present_width)/2),y);
 }
}
static int transition_load(void){
 Player *p=&MAP_STATE->players[MAP_STATE->currentPlayer];unsigned army=((p->armyColour?p->armyColour:MAP_STATE->currentPlayer)-1)%5;size_t n,used;u8 *wall;char path[80];
 transition_kind=present_tag?3:p->front.powerState;transition_upper_ready=0;
 if(transition_kind==1)return 0;
 if(transition_kind==2){
  PresentBg *banner=&transition_bg[0],*middle=&transition_bg[1],*effect=&transition_bg[2],*paper=&transition_bg[3];unsigned co=present_co;
  if(transition_bg_load(banner,super_banner_resource,sizeof(super_banner_resource),0,0x16c,0,32,32,64,4))return -1;
  memcpy(banner->palette,present_palette,32);
  if(transition_bg_load(middle,power_break_resource,sizeof(power_break_resource),0,0x59c,0x8e0+army*32,32,32,32,4))return -1;
  if(port_lz77(super_banner_resource,sizeof(super_banner_resource),middle->tiles,sizeof(middle->tiles),&n,&used))return -1;
  middle->ts=n;
  if(transition_bg_load(effect,super_change_resource,sizeof(super_change_resource),0,0x2540,0x2b74,96,32,32,4))return -1;
  wall=transition_read(transition_wallpaper_paths[co],transition_wallpaper_sizes[co]);if(!wall)return -1;
  int error=transition_bg_load(paper,wall,transition_wallpaper_sizes[co],0,transition_wallpaper_maps[co],transition_wallpaper_palettes[co],512,64,32,8);free(wall);if(error)return -1;
  if(port_lz77(power_break_resource+0x6a4,sizeof(power_break_resource)-0x6a4,transition_edge,sizeof(transition_edge),&n,&used))return -1;
  transition_edge_size=n;transition_total=48+16+32+32+48+16+present_length+60+8+26+16+16;
  port_unit_audio_effect(gCoTable[co].nation==NATION_BLACK_HOLE?190:191);return 0;
 }
 transition_partner=p->back.id&CO_ID_MASK;if(!transition_partner)return -1;
 snprintf(path,sizeof(path),"/syogun/%s",power_portrait_files[transition_partner]);port_file_register(transition_partner_picture,sizeof(transition_partner_picture));transition_partner_size=File_UnpackTo(transition_partner_picture,path);if(!transition_partner_size)return -1;
 for(unsigned side=0;side<2;++side){unsigned co=side?transition_partner:present_co;
  snprintf(path,sizeof(path),"/syogun/%s",tag_lower_files[co]);port_file_register(transition_lower[side],sizeof(transition_lower[side]));transition_lower_size[side]=File_UnpackTo(transition_lower[side],path);if(!transition_lower_size[side])return -1;
  memset(transition_caps[side],0,768);if(co==CO_GRIT||co==CO_KINDLE){unsigned off=co==CO_GRIT?0:0x90;if(port_lz77(tag_head_resource+off,sizeof(tag_head_resource)-off,transition_caps[side],768,&n,&used))return -1;}
 }
 const u8 *back=tag_union_resource;unsigned size=sizeof(tag_union_resource),mo=0x2b4c,po=0x3214;int a=gCoTable[present_co].nation==NATION_BLACK_HOLE,b=gCoTable[transition_partner].nation==NATION_BLACK_HOLE;
 if(a&&b){back=tag_black_resource;size=sizeof(tag_black_resource);mo=0x245c;po=0x2a00;}else if(a||b){back=tag_mix_resource;size=sizeof(tag_mix_resource);mo=0x2b48;po=0x31d4;}
 if(transition_bg_load(&transition_bg[0],back,size,0,mo,po,64,32,64,4)||transition_bg_load(&transition_bg[1],tag_frame_resource,sizeof(tag_frame_resource),0x380,0x2628,0x2c60,32,32,32,4)||transition_bg_load(&transition_bg[2],tag_frame_resource,sizeof(tag_frame_resource),0x2b10,0x2b54,0x2c60,32,32,32,4)||transition_bg_load(&transition_bg[3],tag_change_resource,sizeof(tag_change_resource),0,0x28f0,0x2cd0,96,32,32,4)||transition_bg_load(&transition_bg[4],tag_change_resource,sizeof(tag_change_resource),0,0x24dc,0x2cd0,96,32,32,4)||transition_bg_load(&transition_bg[5],tag_thunder_resource,sizeof(tag_thunder_resource),0,0x2254,0x280c,32,32,32,4)||transition_bg_load(&transition_bg[6],tag_thunder_resource,sizeof(tag_thunder_resource),0,0x252c,0x282c,32,32,32,4))return -1;
 if(port_lz77(tag_frame_resource,sizeof(tag_frame_resource),transition_gauge,sizeof(transition_gauge),&n,&used))return -1;
 transition_gauge_size=n;
 if(port_lz77(tag_thunder_resource+0x284c,sizeof(tag_thunder_resource)-0x284c,transition_spark_tiles,sizeof(transition_spark_tiles),&n,&used)||n!=sizeof(transition_spark_tiles))return -1;
 /* Retail RNG recurrence on a private copy: do not change battle RNG. */
 u32 spark_seed=gRngState;
 for(unsigned wave=0;wave<3;++wave)for(unsigned b=0;b<2;++b)for(unsigned i=0;i<36;++i){u32 factor=spark_seed*4+2;spark_seed=(factor*(factor+1))>>2;transition_spark_styles[wave][b][i]=spark_seed&15;}
 transition_total=114+80+16+Co_GetTagFirepower(present_co,transition_partner)+16+present_count*4+8+60+2+26+32+16;
 return 0;
}
static int transition_super(u32 *pixels,unsigned frame){
 unsigned f=frame;int brightness=0;PresentBg *banner=&transition_bg[0];
 if(f<96){int sy;
  transition_map(pixels);
  if(f<48)sy=Math_Ease(1,204,-52,f+1,48);
  else {unsigned t=f-48;int bounce=0;if(t<4)bounce=Math_Ease(0,0,8,t,4);else if(t<8)bounce=Math_Ease(0,8,0,t-4,4);else if(t<10)bounce=Math_Ease(0,0,4,t-8,2);else if(t<12)bounce=Math_Ease(0,4,0,t-10,2);else if(t<13)bounce=2;sy=-52+bounce;}
  if(transition_background(banner,0,(unsigned)sy,transition_layer))return -1;
  transition_overlay(pixels,16,0);
  if(f>=48){const u8 *cells=transition_cells(power_break_resource+0x86c,0x74,0,f-48);if(cells)for(unsigned i=0;i<5;++i){transition_piece(pixels,transition_edge,transition_edge_size,present_palette,cells,0,i*64+24,36,0,1);transition_piece(pixels,transition_edge,transition_edge_size,present_palette,cells,0,i*64+24,140,0,0);}}
  if(f>=64){transition_brightness(pixels,Math_Ease(4,0,16,f-63,32));}
  return 1;
 }
 f-=96;
 if(transition_background(&transition_bg[3],f<80?(unsigned)Math_Ease(4,64,0,f<32?f:32,32):0,0,pixels))return -1;
 if(port_text_bg(present_tiles,sizeof(present_tiles),present_map,sizeof(present_map),present_palette,32,4,32,32,f*24,0,transition_layer))return -1;
 transition_overlay(pixels,f<32?16:8,f<32?0:8);
 if(transition_background(&transition_bg[1],f*12,0,transition_layer))return -1;
 transition_overlay(pixels,16,0);
 int slide=f<32?128:f<80?Math_Ease(4,128,0,f-31,48):0;
 piece(pixels,present_portrait,present_portrait_size,port_co_palettes[present_co],power_portrait_oam,0,184-slide,128);
 if(f<32)brightness=Math_Ease(4,16,0,f+1,32);
 unsigned letters_at=32+48+16,flash_at=letters_at+present_length+60+8;
 if(f>=letters_at){unsigned lf=f-letters_at;transition_letters(pixels,lf,3,80,0,lf>=present_length);}
 if(f>=flash_at){unsigned a=f-flash_at,alpha=a<16?a+1:16;int white=0;
  if(!a)port_unit_audio_effect(188);
  if(transition_background(&transition_bg[2],0,0,transition_layer))return -1;
  if(a>=16){static const u8 levels[]={1,2,3,4,5,7,9,11,13,16};white=levels[a-16<10?a-16:9];transition_brightness(transition_layer,white);}
  transition_overlay(pixels,alpha,16-alpha);
  if(a>=26){brightness=16;if(a>=42){transition_map(pixels);brightness=Math_Ease(4,16,0,a-41,16);}}
 }
 if(brightness){transition_brightness(pixels,brightness);}
 return 1;
}
static void transition_tag_side(u32 *pixels,unsigned side,int x,int y,int upper,int mirror){
 const u8 *pal=port_co_palettes[side?transition_partner:present_co],*top=side?transition_partner_picture:present_portrait;unsigned ts=side?transition_partner_size:present_portrait_size;
 if(!transition_dual){
  /* Fit both original pieces in one viewport; retain the original virtual seam. */
  transition_piece_scaled(pixels,top,ts,pal,power_portrait_oam,0,x,(y-32)*112/256-12,mirror,0,112);
  transition_piece_scaled(pixels,transition_lower[side],transition_lower_size[side],pal,tag_lower_oam,0,x,(y+160)*112/256-12,mirror,0,112);
  transition_piece_scaled(pixels,transition_caps[side],768,pal,tag_cap_oam,0,x+(mirror?10:-10),(y-192)*112/256-12,mirror,0,112);return;
 }
 /* The window stacks screens without the DS hinge: sample a continuous
  * 192-line viewport instead of dropping the original 64 virtual lines. */
 int screen_origin=upper?0:192,anchor=y-32-screen_origin;
 transition_piece(pixels,top,ts,pal,power_portrait_oam,0,x,anchor,mirror,0);
 transition_piece(pixels,transition_lower[side],transition_lower_size[side],pal,tag_lower_oam,0,x,y+160-screen_origin,mirror,0);
 if(upper)transition_piece(pixels,transition_caps[side],768,pal,tag_cap_oam,0,x+(mirror?24:-24),y-192,mirror,0);
}
/* Diagnostic: the lower viewport must be the next 192 rows of the same
 * source portrait groups, with neither a missing strip nor a repeated strip. */
int port_power_tag_continuity_check(void){
 static u32 actual[256*192],expected[256*192];int saved=transition_dual;transition_dual=1;
 for(unsigned side=0;side<2;++side){int x=side?192:64,mirror=!side;const u8 *pal=port_co_palettes[side?transition_partner:present_co],*top=side?transition_partner_picture:present_portrait;unsigned size=side?transition_partner_size:present_portrait_size;
  memset(actual,0,sizeof(actual));memset(expected,0,sizeof(expected));
  transition_tag_side(actual,side,x,224,0,mirror);
  transition_piece(expected,top,size,pal,power_portrait_oam,0,x,0,mirror,0);
  transition_piece(expected,transition_lower[side],transition_lower_size[side],pal,tag_lower_oam,0,x,192,mirror,0);
  if(memcmp(actual,expected,sizeof(actual))){transition_dual=saved;return 0;}
 }transition_dual=saved;return 1;
}
static void transition_tag_gauge(u32 *pixels,unsigned value,int y){
 unsigned palette=value<60?0:value<80?1:value<100?2:3;const u8 *pal=tag_frame_resource+0x2e0+palette*32;u8 cycle_pal[32];
 memcpy(cycle_pal,tag_frame_resource+0x2e0,32);cycle_pal[12]=tag_frame_resource[0x360+((transition_last_frame>>2)&15)*2];cycle_pal[13]=tag_frame_resource[0x361+((transition_last_frame>>2)&15)*2];
 piece(pixels,transition_gauge,transition_gauge_size,pal,tag_cap_oam,82,34,y);
 for(unsigned i=0,v=value;i<3;++i,v/=10)piece(pixels,transition_gauge,transition_gauge_size,cycle_pal,tag_digit_oam,42+(v%10)*4,57-i*12,y+12);
 piece(pixels,transition_gauge,transition_gauge_size,cycle_pal,tag_bar_oam,value>=5?10:value*2,86,y+16);
 for(unsigned i=0;i<15;++i){unsigned fill=value>5+i*8?value-(5+i*8):0;if(fill>8)fill=8;piece(pixels,transition_gauge,transition_gauge_size,cycle_pal,tag_bar_oam,12+fill*2,94+i*8,y+16);}
 piece(pixels,transition_gauge,transition_gauge_size,cycle_pal,tag_bar_oam,30+(value>=130?10:value>=126?(value-126)*2:0),214,y+16);
}
/* SparkBurst_Update: original directions, staggered styles and sprite frames. */
static void transition_tag_sparks(u32 *pixels,unsigned wave,unsigned age){
 static const signed char offsets[72]={60,5,58,16,54,25,49,34,42,42,34,49,25,54,16,58,5,60,-5,60,-16,58,-25,54,-34,49,-42,42,-49,34,-54,25,-58,16,-60,5,-60,-5,-58,-16,-54,-25,-49,-34,-42,-42,-34,-49,-25,-54,-16,-58,-5,-60,5,-60,16,-58,25,-54,34,-49,42,-42,49,-34,54,-25,58,-16,60,-5};
 static const unsigned durations[4]={32,16,24,8};
 static const int centres[2][2][2]={{{42,146},{172,112}},{{40,48},{158,86}}};
 unsigned middle=wave==1;
 if(age>32)return;
 for(unsigned b=0;b<2;++b)for(unsigned i=0;i<36;++i){unsigned delay=(!middle && b==0)?3:0;if(age<delay)continue;unsigned style=transition_spark_styles[wave][b][i],t=age-delay+2*(style>>2),duration=durations[style&3];if(t>duration)continue;
  int x=centres[middle][b][0]+Math_Ease(4,0,offsets[2*i],t,duration),y=centres[middle][b][1]+Math_Ease(4,0,offsets[2*i+1],t,duration);
  unsigned cell=(unsigned)Math_Ease(4,0,5,t,duration);
  transition_piece(pixels,transition_spark_tiles,sizeof(transition_spark_tiles),tag_thunder_resource+0x28a8,tag_bar_oam,cell*2,x,y,0,0);
 }
}
static int transition_tag(u32 *pixels,unsigned frame,int upper){
 unsigned target=Co_GetTagFirepower(present_co,transition_partner),side_length=80+16+target+16,letters_at=114+side_length,pop_length=present_count*4+8,flash_at=letters_at+pop_length+60+2;
 int screen_y=upper?0:192;
 /* Retail has two 36-frame lightning fades, one 10-frame alternate
  * map fade and a 32-frame fade of both screens to white. */
 if(frame<114){transition_map_screen(pixels,upper);
  if(!upper){
   unsigned shade=(unsigned)Math_Ease(0,31,15,frame<32?frame:32,32);
   for(unsigned i=0;i<256*192;++i){u32 c=pixels[i];pixels[i]=0xff000000|(((c>>16&255)*shade/31)<<16)|(((c>>8&255)*shade/31)<<8)|((c&255)*shade/31);}
   if(frame<82){unsigned middle=frame>=36&&frame<46,local=frame<36?frame:middle?frame-36:frame-46,duration=middle?10:36;
    if(transition_background(&transition_bg[middle?6:5],0,0,transition_layer))return -1;
    transition_overlay(pixels,Math_Ease(1,16,0,local+1,duration),16);
   }
   if(frame<36)transition_tag_sparks(pixels,0,frame);
   if(frame>=36)transition_tag_sparks(pixels,1,frame-36);
   if(frame>=46)transition_tag_sparks(pixels,2,frame-46);
   if(frame==0||frame==36||frame==46)port_unit_audio_effect(234);
  }
  if(frame>=82)transition_brightness(pixels,Math_Ease(4,0,16,frame-81,32));
  return 1;
 }
 unsigned f=frame-114;int sy=f<128?Math_Ease(0,-32,0,f,128):0;
 if(transition_background(&transition_bg[0],0,screen_y+sy,pixels))return -1;
 if(f>=128){unsigned age=f-128;
  if(transition_background(&transition_bg[1],0,(age+1)*12+screen_y,transition_frame_layer))return -1;
  if(transition_background(&transition_bg[2],0,(age+1)*24+screen_y,transition_layer))return -1;
 }
 int offset=f<128?Math_Ease(4,-96,0,f,128):0;
 int apart=frame>=flash_at?Math_Ease(1,0,128,frame-flash_at<32?frame-flash_at:32,32):0;
 memset(transition_obj_layer,0,sizeof(transition_obj_layer));
 transition_tag_side(transition_obj_layer,0,64-apart,224+offset,upper,1);transition_tag_side(transition_obj_layer,1,192+apart,224-offset,upper,0);
 if(f>=128){unsigned age=f-128,alpha=age?Math_Ease(4,2,14,age>32?31:age-1,31):1;
  unsigned bottom=age?Math_Ease(4,16,4,age>32?31:age-1,31):16;
  /* Original priorities: BG1, OBJ, BG2, BG3. Only BG3 is a blend bottom.
   * An intervening OBJ/BG2 pixel prevents BG1 from blending through it. */
  for(unsigned i=0;i<256*192;++i){u32 bg1=transition_layer[i],bg2=transition_frame_layer[i],obj=transition_obj_layer[i];
   pixels[i]=port_power_tag_pixel(pixels[i],bg2,obj,bg1,alpha,bottom);
  }
 }else for(unsigned i=0;i<256*192;++i)if(transition_obj_layer[i])pixels[i]=transition_obj_layer[i];
 /* Retail setup leaves BG0 disabled during the CO slide-in. */
 if(f<32)transition_brightness(pixels,Math_Ease(4,16,0,f+1,32));
 if(!upper && f>=80){unsigned age=f-80,value=age<16?0:age-16;if(value>target)value=target;int base_y=transition_dual?140:160;int yy=age<16?base_y+Math_Ease(4,120,0,age,16):base_y;
  transition_tag_gauge(pixels,value,yy);if(age==16)port_unit_audio_effect(235);if(age>=16 && value<target && !(value&1))port_unit_audio_effect(236);}
 if(!upper && frame>=letters_at)transition_letters(pixels,frame-letters_at,4,48,0,frame>=letters_at+pop_length);
 if(frame>=flash_at){unsigned age=frame-flash_at,alpha=age<16?age+1:16;
  if(transition_background(&transition_bg[upper?4:3],0,0,transition_layer))return -1;
  if(age>=16){static const u8 levels[]={1,2,3,4,5,7,9,11,13,16};transition_brightness(transition_layer,levels[age-16<10?age-16:9]);}
  transition_overlay(pixels,alpha,16-alpha);if(!upper && !age)port_unit_audio_effect(189);
  if(age>=26)transition_brightness(pixels,Math_Ease(4,0,16,age-26<32?age-26:32,32));
  if(age>=58){transition_map_screen(pixels,upper);transition_brightness(pixels,Math_Ease(4,16,0,age-58<16?age-58:16,16));}
 }
 return 1;
}
