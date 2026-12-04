/* Exercise actual retail planner/playback across complete War Room turns.
 * No fabricated result, defeat flag, unit placement, or income changes. */
#include "retail_ai/service.h"
#include "retail_ai/capture_view.h"
#include "retail_ai/cargo_view.h"
#include "retail_ai/dive_view.h"
#include "map_animation.h"
#include "game/Unk_022a7a9c.h"
static unsigned war_cpu_turns,war_cpu_actions,war_cpu_attacks,war_cpu_captures;
static void war_cpu_trace(const PortRetailAiTrace *s,void *context){
 (void)context;
 if(s->event==PORT_AI_TRACE_ACTION_DONE){++war_cpu_actions;war_cpu_attacks+=s->action.action==AI_ACTION_ATTACK_UNIT;war_cpu_captures+=s->action.action==AI_ACTION_CAPTURE;}
 if(s->event==PORT_AI_TRACE_TURN_END){++war_cpu_turns;fprintf(stderr,"CPU end: day=%u player=%u funds=%d actions=%u\n",s->day,s->player,s->funds,war_cpu_actions);}
}
static int war_cpu_snapshot(unsigned day){
 char path[96];
 CHECK(!port_map_camera_draw_current(pixels));port_battle_draw_field_hud(pixels,1);
 snprintf(path,sizeof(path),"build/native/war-cpu-day%u-lower.ppm",day);dump(path);
 port_battle_draw_top(pixels);snprintf(path,sizeof(path),"build/native/war-cpu-day%u-upper.ppm",day);dump(path);return 0;
}
static int war_cpu_checks(int self_play,int suspend){
 CHECK(getenv("AWDS_RETAIL_SAVE"));CHECK(port_retail_progress_load(0));
 port_front_dual(1);port_front_intro_enable(0);CHECK(!port_front_init());
 port_task_destroy_all(&runtime);port_memory_reset();port_task_init(&runtime);port_event_prepare();
 war_test_rules=0;CHECK(!port_task_start(&runtime,war_prepare_test));CHECK(!runtime.failed);
 CHECK(port_war_choose_cos(self_play?CO_KANBEI:CO_JAKE,0));CHECK(port_war_deploy());
 if(self_play){
  /* The harness always copies the source save. Clear only this record table to
   * exercise the new-record write instead of competing with imported scores. */
  memset(gPlayRecords.warRoomRecords[0][0],0,sizeof(gPlayRecords.warRoomRecords[0][0]));
  MAP_STATE->players[1].controller=PLAYER_CONTROLLER_AI;MAP_STATE->players[1].aiBehaviour=AI_BEHAVIOUR_GENERAL;
 }
 CHECK(!port_map_view_init());port_map_camera_follow(1);port_input_init();
 port_cutscene_enable(0);port_day_banner_enable(0);PortRetailAi_DailyEnable(0);
 PortRetailAi_SetTrace(war_cpu_trace,NULL);
 unsigned last_day=0,frames=0;int resumed=0;
 while(!port_match_finished() && frames++<250000){
  port_match_check();if(port_match_finished())break;
  if(MAP_STATE->players[MAP_STATE->currentPlayer].controller==PLAYER_CONTROLLER_HUMAN){
   if(last_day!=MAP_STATE->day){last_day=MAP_STATE->day;fprintf(stderr,"Human day=%u funds=%d enemy units=%u\n",last_day,MAP_STATE->players[1].funds,MAP_STATE->players[2].unitCount);CHECK(!war_cpu_snapshot(last_day));}
   if(suspend && !resumed && MAP_STATE->day==2 && !port_camera_busy()){
    unsigned seed=gRngState;int funds=MAP_STATE->players[1].funds,enemy=MAP_STATE->players[2].funds;
    unsigned units=MAP_STATE->players[2].unitCount;
    CHECK(port_battle_save_write() && port_battle_save_map_for(PORT_SUSPEND_WAR_ROOM)==139);
    PortRetailAi_SetTrace(NULL,NULL);PortRetailAi_Reset();
    port_task_destroy_all(&runtime);port_memory_reset();port_task_init(&runtime);port_event_prepare();
    port_battle_save_select(PORT_SUSPEND_WAR_ROOM);CHECK(!port_task_start(&runtime,load));
    CHECK(MAP_STATE->gameMode==GAME_MODE_WAR_ROOM && MAP_STATE->day==2 && MAP_STATE->currentPlayer==1);
    CHECK(gRngState==seed && MAP_STATE->players[1].funds==funds && MAP_STATE->players[2].funds==enemy && MAP_STATE->players[2].unitCount==units);
    CHECK(!port_map_view_init());port_map_camera_follow(1);port_input_init();
    port_cutscene_enable(0);port_day_banner_enable(0);PortRetailAi_DailyEnable(0);
    PortRetailAi_SetTrace(war_cpu_trace,NULL);resumed=1;fprintf(stderr,"Resumed day 2: %d player funds, %d enemy funds, %u enemy units\n",funds,enemy,units);
   }
   /* Pass each human turn through the production battle's ordinary turn lifecycle. */
   if(!port_camera_busy())CHECK(port_turn_end());
  }else{
   port_battle_input_ai(0);if(!port_camera_busy())port_cpu_step();
  }
  if(port_power_present_active()){CHECK(port_power_present_draw(pixels)>=0);continue;}
  port_map_camera_follow(0);PortRetailAi_CargoTick();port_map_animation_tick(frames);
  CHECK(!runtime.failed);CHECK(!port_map_camera_draw_current(pixels));
  CHECK(PortRetailAi_CaptureViewDraw(pixels)>=0);CHECK(PortRetailAi_ServiceViewDraw(pixels)>=0);
  CHECK(PortRetailAi_HeldDraw(pixels)>=0);CHECK(PortRetailAi_DiveViewDraw(pixels)>=0);
  port_battle_draw_field_hud(pixels,1);port_power_present_capture_map(pixels);
 }
 PortRetailAi_SetTrace(NULL,NULL);
 fprintf(stderr,"War Room finish: frames=%u day=%u winner=%u actions=%u turns=%u\n",frames,MAP_STATE->day,port_match_winner(),war_cpu_actions,war_cpu_turns);
 CHECK(!suspend || resumed);CHECK(!runtime.failed && frames<250000 && port_match_finished());CHECK(port_match_winner()==(self_play?1:2) && war_cpu_turns>=2 && war_cpu_actions>0 && war_cpu_captures>0);
 CHECK(!self_play || war_cpu_attacks>0);
 fprintf(stderr,"Completed attacks=%u captures=%u\n",war_cpu_attacks,war_cpu_captures);
 if(self_play)MAP_STATE->players[1].controller=PLAYER_CONTROLLER_HUMAN;
 CHECK(!war_cpu_snapshot(self_play?1000:999));
 WarRoomRecord before[WAR_ROOM_PLACE_COUNT];memcpy(before,gPlayRecords.warRoomRecords[0][0],sizeof(before));
 unsigned day=MAP_STATE->day,co=MAP_STATE->players[1].front.id;
 CHECK(port_war_record_result(port_match_winner()));unsigned score=data_022a7a9c.score;
 CHECK(port_retail_progress_load(0));
 if(suspend)CHECK(!port_battle_save_map_for(PORT_SUSPEND_WAR_ROOM));
 if(port_match_winner()!=1)CHECK(!memcmp(before,gPlayRecords.warRoomRecords[0][0],sizeof(before)));
 else {const WarRoomRecord *record=&gPlayRecords.warRoomRecords[0][0][0];CHECK(score>0 && record->days==day && record->score==score && record->frontCo==co);fprintf(stderr,"Real victory record reloaded: %u days, %u points, CO %u\n",record->days,record->score,record->frontCo);}
 /* Exercise the real results screen, including the scorecard and return input. */
 port_match_result_enable(1);
 unsigned result_frames=0;int done=0;
 for(;result_frames<3000 && !done;++result_frames){
  port_match_draw(pixels);
  if(port_front_result_scorecard()){dump(self_play?"build/native/war-cpu-win-score-lower.ppm":"build/native/war-cpu-loss-score-lower.ppm");}
  port_match_draw_upper(pixels);
  done=port_match_input(result_frames%2?PAD_BUTTON_A:0);
 }
 CHECK(done && !runtime.failed);port_match_result_enable(0);
 port_front_close();puts("PASS: War Room CPU completes a real match; result screen and save reload");return 0;
}
static int war_cpu_rules_checks(void){
 CHECK(getenv("AWDS_RETAIL_SAVE"));CHECK(port_retail_progress_load(0));
 port_front_dual(1);port_front_intro_enable(0);CHECK(!port_front_init());
 const unsigned maps[]={139,139,139,139,155,167},rules[]={0,1,2,3,0,0};
 for(unsigned test=0;test<sizeof(maps)/sizeof(*maps);++test){
  port_task_destroy_all(&runtime);port_memory_reset();port_task_init(&runtime);port_event_prepare();
  war_test_map=maps[test];war_test_rules=rules[test];
  CHECK(!port_task_start(&runtime,war_prepare_test));CHECK(!runtime.failed);
  CHECK(port_war_choose_cos(CO_JAKE,rules[test]>=2?CO_RACHEL:0));CHECK(port_war_deploy());
  CHECK(!port_map_view_init());port_map_camera_follow(1);port_input_init();
  port_cutscene_enable(0);port_day_banner_enable(0);PortRetailAi_DailyEnable(0);
  war_cpu_actions=war_cpu_turns=war_cpu_attacks=war_cpu_captures=0;
  PortRetailAi_SetTrace(war_cpu_trace,NULL);
  unsigned frames=0,players=MAP_STATE->unk_1c4->playerCount;
  while(MAP_STATE->day<3 && !port_match_finished() && frames++<60000){
   port_match_check();if(port_match_finished())break;
   if(MAP_STATE->players[MAP_STATE->currentPlayer].controller==PLAYER_CONTROLLER_HUMAN){if(!port_camera_busy())CHECK(port_turn_end());}
   else{port_battle_input_ai(0);if(!port_camera_busy())port_cpu_step();}
   if(port_power_present_active()){CHECK(port_power_present_draw(pixels)>=0);continue;}
   port_map_camera_follow(0);PortRetailAi_CargoTick();port_map_animation_tick(frames);
   CHECK(!runtime.failed);CHECK(!port_map_camera_draw_current(pixels));
   CHECK(PortRetailAi_CaptureViewDraw(pixels)>=0);CHECK(PortRetailAi_ServiceViewDraw(pixels)>=0);
   CHECK(PortRetailAi_HeldDraw(pixels)>=0);CHECK(PortRetailAi_DiveViewDraw(pixels)>=0);
   port_power_present_capture_map(pixels);
  }
  PortRetailAi_SetTrace(NULL,NULL);
  CHECK(!runtime.failed && !port_match_finished() && MAP_STATE->day==3 && MAP_STATE->currentPlayer==1);
  CHECK(war_cpu_turns==2*(players-1) && war_cpu_actions>0);
  fprintf(stderr,"PASS: map %u rules %u armies %u — %u CPU turns, %u actions\n",maps[test],rules[test],players,war_cpu_turns,war_cpu_actions);
 }
 port_front_close();return 0;
}

