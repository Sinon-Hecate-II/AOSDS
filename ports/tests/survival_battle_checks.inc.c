/* Test-only replays for Survival's native battle adapter. The wrapper copies
 * the supplied cartridge file and checks it again after execution. */
#include "game/Unk_022a7b80.h"
#include "game/Unk_021694c0.h"
#include "game/map_object.h"
extern Unk_022a7b80 data_022a7b80;
static void survival_prepare_test(void){if(port_survival_prepare())port_task_fault("Survival prepare failed");}
static int survival_test_prepare(void){
 PortRetailAi_Reset();port_task_destroy_all(&runtime);port_memory_reset();port_task_init(&runtime);port_event_prepare();
 CHECK(!port_task_start(&runtime,survival_prepare_test));CHECK(!runtime.failed);
 CHECK(port_war_setup_active() && MAP_STATE->gameMode==GAME_MODE_SURVIVAL && MAP_STATE->day==0);
 CHECK(MAP_STATE->unk_1c4->mapId==port_survival_current_map());
 CHECK(!port_map_view_init());port_map_camera_follow(1);port_input_init();
 port_cutscene_enable(0);port_day_banner_enable(0);PortRetailAi_DailyEnable(0);
 return 0;
}
/* A scripted introduction or hint must finish without consuming the
 * human Time budget, changing the map, or invoking Campaign scoring. */
