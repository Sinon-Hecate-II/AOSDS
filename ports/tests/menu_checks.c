#include "task_runtime.h"
#include "event_state.h"
#include "frontend.h"
#include "host_input.h"
#include "game/keypad.h"
#include "game/co_data.h"
#include <stdio.h>
#include <string.h>
static PortTaskRuntime runtime;
static u32 pixels[256*192],first[256*192],upper[256*192],upper_first[256*192];
#define CHECK(x) do{if(!(x)){fprintf(stderr,"Menu check line %d: %s\n",__LINE__,runtime.failed_callback?runtime.failed_callback:"assertion");return 1;}}while(0)
static void tap(u16 key){while(port_front_opening())port_front_draw(pixels);port_front_input(0);port_front_input(key);port_front_input(0);}
static int settle(void){unsigned i;for(i=0;i<20 || port_front_opening();++i)if(port_front_draw(pixels))return -1;return 0;}
static void dump(const char *name){char path[128];FILE *f;unsigned i;snprintf(path,sizeof(path),"build/native/menu-%s.ppm",name);f=fopen(path,"wb");if(!f)return;fprintf(f,"P6\n256 192\n255\n");for(i=0;i<256*192;++i){u8 rgb[]={pixels[i]>>16,pixels[i]>>8,pixels[i]};fwrite(rgb,1,3,f);}fclose(f);}
static int dump_dual(const char *name){
 char path[128];FILE *f;unsigned i;
 if(port_front_draw(pixels) || port_front_draw_top(upper))return -1;
 snprintf(path,sizeof(path),"build/native/menu-%s.ppm",name);f=fopen(path,"wb");if(!f)return -1;
 fprintf(f,"P6\n256 384\n255\n");for(i=0;i<256*384;++i){u32 c=i<256*192?upper[i]:pixels[i-256*192];u8 rgb[]={c>>16,c>>8,c};fwrite(rgb,1,3,f);}fclose(f);return 0;
}
int main(void){
 unsigned i;
 port_front_setup_enable(0);
 port_task_init(&runtime);port_event_prepare();port_input_init();
 CHECK(!port_front_init());CHECK(port_front_screen()==PORT_FRONT_TITLE);
 CHECK(!port_front_draw(pixels));dump("title");memcpy(first,pixels,sizeof(first));
 for(i=0;i<45;++i)CHECK(!port_front_draw(pixels));
 CHECK(memcmp(first,pixels,sizeof(first)));
 port_front_input(PAD_BUTTON_START);CHECK(port_front_screen()==PORT_FRONT_MODES && port_front_page()==0 && port_front_selection()==0);
 CHECK(!settle());dump("modes");
 port_front_input(PAD_BUTTON_START);CHECK(port_front_page()==0);port_front_input(0);
 tap(PAD_KEY_DOWN);CHECK(port_front_selection()==1);tap(PAD_BUTTON_A);CHECK(!settle());
 CHECK(port_front_page()==2);dump("war-room");
 tap(PAD_KEY_DOWN);CHECK(port_front_selection()==0); /* Continue hidden with no save. */
 tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_NOTICE);tap(PAD_BUTTON_B);tap(PAD_BUTTON_B);CHECK(!settle());
 CHECK(port_front_page()==0 && port_front_selection()==1);
 tap(PAD_KEY_DOWN);tap(PAD_BUTTON_A);CHECK(!settle());CHECK(port_front_page()==3);
 port_front_input(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_START_VERSUS);CHECK(!port_front_draw(pixels));dump("versus");
 CHECK(port_front_input(PAD_BUTTON_A)==0); /* Held confirm does not launch. */
 port_front_input(0);CHECK(port_front_input(PAD_BUTTON_A)==0);
 CHECK(port_front_screen()==PORT_FRONT_MAPS && port_front_map_id()==1);CHECK(!port_front_draw(pixels));dump("map-select");
 tap(PAD_KEY_DOWN);CHECK(port_front_map_id()==2);
 tap(PAD_BUTTON_R);CHECK(port_front_map_id()==18);tap(PAD_KEY_DOWN);CHECK(port_front_map_id()==19);
 tap(PAD_BUTTON_R);CHECK(port_front_map_id()==45);CHECK(!port_front_draw(pixels));dump("extra-list");
 tap(PAD_BUTTON_R);CHECK(port_front_map_players()==3);tap(PAD_BUTTON_R);CHECK(port_front_map_players()==4);tap(PAD_BUTTON_R);CHECK(port_front_map_id()==0x8b);tap(PAD_BUTTON_R);CHECK(port_front_map_id()==2);tap(PAD_BUTTON_L);tap(PAD_BUTTON_L);tap(PAD_BUTTON_L);tap(PAD_BUTTON_L);CHECK(port_front_map_id()==45);
 tap(PAD_BUTTON_L);CHECK(port_front_map_id()==19);tap(PAD_BUTTON_L);CHECK(port_front_map_id()==2);CHECK(!port_front_draw(pixels));dump("map-select-crater");
 tap(PAD_BUTTON_B);CHECK(port_front_screen()==PORT_FRONT_START_VERSUS);tap(PAD_BUTTON_A);CHECK(port_front_map_id()==2);
 port_front_input(0);CHECK(port_front_input(PAD_BUTTON_A)==1);
 port_front_resume();CHECK(port_front_page()==0 && port_front_selection()==2);
 port_front_input(PAD_BUTTON_A);port_front_input(PAD_BUTTON_A);CHECK(port_front_page()==0 && port_front_screen()==PORT_FRONT_MODES);
 port_front_input(0);
 tap(PAD_KEY_RIGHT);CHECK(!settle());CHECK(port_front_page()==6);dump("other");
 for(i=0;i<6;++i){tap(PAD_KEY_DOWN);CHECK(port_front_selection()!=3 && port_front_selection()!=4);}
 tap(PAD_KEY_LEFT);CHECK(!settle());CHECK(port_front_page()==0 && port_front_selection()==2);
 tap(PAD_BUTTON_B);CHECK(port_front_screen()==PORT_FRONT_TITLE);
 CHECK(!port_front_click(-1,50) && port_front_screen()==PORT_FRONT_TITLE);
 CHECK(!port_front_click(100,100) && port_front_screen()==PORT_FRONT_MODES);CHECK(!settle());
 CHECK(!port_front_click(100,65));CHECK(!settle());CHECK(port_front_page()==2);
 tap(PAD_BUTTON_B);CHECK(!settle());CHECK(port_front_page()==0);
 CHECK(!port_front_click(240,144));CHECK(!settle());CHECK(port_front_page()==6);
 CHECK(!port_front_click(240,144));CHECK(!settle());CHECK(port_front_page()==0);
 port_front_resume();port_front_input(0);while(port_front_selection()!=2)tap(PAD_KEY_DOWN);tap(PAD_BUTTON_A);CHECK(!settle());
 CHECK(port_front_page()==3);tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_START_VERSUS);
 CHECK(!port_front_click(100,85));CHECK(port_front_screen()==PORT_FRONT_MAPS);
 tap(PAD_BUTTON_B);CHECK(port_front_screen()==PORT_FRONT_START_VERSUS);
 /* Dual-screen resources and animation: independent displays, one shared clock. */
 port_front_dual(1);CHECK(!port_front_init());CHECK(!port_front_draw(pixels));CHECK(!port_front_draw_top(upper));
 memcpy(first,pixels,sizeof(first));memcpy(upper_first,upper,sizeof(upper));
 CHECK(!port_front_draw_top(upper));CHECK(!memcmp(upper_first,upper,sizeof(upper))); /* Reading upper must not tick animation. */
 for(i=0;i<3900;++i){CHECK(!port_front_draw(pixels));if(i%120==0){unsigned x;CHECK(!port_front_draw_top(upper));for(x=0;x<256;++x){CHECK(upper[4*256+x]!=0xff000000);CHECK(pixels[180*256+x]!=0xff000000);}}}
 CHECK(!port_front_draw_top(upper));CHECK(memcmp(first,pixels,sizeof(first)));CHECK(memcmp(upper_first,upper,sizeof(upper)));
 tap(PAD_BUTTON_A);CHECK(!settle());CHECK(!port_front_draw_top(upper));dump("dual-modes-bottom");
 memcpy(first,pixels,sizeof(first));memcpy(upper_first,upper,sizeof(upper));
 for(i=0;i<64;++i)CHECK(!port_front_draw(pixels));
 CHECK(!port_front_draw_top(upper));
 {int changed=0,top_changed=0;unsigned y;
  for(y=170;y<176;++y)changed|=memcmp(first+y*256,pixels+y*256,160*sizeof(u32))!=0;
  for(y=64;y<128;++y)top_changed|=memcmp(upper_first+y*256,upper+y*256,256*sizeof(u32))!=0;
  CHECK(changed && top_changed); /* wallpaper moves away from text, badges and cursor */
 }
 CHECK(!port_front_click(100,76));CHECK(!settle());CHECK(port_front_page()==2);tap(PAD_BUTTON_B);CHECK(!settle());
 CHECK(!port_front_click(240,144));CHECK(!settle());CHECK(port_front_page()==6);
 CHECK(!port_front_click(240,176));CHECK(port_front_screen()==PORT_FRONT_TITLE);
 tap(PAD_BUTTON_A);CHECK(!settle());while(port_front_selection()!=2)tap(PAD_KEY_DOWN);tap(PAD_BUTTON_A);CHECK(!settle());CHECK(port_front_page()==3);
 tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_START_VERSUS && port_front_page()==13);CHECK(!dump_dual("dual-normal-battle"));
 tap(PAD_KEY_DOWN);tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_NOTICE);tap(PAD_BUTTON_B);CHECK(port_front_screen()==PORT_FRONT_START_VERSUS);tap(PAD_KEY_UP);tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_MAPS);
 if(port_front_map_id()!=1)CHECK(!port_front_click(10,45));
 CHECK(port_front_map_id()==1);CHECK(!dump_dual("dual-map-select"));
 tap(PAD_KEY_RIGHT);CHECK(port_front_map_id()==10);tap(PAD_KEY_DOWN);CHECK(port_front_map_id()==11);tap(PAD_KEY_LEFT);CHECK(port_front_map_id()==2);tap(PAD_KEY_UP);CHECK(port_front_map_id()==1);
 CHECK(!port_front_click(80,45) && port_front_map_id()==10);CHECK(!port_front_click(150,45) && port_front_map_id()==10);CHECK(port_front_click(80,45)==1);
 CHECK(!port_front_click(200,10));CHECK(port_front_map_id()>=18);CHECK(!dump_dual("dual-next-playlist"));
 CHECK(!port_front_click(40,10));CHECK(port_front_map_id()==10);
 tap(PAD_BUTTON_X);tap(PAD_BUTTON_Y);CHECK(port_front_map_id()==10);
 {unsigned p,n;const unsigned counts[]={17,27,15},first_ids[]={1,18,45},late_ids[]={62,65,66,67};
  for(p=0;p<3;++p){for(n=0;n<counts[p];++n){port_front_click(8+(int)(n/9)*72,42+(int)(n%9)*16);CHECK(port_front_map_id()==(p==2 && n>=11?late_ids[n-11]:first_ids[p]+n));CHECK(!port_front_draw(pixels));CHECK(!port_front_draw_top(upper));}tap(PAD_BUTTON_R);}
 }
 CHECK(!port_front_click(240,170));CHECK(port_front_screen()==PORT_FRONT_START_VERSUS);
 port_front_setup_enable(1);tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_MAPS);tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_CO_SETUP);CHECK(!dump_dual("co-setup"));
 tap(PAD_KEY_RIGHT); /* P1 tag slot; Up/Down changes the CO. */
 {unsigned n;for(n=0;n<CO_COUNT*2;++n){tap(PAD_KEY_DOWN);CHECK(port_front_setup_co(1,1)!=port_front_setup_co(1,0));}}
 CHECK(!port_front_click(156,136));CHECK(port_front_setup_co(2,1)!=port_front_setup_co(2,0));
 CHECK(port_front_setup_cpu(2));CHECK(!port_front_click(152,16));CHECK(!port_front_setup_cpu(2));CHECK(!port_front_click(152,44));CHECK(port_front_setup_cpu(2));
 CHECK(!dump_dual("tag-setup"));port_front_dual(0);CHECK(!port_front_draw(pixels));dump("tag-single");port_front_dual(1);
 tap(PAD_BUTTON_START);CHECK(port_front_setup_cpu(2));CHECK(port_front_screen()==PORT_FRONT_RULES);tap(PAD_KEY_RIGHT);tap(PAD_KEY_DOWN);tap(PAD_KEY_RIGHT);CHECK(port_front_setup_weather()==1);CHECK(!dump_dual("fog-weather-options"));
 {unsigned value;for(value=2;value<=4;++value){tap(PAD_KEY_RIGHT);CHECK(port_front_setup_weather()==value);}CHECK(!dump_dual("random-weather-options"));tap(PAD_KEY_RIGHT);CHECK(port_front_setup_weather()==0);tap(PAD_KEY_LEFT);CHECK(port_front_setup_weather()==4);for(value=0;value<3;++value)tap(PAD_KEY_LEFT);CHECK(port_front_setup_weather()==1);}tap(PAD_KEY_LEFT);tap(PAD_KEY_UP);tap(PAD_KEY_LEFT);CHECK(!dump_dual("match-options"));tap(PAD_KEY_DOWN);tap(PAD_KEY_DOWN);tap(PAD_KEY_DOWN);tap(PAD_KEY_RIGHT);tap(PAD_BUTTON_B);CHECK(port_front_screen()==PORT_FRONT_CO_SETUP);tap(PAD_BUTTON_START);port_front_input(0);CHECK(port_front_input(PAD_BUTTON_START)==1);port_front_input(0);
 port_front_dual(0);
 CHECK(!runtime.failed);port_front_close();port_task_destroy_all(&runtime);
 puts("PASS: dual-screen title/menu resources and moving backgrounds; single-screen title, mode pages, cursor memory, hidden Continue, notices, guarded Versus launch and Back navigation");return 0;
}
