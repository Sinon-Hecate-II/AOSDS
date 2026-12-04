/* Focused framebuffer regression of the original campaign selector's skill strips.
 * Run against an isolated retail save (both modes exercised in separate processes). */
#include "frontend.h"
#include "native_data.h"
#include "task_runtime.h"
#include "event_state.h"
#include "host_input.h"
#include "native_startup.h"
#include "native_presentation.h"
#include "retail_save.h"
#include "game/save_progress.h"
#include "game/play_records.h"
#include "game/keypad.h"
#include "game/unlocks.h"
#include "game/skills.h"
#include "campaign_skills.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(c) do {if(!(c)){fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#c);return 1;}}while(0)
static PortTaskRuntime rt;
static u32 p[256*192],t[256*192],before[256*192];
static int hard;
static int draw(void){return hard?(port_front_hard_picker_draw(p,0)||port_front_hard_picker_draw(t,1)):(port_front_draw(p)||port_front_draw_top(t));}
static void tap(u16 k){if(hard){port_front_hard_picker_input(0);port_front_hard_picker_input(k);port_front_hard_picker_input(0);}else{port_front_input(0);port_front_input(k);port_front_input(0);}}
static int shot(const char *base,const char *suffix){char path[512];snprintf(path,sizeof(path),"%s-%s.ppm",base,suffix);FILE *f=fopen(path,"wb");if(!f)return 1;fprintf(f,"P6\n256 384\n255\n");for(unsigned i=0;i<256*384;++i){u32 c=i<256*192?t[i]:p[i-256*192];u8 a[]={c>>16,c>>8,c};fwrite(a,1,3,f);}return fclose(f);}
/* Compare every pixel of the 16x16 tile. Central slot colour comes from
 * the unoccupied circle in the ROM; blank tiles must differ from it. */
static int same_slot(int a,int b){for(unsigned y=168;y<184;++y)if(memcmp(t+y*256+a,t+y*256+b,16*sizeof(u32)))return 0;return 1;}
static int unchanged(int x,int y,int w,int h){for(int j=y;j<y+h;++j)if(memcmp(t+j*256+x,before+j*256+x,w*sizeof(u32)))return 0;return 1;}
static int set_is(unsigned co,const u8 *expected){ForceRankSet set={0};port_skill_read_for(co,PORT_CAMPAIGN_SKILL_SET,set);return !memcmp(set,expected,sizeof(set));}
int main(int argc,char **argv){
 CHECK(argc==3&&getenv("AWDS_RETAIL_SAVE")&&getenv("AWDS_SAVE_FORMAT"));hard=!strcmp(argv[1],"hard");
 CHECK(port_native_ui_load()&&port_native_startup_load()&&port_native_presentation_load());port_task_init(&rt);port_event_prepare();port_input_init();CHECK(port_retail_save_prepare()&&port_retail_progress_load(1));port_front_dual(1);port_front_intro_enable(0);CHECK(!port_front_init());
 data_02290118.hardMode=hard;port_front_campaign_loaded(hard?224:228);
 if(hard){port_front_campaign_restore_slot(1,0,CO_RACHEL);port_front_campaign_restore_slot(1,1,CO_NELL);CHECK(port_front_hard_picker_open());}
 else{CHECK(port_front_campaign_preview(5));for(unsigned i=0;i<300 && port_front_campaign_phase()!=7;++i){CHECK(!draw());tap(PAD_BUTTON_A);}CHECK(port_front_campaign_phase()==7);tap(PAD_BUTTON_A);tap(PAD_KEY_RIGHT);tap(PAD_KEY_RIGHT);tap(PAD_BUTTON_A);CHECK(port_front_campaign_co()==CO_MAX);}
 unsigned co=port_front_campaign_co(),partner=port_front_campaign_partner();CHECK(co== (hard?CO_RACHEL:CO_MAX));
 GameFlag_Set(0x27,1);ForceRankScreen picker={.rank=100};port_campaign_skill_columns(&picker);CHECK(picker.columns[1].count>=4);
 /* The four skills selected in the matching melonDS Max capture. */
 ForceRankSet empty={0},all={SKILL_RANK_BRUISER,SKILL_RANK_SLAM_GUARD,SKILL_RANK_SNIPE_GUARD,SKILL_RANK_COMBAT_PAY},two={0},one={0};one[0]=all[0];two[0]=all[0];two[1]=all[1];
 gPlayRecords.coRecords[co].experience=100000;memcpy(data_02290118.forceRankSets[co],empty,4);
 if(hard){CHECK(partner==CO_NELL);gPlayRecords.coRecords[partner].experience=100000;memcpy(data_02290118.forceRankSets[partner],empty,4);}
 CHECK(!draw());CHECK(same_slot(32,48)&&same_slot(48,64)&&same_slot(64,80));CHECK(!same_slot(32,160)||hard);CHECK(!shot(argv[2],"empty"));memcpy(before,t,sizeof(t));
 GameFlag_Set(0x27,0);CHECK(!draw());CHECK(unchanged(40,152,48,16));CHECK(!unchanged(32,168,64,16));CHECK(same_slot(32,160));tap(PAD_BUTTON_X);CHECK(port_front_campaign_phase()==7);CHECK(!shot(argv[2],"disabled"));
 GameFlag_Set(0x27,1);gPlayRecords.coRecords[co].experience=0;CHECK(!draw());CHECK(same_slot(32,48)&&same_slot(32,80)&&same_slot(32,160)==!hard);CHECK(!shot(argv[2],"rank0"));
 for(unsigned rank=1;rank<=4;++rank){gPlayRecords.coRecords[co].experience=rank*1000;CHECK(!draw());for(unsigned i=0;i<4;++i)CHECK(same_slot(32,32+i*16)==(i<rank));if(rank==2)CHECK(!shot(argv[2],"rank2"));}
 gPlayRecords.coRecords[co].experience=19000;CHECK(!draw());CHECK(!shot(argv[2],"rank19"));
 gPlayRecords.coRecords[co].experience=100000;memcpy(data_02290118.forceRankSets[co],two,4);CHECK(!draw());CHECK(!same_slot(32,64)&&same_slot(64,80));CHECK(!shot(argv[2],"partial"));
 if(hard){memcpy(data_02290118.forceRankSets[partner],one,4);CHECK(!draw());CHECK(!same_slot(160,176)&&same_slot(176,192));}
 memcpy(data_02290118.forceRankSets[co],all,4);CHECK(!draw());CHECK(!same_slot(32,48)&&!same_slot(48,64)&&!same_slot(64,80));CHECK(!shot(argv[2],"equipped"));
 /* Editor round-trip on a disposable save: clear, equip one, save, render. */
 tap(PAD_BUTTON_X);CHECK(!draw());tap(PAD_BUTTON_X);tap(PAD_BUTTON_A);tap(PAD_BUTTON_B);CHECK(port_front_campaign_phase()==7);CHECK(set_is(co,one));CHECK(!draw());CHECK(!same_slot(32,48)&&same_slot(48,64)&&same_slot(64,80));CHECK(!shot(argv[2],"edited"));
 puts("PASS: rank 0-4, 19, 100; disabled slots with visible rank; empty/partial/full strips; independent partner; editor round-trip");return 0;
}