static int survival_event_replay(const char *capture){
 unsigned elapsed=0,seen=0,last=0,remaining=port_survival_remaining(),playtime=MAP_STATE->players[1].playTimeFrames;
 CHECK(port_campaign_busy());
 while(port_campaign_busy() && elapsed<4000){
  port_survival_tick();
  CHECK(port_campaign_tick((elapsed&1)?PAD_BUTTON_A:0)>=0);
  unsigned text=port_campaign_text_id();
  if(text && text!=last){
   CHECK((text>>24)==0x40);++seen;last=text;
   CHECK(!port_map_camera_draw_current(pixels));CHECK(!port_campaign_draw(pixels));
   if(capture && seen==1){
    /* Allow the original typewriter and portrait to settle before capture. */
    for(unsigned i=0;i<180;++i){port_survival_tick();CHECK(port_campaign_tick(0)>=0);}
    CHECK(port_campaign_text_id()==text);CHECK(!port_map_camera_draw_current(pixels));CHECK(!port_campaign_draw(pixels));
    char path[128];snprintf(path,sizeof(path),"build/native/survival-%s.ppm",capture);dump(path);
    if(port_survival_intro_active()){CHECK(!port_campaign_draw_upper(pixels));snprintf(path,sizeof(path),"build/native/survival-%s-upper.ppm",capture);dump(path);}
   }
  }
  ++elapsed;
 }
 CHECK(!runtime.failed && elapsed<4000 && seen && !port_campaign_busy());
 CHECK(port_survival_remaining()==remaining && MAP_STATE->players[1].playTimeFrames==playtime && !port_campaign_active());
 return 0;
}
static int survival_deploy_test(void){
 CHECK(port_war_deploy());CHECK(!survival_event_replay(NULL));return 0;
}
static int survival_snapshot(const char *name){
 char path[128];CHECK(!port_map_camera_draw_current(pixels));port_battle_draw_field_hud(pixels,1);port_menu_draw(pixels);
 snprintf(path,sizeof(path),"build/native/survival-%s-lower.ppm",name);dump(path);
 port_battle_draw_top(pixels);snprintf(path,sizeof(path),"build/native/survival-%s-upper.ppm",name);dump(path);return 0;
}
static int survival_cpu_frames(unsigned max_day,unsigned frame_limit,int tick){
 unsigned frames=0;war_cpu_actions=war_cpu_turns=war_cpu_captures=war_cpu_attacks=0;PortRetailAi_SetTrace(war_cpu_trace,NULL);
 while(!port_match_finished() && (!max_day || MAP_STATE->day<max_day) && frames++<frame_limit){
  if(tick)port_survival_tick();
  port_match_check();if(port_match_finished())break;
  if(MAP_STATE->players[MAP_STATE->currentPlayer].controller==PLAYER_CONTROLLER_HUMAN){if(!port_camera_busy())CHECK(port_turn_end());}
  else {port_battle_input_ai(0);if(!port_camera_busy())port_cpu_step();}
  if(port_power_present_active()){CHECK(port_power_present_draw(pixels)>=0);continue;}
  port_map_camera_follow(0);PortRetailAi_CargoTick();port_map_animation_tick(frames);
  CHECK(!runtime.failed);CHECK(!port_map_camera_draw_current(pixels));
  CHECK(PortRetailAi_CaptureViewDraw(pixels)>=0);CHECK(PortRetailAi_ServiceViewDraw(pixels)>=0);
  CHECK(PortRetailAi_HeldDraw(pixels)>=0);CHECK(PortRetailAi_DiveViewDraw(pixels)>=0);
  port_power_present_capture_map(pixels);
 }
 PortRetailAi_SetTrace(NULL,NULL);
 CHECK(!runtime.failed && frames<frame_limit);
 printf("Survival CPU: mode=%u map=%u day=%u actions=%u turns=%u winner=%u\n",port_survival_course_mode(),MAP_STATE->unk_1c4->mapId,MAP_STATE->day,war_cpu_actions,war_cpu_turns,port_match_finished()?port_match_winner():0);
 return 0;
}
static int survival_battle_checks(void){
 CHECK(getenv("AWDS_RETAIL_SAVE"));CHECK(port_retail_progress_load(0));
 PlayRecords before=gPlayRecords;
 port_front_dual(1);port_front_intro_enable(0);CHECK(!port_front_init());
 front_tap(PAD_BUTTON_A);for(unsigned i=0;i<150;++i)CHECK(!port_front_draw(pixels));
 CHECK(!port_front_click(128,120));for(unsigned i=0;i<32;++i)CHECK(!port_front_draw(pixels));
 front_tap(PAD_BUTTON_A);for(unsigned i=0;i<32;++i)CHECK(!port_front_draw(pixels));
 CHECK(port_front_page()==9);front_tap(PAD_BUTTON_A);CHECK(port_front_survival_mode()==1);
 front_tap(PAD_BUTTON_A);CHECK(!port_survival_active());
 CHECK(port_front_input(PAD_BUTTON_A)==PORT_FRONT_LAUNCH_SURVIVAL);port_front_input(0);
 CHECK(port_survival_active() && port_survival_current_map()==191);
 CHECK(!survival_test_prepare());
 CHECK(MAP_STATE->players[1].controller==PLAYER_CONTROLLER_HUMAN && MAP_STATE->players[2].controller==PLAYER_CONTROLLER_AI);
 CHECK(!survival_snapshot("money-setup"));
 port_day_banner_enable(1);
 CHECK(port_war_choose_cos(CO_SASHA,CO_COLIN));CHECK(port_war_deploy());CHECK(port_survival_intro_active() && !port_day_banner_active());
 CHECK(!survival_event_replay("intro-money"));CHECK(!port_survival_intro_active() && port_day_banner_active());port_day_banner_enable(0);
 CHECK(port_campaign_has_intel_script(1));port_campaign_hint();CHECK(!survival_event_replay("hint-money"));
 CHECK(MAP_STATE->day==1 && !port_war_setup_active() && port_survival_remaining()==500000 && MAP_STATE->players[1].unk_08==0);
 CHECK(!survival_snapshot("money-day1"));
 /* Silo Sweep's original decorative 4x4 object is not an attack target.
  * Compare both renderers with and without the object record. */
 MapObject *blocked=NULL;
 for(MapObject *o=MAP_STATE->objects;o->kind;++o)if(o->kind==MAP_OBJECT_BLOCKED){blocked=o;break;}
 CHECK(blocked && blocked->width==4 && blocked->height==4 && !blocked->hp);
 static u32 decorated[256*192];
 CHECK(!port_map_camera_draw_current(pixels));memcpy(decorated,pixels,sizeof(decorated));
 unsigned kind=blocked->kind;blocked->kind=0;CHECK(!port_map_camera_draw_current(pixels));blocked->kind=kind;
 unsigned changed=0;for(unsigned i=0;i<256*192;++i)changed+=decorated[i]!=pixels[i];CHECK(changed>100);
 unsigned flat_x=blocked->x>8?blocked->x-8:0,flat_y=blocked->y>5?blocked->y-5:0;
 CHECK(!port_map_view_draw(flat_x,flat_y,pixels));memcpy(decorated,pixels,sizeof(decorated));dump("build/native/survival-money-flat.ppm");
 blocked->kind=0;CHECK(!port_map_view_draw(flat_x,flat_y,pixels));blocked->kind=kind;
 changed=0;for(unsigned i=0;i<256*192;++i)changed+=decorated[i]!=pixels[i];CHECK(changed>100);
 /* Money's extra label must not write the former opaque strip. */
 port_battle_draw_top(pixels);unsigned strip=0;for(unsigned y=176;y<192;++y)for(unsigned x=112;x<256;++x)strip+=pixels[y*256+x]==0xfff8fbfa;
 CHECK(strip<144*16);
 CHECK(!survival_cpu_frames(2,60000,0));CHECK(!port_match_finished() && MAP_STATE->day==2 && war_cpu_turns>0 && war_cpu_actions>0);
 CHECK(port_survival_remaining()<=500000);CHECK(!survival_snapshot("money-day2"));
 /* Verify the original spend accounting through the linked original routine. */
 void Player_SpendFunds(int,int);void Player_AddFunds(int,int);
 unsigned funds=MAP_STATE->players[1].funds,spent=MAP_STATE->players[1].unk_04;
 Player_SpendFunds(1,1000);Player_AddFunds(1,1000);
 CHECK(MAP_STATE->players[1].funds==funds-1000 && MAP_STATE->players[1].unk_04==spent+1000);
 /* Budget exhaustion follows the normal defeat path, not a fake win. */
 MAP_STATE->players[1].funds=0;port_match_check();CHECK(port_match_finished() && port_match_winner()!=1);CHECK(!port_survival_finish(port_match_winner()));
 CHECK(!port_survival_active() && !port_survival_can_resume());before=gPlayRecords;
 for(unsigned mode=0;mode<6;++mode){
  if(mode==1)continue;
  CHECK(port_survival_start(mode));CHECK(!survival_test_prepare());
  CHECK(port_war_choose_cos(CO_JAKE,0));CHECK(!survival_deploy_test());
  CHECK(port_survival_remaining()==(unsigned)data_022a7b80.budget);
  if(mode%3==0){for(unsigned i=0;i<60;++i)port_survival_tick();CHECK(port_survival_remaining()==(unsigned)data_022a7b80.budget-60);}
  CHECK(!survival_cpu_frames(2,60000,mode%3==0));CHECK(war_cpu_turns>0 && war_cpu_actions>0);
  if(!port_match_finished()){
   CHECK(MAP_STATE->day==2);
   if(mode%3==2)CHECK(port_survival_remaining()==(unsigned)data_022a7b80.budget-1);
  }
  port_survival_abandon();CHECK(!memcmp(&before,&gPlayRecords,sizeof(before)));
 }
 /* Deterministic progression fixture: after a real CPU turn, surrender the
  * opposing side to exercise the normal match-result and next-map paths.
  * This is a transition test, not a naturally played victory. */
 for(unsigned mode=0;mode<3;++mode){
  CHECK(port_survival_start(mode));CHECK(!survival_test_prepare());
  CHECK(port_war_choose_cos(CO_JAKE,CO_RACHEL));CHECK(!survival_deploy_test());
  CHECK(!survival_cpu_frames(2,60000,0));CHECK(!port_match_finished());
  if(mode==0)for(unsigned i=0;i<60;++i)port_survival_tick();
  if(mode==1)Player_SpendFunds(1,1000);
  unsigned left=port_survival_remaining(),map=port_survival_current_map();
  for(unsigned p=2;p<ARMY_SLOT_COUNT;++p)if(MAP_STATE->players[p].controller==PLAYER_CONTROLLER_AI)MAP_STATE->players[p].unk_33=1;
  port_match_check();CHECK(port_match_finished() && port_match_winner()==1);
  /* Original result presentation should complete directly from the
   * map-cost panel, not pass through generic Versus statistics. */
  port_match_result_enable(1);
  for(unsigned frame=0;frame<180;++frame){CHECK(!port_match_input(0));port_match_draw(pixels);}
  char result_path[100];snprintf(result_path,sizeof(result_path),"build/native/survival-result-%u.ppm",mode);dump(result_path);
  CHECK(port_match_input(PAD_BUTTON_A));CHECK(!runtime.failed);
  port_match_result_enable(0);
  CHECK(port_survival_finish(1));CHECK(port_survival_active() && port_survival_map_index()==1);
  CHECK(port_survival_remaining()==left && port_survival_current_map()!=map);
  CHECK(!port_survival_finish(1)); /* result must not charge twice */
  CHECK(!survival_test_prepare());
  CHECK((MAP_STATE->players[1].front.id&PLAYER_CO_ID_MASK)==CO_JAKE);
  CHECK((MAP_STATE->players[1].back.id&PLAYER_CO_ID_MASK)==CO_RACHEL);
  CHECK(!survival_deploy_test());CHECK(port_survival_remaining()==left);
  printf("Survival transition fixture: mode=%u next map=%u remaining=%u\n",mode,port_survival_current_map(),left);
  port_survival_abandon();CHECK(port_survival_can_resume()==1);before=gPlayRecords;
 }
 /* Exercise every original map deployment, including later blocked objects
  * and both map orders. Never publish these synthetic run checkpoints. */
 int Survival_GetMapCount(int mode);
 unsigned seen[512]={0},unique=0,deployments=0;
 for(unsigned mode=0;mode<6;++mode)for(int index=0;index<Survival_GetMapCount(mode);++index){
  CHECK(port_survival_start(mode));data_022a7b80.mapIndex=index;
  data_022a7b80.coIds[0]=CO_JAKE;data_022a7b80.coIds[1]=CO_RACHEL;
  unsigned map=port_survival_current_map();CHECK(map<ARRAY_COUNT(seen));
  fprintf(stderr,"Survival deployment: mode=%u index=%d map=%u\n",mode,index,map);
  CHECK(!survival_test_prepare());CHECK(!survival_deploy_test());CHECK(MAP_STATE->day==1);
  CHECK((MAP_STATE->players[1].front.id&CO_ID_MASK)==CO_JAKE && (MAP_STATE->players[1].back.id&CO_ID_MASK)==CO_RACHEL);
  CHECK(!port_map_camera_draw_current(pixels));CHECK(!runtime.failed);
  if(!seen[map]++){++unique;CHECK(port_campaign_has_intel_script(1));port_campaign_hint();CHECK(!survival_event_replay(NULL));}++deployments;
  port_survival_abandon();
 }
 CHECK(unique==33);printf("PASS: %u Survival deployments across %u unique maps\n",deployments,unique);
 port_front_close();puts("PASS: Survival course entry, original budgets, CPU turns, budget loss and persistent map checkpoints");return 0;
}
/* Run exclusively on disposable saves. Check the existing retail course,
 * write a new battle suspend, reload it, and commit an inter-map checkpoint. */
