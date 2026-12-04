#include "campaign_battle.h"
#include "campaign_skills.h"
#include "retail_save.h"
#include "game/skills.h"
#include "game/unlocks.h"
/* Focused coverage for the expanded selector and newly enabled match rules. */
static unsigned option_map;
static void options_prepare(void){void Map_LoadPredeployedUnits(void);unsigned p;port_battle_prepare(option_map);port_battle_no_co_init();Map_LoadPredeployedUnits();for(p=1;p<=MAP_STATE->unk_1c4->playerCount;++p)MAP_STATE->players[p].controller=PLAYER_CONTROLLER_HUMAN;port_turn_start_battle();}
static int options_load_map(unsigned id){option_map=id;port_task_init(&runtime);port_event_prepare();return port_task_start(&runtime,options_prepare);}
static int expanded_versus_checks(void){
 unsigned id,p,count[5]={0},first[5]={0},i,row=0;u32 land_hash[4];
 port_menu_close();port_battle_cancel();
 /* All newly exposed maps load their original roster and slot count. */
 for(id=1;id<MAP_COUNT;++id)if(port_battle_map_supported(id) && Ov000_gMapHeaders[id].mapCase>=MAP_CASE_VERSUS_FIRST && Ov000_gMapHeaders[id].mapCase<=MAP_CASE_WAR_ROOM_DS){
  unsigned players=port_battle_map_players(id);CHECK(players>=2 && players<=4);++count[players];if(!first[players])first[players]=id;
  CHECK(!options_load_map(id));CHECK(!runtime.failed && MAP_STATE->unk_1c4->playerCount==players);
  for(p=1;p<5;++p)CHECK((MAP_STATE->players[p].controller!=PLAYER_CONTROLLER_NONE)==(p<=players));
 }
 CHECK(count[2]==94 && count[3]==42 && count[4]==51);
 port_front_setup_enable(1);port_front_dual(1);CHECK(!port_front_init());front_tap(PAD_BUTTON_A);for(i=0;i<20;++i)CHECK(!port_front_draw(pixels));front_tap(PAD_KEY_DOWN);front_tap(PAD_KEY_DOWN);front_tap(PAD_BUTTON_A);for(i=0;i<20;++i)CHECK(!port_front_draw(pixels));front_tap(PAD_BUTTON_A);front_tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_MAPS);
 for(i=0;i<5 && port_front_map_players()!=3;++i)front_tap(PAD_BUTTON_R);
 CHECK(port_front_map_players()==3);CHECK(!port_front_draw(pixels));dump("build/native/versus-three-list.ppm");front_tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_CO_SETUP);
 const char *versus_skill_file="build/native/versus-skill-check.save";
 remove(versus_skill_file);
#ifdef _WIN32
 CHECK(!_putenv_s("AWDS_VERSUS_SKILLS",versus_skill_file));
#else
 CHECK(!setenv("AWDS_VERSUS_SKILLS",versus_skill_file,1));
