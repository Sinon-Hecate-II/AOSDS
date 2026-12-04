/* Native raster transport of the original title-call resources and curves. */
#include "game/affine_params.h"
static unsigned campaign_entry_age,campaign_entry_wiping;
enum {CAMPAIGN_ENTRY_NUMBER=116,CAMPAIGN_ENTRY_HOLD_END=532,CAMPAIGN_ENTRY_WIPE_SPEED=30};
static void campaign_entry_begin(void){campaign_entry_age=campaign_entry_wiping=campaign_wipe=0;}
static void campaign_entry_tick(void){
 ++campaign_entry_age;
 if(!campaign_entry_wiping && campaign_entry_age>=CAMPAIGN_ENTRY_HOLD_END)campaign_entry_wiping=1;
 if(campaign_entry_wiping){campaign_wipe+=CAMPAIGN_ENTRY_WIPE_SPEED;if(campaign_wipe>CAMPAIGN_WIPE_END)campaign_wipe=CAMPAIGN_WIPE_END;}
}
static u32 entry_mix(u32 a,u32 b,unsigned eva,unsigned evb){
 unsigned r=((a>>16&255)*eva+(b>>16&255)*evb)/16,g=((a>>8&255)*eva+(b>>8&255)*evb)/16,v=((a&255)*eva+(b&255)*evb)/16;
 return 0xff000000|((r>255?255:r)<<16)|((g>255?255:g)<<8)|(v>255?255:v);
}
static void entry_cells(u32 *p,const u8 *tiles,unsigned size,const u8 *palette,const u8 *cells,unsigned base,int x,int y,unsigned scale_x,unsigned scale_y,int twice){
 static const u8 widths[3][4]={{8,16,32,64},{16,32,32,64},{8,8,16,32}},heights[3][4]={{8,16,32,64},{8,8,16,32},{16,32,32,64}};
 unsigned count=cells[0]|cells[1]<<8;if(!scale_x || !scale_y)return;
 for(unsigned i=0;i<count;++i){const u8 *c=cells+2+i*6;unsigned a=c[0]|c[1]<<8,b=c[2]|c[3]<<8,shape=a>>14,sz=b>>14,tile=(c[4]|c[5]<<8)&1023;if(shape>2)continue;
  unsigned w=widths[shape][sz],h=heights[shape][sz],bw=twice?w*2:w,bh=twice?h*2:h;int ox=b&511,oy=a&255;if(ox>=256)ox-=512;if(oy>=128)oy-=256;
  for(unsigned dy=0;dy<bh;++dy)for(unsigned dx=0;dx<bw;++dx){int sx=(((65536/(int)scale_x)*((int)dx-(int)bw/2))>>8)+(int)w/2,sy=(((65536/(int)scale_y)*((int)dy-(int)bh/2))>>8)+(int)h/2,px=x+ox+(int)dx,py=y+oy+(int)dy;
   if(sx<0 || sy<0 || sx>=(int)w || sy>=(int)h || px<0 || py<0 || px>=256 || py>=192)continue;
   if(b&0x1000)sx=w-1-sx;
   if(b&0x2000)sy=h-1-sy;
   unsigned at=(base+tile+(unsigned)sy/8*(w/8)+(unsigned)sx/8)*32+((unsigned)sy&7)*4+((unsigned)sx&7)/2;
   if(at>=size){port_task_fault("campaign title sprite outside OBJ");return;}unsigned ink=tiles[at]>>((sx&1)*4)&15;if(ink)p[py*256+px]=colour(palette,ink);
  }
 }
}
static int entry_walls(u32 *p,int top){
 const u8 *t1=top?entry_wall1_tiles1:entry_wall2_tiles1,*t2=top?entry_wall1_tiles2:entry_wall2_tiles2,*m1=top?entry_wall1_map1:entry_wall2_map1,*m2=top?entry_wall1_map2:entry_wall2_map2,*pal=top?entry_wall1_palette:entry_wall2_palette;
 unsigned scroll=(136-campaign_entry_age/4)&511;
 if(port_text_bg(t2,16384,m2,4096,pal,512,4,64,32,scroll,0,p) || port_text_bg(t1,24576,m1,4096,pal,512,4,64,32,scroll,0,campaign_overlay))return -1;
 for(unsigned i=0;i<256*192;++i){if(campaign_overlay[i])p[i]=campaign_overlay[i];if(!p[i])p[i]=colour(pal,0);}
 return 0;
}
static void entry_ring(u32 *p,int top){
 unsigned t=campaign_entry_age;if(t>120)return;
 AffineParams params={.srcX=256,.srcY=256,.centerX=128,.centerY=top?192:0,.scaleX=(s16)Math_Ease(4,192,256,t,120),.scaleY=(s16)Math_Ease(4,192,256,t,120),.angle=(u16)Math_Ease(4,384,256,t,120)};BgAffine matrix;BgAffine_FromParams(&params,&matrix);
 unsigned eva=t<32?16:(unsigned)Math_Ease(4,16,0,t-32,88);
 for(int y=0;y<192;++y)for(int x=0;x<256;++x){unsigned sx=((matrix.x+matrix.pa*x+matrix.pb*y)>>8)&511,sy=((matrix.y+matrix.pc*x+matrix.pd*y)>>8)&511,tile=entry_ring_map[(sy/8)*64+sx/8],ink=entry_ring_tiles[tile*64+(sy&7)*8+(sx&7)];if(ink)p[y*256+x]=entry_mix(colour(entry_ring_palette,ink),p[y*256+x],eva,16-eva);}
}
static unsigned entry_digit_width(unsigned d){return d==1?6:d==4?14:12;}
static void entry_title(u32 *p,unsigned n){
 if(n<4)return;
 unsigned scale=n<20?(unsigned)Math_Ease(0,2,256,n-4,16):256,number=campaign_display_number(),width=106+entry_digit_width(number%10)+(number>=10?entry_digit_width(number/10)+1:0);int x=(256-(int)width)/2;
 entry_cells(p,entry_obj,sizeof(entry_obj),entry_obj_palette,entry_label_cells,0,x,76,256,scale,0);x+=106;
 if(number>=10){entry_cells(p,entry_obj,sizeof(entry_obj),entry_obj_palette,entry_digit_cells,24+(number/10)*4,x,76,256,scale,0);x+=(int)entry_digit_width(number/10)+1;}
 entry_cells(p,entry_obj,sizeof(entry_obj),entry_obj_palette,entry_digit_cells,24+(number%10)*4,x,76,256,scale,0);
 const u8 *name=Text_Get(campaign_front_missions[campaign_mission].name);unsigned indices[64],count=0,total=0;
 for(;*name && count<64;++name){unsigned j=0;while(entry_glyphs[j].ch && entry_glyphs[j].ch!=*name)++j;indices[count++]=j;total+=entry_glyphs[j].width;}
 x=(256-(int)total)/2;
 for(unsigned i=0;i<count;++i){unsigned j=indices[i],w=entry_glyphs[j].width;entry_cells(p,entry_glyphs[j].tiles,512,entry_font_palette,entry_square_cells,0,x-(32-(int)w)/2,96,256,scale,0);x+=(int)w;}
}
static int campaign_entry_draw(u32 *p,int top){
 if(entry_walls(p,top))return -1;
 entry_ring(p,top);
 unsigned t=campaign_entry_age;
 if(top && t>=32){static const int xs[]={8,40,72,96,120,159,191,223};unsigned f=t-32;
  for(unsigned i=0;i<8;++i)if(f>=i*4){unsigned sx=f<i*4+20?(unsigned)Math_Ease(0,2,256,f-i*4,20):256;entry_cells(p,entry_sub_obj,sizeof(entry_sub_obj),entry_obj_palette,entry_letter_cells,i*32,xs[i],64,sx,256,0);}
 }
 if(!top && t>=CAMPAIGN_ENTRY_NUMBER){unsigned n=t-CAMPAIGN_ENTRY_NUMBER;
  if(n && n<=64){int slide=Math_Ease(4,184,-184,n,64);unsigned eva=n<8?(unsigned)Math_Ease(1,1,16,n,8):(unsigned)Math_Ease(4,16,1,n-8,56);
   if(port_text_bg(entry_flash_tiles,sizeof(entry_flash_tiles),entry_flash_map,sizeof(entry_flash_map),entry_flash_palette,sizeof(entry_flash_palette),4,64,32,(unsigned)(slide-8)&511,0,campaign_overlay))return -1;
   for(unsigned i=0;i<256*192;++i)if(campaign_overlay[i])p[i]=entry_mix(campaign_overlay[i],p[i],eva,16);
   entry_cells(p,entry_obj,sizeof(entry_obj),entry_obj_palette,entry_square_cells,64,slide+112,80,256,256,0);
   if(n>=8 && n<=40){unsigned scale=(unsigned)Math_Ease(4,2,512,n-8,32);entry_cells(p,entry_obj,sizeof(entry_obj),entry_obj_palette,entry_zoom_cells,80,64,32,scale,scale,1);}
  }
  entry_title(p,n);
 }
 if(t<32){unsigned gain=t>>1;for(unsigned i=0;i<256*192;++i)p[i]=entry_mix(p[i],0xff000000,gain,0);}
 if(campaign_entry_wiping)campaign_wipe_draw(p);
 return 0;
}
void port_front_draw_dialogue_frame(u32 *p,int window_y){
 if(!map_wall.ts && map_skin_load())return;
 for(unsigned y=0;y<48;++y)for(unsigned x=0;x<256;++x){unsigned e=campaign_dialogue_frame[(y/8)*32+x/8],sx=e&0x400?7-(x&7):x&7,sy=e&0x800?7-(y&7):y&7,at=(e&1023)*32+sy*4+sx/2,ink=map_frame_tiles[at]>>((sx&1)*4)&15;p[(y+(unsigned)window_y)*256+x]=colour(ui_palette,ink);}
}
unsigned port_front_campaign_entry_age(void){return campaign_entry_age;}
unsigned port_front_campaign_wipe(void){return campaign_wipe;}