static int survival_suspend_checks(int export_only){
 CHECK(getenv("AWDS_RETAIL_SAVE"));
 if(!port_retail_save_enabled())CHECK(port_retail_save_install(getenv("AWDS_RETAIL_SAVE"),0));
 CHECK(port_retail_progress_load(0));
 PortRetailSave *before=malloc(sizeof(*before)),*after=malloc(sizeof(*after));CHECK(before && after);
 char msg[128];CHECK(port_retail_save_read(getenv("AWDS_RETAIL_SAVE"),before,msg,sizeof(msg)));
 Unk_022a7b80 saved;int has_battle=0;
 CHECK(port_survival_progress_read(&saved,&has_battle));
 fprintf(stderr,"Imported Survival: mode=%u mapIndex=%u budget=%d left=%d record=%d co=%u/%u\n",saved.mode,saved.mapIndex,saved.budget,saved.budgetLeft,has_battle,saved.coIds[0],saved.coIds[1]);
 port_front_dual(1);port_front_intro_enable(0);CHECK(!port_front_init());
 CHECK(port_survival_can_resume());
 front_tap(PAD_BUTTON_A);for(unsigned i=0;i<150;++i)CHECK(!port_front_draw(pixels));
 CHECK(!port_front_click(128,120));for(unsigned i=0;i<32;++i)CHECK(!port_front_draw(pixels));CHECK(port_front_page()==4);
 /* The native menu starts on New Game even when a run is available. */
 if(port_front_selection()!=1)front_tap(PAD_KEY_DOWN);
 CHECK(port_front_selection()==1);
 int launch=port_front_input(PAD_BUTTON_A);port_front_input(0);
 if(!has_battle){CHECK(!launch && port_front_screen()==PORT_FRONT_SURVIVAL);CHECK(!port_front_draw(pixels));dump("build/native/survival-continue-next-lower.ppm");CHECK(!port_front_draw_top(pixels));dump("build/native/survival-continue-next-upper.ppm");CHECK(port_front_input(PAD_BUTTON_A)==PORT_FRONT_LAUNCH_SURVIVAL);port_front_input(0);}
 else CHECK(launch==PORT_FRONT_LAUNCH_CONTINUE);
 CHECK(port_survival_active());
 CHECK(port_survival_course_mode()==saved.mode && port_survival_map_index()==saved.mapIndex);
 if(has_battle){PortRetailAi_Reset();port_task_destroy_all(&runtime);port_memory_reset();port_task_init(&runtime);port_event_prepare();port_battle_save_select(PORT_SUSPEND_SURVIVAL);CHECK(!port_task_start(&runtime,load));CHECK(!runtime.failed);CHECK(!port_map_view_init());port_map_camera_follow(1);port_input_init();}
 else CHECK(!survival_test_prepare());
 CHECK(!survival_snapshot("imported-continue"));
 fprintf(stderr,"Imported map=%u day=%u remaining=%u\n",MAP_STATE->unk_1c4->mapId,MAP_STATE->day,port_survival_remaining());
 port_survival_abandon();
 CHECK(port_survival_start(1));CHECK(!survival_test_prepare());CHECK(port_war_choose_cos(CO_SASHA,CO_COLIN));CHECK(!survival_deploy_test());
 CHECK(!survival_cpu_frames(2,60000,0));CHECK(!port_match_finished());
 void Player_SpendFunds(int,int);Player_SpendFunds(1,1000);
 unsigned remaining=port_survival_remaining(),seed=gRngState,units=MAP_STATE->players[2].unitCount;
 CHECK(!survival_snapshot("suspend-before"));
 if(!port_battle_save_write())fprintf(stderr,"Save failure: %s\n",port_battle_save_message());
 CHECK(port_survival_can_resume()==2 && port_battle_save_map_for(PORT_SUSPEND_SURVIVAL)==191);
 /* A native-only scene mode 4 leaves retail's information screen on the
  * preceding menu. Retail single-front Survival resumes in mode 5. */
 if(port_retail_save_enabled()){
  CHECK(port_retail_save_read(getenv("AWDS_RETAIL_SAVE"),after,msg,sizeof(msg)));
  CHECK(after->battle_mask&(1u<<1));
  Unk_021694c0 scene;memcpy(&scene,&after->battles[0].unk_98,sizeof(scene));
  CHECK(scene.sceneKind==0 && scene.previousMode==1 && scene.mode==5 && scene.requestedMode==5);
 }
 if(export_only){free(before);free(after);puts("PASS: Survival export fixture saved day two");return 0;}
 port_survival_abandon();CHECK(port_retail_progress_load(0));CHECK(port_survival_resume()==2);
 PortRetailAi_Reset();port_task_destroy_all(&runtime);port_memory_reset();port_task_init(&runtime);port_event_prepare();
 port_battle_save_select(PORT_SUSPEND_SURVIVAL);CHECK(!port_task_start(&runtime,load));CHECK(!runtime.failed);
 CHECK(MAP_STATE->gameMode==GAME_MODE_SURVIVAL && MAP_STATE->day==2 && MAP_STATE->currentPlayer==1);
 CHECK(gRngState==seed && MAP_STATE->players[2].unitCount==units && port_survival_remaining()==remaining);
 CHECK((MAP_STATE->players[1].front.id&CO_ID_MASK)==CO_SASHA && (MAP_STATE->players[1].back.id&CO_ID_MASK)==CO_COLIN);
 CHECK(!port_map_view_init());port_map_camera_follow(1);port_input_init();port_cutscene_enable(0);port_day_banner_enable(0);PortRetailAi_DailyEnable(0);
 CHECK(port_survival_events_begin(0));CHECK(!port_campaign_busy() && port_campaign_has_intel_script(1));
 CHECK(!survival_snapshot("suspend-after"));
 /* Controlled win fixture to test result publication and next-map persistence. */
 for(unsigned p=2;p<ARMY_SLOT_COUNT;++p)if(MAP_STATE->players[p].controller==PLAYER_CONTROLLER_AI)MAP_STATE->players[p].unk_33=1;
 port_match_check();CHECK(port_match_finished() && port_match_winner()==1);
 unsigned maps=gPlayRecords.survivalMapsWon[2];CHECK(port_survival_finish(1)==1);CHECK(port_survival_can_resume()==1);
 CHECK(!port_battle_save_map_for(PORT_SUSPEND_SURVIVAL));CHECK(!port_survival_finish(1));
 port_survival_abandon();CHECK(port_retail_progress_load(0));CHECK(gPlayRecords.survivalMapsWon[2]==(maps<999999?maps+1:maps));
 CHECK(port_survival_resume()==1 && port_survival_map_index()==1 && port_survival_remaining()==remaining);
 CHECK(!survival_test_prepare());CHECK(!survival_deploy_test());CHECK(port_survival_remaining()==remaining);
 CHECK(!survival_snapshot("checkpoint-resumed"));
 CHECK(port_match_yield() && port_match_finished());CHECK(port_survival_finish(port_match_winner())==0);
 CHECK(!port_survival_can_resume());
 if(port_retail_save_enabled()){
  CHECK(port_retail_save_read(getenv("AWDS_RETAIL_SAVE"),after,msg,sizeof(msg)));
  CHECK(!(after->battle_mask&(1u<<1)) && !after->progress.playRecords.unk_0d);
  CHECK((before->battle_mask&~2u)==(after->battle_mask&~2u));
  for(unsigned id=2;id<=6;++id)if(before->battle_mask&(1u<<id))CHECK(!memcmp(&before->battles[id-1],&after->battles[id-1],sizeof(BattleSaveRecord)));
  CHECK(before->design_mask==after->design_mask && !memcmp(before->design_maps,after->design_maps,sizeof(before->design_maps)));
 }
 free(before);free(after);port_front_close();puts("PASS: Survival imported run, suspend/restore, inter-map checkpoint, result cleanup and unrelated save records");return 0;
}

