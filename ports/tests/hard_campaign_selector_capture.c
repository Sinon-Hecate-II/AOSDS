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
int shot(const char *path){if(port_front_hard_picker_draw(p,0)||port_front_hard_picker_draw(t,1))return 1;FILE*f=fopen(path,"wb");if(!f)return 1;fprintf(f,"P6\n256 384\n255\n");for(int i=0;i<256*384;i++){u32 c=i<256*192?t[i]:p[i-256*192];u8 a[]={c>>16,c>>8,c};fwrite(a,1,3,f);}fclose(f);return 0;}
int main(int argc,char **argv){if(!port_native_ui_load()||!port_native_startup_load()||!port_native_presentation_load())return 2;port_task_init(&rt);port_event_prepare();port_input_init();if(!port_retail_save_prepare()||!port_retail_progress_load(1))return 3;port_front_dual(1);port_front_intro_enable(0);if(port_front_init())return 4;data_02290118.hardMode=1;port_front_campaign_loaded(224);port_front_campaign_restore_slot(1,0,CO_RACHEL);port_front_campaign_restore_slot(1,1,CO_NELL);if(!port_front_hard_picker_open())return 5;if(shot(argv[1]))return 6;
/* R opens the read-only CO viewer and all four pages draw safely. */
#define T(k) (port_front_hard_picker_input(0),port_front_hard_picker_input(k))
T(PAD_BUTTON_R);if(argc>2 && shot(argv[2]))return 14;
for(unsigned i=0;i<3;++i){T(PAD_KEY_DOWN);if(port_front_hard_picker_draw(p,0)||port_front_hard_picker_draw(t,1))return 15;}
T(PAD_KEY_RIGHT);if(port_front_hard_picker_draw(t,1))return 17;T(PAD_KEY_RIGHT);if(port_front_hard_picker_draw(p,0))return 18;T(PAD_BUTTON_B);if(!port_front_hard_picker_active() || port_front_campaign_co()!=CO_RACHEL)return 16;
if(T(PAD_BUTTON_A)!=0)return 7;
if(T(PAD_KEY_RIGHT)!=0 || port_front_campaign_co()!=CO_NELL)return 8;
if(T(PAD_BUTTON_A)!=0 || port_front_campaign_partner()!=CO_RACHEL)return 9;
T(PAD_BUTTON_A);T(PAD_KEY_LEFT);T(PAD_BUTTON_B);
if(port_front_campaign_co()!=CO_NELL)return 10;
if(T(PAD_BUTTON_START)!=1 || port_front_hard_picker_active())return 11;
if(!port_front_hard_picker_open())return 12;
T(PAD_BUTTON_A);T(PAD_KEY_LEFT);T(PAD_BUTTON_A);
if(T(PAD_BUTTON_B)!=-1 || port_front_campaign_co()!=CO_NELL || port_front_campaign_partner()!=CO_RACHEL)return 13;
puts("PASS: hard grid preview, duplicate swap, list cancel, Start confirm, overview cancel");return 0;}
