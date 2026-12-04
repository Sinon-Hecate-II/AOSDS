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
#include "campaign_skills.h"
#include "game/skills.h"
#include "game/play_records.h"
#include <stdlib.h>
static int eq(unsigned set,unsigned a,unsigned b,unsigned c,unsigned d){u8 out[4];port_skill_read_for(CO_RACHEL,set,out);return out[0]==a&&out[1]==b&&out[2]==c&&out[3]==d;}
int main(int argc,char **argv){
 if(argc!=3 || !getenv("AWDS_RETAIL_SAVE") || !getenv("AWDS_SAVE_FORMAT")){fputs("Use isolated save and explicit save format; arguments: empty.ppm equipped.ppm\n",stderr);return 1;}
 CHECK(port_native_ui_load()&&port_native_startup_load()&&port_native_presentation_load());port_task_init(&rt);port_event_prepare();port_input_init();CHECK(port_retail_save_prepare());CHECK(port_retail_progress_load(0));port_front_dual(1);port_front_intro_enable(0);port_front_setup_enable(1);CHECK(!port_front_init());
 tap(PAD_BUTTON_A);tap(PAD_KEY_DOWN);tap(PAD_KEY_DOWN);tap(PAD_BUTTON_A);tap(PAD_BUTTON_A);tap(PAD_BUTTON_A);tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_CO_SETUP);CHECK(port_front_setup_co(1,1)==CO_RACHEL);tap(PAD_KEY_RIGHT);
 CHECK(port_campaign_skill_rank(CO_RACHEL)>=9);unsigned start=port_front_setup_skill_set(1,1);while(port_front_setup_skill_set(1,1)!=0)tap(PAD_BUTTON_L);
 ForceRankScreen picker={.rank=100};port_campaign_skill_columns(&picker);unsigned first=picker.columns[1].skills[0],second=picker.columns[1].skills[1],third=picker.columns[1].skills[2],fourth=picker.columns[1].skills[3],fifth=picker.columns[1].skills[4];
 CHECK(first==SKILL_RANK_BRUISER&&second==SKILL_RANK_SHARPSHOOTER);tap(PAD_BUTTON_X);tap(PAD_BUTTON_X);CHECK(!shot(argv[1]));tap(PAD_BUTTON_A);tap(PAD_KEY_DOWN);tap(PAD_BUTTON_A);CHECK(!shot(argv[2]));tap(PAD_BUTTON_B);CHECK(eq(0,first,second,0,0));
 /* Reopen, remove duplicate, use L/R, touch no-skill, then reset. */
 tap(PAD_BUTTON_X);tap(PAD_BUTTON_A);tap(PAD_BUTTON_B);CHECK(eq(0,second,0,0,0));tap(PAD_BUTTON_X);tap(PAD_BUTTON_X);tap(PAD_BUTTON_R);tap(PAD_BUTTON_A);tap(PAD_BUTTON_L);CHECK(!port_front_click(240,136));tap(PAD_BUTTON_B);CHECK(eq(0,0,0,0,0));
 /* Four slots, replacement of last slot rather than overflow. */
 tap(PAD_BUTTON_X);tap(PAD_BUTTON_X);for(unsigned i=0;i<5;++i)CHECK(!port_front_click(4,56+16*i));tap(PAD_BUTTON_B);CHECK(eq(0,first,second,third,fifth));
 /* Independent A/B/C/D sets, R wraps and L wraps. */
 for(unsigned set=1;set<4;++set){tap(PAD_BUTTON_R);CHECK(port_front_setup_skill_set(1,1)==set);tap(PAD_BUTTON_X);tap(PAD_BUTTON_X);CHECK(!port_front_click(4,56+16*set));tap(PAD_BUTTON_B);CHECK(eq(set,picker.columns[1].skills[set],0,0,0));}
 tap(PAD_BUTTON_R);CHECK(port_front_setup_skill_set(1,1)==0);tap(PAD_BUTTON_L);CHECK(port_front_setup_skill_set(1,1)==3);tap(PAD_BUTTON_R);CHECK(eq(0,first,second,third,fifth));
 /* Reload saved progress; verify every set remains independent. */
 CHECK(port_retail_progress_load(0));CHECK(eq(0,first,second,third,fifth));for(unsigned set=1;set<4;++set)CHECK(eq(set,picker.columns[1].skills[set],0,0,0));
 /* Rank 1 permits one slot only; higher rank columns must be skipped. */
 unsigned exp=gPlayRecords.coRecords[CO_RACHEL].experience;gPlayRecords.coRecords[CO_RACHEL].experience=1000;CHECK(port_campaign_skill_rank(CO_RACHEL)==1);tap(PAD_BUTTON_X);tap(PAD_BUTTON_X);tap(PAD_BUTTON_A);tap(PAD_KEY_DOWN);tap(PAD_BUTTON_R);tap(PAD_BUTTON_A);tap(PAD_BUTTON_B);CHECK(eq(0,second,0,0,0));gPlayRecords.coRecords[CO_RACHEL].experience=exp;
 /* Campaign-clear special columns derive from the original flags. */
 unsigned normal=GameFlag_IsSet(0x21),hard=GameFlag_IsSet(0x22);GameFlag_Set(0x21,0);GameFlag_Set(0x22,0);port_campaign_skill_columns(&picker);CHECK(picker.columns[10].count==0);GameFlag_Set(0x21,1);port_campaign_skill_columns(&picker);CHECK(picker.columns[10].count==3);GameFlag_Set(0x22,1);port_campaign_skill_columns(&picker);CHECK(picker.columns[10].count==5);GameFlag_Set(0x21,normal);GameFlag_Set(0x22,hard);
 /* Rank zero refuses X; A must advance to rules instead of equip. */
 gPlayRecords.coRecords[CO_RACHEL].experience=0;tap(PAD_BUTTON_X);tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_RULES);gPlayRecords.coRecords[CO_RACHEL].experience=exp;
 (void)start;(void)fourth;puts("PASS: four independent sets, add/remove, clear, slot cycling, cap, touch, save reload, rank 0/1, campaign unlock gates");return 0;
}