/* Controlled last-map and Champion-loss fixtures. No claim of an entire
 * naturally played course. Validate original record/reward calculations. */
static int survival_finish_checks(void){
 CHECK(port_retail_progress_load(0));
 port_front_dual(1);port_front_intro_enable(0);CHECK(!port_front_init());
 int Survival_GetMapCount(int);
 unsigned clears=gPlayRecords.survivalRunsCleared[2],maps=gPlayRecords.survivalMapsWon[2];
 unsigned co=CO_JAKE,tag=CO_RACHEL;
 CHECK(port_survival_start(1));data_022a7b80.mapIndex=Survival_GetMapCount(1)-1;
 memset(&gPlayRecords.survivalRecords[1],0,sizeof(SurvivalRecord));GameFlag_Set(46,0);
 CHECK(!survival_test_prepare());
 CHECK(port_war_choose_cos(co,tag));CHECK(!survival_deploy_test());
 void Player_SpendFunds(int,int);Player_SpendFunds(1,1000);
 gPlayRecords.coRecords[co].experience=100;gPlayRecords.coRecords[tag].experience=200;
 unsigned exp=gPlayRecords.coRecords[co].experience,left=port_survival_remaining();
 for(unsigned p=2;p<ARMY_SLOT_COUNT;++p)if(MAP_STATE->players[p].controller==PLAYER_CONTROLLER_AI)MAP_STATE->players[p].unk_33=1;
 port_match_check();CHECK(port_match_finished() && port_match_winner()==1);
 CHECK(port_survival_finish(1)==0);CHECK(!port_survival_active() && !port_survival_can_resume());
 const PortSurvivalSummary *summary=port_survival_summary();
 CHECK(summary->completed && summary->mode==1 && summary->maps==(unsigned)Survival_GetMapCount(1) && summary->left==left && summary->grade==5);
 CHECK(summary->co[0]==co && summary->co[1]==tag && summary->experience_before[0]==100 && summary->experience_before[1]==200);
 port_front_survival_summary();CHECK(!port_front_draw(pixels));dump("build/native/survival-summary-basic-lower.ppm");CHECK(!port_front_draw_top(pixels));dump("build/native/survival-summary-basic-upper.ppm");front_tap(PAD_BUTTON_A);

 CHECK(port_retail_progress_load(0));CHECK(GameFlag_IsSet(46));
 CHECK(gPlayRecords.survivalRunsCleared[2]==(clears<999999?clears+1:clears));CHECK(gPlayRecords.survivalMapsWon[2]==(maps<999999?maps+1:maps));
 CHECK(gPlayRecords.survivalRecords[1].co==co && gPlayRecords.survivalRecords[1].tagCo==tag && gPlayRecords.survivalRecords[1].value==left);
 unsigned gain=data_022a7b80.points+left/200;if(gain>9999)gain=9999;
 CHECK(gPlayRecords.coRecords[co].experience==exp+gain && gPlayRecords.coRecords[tag].experience==200+gain);
 fprintf(stderr,"Basic completion fixture: remaining=%u record=%u COs=%u/%u experience=%u -> %u\n",left,gPlayRecords.survivalRecords[1].value,co,tag,exp,gPlayRecords.coRecords[co].experience);
 CHECK(port_survival_start(4));data_022a7b80.mapIndex=2;
 memset(&gPlayRecords.survivalRecords[4],0,sizeof(SurvivalRecord));
 CHECK(!survival_test_prepare());CHECK(!survival_deploy_test());CHECK(port_match_yield() && port_match_finished());
 CHECK(port_survival_finish(port_match_winner())==0);CHECK(!port_survival_can_resume());
 summary=port_survival_summary();CHECK(!summary->completed && summary->mode==4 && summary->maps==2 && !summary->left && summary->bonus==15);
 port_front_survival_summary();CHECK(!port_front_draw(pixels));dump("build/native/survival-summary-champion-lower.ppm");CHECK(!port_front_draw_top(pixels));dump("build/native/survival-summary-champion-upper.ppm");front_tap(PAD_BUTTON_A);
 CHECK(port_retail_progress_load(0));
 CHECK(gPlayRecords.survivalRecords[4].value==2 && gPlayRecords.survivalRecords[4].co==co);
 port_front_close();puts("PASS: Basic course completion, unlock, records and Champion loss fixtures");return 0;
}

