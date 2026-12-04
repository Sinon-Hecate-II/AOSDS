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
#include "campaign_skills.h"
#include "game/skills.h"
#include "game/Unk_02080440.h"
#include "game/battle_save.h"
#include "game/player.h"
#include "battle_state.h"
#include <stdlib.h>
extern BattleSaveSkillSet data_022a72c8[ARMY_SLOT_COUNT][PLAYER_CO_COUNT];
void port_battle_no_co_init(void);
void Map_LoadPredeployedUnits(void);
#define CHECK(c) do{if(!(c)){fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#c);return 6;}}while(0)
static PortTaskRuntime rt;static u32 p[256*192],t[256*192];
static void tap(u16 k){for(int i=0;i<100&&port_front_opening();i++)port_front_draw(p);port_front_input(0);port_front_input(k);port_front_input(0);for(int i=0;i<24;i++)port_front_draw(p);}
static int shot(const char *path){if(port_front_draw(p)||port_front_draw_top(t))return 1;FILE*f=fopen(path,"wb");if(!f)return 1;fprintf(f,"P6\n256 384\n255\n");for(int i=0;i<256*384;i++){u32 c=i<256*192?t[i]:p[i-256*192];u8 a[]={c>>16,c>>8,c};fwrite(a,1,3,f);}fclose(f);return 0;}
int main(int argc,char**argv){if(argc!=2 || !getenv("AWDS_RETAIL_SAVE") || !getenv("AWDS_SAVE_FORMAT")){fputs("Usage: AWDS_RETAIL_SAVE=<isolated all-CO save> versus_co_setup_checks <capture.ppm>\n",stderr);return 1;}if(!port_native_ui_load()||!port_native_startup_load()||!port_native_presentation_load())return 2;port_task_init(&rt);port_event_prepare();port_input_init();if(!port_retail_save_prepare())return 3;if(!port_retail_save_enabled()){CHECK(getenv("AWDS_NATIVE_IMPORT")&&getenv("AWDS_VERSUS_SKILLS"));CHECK(port_retail_save_install(getenv("AWDS_RETAIL_SAVE"),0));}CHECK(port_retail_progress_load(0));port_front_dual(1);port_front_intro_enable(0);port_front_setup_enable(1);if(port_front_init())return 4;tap(PAD_BUTTON_A);tap(PAD_KEY_DOWN);tap(PAD_KEY_DOWN);tap(PAD_BUTTON_A);tap(PAD_BUTTON_A);tap(PAD_KEY_DOWN);tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_MAPS && port_front_two_maps());tap(PAD_BUTTON_A);tap(PAD_KEY_RIGHT);tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_CO_SETUP);
unsigned co[2][2],ids[2][2]={{SKILL_RANK_BRUISER,SKILL_RANK_SHARPSHOOTER},{SKILL_RANK_BRUISER,SKILL_RANK_SHARPSHOOTER}};
for(unsigned p=1;p<=2;++p)for(unsigned f=0;f<2;++f){co[p-1][f]=port_front_setup_co(p,f);unsigned set=port_front_setup_skill_set(p,f);CHECK(port_campaign_skill_rank(co[p-1][f])>=1);ForceRankSet list={ids[p-1][f],0,0,0};CHECK(port_skill_write_for(co[p-1][f],set,list));}
CHECK(!shot(argv[1]));tap(PAD_BUTTON_START);CHECK(port_front_screen()==PORT_FRONT_RULES);CHECK(port_front_input(PAD_BUTTON_START)==PORT_FRONT_LAUNCH_TWO_FRONTS);port_front_input(0);
CHECK(port_front_prepare_two_maps());CHECK(!rt.failed);
for(unsigned f=0;f<2;++f){data_027c0284=f;for(unsigned p=1;p<=2;++p){CHECK(MAP_STATE->players[p].front.id==co[p-1][f]);CHECK(CheckSkillsEquipped(data_022a72c8[p][f].words,ids[p-1][f]));CHECK(CheckSkillsEquipped(MAP_STATE->players[p].skills[0],ids[p-1][f]));}}
data_027c0284=0;puts("PASS: DS Battle first and second front selected skill bits and active CO skills retained for human/CPU");return 0;}
