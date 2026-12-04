#include "frontend.h"
#include "native_data.h"
#include "task_runtime.h"
#include "event_state.h"
#include "host_input.h"
#include "native_startup.h"
#include "native_presentation.h"
#include "retail_save.h"
#include "game/save_progress.h"
#include "game/keypad.h"
#include "campaign_battle.h"
#include <stdio.h>
static PortTaskRuntime rt;static u32 p[256*192],t[256*192];
static int shot(const char *path){if(port_front_draw(p)||port_front_draw_top(t))return 1;FILE*f=fopen(path,"wb");if(!f)return 1;fprintf(f,"P6\n256 384\n255\n");for(int i=0;i<256*384;i++){u32 c=i<256*192?t[i]:p[i-256*192];u8 a[]={c>>16,c>>8,c};fwrite(a,1,3,f);}fclose(f);return 0;}
#define T(k) (port_front_input(0),port_front_input(k),port_front_input(0))
int main(int argc,char **argv){if(!port_native_ui_load()||!port_native_startup_load()||!port_native_presentation_load())return 2;port_task_init(&rt);port_event_prepare();port_input_init();if(!port_retail_save_prepare()||!port_retail_progress_load(1))return 3;port_front_dual(1);port_front_intro_enable(0);if(port_front_init())return 4;data_02290118.hardMode=0;port_front_campaign_loaded(228);if(!port_front_campaign_preview(5))return 5;for(unsigned j=0;j<300 && port_front_campaign_phase()!=7;++j){if(port_front_draw(p)||port_front_draw_top(t))return 6;T(PAD_BUTTON_A);}if(port_front_campaign_phase()!=7){printf("phase %u\n",port_front_campaign_phase());return 7;}if(port_front_campaign_co()!=CO_JAKE || shot(argv[1]))return 8;T(PAD_BUTTON_A);T(PAD_KEY_RIGHT);if(port_front_campaign_co()!=CO_RACHEL)return 9;T(PAD_KEY_RIGHT);if(port_front_campaign_co()!=CO_MAX)return 10;if(argc>2){for(int f=0;f<16;++f){if(port_front_draw(p)||port_front_draw_top(t))return 14;}if(shot(argv[2]))return 14;}T(PAD_KEY_RIGHT);if(port_front_campaign_co()!=CO_JAKE)return 11;T(PAD_KEY_RIGHT);T(PAD_BUTTON_B);if(port_front_campaign_co()!=CO_JAKE)return 12;T(PAD_BUTTON_B);if(port_front_campaign_phase()!=4)return 13;puts("PASS: Normal M5 4x5 selector, mission-only cycling, list/overview cancel");return 0;}