/* Exercise a day-two retail suspend for every course, without modifying
 * the production controller or any non-Survival record. */
static int survival_all_suspend_checks(void){
 CHECK(port_retail_save_enabled() && port_retail_progress_load(0));
 port_front_dual(1);port_front_intro_enable(0);CHECK(!port_front_init());
 for(unsigned mode=0;mode<6;++mode){
  CHECK(port_survival_start(mode));CHECK(!survival_test_prepare());
  CHECK(port_war_choose_cos(CO_SASHA,CO_COLIN));CHECK(!survival_deploy_test());
  CHECK(!survival_cpu_frames(2,60000,mode%3==0));CHECK(!port_match_finished());
  if(mode%3==0)for(unsigned i=0;i<120;++i)port_survival_tick();
  if(mode%3==1){void Player_SpendFunds(int,int);Player_SpendFunds(1,1000);}
  unsigned remaining=port_survival_remaining(),map=port_survival_current_map(),seed=gRngState;
  CHECK(port_battle_save_write());CHECK(port_survival_can_resume()==2);
  port_survival_abandon();CHECK(port_retail_progress_load(0));CHECK(port_survival_resume()==2);
  PortRetailAi_Reset();port_task_destroy_all(&runtime);port_memory_reset();port_task_init(&runtime);port_event_prepare();
  port_battle_save_select(PORT_SUSPEND_SURVIVAL);CHECK(!port_task_start(&runtime,load));CHECK(!runtime.failed);
  CHECK(MAP_STATE->gameMode==GAME_MODE_SURVIVAL && MAP_STATE->day==2 && MAP_STATE->currentPlayer==1);
  CHECK(port_survival_course_mode()==mode && port_survival_current_map()==map && port_survival_remaining()==remaining && gRngState==seed);
  CHECK((MAP_STATE->players[1].front.id&CO_ID_MASK)==CO_SASHA && (MAP_STATE->players[1].back.id&CO_ID_MASK)==CO_COLIN);
  CHECK(!port_map_view_init());port_map_camera_follow(1);port_input_init();CHECK(port_survival_events_begin(0));CHECK(!port_campaign_busy() && port_campaign_has_intel_script(1));
  printf("PASS: retail-format Survival suspend mode=%u map=%u budget=%u\n",mode,map,remaining);
  port_survival_abandon();
 }
 port_front_close();return 0;
}
/* Test a battle that ends by ordinary play, rather than a forced result.
 * Both sides use the existing retail CPU in this test only. */
