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
int main(int argc,char**argv){if(argc!=2 || !getenv("AWDS_RETAIL_SAVE") || !getenv("AWDS_SAVE_FORMAT")){fputs("Usage: AWDS_RETAIL_SAVE=<isolated all-CO save> versus_co_setup_checks <capture.ppm>\n",stderr);return 1;}if(!port_native_ui_load()||!port_native_startup_load()||!port_native_presentation_load())return 2;port_task_init(&rt);port_event_prepare();port_input_init();if(!port_retail_save_prepare())return 3;if(!port_retail_save_enabled()){CHECK(getenv("AWDS_NATIVE_IMPORT")&&getenv("AWDS_VERSUS_SKILLS"));CHECK(port_retail_save_install(getenv("AWDS_RETAIL_SAVE"),0));}CHECK(port_retail_progress_load(0));port_front_dual(1);port_front_intro_enable(0);port_front_setup_enable(1);if(port_front_init())return 4;tap(PAD_BUTTON_A);tap(PAD_KEY_DOWN);tap(PAD_KEY_DOWN);tap(PAD_BUTTON_A);tap(PAD_BUTTON_A);tap(PAD_BUTTON_A);fprintf(stderr,"map %u screen %d\n",port_front_map_id(),port_front_screen());tap(PAD_BUTTON_A);fprintf(stderr,"CO screen %d cos %u %u %u %u\n",port_front_screen(),port_front_setup_co(1,0),port_front_setup_co(1,1),port_front_setup_co(2,0),port_front_setup_co(2,1));if(port_front_screen()!=PORT_FRONT_CO_SETUP)return 5;CHECK(port_front_setup_co(1,0)==CO_JAKE && port_front_setup_co(1,1)==CO_RACHEL);
CHECK(port_front_setup_co(2,0)==CO_SASHA && port_front_setup_co(2,1)==CO_COLIN && port_front_setup_cpu(2));
/* Use distinct non-default sets for human and CPU, both CO slots. */
unsigned co[4]={CO_JAKE,CO_RACHEL,CO_SASHA,CO_COLIN};
unsigned ids[4]={SKILL_RANK_BRUISER,SKILL_RANK_SHARPSHOOTER,SKILL_RANK_BRUISER,SKILL_RANK_SHARPSHOOTER};
unsigned set[4]={2,3,0,2};
PortRetailSave *before=malloc(sizeof(*before)),*after=malloc(sizeof(*after));CHECK(before&&after);
for(unsigned i=0;i<4;++i){CHECK(port_campaign_skill_rank(co[i])>=1);ForceRankSet list={ids[i],0,0,0};CHECK(port_skill_write_for(co[i],set[i],list));}
/* Cancellation must not change persistent selection. */
unsigned previous=port_versus_skill_set(co[0],1);tap(PAD_BUTTON_R);tap(PAD_BUTTON_B);CHECK(port_retail_progress_load(0));CHECK(port_versus_skill_set(co[0],1)==previous);tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_CO_SETUP);
for(unsigned i=0;i<4;++i){unsigned player=1+i/2,slot=i%2;CHECK(port_front_setup_co(player,slot)==co[i]);for(unsigned j=0;j<4 && port_front_setup_skill_set(player,slot)!=set[i];++j)tap(PAD_BUTTON_R);CHECK(port_front_setup_skill_set(player,slot)==set[i]);if(i!=3)tap(PAD_KEY_RIGHT);}
CHECK(!shot(argv[1]));
unsigned map=port_front_map_id();
if(port_retail_save_enabled())CHECK(port_retail_save_read(getenv("AWDS_RETAIL_SAVE"),before,NULL,0));
/* Load the same map and execute the real setup handoff. */
port_event_prepare();CHECK(!port_battle_prepare(map));port_battle_no_co_init();Map_LoadPredeployedUnits();port_front_apply_setup();CHECK(!rt.failed);
CHECK(MAP_STATE->players[1].controller==PLAYER_CONTROLLER_HUMAN);CHECK(MAP_STATE->players[2].controller==PLAYER_CONTROLLER_AI);
for(unsigned i=0;i<4;++i){unsigned player=1+i/2,slot=i%2;CHECK(CheckSkillsEquipped(data_022a72c8[player][slot].words,ids[i]));CHECK(CheckSkillsEquipped(MAP_STATE->players[player].skills[slot],ids[i]));CHECK(port_versus_skill_set(co[i],player)==set[i]);}
if(port_retail_save_enabled()){
 CHECK(port_retail_save_read(getenv("AWDS_RETAIL_SAVE"),after,NULL,0));
 for(unsigned c=1;c<CO_COUNT;++c)before->progress.playRecords.coRecords[c].forceRankSetByPlayer=after->progress.playRecords.coRecords[c].forceRankSetByPlayer;
 CHECK(!memcmp(&before->progress,&after->progress,sizeof(before->progress)));CHECK(before->battle_mask==after->battle_mask);CHECK(before->design_mask==after->design_mask);CHECK(!memcmp(before->battles,after->battles,sizeof(before->battles)));CHECK(!memcmp(before->design_maps,after->design_maps,sizeof(before->design_maps)));
}
CHECK(port_retail_progress_load(0));for(unsigned i=0;i<4;++i){CHECK(port_versus_skill_set(co[i],1+i/2)==set[i]);ForceRankSet list;port_skill_read_for(co[i],set[i],list);CHECK(list[0]==ids[i]);}
free(before);free(after);puts("PASS: cancel, launch, four distinct selected sets, human/CPU active skills, progress reload and unrelated retail blocks");return 0;}
