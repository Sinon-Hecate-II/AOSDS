#include "native_audio.h"
static unsigned welcome_flip_cues;
static void welcome_audio(u32 id,int kind){if(!kind && id==76)++welcome_flip_cues;}
static int opening_checks(void){
 static u32 upper[256*192],again[256*192];unsigned i,start,selected,seed=gRngState;u32 left[32]={0};
 port_front_dual(1);CHECK(!port_front_init());port_audio_set_sink(welcome_audio);welcome_flip_cues=0;
 port_front_input(0);port_front_input(PAD_BUTTON_A);CHECK(port_front_opening());selected=port_front_selection();
 for(i=0;i<72;++i){
  port_front_input(PAD_BUTTON_A|PAD_KEY_DOWN);CHECK(port_front_screen()==PORT_FRONT_MODES && port_front_selection()==selected);CHECK(!port_front_click(80,64));CHECK(!port_front_draw(pixels));
  if(i==39)dump("build/native/menu-welcome-full.ppm");
  if(i==61)dump("build/native/menu-welcome-flip.ppm");
  CHECK(!port_front_draw_top(upper));memcpy(again,upper,sizeof(again));start=port_front_opening();CHECK(!port_front_draw_top(upper) && start==(unsigned)port_front_opening() && !memcmp(again,upper,sizeof(again)));
  CHECK(welcome_flip_cues==(i>=55));CHECK(port_front_opening()==(i<71));
 }
 CHECK(gRngState==seed);port_front_input(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_MODES);port_front_input(0);
 /* Pulse animation is visible outside the menu and moves with selection. */
 for(i=0;i<32;++i){unsigned at;CHECK(!port_front_draw(pixels));for(at=0;at<192*256;at+=256){u32 c=pixels[at];unsigned red=(c>>16&255)>200 && (c>>8&255)<100 && (c&255)<100;left[i]=left[i]*33+red;}if(i==0)dump("build/native/menu-band-low.ppm");if(i==8)dump("build/native/menu-band-pulse.ppm");}
 {int differs=0;for(i=1;i<32;++i)differs|=left[i]!=left[0];CHECK(differs);}
 port_front_input(PAD_KEY_DOWN);CHECK(port_front_selection()!=selected);CHECK(!port_front_draw(pixels));dump("build/native/menu-band-next-row.ppm");
 CHECK(welcome_flip_cues==1);port_front_resume();CHECK(!port_front_opening());port_audio_set_sink(NULL);port_front_close();return 0;
}