static int survival_self_play_checks(void){
 CHECK(port_retail_progress_load(0));port_front_dual(1);port_front_intro_enable(0);CHECK(!port_front_init());
 CHECK(port_survival_start(2));CHECK(!survival_test_prepare());CHECK(port_war_choose_cos(CO_KANBEI,0));CHECK(!survival_deploy_test());
 MAP_STATE->players[1].controller=PLAYER_CONTROLLER_AI;MAP_STATE->players[1].aiBehaviour=AI_BEHAVIOUR_GENERAL;
 CHECK(!survival_cpu_frames(0,250000,0));CHECK(port_match_finished() && war_cpu_actions>0 && war_cpu_attacks>0);
 MAP_STATE->players[1].controller=PLAYER_CONTROLLER_HUMAN;
 unsigned winner=port_match_winner();CHECK(!survival_snapshot("selfplay-finish"));
 int next=port_survival_finish(winner);CHECK(next==(winner==1));
 if(next)CHECK(port_survival_map_index()==1 && port_survival_can_resume()==1);else CHECK(!port_survival_can_resume());
 printf("PASS: naturally resolved Survival CPU self-play, winner=%u day=%u actions=%u\n",winner,MAP_STATE->day,war_cpu_actions);
 port_survival_abandon();port_front_close();return 0;
}
