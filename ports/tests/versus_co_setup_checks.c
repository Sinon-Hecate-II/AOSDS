#include "frontend.h"
#include "native_data.h"
#include "task_runtime.h"
#include "event_state.h"
#include "host_input.h"
#include "native_startup.h"
#include "native_presentation.h"
#include "retail_save.h"
#include "game/keypad.h"
#include "game/co_data.h"
#include "game/unlocks.h"
#include <stdio.h>
#include <string.h>
#include "game/save_progress.h"
#define CHECK(c) do{if(!(c)){fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#c);return 6;}}while(0)
static PortTaskRuntime rt;static u32 p[256*192],t[256*192];
static void tap(u16 k){for(int i=0;i<100&&port_front_opening();i++)port_front_draw(p);port_front_input(0);port_front_input(k);port_front_input(0);for(int i=0;i<24;i++)port_front_draw(p);}
static int shot(const char *path){if(port_front_draw(p)||port_front_draw_top(t))return 1;FILE*f=fopen(path,"wb");if(!f)return 1;fprintf(f,"P6\n256 384\n255\n");for(int i=0;i<256*384;i++){u32 c=i<256*192?t[i]:p[i-256*192];u8 a[]={c>>16,c>>8,c};fwrite(a,1,3,f);}fclose(f);return 0;}
int main(int argc,char**argv){if(argc!=2){fputs("Usage: AWDS_RETAIL_SAVE=<isolated all-CO save> versus_co_setup_checks <capture.ppm>\n",stderr);return 1;}if(!port_native_ui_load()||!port_native_startup_load()||!port_native_presentation_load())return 2;port_task_init(&rt);port_event_prepare();port_input_init();if(!port_retail_save_prepare())return 3;port_retail_progress_load(0);port_front_dual(1);port_front_intro_enable(0);port_front_setup_enable(1);if(port_front_init())return 4;tap(PAD_BUTTON_A);tap(PAD_KEY_DOWN);tap(PAD_KEY_DOWN);tap(PAD_BUTTON_A);tap(PAD_BUTTON_A);tap(PAD_BUTTON_A);fprintf(stderr,"map %u screen %d\n",port_front_map_id(),port_front_screen());tap(PAD_BUTTON_A);fprintf(stderr,"CO screen %d cos %u %u %u %u\n",port_front_screen(),port_front_setup_co(1,0),port_front_setup_co(1,1),port_front_setup_co(2,0),port_front_setup_co(2,1));if(port_front_screen()!=PORT_FRONT_CO_SETUP)return 5;CHECK(port_front_setup_co(1,0)==CO_JAKE && port_front_setup_co(1,1)==CO_RACHEL);
CHECK(port_front_setup_co(2,0)==CO_SASHA && port_front_setup_co(2,1)==CO_COLIN && port_front_setup_cpu(2));
CHECK(!shot(argv[1]));
unsigned set=port_front_setup_skill_set(1,0);tap(PAD_BUTTON_R);CHECK(port_front_setup_skill_set(1,0)==(set+1)%4);tap(PAD_BUTTON_L);CHECK(port_front_setup_skill_set(1,0)==set);
tap(PAD_KEY_DOWN);CHECK(port_front_setup_co(1,0)==CO_NELL);tap(PAD_KEY_UP);CHECK(port_front_setup_co(1,0)==CO_JAKE);
tap(PAD_KEY_RIGHT);tap(PAD_KEY_UP);CHECK(port_front_setup_co(1,1)==CO_NONE);tap(PAD_KEY_DOWN);CHECK(port_front_setup_co(1,1)==CO_RACHEL);
for(unsigned i=0;i<CO_COUNT*2;i++){tap(PAD_KEY_DOWN);CHECK(port_front_setup_co(1,0)!=port_front_setup_co(1,1));}
/* Touch focuses the P2 controller and arrows change it. */
CHECK(!port_front_click(152,16));CHECK(!port_front_setup_cpu(2));CHECK(!port_front_click(152,44));CHECK(port_front_setup_cpu(2));
tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_RULES);tap(PAD_BUTTON_B);CHECK(port_front_screen()==PORT_FRONT_CO_SETUP);tap(PAD_BUTTON_B);CHECK(port_front_screen()==PORT_FRONT_MAPS);
/* Deliberately lock every CO except Jake and Andy; locked entries must be skipped. */
memset(gGameFlagsMid.value+44,0,4);gGameFlagsMid.value[44+CO_JAKE/8]|=1<<(CO_JAKE%8);gGameFlagsMid.value[44+CO_ANDY/8]|=1<<(CO_ANDY%8);
tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_CO_SETUP);CHECK(port_front_setup_co(1,0)==CO_ANDY || port_front_setup_co(1,0)==CO_JAKE);tap(PAD_KEY_DOWN);CHECK(port_front_setup_co(1,0)==CO_ANDY || port_front_setup_co(1,0)==CO_JAKE);
/* Fresh profile: starter roster should be usable before visiting the Shop. */
tap(PAD_BUTTON_B);memset(gGameFlagsMid.value+44,0,4);tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_CO_SETUP);CHECK(port_front_setup_co(1,0)!=0);tap(PAD_KEY_DOWN);CHECK(port_front_setup_co(1,0)!=CO_NELL && port_front_setup_co(1,0)!=0);puts("PASS: retail defaults, CPU, roster wrap, duplicate prevention, tag none, skill set, touch, Next/Back, locked and fresh roster");return 0;}
