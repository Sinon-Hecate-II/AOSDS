/* Same physical lower screen and input path in either host display mode. */
#include "frontend.h"
#include "task_runtime.h"
#include "event_state.h"
#include "host_input.h"
#include "game/keypad.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>
static PortTaskRuntime runtime;
static u32 lower[256*192],upper[256*192];
static uint64_t hashes[2048];
static unsigned count;
#define CHECK(c) do{if(!(c)){fprintf(stderr,"Single menu check %d: %s\n",__LINE__,#c);return 1;}}while(0)
static uint64_t hash_frame(void){uint64_t h=UINT64_C(14695981039346656037);for(unsigned i=0;i<256*192;++i){h^=lower[i];h*=UINT64_C(1099511628211);}return h;}
static int tick(int dual,unsigned n){for(unsigned i=0;i<n;++i){CHECK(!port_front_draw(lower));uint64_t h=hash_frame();CHECK(count<sizeof(hashes)/sizeof(*hashes));if(dual)CHECK(hashes[count]==h);else hashes[count]=h;++count;CHECK(!port_front_draw_top(upper));}return 0;}
static void tap(u16 k){port_front_input(0);port_front_input(k);port_front_input(0);}
static int run(int dual){count=0;port_front_dual(dual);port_front_intro_enable(0);port_input_init();CHECK(!port_front_init());tap(PAD_BUTTON_A);CHECK(!tick(dual,96));CHECK(port_front_screen()==PORT_FRONT_MODES && port_front_page()==0);for(unsigned row=0;row<5;++row){CHECK(port_front_selection()==row);tap(PAD_BUTTON_A);CHECK(!tick(dual,20));CHECK(port_front_page()==row+1);/* Original B touch button, at bottom right. */CHECK(!port_front_click(240,176));CHECK(!tick(dual,20));CHECK(port_front_page()==0 && port_front_selection()==row);if(row<4)tap(PAD_KEY_DOWN);CHECK(!tick(dual,4));}
 /* Retail Turn hitbox and both page-flip directions. */
 CHECK(!port_front_click(240,144));CHECK(!tick(dual,20));CHECK(port_front_page()==6);tap(PAD_KEY_LEFT);CHECK(!tick(dual,20));CHECK(port_front_page()==0);
 /* Click the Versus row at its physical DS location, then go back. */
 CHECK(!port_front_click(100,100));CHECK(!tick(dual,20));CHECK(port_front_page()==3);CHECK(!port_front_click(240,176));CHECK(!tick(dual,20));CHECK(port_front_page()==0 && port_front_selection()==2);
 /* Old compact arrow and help strip must not be active touch targets. */
 CHECK(!port_front_click(12,150));CHECK(!tick(dual,20));CHECK(port_front_page()==0);CHECK(!port_front_click(240,176));CHECK(port_front_screen()==PORT_FRONT_TITLE);port_front_close();return 0;}
int main(void){port_task_init(&runtime);port_event_prepare();CHECK(!run(0));unsigned frames=count;CHECK(!run(1));CHECK(count==frames && !runtime.failed);port_task_destroy_all(&runtime);printf("PASS: %u identical single/dual lower-screen frames, five mode pages, page transitions, Turn/Back and row touch hitboxes\n",frames);return 0;}
