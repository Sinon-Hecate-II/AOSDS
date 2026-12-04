/* Sound Room: original ov005 catalogue, host input and audio adapter. */
static const u8 sound_sequences[]={5,24,15,12,0,2,1,18,14,10,37,16,17,30,40,3,4,13,34,19,11,8,9,36,39,27,38,61,62,63,64,65,41,66,7,51,6,43,25,22,26,23,53,33,52,58,59,60,44,45,20,21,42,49,29,28,31,32,46,47,54,48,50,35,56,57,0};
static const u8 sound_cos[]={20,21,1,16,2,3,5,4,6,17,22,9,10,18,23,7,8,19,24,26,13,27,15,12,14,25,11,128,129,131,130,132,133,133,133,133,133,133,133,132,133,132,133,133,133,133,132,132,133,133,133,133,133,133,133,132,133,132,133,132,133,8,133,11,133,22,133};
/* Original ov005 group pointer order (0x0236af24), not the army menu order.
 * 0x85 includes the four Allied Nations, not Black Hole. The retail picker
 * rolls only when selecting a cell, not continuously while a track plays. */
static const u8 sound_groups[6][20]={
 {7,20,21,1,2,3,5,16},{4,4,6,17,22},{4,9,10,18,23},
 {4,7,8,19,24},{8,26,13,27,15,12,14,25,11},
 {19,20,21,1,2,3,5,16,4,6,17,22,9,10,18,23,7,8,19,24}
};
static unsigned sound_selected,sound_co,sound_display_co,sound_slide,sound_page_row;
static u32 sound_requested=UINT32_MAX,sound_pending=UINT32_MAX;
static unsigned sound_change,sound_exit;static u8 sound_levels[16];static u16 sound_mask;
void port_front_sound_channels(uint16_t mask,const uint8_t levels[16]){sound_mask=mask;memcpy(sound_levels,levels,sizeof(sound_levels));}
static u8 sound_layer[2048],sound_speaker[1024],sound_speaker_pal[32],sound_buttons[1024],sound_title_bar[3072],sound_bar_pal[32],sound_meter_tiles[512],sound_meter_pal[32];static int sound_ready;
/* A shared portrait cache for the two non-battle rooms. */
static u8 extra_co_body[16384];static unsigned extra_co_body_key,extra_co_body_size;
static void extra_co_portrait_at_flip(u32 *p,unsigned co,unsigned picture,unsigned palette,int x,int y,int flip){
 if(!co||co>=CO_COUNT||picture>1||palette>7)return;
 unsigned key=co*2+picture+1;
 if(extra_co_body_key!=key){char path[64];u8 *data=NULL;size_t n,written,used;snprintf(path,sizeof(path),"syogun/%s",co_info_body_files[co][picture]);extra_co_body_size=0;extra_co_body_key=0;
 if(!read_file(path,&data,&n)){if(!port_lz77(data,n,extra_co_body,sizeof(extra_co_body),&written,&used)){extra_co_body_size=(unsigned)written;extra_co_body_key=key;}free(data);}}
 if(extra_co_body_size)campaign_cells(p,extra_co_body,extra_co_body_size,port_co_mood_palettes[co][palette],co_info_body_oam,0,x,y,256,flip);
}
static void extra_co_portrait_at(u32 *p,unsigned co,unsigned picture,unsigned palette,int x,int y){extra_co_portrait_at_flip(p,co,picture,palette,x,y,0);}
static void extra_co_portrait(u32 *p,unsigned co,unsigned picture,unsigned palette,int y){extra_co_portrait_at(p,co,picture,palette,200,y);}
static void extra_help(u32 *p,const char *s){shop_box(p,0,176,256,16,0xff000000);unsigned n=(unsigned)strlen(s);port_ui_text(p,n<40?128-(int)n*3:4,179,s,0xffffffff);}
static void extra_bar(u32 *p,int x,int y,int w,int h){shop_box(p,x,y,w,h,0xfffafafa);shop_box(p,x,y,w,3,0xfff33b38);shop_box(p,x,y+h-3,w,3,0xff525dff);}
static void sound_pick(unsigned index){
 sound_selected=index;unsigned co=sound_cos[index];
 if(co>=128&&co<134){u32 Rng_Next(void);const u8 *group=sound_groups[co-128];co=group[1+Rng_Next()%group[0]];}
 if(sound_co!=co){sound_co=co;if(!sound_slide)sound_slide=20;}
}
static unsigned sound_rows(void){unsigned left=67-sound_selected/8*8;return left<8?left:8;}
static u32 sound_room_music(void){return sound_requested;}
static void sound_se(u32 id){void Sound_PlaySe(u32);Sound_PlaySe(id);}
static int sound_open(void){
 if(!GameFlag_IsSet(38))return -1;
 if(!sound_ready){if(load("rikiishi/04e",sound_layer,sizeof(sound_layer),1)||load("rikiishi/045",sound_speaker,sizeof(sound_speaker),1)||load("rikiishi/047",sound_speaker_pal,sizeof(sound_speaker_pal),0)||load("rikiishi/048",sound_buttons,sizeof(sound_buttons),1)||load("rikiishi/04b",sound_title_bar,sizeof(sound_title_bar),1)||load("rikiishi/04d",sound_bar_pal,sizeof(sound_bar_pal),0)||load("rikiishi/049",sound_meter_tiles,sizeof(sound_meter_tiles),1)||load("rikiishi/04a",sound_meter_pal,sizeof(sound_meter_pal),0))return -1;sound_ready=1;}
 sound_pick(0);sound_display_co=sound_co;sound_slide=sound_page_row=sound_change=sound_exit=0;sound_requested=sound_pending=UINT32_MAX;sound_mask=0;memset(sound_levels,0,sizeof sound_levels);screen=PORT_FRONT_SOUND_ROOM;return 0;
}
static void sound_leave(void){sound_requested=sound_pending=UINT32_MAX;sound_change=sound_exit=0;screen=PORT_FRONT_MODES;build_page(6);}
static void sound_request(u32 id){if(sound_pending==id)return;sound_pending=id;sound_change=34;if(sound_requested!=UINT32_MAX)port_audio_music_fade(-1,0,32);}
static void sound_back(void){sound_se(0x10009);if(sound_requested==UINT32_MAX&&!sound_change){sound_leave();return;}sound_exit=1;sound_request(UINT32_MAX);}
static void sound_tick(void){
 if(sound_slide){if(--sound_slide==12)sound_display_co=sound_co; if(!sound_slide&&sound_display_co!=sound_co)sound_slide=20;}
 if(sound_change&&!--sound_change){sound_requested=sound_pending;if(sound_exit)sound_leave();}
}
static void sound_page(int next){unsigned page=(sound_selected/8+(next?1:8))%9,index=page*8+sound_page_row;sound_pick(index<67?index:66);sound_se(0x10002);}
static void sound_play(void){if(sound_change||sound_exit)return;u32 id=sound_selected==66?0x70000000u:sound_sequences[sound_selected];if(id!=sound_requested){sound_se(0x10006);sound_request(id);}}
static void sound_keys(unsigned pressed,unsigned repeat){
 if(sound_exit)return;
 if(pressed&PAD_BUTTON_B){sound_back();return;}if(pressed&PAD_BUTTON_A){sound_play();return;}if(pressed&PAD_BUTTON_X){sound_request(UINT32_MAX);return;}
 if((pressed&PAD_BUTTON_L)||(repeat&PAD_KEY_LEFT)){sound_page(0);return;}if((pressed&PAD_BUTTON_R)||(repeat&PAD_KEY_RIGHT)){sound_page(1);return;}
 unsigned base=sound_selected/8*8,row=sound_selected%8,n=sound_rows();if(repeat&PAD_KEY_DOWN)sound_pick(base+(row+1)%n);else if(repeat&PAD_KEY_UP)sound_pick(base+(row+n-1)%n);else return;
 sound_page_row=sound_selected%8;sound_se(0x10002);
}
static void sound_click(int x,int y){if(sound_exit)return;if(x>=224&&y>=160){sound_back();return;}if(y>=8&&y<40){if(x>=88&&x<120)sound_play();else if(x>=136&&x<168)sound_request(UINT32_MAX);return;}if(y>=88&&y<120){if(x>=4&&x<36){sound_page(0);return;}if(x>=222){sound_page(1);return;}}if(x>=40&&x<216&&y>=56&&y<184){unsigned row=(y-56)/16;if(row<sound_rows()){if(sound_selected!=sound_selected/8*8+row)sound_se(0x10002);sound_pick(sound_selected/8*8+row);sound_page_row=row;sound_play();}}}
static void sound_name(u32 *p,int x,int y,unsigned index){selector_map_name(p,x,y,176,Text_Get(0x45000000u+index),0);}
/* The retail bars use tiles 1..10 from 049. Heights here are derived from
 * the live DS channel gain registers; exact retail capture analysis is pending. */
