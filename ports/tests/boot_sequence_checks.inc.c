#include "boot_sequence.h"
#include "title_entry.h"
static void title_replay_capture(const char *phase,u32 *upper){
 char name[128];snprintf(name,sizeof(name),"build/native/title-replay-%s-lower.ppm",phase);dump(name);
 u32 tmp[256*192];memcpy(tmp,pixels,sizeof(tmp));memcpy(pixels,upper,sizeof(tmp));snprintf(name,sizeof(name),"build/native/title-replay-%s-upper.ppm",phase);dump(name);memcpy(pixels,tmp,sizeof(tmp));
}
static int boot_sequence_checks(void){
 static u32 upper[256*192],again[256*192];unsigned count;
 port_front_intro_enable(1);CHECK(!port_front_init() && port_front_intro_active());
 port_front_input(PAD_BUTTON_A);CHECK(port_front_intro_active());
 for(count=0;port_boot_sequence_scene()==1 && count<200;++count){CHECK(!port_front_draw(pixels) && !port_front_draw_top(upper));memcpy(again,upper,sizeof(again));CHECK(!port_front_draw_top(upper) && !memcmp(upper,again,sizeof(upper)));}
 CHECK(count<200 && port_boot_sequence_scene()==2);
 port_front_input(0);port_front_input(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_TITLE);
 for(count=0;port_front_intro_active() && count<10;++count){CHECK(!port_front_draw(pixels) && !port_front_draw_top(upper));}
 CHECK(!port_front_intro_active());port_front_input(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_TITLE && !port_front_opening());
 for(count=0;port_front_title_entry_active() && count<100;++count){port_front_input(PAD_BUTTON_A);CHECK(!port_front_draw(pixels) && !port_front_draw_top(upper));}
 CHECK(count<100);
 port_front_input(0);port_front_input(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_MODES && port_front_opening());
 port_front_close();
 /* Unskipped run: keep song 41 through the title flight and its 90-frame
  * retail title-music delay (OV004 script at 0x022beff4). */
 port_front_dual(1);CHECK(!port_front_init());
 unsigned heard=0;
 for(count=0;port_front_intro_active() && count<4000;++count){if(port_front_music()==41)heard=1;if(heard)CHECK(port_front_music()==41);CHECK(!port_front_draw(pixels));}
 CHECK(heard);
 CHECK(count<4000 && port_front_music()==41);
 for(count=0;count<80;count+=8){CHECK(port_front_music()==41);port_front_intro_steps(8);CHECK(!port_front_draw(pixels));}
 port_front_intro_steps(0);CHECK(!port_front_draw(pixels));CHECK(port_front_music()==41);
 for(count=80;count<208;count+=8){CHECK(port_front_music()==41);port_front_intro_steps(8);CHECK(!port_front_draw(pixels));}
 CHECK(port_front_music()==41);port_front_intro_steps(7);CHECK(!port_front_draw(pixels));CHECK(port_front_music()==66);
 /* The attract timer starts with title setup (not song 66 or PRESS START).
  * No input: stop music at tick 688, fade both screens, restart at tick 752. */
 port_front_input(0);port_front_intro_steps(PORT_TITLE_IDLE_LIMIT-215-1);
 CHECK(!port_front_draw(pixels) && !port_front_draw_top(upper));
 CHECK(!port_front_intro_active() && !port_front_title_entry_active() && port_front_music()==66);
 title_replay_capture("title",upper);
 port_front_intro_steps(1);CHECK(!port_front_draw(pixels) && !port_front_draw_top(upper));
 CHECK(!port_front_intro_active() && port_front_title_entry_active() && port_front_music()==UINT32_MAX);
 port_front_input(PAD_BUTTON_A);port_front_click(128,96);CHECK(port_front_screen()==PORT_FRONT_TITLE);
 port_front_intro_steps(32);CHECK(!port_front_draw(pixels) && !port_front_draw_top(upper));
 title_replay_capture("fade",upper);
 memcpy(again,upper,sizeof(again));CHECK(!port_front_draw_top(upper) && !memcmp(again,upper,sizeof(upper)));
 port_front_intro_steps(32);CHECK(!port_front_draw(pixels) && !port_front_draw_top(upper));
 CHECK(port_front_intro_active() && port_boot_sequence_scene()==1 && port_front_music()==UINT32_MAX);
 title_replay_capture("black",upper);
 for(count=0;port_boot_sequence_scene()==1 && count<200;++count){port_front_intro_steps(1);CHECK(!port_front_draw(pixels) && !port_front_draw_top(upper));if(count==55)title_replay_capture("logo",upper);}
 CHECK(count<200 && port_boot_sequence_scene()==2);
 for(count=0;port_boot_sequence_scene()==2 && count<200;++count){port_front_intro_steps(1);CHECK(!port_front_draw(pixels) && !port_front_draw_top(upper));}
 CHECK(port_boot_sequence_scene()==3 && port_front_music()==41);
 for(count=0;count<45;++count){CHECK(!port_front_draw(pixels) && !port_front_draw_top(upper));}
 title_replay_capture("opening",upper);
 /* Skip the replay, verify another timeout, and enter normally after replay. */
 port_front_input(0);port_front_input(PAD_BUTTON_A);
 for(count=0;port_front_intro_active() && count<10;++count){CHECK(!port_front_draw(pixels));}
 CHECK(!port_front_intro_active());port_front_intro_steps(PORT_TITLE_IDLE_LIMIT-1);CHECK(!port_front_draw(pixels));
 CHECK(port_front_music()==66 && !port_front_title_entry_active());
 port_front_intro_steps(1);CHECK(!port_front_draw(pixels));CHECK(port_front_music()==UINT32_MAX);
 port_front_intro_steps(PORT_TITLE_IDLE_FADE);CHECK(!port_front_draw(pixels));CHECK(port_boot_sequence_scene()==1 && port_front_intro_active());
 for(count=0;port_boot_sequence_scene()==1 && count<200;++count){CHECK(!port_front_draw(pixels));}
 port_front_input(0);port_front_input(PAD_BUTTON_A);
 for(count=0;port_front_intro_active() && count<10;++count){CHECK(!port_front_draw(pixels));}
 port_front_intro_steps(25);CHECK(!port_front_draw(pixels));port_front_input(0);port_front_input(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_MODES);
 port_front_close();port_front_intro_enable(0);port_front_dual(0);puts("PASS: retail 688-frame title timeout, dual-screen fade, repeated intro and skip/confirm");return 0;
}