#endif
 GameFlag_Set(39,1);
 unsigned co=port_front_setup_co(1,0);
 gPlayRecords.coRecords[co].experience=1000;
 ForceRankScreen picker={.rank=1};
 port_campaign_skill_columns(&picker);
 unsigned skill=picker.columns[1].skills[0];
 CHECK(skill);while(port_front_setup_skill_set(1,0))front_tap(PAD_BUTTON_L);front_tap(PAD_BUTTON_X);
 CHECK(!port_front_draw(pixels));dump("build/native/versus-force-rank-grid.ppm");
 CHECK(!port_front_draw_top(pixels));dump("build/native/versus-force-rank-details.ppm");
 front_tap(PAD_BUTTON_A);
 front_tap(PAD_BUTTON_B);
 memset(gPlayRecords.coRecords[co].setsMode2[0],0,sizeof(ForceRankSet));
 (void)port_retail_progress_load(0);
 ForceRankSet equipped;
 port_skill_read_for(co,0,equipped);
 CHECK(equipped[0]==skill);
 CHECK(port_front_setup_cpu(3));CHECK(!port_front_draw(pixels));dump("build/native/versus-three-co.ppm");unsigned setup_song=port_front_music();CHECK(setup_song==7);front_tap(PAD_BUTTON_START);CHECK(port_front_screen()==PORT_FRONT_RULES);CHECK(port_front_music()==setup_song);
 CHECK(!port_front_draw(pixels));dump("build/native/versus-settings-lower.ppm");
 CHECK(!port_front_draw_top(pixels));dump("build/native/versus-settings-upper.ppm");
 for(row=0;row<9;++row){
  if(row==3){for(i=0;i<20;++i)front_tap(PAD_KEY_LEFT);CHECK(port_front_setup_option(3)==500);}
  front_tap(PAD_KEY_RIGHT);
  CHECK(!port_front_draw(pixels));CHECK(!port_front_draw_top(pixels));
  if(row<8)front_tap(PAD_KEY_DOWN);
 }
 CHECK(port_front_setup_option(0)==1 && port_front_setup_option(1)==1 && port_front_setup_option(2)==1 && port_front_setup_option(3)==1000 && port_front_setup_option(4)==5 && port_front_setup_option(5)>0 && port_front_setup_option(6)==0 && port_front_setup_option(7)==2 && port_front_setup_option(8)==3);
 /* Source bounds/wrap: day off/5..99, property off/min..total, all Visual modes. */
 for(i=0;i<4;++i)front_tap(PAD_KEY_UP);
 front_tap(PAD_KEY_LEFT);CHECK(!port_front_setup_option(4));front_tap(PAD_KEY_LEFT);CHECK(port_front_setup_option(4)==99);front_tap(PAD_KEY_RIGHT);front_tap(PAD_KEY_RIGHT);CHECK(port_front_setup_option(4)==5);
 front_tap(PAD_KEY_DOWN);{unsigned min=port_front_setup_option(5);front_tap(PAD_KEY_LEFT);CHECK(!port_front_setup_option(5));front_tap(PAD_KEY_LEFT);CHECK(port_front_setup_option(5)>=min);front_tap(PAD_KEY_RIGHT);CHECK(!port_front_setup_option(5));front_tap(PAD_KEY_RIGHT);CHECK(port_front_setup_option(5)==min);}
 front_tap(PAD_KEY_DOWN);front_tap(PAD_KEY_DOWN);for(i=0;i<5;++i)front_tap(PAD_KEY_RIGHT);CHECK(port_front_setup_option(7)==2);front_tap(PAD_KEY_DOWN);
 option_map=port_front_map_id();CHECK(!options_load_map(option_map));port_front_apply_setup();CHECK(!runtime.failed && MAP_STATE->unk_1c4->playerCount==3 && MAP_STATE->players[3].controller==PLAYER_CONTROLLER_AI && !MAP_STATE->players[4].controller);
 CHECK(CheckSkillsEquipped(MAP_STATE->players[1].skills[0],skill));
 CHECK(!CheckSkillsEquipped(MAP_STATE->players[3].skills[0],skill));
 remove(versus_skill_file);
 CHECK(MAP_STATE->dayLimit==5 && MAP_STATE->propertyGoal==port_front_setup_option(5) && !MAP_STATE->coEffectsOn && !MAP_STATE->unk_5c && MAP_STATE->visualMode==VISUAL_B && MAP_STATE->unk_1c4->tileset==1 && MAP_STATE->fundsPerProperty==1000);
 /* Original normal/snow/desert/wasteland assets must produce distinct maps. */
 MAP_STATE->unk_1c4->fog=0;{void port_weather_configure(unsigned);port_weather_configure(0);}
 for(i=0;i<4;++i){unsigned at;u32 hash=2166136261u;char path[80];MAP_STATE->unk_1c4->tileset=i;CHECK(!port_map_view_init() && !port_map_camera_draw_current(pixels));for(at=0;at<256*192;++at)hash=(hash^pixels[at])*16777619u;land_hash[i]=hash;snprintf(path,sizeof(path),"build/native/versus-land-%u.ppm",i);dump(path);}
 for(i=0;i<4;++i)for(p=i+1;p<4;++p)CHECK(land_hash[i]!=land_hash[p]);
 /* Four players: CO/control choices survive, turn order wraps only after P4. */
 front_tap(PAD_BUTTON_B);front_tap(PAD_BUTTON_B);CHECK(port_front_screen()==PORT_FRONT_MAPS);front_tap(PAD_BUTTON_R);CHECK(port_front_map_players()==4);CHECK(!port_front_draw(pixels));dump("build/native/versus-four-list.ppm");front_tap(PAD_BUTTON_A);
 CHECK(port_front_setup_cpu(4));
 for(p=0;p<4;++p){CHECK(!port_front_click(38+(int)p*56,100));CHECK(port_front_setup_co(p+1,1)>0);}
 CHECK(!port_front_draw(pixels));dump("build/native/versus-four-co.ppm");CHECK(!port_front_draw_top(pixels));dump("build/native/versus-four-co-upper.ppm");
 front_tap(PAD_BUTTON_Y);
 option_map=port_front_map_id();CHECK(!options_load_map(option_map));port_front_apply_setup();CHECK(MAP_STATE->players[4].team==0);CHECK(!runtime.failed && MAP_STATE->players[4].controller==PLAYER_CONTROLLER_AI && MAP_STATE->players[4].front.id==port_front_setup_co(4,0));
 for(p=1;p<=4;++p)MAP_STATE->players[p].controller=PLAYER_CONTROLLER_HUMAN;
 MAP_STATE->dayLimit=0;MAP_STATE->propertyGoal=0;CHECK(port_match_start());
 for(p=1;p<=4;++p){CHECK(MAP_STATE->currentPlayer==p);CHECK(port_turn_end());}CHECK(MAP_STATE->currentPlayer==1 && MAP_STATE->day==2);
 /* P4 suspend/Continue, source day-limit draw and property-goal win. */
 MAP_STATE->currentPlayer=4;MAP_STATE->currentUnitBase=192;MAP_STATE->unk_1c4->tileset=3;CHECK(port_battle_save_write());CHECK(port_battle_save_map()==option_map);CHECK(!port_task_start(&runtime,load));CHECK(MAP_STATE->currentPlayer==4 && MAP_STATE->unk_1c4->playerCount==4 && MAP_STATE->unk_1c4->tileset==3);
 CHECK(!port_map_view_init());port_battle_draw_top(pixels);dump("build/native/versus-four-summary.ppm");
 CHECK(!options_load_map(first[4]));CHECK(port_match_start());MAP_STATE->dayLimit=1;for(p=1;p<=4;++p){CHECK(port_turn_end());CHECK(port_match_finished()==(p==4));}CHECK(port_match_finished());
 CHECK(!options_load_map(first[3]));CHECK(port_match_start());MAP_STATE->propertyGoal=1;port_match_check();CHECK(port_match_finished() && port_match_winner()==1 && MAP_STATE->players[2].defeatCode==32 && MAP_STATE->players[3].defeatCode==32);
 CHECK(!options_load_map(first[4]));CHECK(port_match_start());for(p=1;p<4;++p){MAP_STATE->currentPlayer=p;CHECK(port_match_yield());CHECK(!port_match_finished() || p==3);}CHECK(port_match_finished() && port_match_winner()==4);
 CHECK(!options_load_map(first[4]));MAP_STATE->players[4].team=MAP_STATE->players[1].team;CHECK(port_match_start());MAP_STATE->currentPlayer=2;CHECK(port_match_yield() && !port_match_finished());MAP_STATE->currentPlayer=3;CHECK(port_match_yield() && port_match_finished() && port_match_winner()==1 && !MAP_STATE->players[4].defeated);
 front_tap(PAD_BUTTON_B);CHECK(port_front_screen()==PORT_FRONT_MAPS);front_tap(PAD_BUTTON_R);
 CHECK(port_front_map_id()==0x8b);CHECK(!port_front_draw(pixels));dump("build/native/versus-warroom-list.ppm");
 front_tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_CO_SETUP);CHECK(!port_front_draw(pixels));dump("build/native/versus-warroom-co.ppm");
 port_front_close();return 0;
}