/* All original linked map pairs and both CPU / human upper-front rulesets.
 * Advance ordinary turns with the actual planner and preserve retail saves. */
static int war_linked_checks(void){
 CHECK(getenv("AWDS_RETAIL_SAVE"));CHECK(port_retail_progress_load(0));
 port_front_dual(1);port_front_intro_enable(0);CHECK(!port_front_init());
 for(unsigned id=178;id<=182;++id)CHECK(port_war_second_map(id)==id+5);
 war_test_map=178;
 for(war_test_rules=0;war_test_rules<4;++war_test_rules){
  port_task_destroy_all(&runtime);port_memory_reset();port_task_init(&runtime);port_event_prepare();
  CHECK(!port_task_start(&runtime,war_prepare_test));CHECK(!runtime.failed && port_war_setup_active());
  CHECK(MAP_STATE->unk_1c4->mapId==178 && MAP_STATE->secondMapId==183 && MAP_STATE->twoMaps);
  CHECK(port_war_requires_partner());
  CHECK(port_war_choose_cos(CO_KINDLE,CO_JAKE));
  CHECK(MAP_STATE->players[1].front.id==CO_KINDLE && !MAP_STATE->players[1].back.id && port_war_setup_partner()==CO_JAKE);
  CHECK(MAP_STATE->players[2].front.id==Ov000_gMapHeaders[178].co[2][0]);
  data_027c0284=1;CHECK(MAP_STATE->unk_1c4->mapId==183 && MAP_STATE->secondMapId==178 && MAP_STATE->gameMode==GAME_MODE_WAR_ROOM && MAP_STATE->coSelectPhase);
  CHECK(MAP_STATE->players[1].front.id==CO_JAKE && MAP_STATE->players[2].front.id==Ov000_gMapHeaders[178].co[2][1]);
  CHECK(MAP_STATE->players[1].controller==(war_test_rules<2?PLAYER_CONTROLLER_AI:PLAYER_CONTROLLER_HUMAN));
  data_027c0284=0;
  CHECK(!port_map_view_init_pair());port_map_camera_follow(1);port_input_init();
  if(!war_test_rules){
   CHECK(!port_map_camera_draw_current(pixels));port_battle_draw_field_hud(pixels,1);dump("build/native/war-linked-setup-lower.ppm");
   CHECK(!port_map_view_draw_other(pixels,0));dump("build/native/war-linked-setup-upper.ppm");
   CHECK(port_battle_save_write());port_battle_save_select(PORT_SUSPEND_WAR_ROOM);CHECK(port_battle_save_load());
   CHECK(port_war_setup_active() && MAP_STATE->day==0 && !port_two_front_active() && port_war_setup_partner()==CO_JAKE);
   CHECK(!port_map_view_init_pair());
  }
  CHECK(port_war_deploy() && port_two_front_active());
  port_cutscene_enable(0);port_day_banner_enable(0);PortRetailAi_DailyEnable(0);
  if(!war_test_rules){CHECK(!port_map_camera_draw_current(pixels));port_battle_draw_field_hud(pixels,1);dump("build/native/war-linked-day1-lower.ppm");CHECK(!port_map_view_draw_other(pixels,0));dump("build/native/war-linked-day1-upper.ppm");}
  war_cpu_actions=war_cpu_turns=war_cpu_attacks=war_cpu_captures=0;
  PortRetailAi_SetTrace(war_cpu_trace,NULL);
  unsigned frames=0,seen=0,draw_front=0;
  while(!(port_two_front_current()==0 && MAP_STATE->day==4 && MAP_STATE->currentPlayer==1) && frames++<90000){
   port_match_check();if(port_match_finished())break;
   seen|=1u<<port_two_front_current();
   if(MAP_STATE->players[MAP_STATE->currentPlayer].controller==PLAYER_CONTROLLER_HUMAN){if(!port_camera_busy())CHECK(port_turn_end());}
   else{port_battle_input_ai(0);if(!port_camera_busy())port_cpu_step();}
   if(draw_front!=port_two_front_current()){draw_front=port_two_front_current();CHECK(!port_map_camera_init());}
   if(port_power_present_active()){CHECK(port_power_present_draw(pixels)>=0);continue;}
   port_map_camera_follow(0);PortRetailAi_CargoTick();port_map_animation_tick(frames);
   CHECK(!runtime.failed);CHECK(!port_map_camera_draw_current(pixels));
   CHECK(PortRetailAi_CaptureViewDraw(pixels)>=0);CHECK(PortRetailAi_ServiceViewDraw(pixels)>=0);
   CHECK(PortRetailAi_HeldDraw(pixels)>=0);CHECK(PortRetailAi_DiveViewDraw(pixels)>=0);port_power_present_capture_map(pixels);
  }
  PortRetailAi_SetTrace(NULL,NULL);
  CHECK(!runtime.failed && !port_match_finished() && frames<90000 && seen==3);
  CHECK(war_cpu_turns==3*(war_test_rules<2?3:2) && war_cpu_actions>0);
  if(!war_test_rules){
   CHECK(port_battle_save_write());port_battle_save_select(PORT_SUSPEND_WAR_ROOM);CHECK(port_battle_save_load());
   CHECK(port_two_front_active() && MAP_STATE->day==4 && port_two_front_current()==0);
   data_027c0284=1;CHECK(MAP_STATE->day==4 && MAP_STATE->players[1].front.id==CO_JAKE);data_027c0284=0;
  }
  fprintf(stderr,"PASS: linked War Room rules %u; day four; %u CPU turns, %u actions\n",war_test_rules,war_cpu_turns,war_cpu_actions);
 }
 port_front_close();return 0;
}