static void sound_draw_meter(u32 *p){if(sound_requested==UINT32_MAX)return;for(unsigned ch=0;ch<16;++ch)if(sound_mask&(1u<<ch)){unsigned height=(sound_levels[ch]*10u+126)/127;if(height>10)height=10;for(unsigned r=0;r<height;++r){unsigned tile=1+(r/2)*2;sprite(p,ch*16,152-(int)r*8,8,8,sound_meter_tiles+tile*32,sound_meter_pal);sprite(p,ch*16+8,152-(int)r*8,8,8,sound_meter_tiles+(tile+1)*32,sound_meter_pal);}}}
static void sound_disc(u32 *p,int cx,int cy,unsigned scale){unsigned sz=32*scale/256;for(unsigned y=0;y<sz;++y)for(unsigned x=0;x<sz;++x){unsigned sx=x*32/sz,sy=y*32/sz,at=512+((sy/8)*4+sx/8)*32+(sy&7)*4+(sx&7)/2;unsigned ink=(sound_speaker[at]>>((sx&1)*4))&15;int px=cx+(int)x-(int)sz/2,py=cy+(int)y-(int)sz/2;if(ink&&px>=0&&px<256&&py>=0&&py<192)p[py*256+px]=colour(sound_speaker_pal,ink);}}
static void sound_draw_speakers(u32 *p,int y){unsigned count=0;static const u8 pulse[16]={8,8,8,8,8,8,7,6,5,4,3,3,4,5,6,7};if(sound_requested!=UINT32_MAX)for(unsigned ch=0;ch<16;++ch)count+=(sound_mask>>ch)&1;unsigned scale=256+count*16*pulse[frame&15]/8;for(int x=0;x<=224;x+=224){sprite(p,x,y,32,32,sound_speaker,sound_speaker_pal);sound_disc(p,x+16,y+16,scale);}}
static int sound_draw(u32 *p,int upper){if(!upper){sound_tick();if(screen!=PORT_FRONT_SOUND_ROOM)return wallpaper(p,0);}if(wallpaper(p,upper))return -1;
 if(upper){sound_draw_meter(p);mode_heading(p,0x7d000003);unsigned co=sound_display_co;int off=sound_slide>=12?(20-(int)sound_slide)*18:sound_slide>8?144:(int)sound_slide*18;if(co&&co<CO_COUNT){unsigned picture=gPlayRecords.coRecords[co].pictureVariant,palette=gPlayRecords.coRecords[co].paletteVariant;extra_co_portrait_at(p,co,picture<2?picture:0,palette<8?palette:0,200+off,128);}for(unsigned k=0;k<3;++k)sprite(p,32+k*64,160,64,32,sound_title_bar+k*1024,sound_bar_pal);sound_name(p,40,168,sound_selected);sound_draw_speakers(p,160);return 0;}
 if(!port_text_bg(map_frame_tiles,sizeof(map_frame_tiles),sound_layer,sizeof(sound_layer),ui_palette,32,4,32,32,0,0,scratch))for(unsigned i=0;i<256*192;++i)if(scratch[i])p[i]=scratch[i];
 sound_draw_speakers(p,0);sprite(p,88,8,32,32,sound_buttons,sound_speaker_pal);sprite(p,136,8,32,32,sound_buttons+512,sound_speaker_pal);
 unsigned base=sound_selected/8*8;for(unsigned r=0;r<sound_rows();++r)sound_name(p,40,56+16*r,base+r);
 int y=56+16*(sound_selected%8);corner(p,36,y-3,0,0);corner(p,212,y-3,1,0);corner(p,36,y+13,0,1);corner(p,212,y+13,1,1);
 selector_icon(p,184,48,150+base/8+1);selector_icon(p,192,48,162);selector_icon(p,200,48,159);sprite(p,4,88,32,32,tp_icons+3*512,common_palette);sprite(p,222,88,32,32,tp_icons+4*512,common_palette);back_button(p);return 0;
}
unsigned port_front_sound_selection(void){return sound_selected;}

unsigned port_front_sound_co(void){return sound_display_co;}
