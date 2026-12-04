/* Retail overlay 5 state viewer, data_ov005_0236a74c. Read only: never
 * changes selected wallpaper, purchase flags or progress records. */
static const u8 gallery_wallpapers[28]={0,20,21,2,3,5,1,16,22,17,6,4,23,18,9,10,24,19,8,7,12,14,25,11,26,13,27,15};
static const u8 gallery_pictures[10][3]={{0x1c,0x1d,0x1e},{0x1f,0x20,0x21},{0x22,0x23,0x26},{0x24,0x25,0x26},{0x27,0x28,0x29},{0x2a,0x2b,0x2c},{0x2d,0x2e,0x2f},{0x30,0x31,0x32},{0x33,0x34,0x35},{0x36,0x37,0x38}};
static const unsigned gallery_rank_flags[]={61,62,34};
static const unsigned gallery_rank_offsets[3][3]={{0x49cc,0x9a14,0xa0d0},{0x3a8c,0x7864,0x7edc},{0x3c40,0x84b0,0x8b68}};
static FrontBg gallery_bg,gallery_candidate;
static u8 gallery_digits[3072],gallery_digit_palette[32],gallery_digit_cells[236];
static unsigned gallery_page,gallery_scroll,gallery_pending,gallery_fade;
static int gallery_locked,gallery_info,gallery_touch_pan;
static int gallery_unpack(const char *path,u8 *dest,size_t cap,size_t *written){
 u8 *data=NULL;size_t size=0,used;int result=read_file(path,&data,&size);
 if(!result)result=port_lz77(data,size,dest,cap,written,&used);
 free(data);return result;
}
static int gallery_picture(FrontBg *bg,unsigned tile,unsigned map,unsigned pal,unsigned ps){
 char path[32];size_t n;memset(bg,0,sizeof(*bg));bg->bpp=4;bg->width=32;bg->height=32;bg->ps=ps;
 snprintf(path,sizeof(path),"rikiishi/%03x",tile);if(gallery_unpack(path,bg->tiles,sizeof(bg->tiles),&bg->ts))return -1;
 snprintf(path,sizeof(path),"rikiishi/%03x",map);if(gallery_unpack(path,bg->map,sizeof(bg->map),&n)||n!=2048)return -1;
 snprintf(path,sizeof(path),"rikiishi/%03x",pal);u8 *data=NULL;size_t size=0;if(read_file(path,&data,&size))return -1;
 if(size<ps){free(data);return -1;}memcpy(bg->palette,data,ps);free(data);return 0;
}
static int gallery_rank(FrontBg *bg,unsigned i){
 char path[64];u8 *data=NULL;size_t size=0,n,used;const unsigned *o=gallery_rank_offsets[i];
 snprintf(path,sizeof(path),"ohashi/res_totalrank_wall%u",i+1);if(read_file(path,&data,&size))return -1;
 memset(bg,0,sizeof(*bg));bg->bpp=4;bg->width=32;bg->height=32;bg->ps=320;
 int bad=size<o[2]+320 || port_lz77(data+o[0],size-o[0],bg->tiles,sizeof(bg->tiles),&bg->ts,&used) || port_lz77(data+o[1],size-o[1],bg->map,sizeof(bg->map),&n,&used) || n!=1536;
 if(!bad)memcpy(bg->palette,data+o[2],320);free(data);return bad?-1:0;
}
static int gallery_load(unsigned page){
 int locked=0,rc;FrontBg *bg=&gallery_candidate;
 if(page>=41)return -1;
 if(page<28){rc=wallpaper_read(gallery_wallpapers[page],bg);bg->height=32;}
 else if(page<38){const u8 *p=gallery_pictures[page-28];rc=gallery_picture(bg,p[0],p[1],p[2],page==28?256:320);}
 else {unsigned i=page-38;locked=!GameFlag_IsSet(gallery_rank_flags[i]);rc=locked?gallery_picture(bg,0x52,i==2?0x54:0x53,0x51,32):gallery_rank(bg,i);}
 if(rc)return -1;
 gallery_bg=*bg;gallery_page=page;gallery_locked=locked;gallery_scroll=0;gallery_info=0;gallery_touch_pan=0;return 0;
}
static int gallery_open(void){
 if(!GameFlag_IsSet(37))return -1;
 if(load("rikiishi/04f",gallery_digits,sizeof(gallery_digits),1)||load("rikiishi/050",gallery_digit_cells,sizeof(gallery_digit_cells),0)||load("rikiishi/051",gallery_digit_palette,sizeof(gallery_digit_palette),0)||gallery_load(0))return -1;
 gallery_fade=0;gallery_pending=0;screen=PORT_FRONT_GALLERY;return 0;
}
static void gallery_sound(u32 id){void Sound_PlaySe(u32);Sound_PlaySe(id);}
static void gallery_leave(void){gallery_fade=0;gallery_info=0;gallery_touch_pan=0;screen=PORT_FRONT_MODES;build_page(6);}
static void gallery_step(int right){if(gallery_fade)return;gallery_pending=(gallery_page+(right?1:40))%41;gallery_fade=32;gallery_sound(0x10002);}
static void gallery_pan(int right){unsigned max=gallery_page<28?64:0;if(right&&gallery_scroll<max)++gallery_scroll;else if(!right&&gallery_scroll)--gallery_scroll;}
static void gallery_toggle_info(void){if(!gallery_locked&&!gallery_fade){gallery_info=1;gallery_sound(0x10006);}}
static void gallery_back(void){if(gallery_fade)return;gallery_sound(0x10009);if(gallery_info){gallery_info=0;gallery_touch_pan=0;}else gallery_leave();}
static void gallery_keys(unsigned pressed,unsigned held){
 if(gallery_fade)return;
 if(pressed&PAD_BUTTON_B){gallery_back();return;}
 if(gallery_info){if(held&PAD_KEY_LEFT)gallery_pan(0);else if(held&PAD_KEY_RIGHT)gallery_pan(1);else if(gallery_touch_pan)gallery_pan(gallery_touch_pan>0);return;}
 if(pressed&PAD_BUTTON_R){gallery_toggle_info();return;}
 if(pressed&PAD_KEY_LEFT)gallery_step(0);else if(pressed&PAD_KEY_RIGHT)gallery_step(1);
}
static void gallery_click(int x,int y){
 if(gallery_fade)return;
 if(x>=224&&y>=160){gallery_back();return;}
 if(gallery_info){if(y>=88&&y<104){if(x<16)gallery_pan(0);else if(x>=240)gallery_pan(1);}return;}
 if(x>=224&&y>=128){gallery_toggle_info();return;}
 if(y>=88&&y<120){if(x>=4&&x<36)gallery_step(0);else if(x>=224)gallery_step(1);}
}
static void gallery_pointer(const PortPointerEvent *event){
 if(event->phase==PORT_POINTER_RELEASE||event->phase==PORT_POINTER_CANCEL){gallery_touch_pan=0;return;}
 if(gallery_info&&event->y>=88&&event->y<104){gallery_touch_pan=event->x>=240?1:event->x>=0&&event->x<16?-1:0;return;}
 gallery_touch_pan=0;if(event->phase==PORT_POINTER_PRESS)gallery_click(event->x,event->y);
}
static void gallery_digit(u32 *p,unsigned digit,int x,int y){
 /* 050 has cell list offsets relative to its first table (offset 4). */
 unsigned off=4+gallery_digit_cells[4+digit*2]+256u*gallery_digit_cells[5+digit*2];
 if(off+2>sizeof(gallery_digit_cells))return;
 unsigned count=gallery_digit_cells[off]+256u*gallery_digit_cells[off+1];
 if(digit==0&&count==2){u8 first[8];memcpy(first,gallery_digit_cells+off,8);first[0]=1;campaign_cells(p,gallery_digits,sizeof(gallery_digits),gallery_digit_palette,first,0,x,y,256,0);return;}
 if(count<=2&&off+2+count*6<=sizeof(gallery_digit_cells))campaign_cells(p,gallery_digits,sizeof(gallery_digits),gallery_digit_palette,gallery_digit_cells+off,0,x,y,256,0);
}
static int gallery_draw(u32 *p,int upper){
 if(!upper&&gallery_fade){--gallery_fade;if(gallery_fade==16&&gallery_load(gallery_pending)){port_diagnostic("Gallery page unavailable: %u",gallery_pending+1);}}
 unsigned sy=(gallery_page>=29&&gallery_page<38)?228:0;
 if(gallery_locked&&!upper)memset(p,0,256*192*sizeof(*p));
 else if(port_text_bg(gallery_bg.tiles,gallery_bg.ts,gallery_bg.map,sizeof(gallery_bg.map),gallery_bg.palette,gallery_bg.ps,gallery_bg.bpp,gallery_bg.width,gallery_bg.height,gallery_scroll,sy,p))return -1;
 unsigned dark=upper?0:8;if(gallery_fade){unsigned f=gallery_fade>16?32-gallery_fade:gallery_fade;dark+=(16-dark)*f/16;}
 for(unsigned i=0;i<256*192;++i){u32 c=p[i]?p[i]:0xff000000;unsigned r=(c>>16&255)*(16-dark)/16,g=(c>>8&255)*(16-dark)/16,b=(c&255)*(16-dark)/16;p[i]=0xff000000|(r<<16)|(g<<8)|b;}
 if(!upper){
  if(!gallery_info){mode_heading(p,0x7d00001b);unsigned n=gallery_page+1,t=n/10;gallery_digit(p,10,96,64);gallery_digit(p,t,138,64);gallery_digit(p,n%10,138+(t==1?8:14),64);
   sprite(p,4,88,32,32,map_tp3+2560,common_palette);sprite(p,224,88,32,32,map_tp3+3072,common_palette);
   if(!gallery_locked)sprite(p,224,128,32,32,tp_icons,common_palette);
  }else {if(gallery_scroll)sprite(p,0,88,16,16,tp_icons2+1792,common_palette);if(gallery_page<28&&gallery_scroll<64)sprite(p,240,88,16,16,tp_icons2+1920,common_palette);}
  back_button(p);
 }
 return 0;
}
unsigned port_front_gallery_page(void){return gallery_page+1;}
unsigned port_front_gallery_scroll(void){return gallery_scroll;}
int port_front_gallery_info(void){return gallery_info;}
int port_front_gallery_locked(void){return gallery_locked;}
