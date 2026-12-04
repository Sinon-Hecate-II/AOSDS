#include "campaign_skills.h"
#include "campaign_objects.h"
#include "campaign_satellite.h"
#include "campaign_satellite_view.h"
#include "game/map_object.h"
#include "game/skills.h"
#include "retail_save.h"
#include "campaign_battle.h"
#include "two_front.h"
#include "game/play_records.h"
#include "camera_state.h"
#include "map_animation.h"
#include "game/unlocks.h"
#include "game/event_script.h"
#include "combat_state.h"
#include "power_state.h"
#include "game/ai_unit_action.h"
#include "game/unit_action.h"
#include "retail_ai/capture_view.h"
static unsigned campaign_check_map,campaign_branch_mask,campaign_tag_mask;
static int campaign_views(void){
 port_map_camera_follow(0);port_camera_prepare(-1);
#ifdef AWDS_RETAIL_AI_INTEGRATION
 void PortRetailAi_CargoTick(void);PortRetailAi_CargoTick();
 int PortRetailAi_ServiceViewDraw(u32*),PortRetailAi_DiveViewDraw(u32*),PortRetailAi_HeldDraw(u32*);
 CHECK(PortRetailAi_ServiceViewDraw(pixels)>=0 && PortRetailAi_DiveViewDraw(pixels)>=0 && PortRetailAi_HeldDraw(pixels)>=0);
#endif
 CHECK(PortRetailAi_CaptureViewDraw(pixels)>=0);
 if(port_power_present_active())CHECK(port_power_present_draw(pixels)>=0);return 0;
}
static void campaign_prepare_fixture(void)
{
 if (port_campaign_prepare(campaign_check_map)) port_task_fault("campaign fixture battle setup");
 if (port_map_view_init()) port_task_fault("campaign fixture map graphics setup");
}
static int campaign_drain(void){
 unsigned frame=0,quiet=0;
 do{
  port_match_check();
  port_campaign_tick((frame++&1)?PAD_BUTTON_A:0);
  unsigned id=port_campaign_text_id();
  if(id==0x3e00001f){void port_feedback_cursor(u32*,unsigned);CHECK(port_campaign_check_pointer());memset(pixels,0,sizeof(pixels));port_feedback_cursor(pixels,0);for(unsigned q=0;q<256*192;++q)CHECK(!pixels[q]);}
  if(campaign_check_map==225 && id==0x3d000008){for(unsigned q=0;q<256*192;++q)pixels[q]=0xff123456;CHECK(!port_campaign_draw_upper(pixels));for(unsigned q=0;q<256*192;++q)CHECK(pixels[q]==0xff123456);CHECK(!port_campaign_draw(pixels));CHECK(pixels[256]==0xffff2929 && pixels[80*256]==0xff123456);dump("build/native/campaign-mission2-enemy-top-window.ppm");}
if(id>=0x3a000015 && id<=0x3a000017)campaign_branch_mask|=1u<<(id-0x3a000015);
  if(id>=0x37000007 && id<=0x3700000b)campaign_tag_mask|=1u<<(id-0x37000007);
  port_battle_input_ai(0);CHECK(!port_task_frame(&runtime));
  CHECK(!campaign_views());
  CHECK(port_campaign_draw(pixels)>=0 && port_campaign_draw_upper(pixels)>=0 && !runtime.failed);
  CHECK(frame<12000);
  if(!port_campaign_busy() && !PortRetailAi_CaptureViewPending() && !port_camera_busy())++quiet;else quiet=0;
 }while(port_campaign_busy() || PortRetailAi_CaptureViewPending() || port_camera_busy() || quiet<2);
 return 0;
}
static void campaign_press(u16 key)
{
 port_front_input(key);
 port_front_input(0);
}

static int campaign_skills_checks(void)
{
 const char *base = "build/native/campaign-skill-check";
 const char *loadout = "build/native/campaign-skill-check.1.skills";
 remove(loadout);
#ifdef _WIN32
 CHECK(!_putenv_s("AWDS_CAMPAIGN_SAVE", base));
#else
 CHECK(!setenv("AWDS_CAMPAIGN_SAVE", base, 1));
#endif
 port_campaign_progress_open(0);
 port_front_intro_enable(0);
 port_front_dual(1);
 CHECK(!port_front_init());
 CHECK(port_front_campaign_preview(5));
 campaign_press(PAD_BUTTON_A);
 for (unsigned guard = 0; port_front_campaign_phase() != 7; ++guard) {
  CHECK(guard < 400);
  CHECK(!port_front_draw(pixels));
  campaign_press(PAD_BUTTON_A);
 }
 CHECK(port_front_campaign_co() == CO_JAKE);
 campaign_press(PAD_BUTTON_X);
 CHECK(port_front_campaign_phase() == 7);

 // Retail rank and story flags normally arrive from the imported profile.
 gPlayRecords.coRecords[CO_JAKE].experience = 1000;
 GameFlag_Set(39, 1);
 CHECK(port_campaign_skill_rank(CO_JAKE) == 1);
 CHECK(port_campaign_skill_rank(CO_RACHEL) == 0);
 ForceRankScreen columns = {.rank = 1};
 port_campaign_skill_columns(&columns);
 CHECK(columns.columns[1].count && !columns.columns[2].count);
 CHECK(!columns.columns[FORCE_RANK_COLUMN_SPECIAL].count);
 GameFlag_Set(33, 1);
 port_campaign_skill_columns(&columns);
 CHECK(columns.columns[FORCE_RANK_COLUMN_SPECIAL].count == 3);
 GameFlag_Set(33, 0);
 unsigned first = columns.columns[1].skills[0];
 CHECK(first >= SKILL_RANK_BRUISER);

 CHECK(!port_front_click(240, 112)); // Retail selector Skill button (V2.49 layout).
 CHECK(port_front_campaign_phase() == 10);
 CHECK(!port_front_draw(pixels));
 dump("build/native/campaign-force-rank-grid.ppm");
 CHECK(!port_front_draw_top(pixels));
 dump("build/native/campaign-force-rank-details.ppm");
 campaign_press(PAD_KEY_RIGHT); // Rank 1 skips all locked ranks.
 campaign_press(PAD_KEY_LEFT);
 CHECK(!port_front_click(8, 60)); // First rank, first skill.
 campaign_press(PAD_BUTTON_X); // Clear, then equip again with the keyboard.
 campaign_press(PAD_BUTTON_A);
 campaign_press(PAD_BUTTON_B);
 CHECK(port_front_campaign_phase() == 7);
 ForceRankSet saved;
 port_campaign_skill_read(CO_JAKE, saved);
 CHECK(saved[0] == first && !saved[1]);
 memset(data_02290118.forceRankSets[CO_JAKE], 0, sizeof(ForceRankSet));
 port_campaign_progress_open(0);
 port_campaign_skill_read(CO_JAKE, saved);
 CHECK(saved[0] == first);

 campaign_check_map = 228;
 CHECK(!port_task_start(&runtime, campaign_prepare_fixture));
 CHECK(CheckSkillsEquipped(MAP_STATE->players[1].skills[0], first));
 CHECK(!CheckSkillsEquipped(MAP_STATE->players[2].skills[0], first));
 CHECK(port_campaign_begin() && !campaign_drain());
 CHECK(port_battle_save_write() && port_battle_save_load() && port_campaign_resume());
 CHECK(CheckSkillsEquipped(MAP_STATE->players[1].skills[0], first));
 CHECK(!runtime.failed);
 const char *retail="build/native/campaign-suspend-check.sav";
 remove(retail);
#ifdef _WIN32
 CHECK(!_putenv_s("AWDS_SAVE_FORMAT","retail"));
 CHECK(!_putenv_s("AWDS_RETAIL_SAVE",retail));
#else
 CHECK(!setenv("AWDS_SAVE_FORMAT","retail",1));
 CHECK(!setenv("AWDS_RETAIL_SAVE",retail,1));
#endif
 CHECK(port_retail_save_prepare());
 port_campaign_progress_open(1);
 MAP_STATE->day=7;
 CHECK(port_battle_save_write());
 CHECK(port_battle_save_map_for(1)==campaign_check_map && !port_battle_save_map_for(0));
 CHECK(port_campaign_skill_write(CO_JAKE,saved));
 PortRetailSave *image=malloc(sizeof(*image));
 char why[192];
 CHECK(image && port_retail_save_read(retail,image,why,sizeof(why)));
 CHECK(image->battle_mask==(1u<<3));
 CHECK(image->progress.playRecords.profiles[1].unk_06==7);
 CHECK(image->progress.playRecords.profiles[1].unk_0c==campaign_check_map);
 CHECK(image->progress.profileBlocks[1].progress.forceRankSets[CO_JAKE][0]==first);
 const unsigned versus_set=2;
 CHECK(port_versus_progress_save_skills(CO_JAKE,versus_set,saved));
 CHECK(port_retail_save_read(retail,image,why,sizeof(why)) &&
       image->progress.playRecords.coRecords[CO_JAKE].setsMode2[versus_set][0]==first);
 free(image);
 port_battle_save_select(1);
 CHECK(port_battle_save_load() && port_campaign_resume());
 CHECK(MAP_STATE->day==7 && CheckSkillsEquipped(MAP_STATE->players[1].skills[0],first));
 u32 after[CO_COUNT]={0};
 after[CO_JAKE]=1000;
 CHECK(port_campaign_progress_finish(campaign_check_map-PORT_CAMPAIGN_FIRST,1,0,250,after,1,7,250));
 CHECK(!port_battle_save_map_for(1));
 remove(retail);
 remove(loadout);
 port_front_close();
 puts("PASS: Force Rank gate, rank and special columns, keyboard/pointer picker, profile persistence, battle and suspend");
 return 0;
}

static int campaign_experience_checks(void)
{
 void LinkPlayer_MarkDefeated(int player, int code);
 const char *base = "build/native/campaign-experience-check";
 const char *profile = "build/native/campaign-experience-check.1";
 remove(profile);
#ifdef _WIN32
 CHECK(!_putenv_s("AWDS_CAMPAIGN_SAVE", base));
#else
 CHECK(!setenv("AWDS_CAMPAIGN_SAVE", base, 1));
#endif
 FILE *old = fopen(profile,"wb");
 CHECK(old);
 CHECK(fputs("AWDS-CAMPAIGN-1 10000000\n",old) >= 0);
 CHECK(!fclose(old));
 port_campaign_progress_open(0);
 CHECK(port_campaign_progress_exists() && !port_campaign_progress_done());
 port_front_intro_enable(0);
 port_front_dual(1);
 CHECK(!port_front_init());
 CHECK(port_front_campaign_preview(1));
 campaign_check_map = 224;
 CHECK(!port_task_start(&runtime,campaign_prepare_fixture));
 CHECK(port_campaign_begin() && !campaign_drain());

 GameFlag_Set(39,0);
 CHECK(MAP_STATE->players[1].front.id == CO_JAKE);
 gPlayRecords.coRecords[CO_JAKE].experience = 875;
 unsigned enemy_co = MAP_STATE->players[2].front.id;
 unsigned enemy_experience = gPlayRecords.coRecords[enemy_co].experience;
 CHECK(!port_campaign_skill_rank(CO_JAKE));
 MAP_STATE->players[1].mostTurnKills = 1;
 MAP_STATE->players[1].destroyedCounts[0] = 1;
 CHECK(port_battle_save_write());
 for (unsigned attempt = 0; attempt < 3; ++attempt) {
  if (attempt) {
   CHECK(port_battle_save_load() && port_campaign_resume());
   u32 checkpoint = port_battle_campaign_checkpoint();
   CHECK(checkpoint && port_campaign_progress_checkpoint_best(checkpoint) == 330);
   CHECK(port_battle_save_write() && port_battle_campaign_checkpoint() == checkpoint);
   if (attempt == 2) ++MAP_STATE->players[1].destroyedCounts[0];
  }
  LinkPlayer_MarkDefeated(2,128);
  port_match_check();
  CHECK(!campaign_drain());
  CHECK(port_match_finished() && port_match_winner() == 1);
  CHECK(gPlayRecords.coRecords[CO_JAKE].experience == (attempt ? 1205u : 875u));
  CHECK(port_campaign_return() == 1);
  CHECK(gPlayRecords.coRecords[CO_JAKE].experience == (attempt == 2 ? 1235u : 1205u));
  CHECK(gPlayRecords.coRecords[enemy_co].experience == enemy_experience);
 }
 CHECK(!port_campaign_return());
 CHECK(port_campaign_skill_rank(CO_JAKE) == 1);
 CHECK(port_campaign_progress_done() == 1);
 gPlayRecords.coRecords[CO_JAKE].experience = 0;
 GameFlag_Set(39,0);
 port_campaign_progress_open(0);
 CHECK(port_campaign_progress_mission() == 1);
 CHECK(gPlayRecords.coRecords[CO_JAKE].experience == 1235);
 CHECK(port_campaign_skill_rank(CO_JAKE) == 1);
 remove(profile);
 port_front_close();
 puts("PASS: original score-to-EXP, first rank-up, profile migration, persistence and suspended battle replay credit");
 return 0;
}

static int campaign_music_checks(void)
{
 static const EventScriptCommand dialogue_fade[] = {
  {.opcode = EVENT_OP_PLAY_SONG, .arg = 63},
  {.opcode = EVENT_OP_FADE_OUT_SONG_AFTER_REQUEST},
  {.opcode = EVENT_OP_WAIT, .arg = 40},
  {.opcode = EVENT_OP_RELEASE_INPUT},
  {.opcode = EVENT_OP_END},
 };
 static const EventScriptCommand explicit_theme[] = {
  {.opcode = EVENT_OP_PLAY_SONG, .arg = 63},
  {.opcode = EVENT_OP_PLAY_CO_THEME},
  {.opcode = EVENT_OP_WAIT, .arg = 5},
  {.opcode = EVENT_OP_END},
 };

 MAP_STATE->musicReady = 1;
 for (unsigned co = 1; co < CO_COUNT; ++co) {
  unsigned player = co % 2 + 1;
  MAP_STATE->currentPlayer = player;
  MAP_STATE->players[player].front.id = co;
  CHECK(port_battle_music() == gCoTable[co].theme);
 }
 MAP_STATE->currentPlayer = 1;
 Player *player = &MAP_STATE->players[1];
 player->front.id = CO_CLONE_OLAF;
 CHECK(port_battle_music() == gCoTable[CO_OLAF].theme);
 player->front.id = CO_LASH;
 player->front.powerState = POWER_CO;
 CHECK(port_battle_music() == 28);
 player->front.powerState = POWER_SUPER;
 CHECK(port_battle_music() == 32);
 player->back.id = CO_HAWKE;
 player->tagPowerHalf = TAG_POWER_FRONT;
 CHECK(port_battle_music() == 47);
 MAP_STATE->musicReady = 0;
 CHECK(port_battle_music() == UINT32_MAX);

 port_front_intro_enable(0);
 port_front_dual(1);
 CHECK(!port_front_init());
 CHECK(port_front_campaign_preview(1));
 campaign_check_map = 224;
 CHECK(!port_task_start(&runtime, campaign_prepare_fixture));
 CHECK(port_campaign_begin() && !campaign_drain());
 MAP_STATE->musicReady = 1;
 unsigned theme = gCoTable[MAP_STATE->players[1].front.id].theme;
 CHECK(port_battle_music() == theme);

 EventScript_Start(dialogue_fade);
 port_campaign_tick(0);
 CHECK(port_battle_music() == 63);
 for (unsigned i = 0; i < 33; ++i) port_campaign_tick(0);
 CHECK(port_campaign_busy() && port_battle_music() == UINT32_MAX);
 CHECK(!campaign_drain());
 CHECK(MAP_STATE->currentPlayer == 1 && port_battle_music() == theme);

 EventScript_Start(explicit_theme);
 port_campaign_tick(0);
 CHECK(port_campaign_busy() && port_battle_music() == theme);
 CHECK(!campaign_drain() && !runtime.failed);
 port_front_close();
 puts("PASS: the whole CO roster, cloned CO themes, power music and same-turn campaign dialogue handoff");
 return 0;
}

static int campaign_navigation_checks(void)
{
 const char *save_base = "build/native/campaign-replay-check";
 const char *save_path = "build/native/campaign-replay-check.1";
 remove(save_path);
#ifdef _WIN32
 CHECK(!_putenv_s("AWDS_CAMPAIGN_SAVE", save_base));
#else
 CHECK(!setenv("AWDS_CAMPAIGN_SAVE", save_base, 1));
#endif
 port_front_intro_enable(0);
 port_front_dual(1);
 port_campaign_progress_open(0);
 CHECK(!port_front_init());
 CHECK(port_front_campaign_preview(1));
 campaign_press(PAD_KEY_RIGHT);
 CHECK(port_front_campaign_mission() == 0);
 port_front_campaign_unlock_all(1);
 unsigned last_playable_map = PORT_CAMPAIGN_FIRST;
 for (unsigned map = PORT_CAMPAIGN_FIRST + 1; map <= PORT_CAMPAIGN_LAB_LAST; ++map) {
  if (!port_campaign_playable(map)) continue;
  campaign_press(PAD_BUTTON_R);
  CHECK(port_front_map_id() == map);
  last_playable_map = map;
 }
 campaign_press(PAD_BUTTON_R);
 CHECK(port_front_campaign_mission() == 0);
 campaign_press(PAD_BUTTON_L);
 CHECK(port_front_map_id() == last_playable_map);
 port_front_campaign_unlock_all(0);

 for (unsigned mission = 0; mission < 10; ++mission) port_campaign_progress_clear(mission);
 port_campaign_progress_open(0);
 CHECK(port_campaign_progress_mission() == 10);
 CHECK(port_front_campaign_preview(11));
 campaign_press(PAD_KEY_LEFT);
 campaign_press(PAD_KEY_LEFT);
 CHECK(port_front_campaign_mission() == 8);
 campaign_press(PAD_KEY_RIGHT);
 CHECK(port_front_campaign_mission() == 9);

 // Hit Mission 8's completed flag using its original world coordinates.
 int x, y;
 port_front_campaign_view(&x, &y);
 CHECK(!port_front_click(256 - x + 8, 156 - y + 8));
 CHECK(port_front_campaign_mission() == 7 && port_front_campaign_phase() == 4);
 campaign_press(PAD_BUTTON_A);
 CHECK(port_front_campaign_phase() == 5);
 campaign_press(PAD_BUTTON_B);
 CHECK(port_front_campaign_phase() == 4);

 port_front_campaign_return(1);
 CHECK(port_front_campaign_mission() == 7 && port_campaign_progress_mission() == 10);
 campaign_press(PAD_KEY_RIGHT);
 campaign_press(PAD_KEY_RIGHT);
 campaign_press(PAD_KEY_RIGHT);
 CHECK(port_front_campaign_mission() == 10);
 campaign_press(PAD_KEY_RIGHT);
 CHECK(port_front_campaign_mission() == 0);
 port_front_close();
 remove(save_path);
 puts("PASS: arrow and pointer replay selection preserves the saved campaign frontier");
 return 0;
}

#ifdef AWDS_RETAIL_AI_INTEGRATION
static int mission9_checks(void){
 void LinkPlayer_MarkDefeated(int player,int code);
 port_front_dual(1);
 port_campaign_enable_linked(1);
 CHECK(!port_front_init());
 CHECK(port_front_campaign_preview(9));
 campaign_check_map=232;
 CHECK(!port_task_start(&runtime,campaign_prepare_fixture));
 CHECK(port_campaign_begin() && port_two_front_active());
 CHECK(!campaign_drain());
 CHECK(MAP_STATE->unk_1c4->unk_37==18);
 CHECK(data_027c027c->unk_48[1]->unk_1c4->unk_37==18);
 CHECK(!port_battle_save_write());
 CHECK(port_turn_end() && !campaign_drain());
 CHECK(port_turn_end() && port_two_front_current()==1 && !campaign_drain());
 LinkPlayer_MarkDefeated(2,128);
 port_match_check();
 CHECK(port_two_front_resolve() && port_two_front_current()==0);
 CHECK(!campaign_drain());
 LinkPlayer_MarkDefeated(2,128);
 port_match_check();
 CHECK(port_match_finished() && port_match_winner()==1);
 CHECK(!campaign_drain());
 CHECK(port_campaign_return() && port_front_campaign_mission()==9);
 port_front_close();
 puts("PASS: Mission 9 scripted setup, secondary merge and advancement to Mission 10");
 return 0;
}
static int campaign_launch_from_briefing(unsigned mission, unsigned picks)
{
 CHECK(port_front_campaign_preview(mission));
 campaign_press(PAD_BUTTON_A);
 unsigned frames = 0;
 while (port_front_campaign_phase() == 5 || port_front_campaign_phase() == 6) {
  CHECK(!port_front_draw(pixels) && !port_front_draw_top(pixels));
  campaign_press(PAD_BUTTON_A);
  CHECK(++frames < 400);
 }
 /* The V2.49 overview replaces sequential cards. Start confirms the
  * current legal deployment, whereas A opens the CO list. */
 (void)picks;
 if(port_front_campaign_phase()==7){
  CHECK(!port_front_draw(pixels));
  campaign_press(PAD_BUTTON_START);
 }
 CHECK(port_front_campaign_phase() == 9);
 int launch = 0;
 for (unsigned frame = 0; frame < 700 && !launch; ++frame) {
  CHECK(!port_front_draw(pixels) && !port_front_draw_top(pixels));
  launch = port_front_input(0);
 }
 CHECK(launch == 3);
 /* Direct fixture loads bypass the frontend Continue handler. */
 port_battle_save_select(PORT_SUSPEND_CAMPAIGN);
 return 0;
}

static int campaign_after_ten_checks(void)
{
 void LinkPlayer_MarkDefeated(int player, int code);
 port_front_intro_enable(0);
 port_front_dual(1);
 CHECK(!port_front_init());
 CHECK(port_campaign_map(234) && !port_campaign_playable(234));
 port_campaign_enable_linked(1);
 CHECK(port_battle_campaign_second_map(234) == 253);
 CHECK(!campaign_launch_from_briefing(11, 1));
 campaign_check_map = 234;
 CHECK(!port_task_start(&runtime, campaign_prepare_fixture));
 CHECK(port_campaign_begin() && port_campaign_linked());
 CHECK(MAP_STATE->players[1].front.id == CO_RACHEL);
 CHECK(data_027c027c->unk_48[1]->players[1].front.id == CO_JAKE);
 CHECK(MAP_STATE->players[2].front.id == CO_GRIMM);
 CHECK(data_027c027c->unk_48[1]->players[2].front.id == CO_SENSEI);
 CHECK(!campaign_drain());
 CHECK(port_turn_end() && !campaign_drain());
 CHECK(port_turn_end() && port_two_front_current() == 1 && !campaign_drain());
 LinkPlayer_MarkDefeated(2, 128);
 port_match_check();
 CHECK(port_two_front_resolve() && port_two_front_current() == 0);
 CHECK(!campaign_drain());
 LinkPlayer_MarkDefeated(2, 128);
 port_match_check();
 CHECK(!campaign_drain());
 CHECK(port_match_finished() && port_match_winner() == 1);
 CHECK(port_campaign_return() && port_front_campaign_mission() == 11);

 CHECK(!campaign_launch_from_briefing(12, 4));
 campaign_check_map = 235;
 CHECK(!port_task_start(&runtime, campaign_prepare_fixture));
 CHECK(port_campaign_begin() && !port_campaign_linked());
 CHECK(MAP_STATE->unk_1c4->playerCount == 3);
 CHECK(MAP_STATE->players[1].team == MAP_STATE->players[2].team);
 CHECK(MAP_STATE->players[1].team != MAP_STATE->players[3].team);
 CHECK(MAP_STATE->players[2].controller == PLAYER_CONTROLLER_HUMAN);
 CHECK(MAP_STATE->players[2].front.id != MAP_STATE->players[1].front.id);
 CHECK(MAP_STATE->players[3].front.id == CO_KINDLE && MAP_STATE->players[3].back.id == CO_JUGGER);
 CHECK(!campaign_drain());
 CHECK(!port_match_finished());
 CHECK(MAP_STATE->currentPlayer == 1);
 CHECK(port_turn_end());
 CHECK(MAP_STATE->currentPlayer == 2);
 CHECK(!campaign_drain());
 CHECK(port_turn_end());
 CHECK(MAP_STATE->currentPlayer == 3);
 CHECK(!campaign_drain());
 for (unsigned turn = 0; turn < 4; ++turn) {
  CHECK(port_turn_end());
  CHECK(!campaign_drain());
 }
 CHECK(MAP_STATE->day == 3 && MAP_STATE->currentPlayer == 1);
 CHECK(MAP_STATE->unk_1c4->weather == WEATHER_SNOW);
 CHECK(port_battle_save_write());
 CHECK(port_battle_save_load() && port_campaign_resume());
 CHECK(MAP_STATE->players[2].front.id == port_front_campaign_slot_co(2, 0));
 LinkPlayer_MarkDefeated(1, 128);
 LinkPlayer_MarkDefeated(3, 128);
 port_match_check();
 CHECK(!campaign_drain());
 CHECK(port_match_finished() && port_match_winner() == 1 && port_campaign_return());
 CHECK(!runtime.failed);
 CHECK(port_front_map_id() == 0xec);
 port_front_close();
 puts("PASS: missions 11 and 12 briefing, CO setup, turn handoff, results and Mission 12 suspend");
 return 0;
}
/* Leave navigation and the original event dispatcher in the loop, but set up
 * the last capture action directly so each map can be checked in minutes. */
static int campaign_capture_test_property(unsigned x, unsigned y)
{
 CHECK(!MAP_STATE->mapTiles->unitAt[MAP_TILE_INDEX(x,y)]);
 MapUnit *infantry = Unit_Create(x,y,UNIT_INFANTRY);
 CHECK(infantry);
 infantry->captureProgress = 10;
 MAP_STATE->visualMode = VISUAL_NONE;
 Map_RebuildUnitTiles();
 CHECK(port_battle_select(x,y) && !campaign_drain());
 CHECK(port_battle_support_available(8) && port_battle_support_action(8));
 CHECK(MAP_TILE_OWNER(MAP_TILE_AT(x,y)) == 1);
 CHECK(!campaign_drain());
 return 0;
}

static int campaign_spiral_pipe_check(void)
{
 /* A stock inner pipe seam has 99 HP. Arrange the last shot and go
  * through the ordinary Fire menu so targeting and tile removal run. */
 const unsigned target_x = 2, target_y = 4;
 unsigned at = MAP_TILE_INDEX(target_x,target_y);
 CHECK(MAP_TILE_TERRAIN(MAP_TILE_AT(target_x,target_y)) == TERRAIN_PIPE_SEAM);
 CHECK((MAP_STATE->tileHp[at] & 0x7f) == 99);
 CHECK(!MAP_STATE->mapTiles->unitAt[MAP_TILE_INDEX(2,3)]);
 MapUnit *attacker = Unit_Create(2,3,UNIT_MEGATANK);
 CHECK(attacker && attacker->ammo);
 unsigned ammo = attacker->ammo;
 MAP_STATE->tileHp[at] = 1;
 Map_RebuildUnitTiles();
 MAP_STATE->cursorX = attacker->x;
 MAP_STATE->cursorY = attacker->y;
 tap(PAD_BUTTON_A);
 tap(PAD_BUTTON_A);
 CHECK(port_menu_active() && port_battle_destination_can_fire());
 choose(0);
 MAP_STATE->cursorX = target_x;
 MAP_STATE->cursorY = target_y;
 tap(PAD_BUTTON_A);
 CHECK(!campaign_drain());
 CHECK(attacker->ammo == ammo-1 && (attacker->flags & MAP_UNIT_WAITED));
 CHECK(MAP_TILE_TERRAIN(MAP_TILE_AT(target_x,target_y)) != TERRAIN_PIPE_SEAM);
 return 0;
}

static int campaign_spiral_property_goal_check(void)
{
 CHECK(!campaign_launch_from_briefing(28,2));
 campaign_check_map = 0xfb;
 CHECK(!port_task_start(&runtime,campaign_prepare_fixture));
 CHECK(port_campaign_begin() && !campaign_drain());
 CHECK(MAP_STATE->propertyGoal == 15 && !port_match_finished());

 unsigned properties = MAP_STATE->players[1].propertyCount;
 for (unsigned y = 0; y < MAP_STATE->unk_1c4->mapHeight; ++y) {
  for (unsigned x = 0; x < MAP_STATE->unk_1c4->mapWidth; ++x) {
   if (MAP_TILE_AT(x,y) != MAP_TILE(TERRAIN_CITY,0) ||
       MAP_STATE->mapTiles->unitAt[MAP_TILE_INDEX(x,y)]) continue;
   if (properties == 14) {
    port_match_check();
    CHECK(MAP_STATE->players[1].propertyCount == 14 && !port_match_finished());
    CHECK(!campaign_capture_test_property(x,y));
    CHECK(port_match_finished() && port_match_winner() == 1);
    CHECK(MAP_TILE_OWNER(MAP_TILE_AT(3,1)) == 2);
    CHECK(port_campaign_return() == 1);
    return 0;
   }
   port_match_set_property(x,y,TERRAIN_CITY,1);
   ++properties;
  }
 }
 CHECK(0 && "Spiral Garden property goal fixture has too few neutral cities");
 return 1;
}

static int campaign_labs_checks(void)
{
 const char *save_base = "build/native/campaign-labs-check";
 const char *save_path = "build/native/campaign-labs-check.1";
 remove(save_path);
#ifdef _WIN32
 CHECK(!_putenv_s("AWDS_CAMPAIGN_SAVE", save_base));
#else
 CHECK(!setenv("AWDS_CAMPAIGN_SAVE", save_base, 1));
#endif
 port_campaign_progress_open(0);
 port_front_intro_enable(0);
 port_front_dual(1);
 CHECK(!port_front_init());
 CHECK(!port_campaign_map(0xfc) && !port_front_campaign_preview(29));
 const struct LabFixture {
  unsigned story, city_x, city_y, story_picks, enemy_slot;
  unsigned lab_x, lab_y, lab_picks, reward_flag, reward_unit;
 } labs[] = {
  {10, 9, 1, 2, 2, 10, 1, 4, 101, UNIT_BLACK_BOAT},
  {12, 17, 1, 4, 3, 7, 1, 2, 100, UNIT_BLACK_BOMB},
  {14, 23, 14, 2, 2, 3, 1, 2, 99, UNIT_PIPERUNNER},
 };
 void LinkPlayer_MarkDefeated(int player, int code);
 BOOL Campaign_CanPlayerBuildUnit(int player, int unit);
 for (unsigned i = 0; i < PORT_CAMPAIGN_LAB_COUNT; ++i) {
  const struct LabFixture *fixture = &labs[i];
  unsigned lab = PORT_CAMPAIGN_LAB_FIRST_INDEX + i;
  CHECK(!port_campaign_lab_unlocked(lab));
  for (unsigned story = 0; story + 1 < fixture->story; ++story)
   port_campaign_progress_clear(story);
  CHECK(!campaign_launch_from_briefing(fixture->story, fixture->story_picks));
  campaign_check_map = PORT_CAMPAIGN_FIRST + fixture->story - 1;
  CHECK(!port_task_start(&runtime, campaign_prepare_fixture));
  CHECK(port_campaign_begin() && !campaign_drain());
  CHECK(!GameFlag_IsSet(fixture->reward_flag));
  CHECK(MAP_TILE_TERRAIN(MAP_TILE_AT(fixture->city_x,fixture->city_y)) == TERRAIN_CITY);
  CHECK(!campaign_capture_test_property(fixture->city_x,fixture->city_y));
  CHECK(GameFlag_IsSet(i == 1 ? 1 : 0) && !port_campaign_lab_unlocked(lab));
  CHECK(port_battle_save_write() && port_battle_save_load() && port_campaign_resume());
  LinkPlayer_MarkDefeated(fixture->enemy_slot,128);
  port_match_check();
  CHECK(!campaign_drain() && port_match_winner() == 1);
  CHECK(port_campaign_return() == 1 && port_front_campaign_mission() == lab);
  GameFlag_Set(96+i,0);
  port_campaign_progress_open(0);
  CHECK(GameFlag_IsSet(96+i) && port_campaign_lab_unlocked(lab));
  CHECK(port_campaign_pending_lab(fixture->story) == lab);

  CHECK(!campaign_launch_from_briefing(lab+1,fixture->lab_picks));
  campaign_check_map = PORT_CAMPAIGN_FIRST + lab;
  CHECK(!port_task_start(&runtime, campaign_prepare_fixture));
  CHECK(port_campaign_begin() && !campaign_drain());
  CHECK(!Campaign_CanPlayerBuildUnit(1,fixture->reward_unit));
  CHECK(MAP_TILE_TERRAIN(MAP_TILE_AT(fixture->lab_x,fixture->lab_y)) == TERRAIN_LAB);
  if (i == 0) CHECK(MAP_STATE->unk_1c4->fog && MAP_STATE->players[1].team == MAP_STATE->players[2].team);
  if (i == 2) {
   CHECK(MAP_STATE->propertyGoal == 15);
   CHECK(!campaign_spiral_pipe_check());
  }
  CHECK(!campaign_capture_test_property(fixture->lab_x,fixture->lab_y));
  CHECK(port_match_finished() && port_match_winner() == 1);
  CHECK(GameFlag_IsSet(fixture->reward_flag));
  CHECK(port_campaign_return() == 1 && port_front_campaign_mission() == fixture->story);
  GameFlag_Set(fixture->reward_flag,0);
  port_campaign_progress_open(0);
  CHECK(GameFlag_IsSet(fixture->reward_flag) && Campaign_CanPlayerBuildUnit(1,fixture->reward_unit));
  CHECK(port_campaign_pending_lab(fixture->story) == fixture->story);
 }
 CHECK(port_campaign_progress_mission() == 14);
 CHECK(!campaign_spiral_property_goal_check());
 CHECK(!runtime.failed);
 port_front_close();
 remove(save_path);
 puts("PASS: three hidden-city branches, suspend, lab and property wins, pipe seam, rewards and return to story");
 return 0;
}

static int campaign_beyond_twelve_checks(void)
{
 void LinkPlayer_MarkDefeated(int player, int code);
 void Unit_Remove(int slot, int hide);
 port_front_intro_enable(0);
 port_front_dual(1);
 CHECK(!port_front_init());
 CHECK(!campaign_launch_from_briefing(13, 4));
 campaign_check_map = 0xec;
 CHECK(!port_task_start(&runtime, campaign_prepare_fixture));
 CHECK(port_campaign_begin() && !campaign_drain());
 CHECK(MAP_STATE->unk_1c4->fog && MAP_STATE->unk_1c4->playerCount == 3);
 CHECK(MAP_STATE->players[1].team == MAP_STATE->players[2].team);
 CHECK(MAP_STATE->players[2].controller == PLAYER_CONTROLLER_HUMAN);
 CHECK(MAP_STATE->players[3].front.id == CO_JAVIER);
 CHECK(MAP_STATE->players[3].back.id == CO_JESS);
 unsigned megatank = 0;
 for (unsigned slot = 129; slot < 179; ++slot) {
  if (MAP_STATE->units[slot].type == UNIT_MEGATANK) megatank = slot;
 }
 CHECK(megatank);
 Unit_Remove(megatank,1);
 Map_RebuildUnitTiles();
 CHECK(!campaign_drain() && GameFlag_IsSet(0));
 LinkPlayer_MarkDefeated(3,128);
 port_match_check();
 CHECK(!campaign_drain() && port_match_winner() == 1);
 CHECK(port_campaign_return() == 1 && port_front_map_id() == 0xed);

 CHECK(!campaign_launch_from_briefing(14, 2));
 campaign_check_map = 0xed;
 CHECK(!port_task_start(&runtime, campaign_prepare_fixture));
 CHECK(port_campaign_begin() && !campaign_drain());
 CHECK(MAP_STATE->players[2].front.id == CO_HAWKE);
 CHECK(MAP_STATE->unk_1c4->unk_37 == 18);

 unsigned cannons = 0;
 for (MapObject *object = MAP_STATE->objects; object->kind; ++object) {
  CHECK(object->kind == MAP_OBJECT_MINICANNON && object->hp == 99);
  CHECK(MAP_TILE_TERRAIN(MAP_TILE_AT(object->x,object->y)) == TERRAIN_MINICANNON);
  ++cannons;
 }
 CHECK(cannons >= 2);
 CHECK(port_battle_save_write() && port_battle_save_load() && port_campaign_resume());
 CHECK(MAP_STATE->objects[cannons-1].hp == 99);
 const MapObject *first = &MAP_STATE->objects[0];
 CHECK(first->x == 2 && first->y == 4 && first->variant == 3);
 CHECK(!MAP_STATE->mapTiles->unitAt[MAP_TILE_INDEX(3,4)]);
 MapUnit *shot_target = Unit_Create(3,4,UNIT_MEGATANK);
 CHECK(shot_target && shot_target->hp == 100);
 Map_RebuildUnitTiles();
 CHECK(port_turn_end() && !campaign_drain() && MAP_STATE->currentPlayer == 2);
 CHECK(MAP_STATE->objects[0].state == 0 && shot_target->hp == 70);
 CHECK(port_turn_end() && !campaign_drain() && MAP_STATE->currentPlayer == 1);

 /* Shorten the test at the last cannon, then use the player's Fire menu.
  * The native action must spend ammo, destroy the object and trigger a win. */
 MapObject *last = &MAP_STATE->objects[0];
 unsigned cannon_x = last->x, cannon_y = last->y;
 last->hp = 1;
 for (unsigned i = 1; i < cannons; ++i) MAP_STATE->objects[i].hp = 0;
 MapUnit *attacker = NULL;
 for (unsigned y = 0; y < MAP_STATE->unk_1c4->mapHeight && !attacker; ++y) {
  for (unsigned x = 0; x < MAP_STATE->unk_1c4->mapWidth; ++x) {
   int distance = abs((int)x-(int)cannon_x) + abs((int)y-(int)cannon_y);
   if (distance != 3 || MAP_TILE_TERRAIN(MAP_TILE_AT(x,y)) != TERRAIN_PLAIN ||
       MAP_STATE->mapTiles->unitAt[MAP_STATE->mapTiles->rowStart[y]+x]) continue;
   attacker = Unit_Create(x,y,UNIT_ARTILLERY);
   break;
  }
 }
 CHECK(attacker && attacker->ammo);
 unsigned ammo = attacker->ammo;
 Map_RebuildUnitTiles();
 MAP_STATE->cursorX = attacker->x;
 MAP_STATE->cursorY = attacker->y;
 tap(PAD_BUTTON_A);
 tap(PAD_BUTTON_A);
 CHECK(port_menu_active() && port_battle_destination_can_fire());
 choose(0);
 MAP_STATE->cursorX = cannon_x;
 MAP_STATE->cursorY = cannon_y;
 tap(PAD_BUTTON_A);
 CHECK(!last->hp);
 CHECK(!campaign_drain());
 CHECK(attacker->ammo == ammo-1 && (attacker->flags & MAP_UNIT_WAITED));
 CHECK(MAP_TILE_TERRAIN(MAP_TILE_AT(cannon_x,cannon_y)) == TERRAIN_PLAIN);
 port_match_check();
 CHECK(port_match_finished() && port_match_winner() == 1);
 CHECK(port_campaign_return() == 1);
 CHECK(port_front_map_id() == 0xee);

 port_campaign_enable_linked(1);
 CHECK(!campaign_launch_from_briefing(15, 2));
 campaign_check_map = 0xee;
 CHECK(!port_task_start(&runtime, campaign_prepare_fixture));
 CHECK(port_campaign_begin() && port_campaign_linked() && !campaign_drain());
 CHECK(MAP_STATE->secondMapId == 0xfe);
 CHECK(MAP_STATE->unk_1c4->unk_37 == 18);
 CHECK(MAP_STATE->players[2].front.id == CO_JUGGER);
 CHECK(MAP_STATE->objects[0].kind == MAP_OBJECT_MINICANNON);
 CHECK(port_turn_end() && !campaign_drain());
 CHECK(port_turn_end() && port_two_front_current() == 1 && !campaign_drain());
 CHECK(MAP_STATE->unk_1c4->mapId == 0xfe);
 CHECK(MAP_STATE->players[2].front.id == CO_KOAL);
 CHECK(MAP_STATE->objects[0].kind == MAP_OBJECT_MINICANNON);

 for (MapObject *object = MAP_STATE->objects; object->kind; ++object) object->hp = 0;
 CHECK(MAP_STATE->units[1].type);
 MAP_STATE->units[1].flags |= MAP_UNIT_WAITED;
 CHECK(!campaign_drain());
 CHECK(port_match_finished() && port_match_winner() == 1);
 CHECK(port_two_front_resolve() && port_two_front_current() == 0);
 CHECK(!campaign_drain() && !port_match_finished());
 for (MapObject *object = MAP_STATE->objects; object->kind; ++object) object->hp = 0;
 CHECK(MAP_STATE->units[1].type);
 MAP_STATE->units[1].flags &= ~MAP_UNIT_WAITED;
 CHECK(!campaign_drain());
 MAP_STATE->units[1].flags |= MAP_UNIT_WAITED;
 CHECK(!campaign_drain());
 CHECK(port_match_finished() && port_match_winner() == 1);
 CHECK(port_campaign_return() == 1 && port_front_map_id() == 0xef);
 CHECK(!runtime.failed);
 port_front_close();
 puts("PASS: Verdant Hills, Snow Hunters and Omens and Signs, source objectives, suspend and linked results");
 return 0;
}
#endif

#ifdef AWDS_RETAIL_AI_INTEGRATION
static int launch_later_campaign_mission(unsigned mission, unsigned picks)
{
 CHECK(!campaign_launch_from_briefing(mission,picks));
 campaign_check_map = PORT_CAMPAIGN_FIRST + mission - 1;
 CHECK(!port_task_start(&runtime,campaign_prepare_fixture));
 CHECK(port_campaign_begin() && !campaign_drain());
 return 0;
}

static int campaign_destroy_object(MapObject *object)
{
 BOOL MapObject_GetTargetTile(MapObject *, s16 *);
 s16 target[2];
 CHECK(MapObject_GetTargetTile(object,target));
 object->hp = 1;
 const int weak_point = object->kind >= MAP_OBJECT_GRAND_BOLT_WEAK_POINT;
 MapUnit *attacker = NULL;
 for (int range = weak_point ? 1 : 3; range <= (weak_point ? 1 : 5) && !attacker; ++range) {
  for (unsigned y = 0; y < MAP_STATE->unk_1c4->mapHeight && !attacker; ++y) {
   for (unsigned x = 0; x < MAP_STATE->unk_1c4->mapWidth; ++x) {
    int distance = abs((int)x-target[0]) + abs((int)y-target[1]);
    unsigned terrain = MAP_TILE_TERRAIN(MAP_TILE_AT(x,y));
    if (distance != range ||
        (terrain != TERRAIN_PLAIN && terrain != TERRAIN_ROAD && terrain != TERRAIN_WOOD) ||
        MAP_STATE->mapTiles->unitAt[MAP_TILE_INDEX(x,y)]) continue;
    attacker = Unit_Create(x,y,weak_point ? UNIT_ANTI_AIR : UNIT_ROCKETS);
    break;
   }
  }
 }
 CHECK(attacker && attacker->ammo);
 unsigned ammo = attacker->ammo;
 Map_RebuildUnitTiles();
 MAP_STATE->cursorX = attacker->x;
 MAP_STATE->cursorY = attacker->y;
 tap(PAD_BUTTON_A);
 CHECK(port_campaign_object_target(attacker->x,attacker->y,target[0],target[1]));
 tap(PAD_BUTTON_A);
 CHECK(port_menu_active() && port_battle_destination_can_fire());
 choose(0);
 MAP_STATE->cursorX = target[0];
 MAP_STATE->cursorY = target[1];
 tap(PAD_BUTTON_A);
 CHECK(!campaign_drain());
 CHECK(attacker->ammo == ammo-1 && (attacker->flags & MAP_UNIT_WAITED));
 return 0;
}

static int hard_campaign_map_checks(void)
{
 int Shop_HardCampaign(u32);
 GameFlag_Set(0x20,0);
 GameFlag_Set(0x21,0);
 CHECK(Shop_HardCampaign(0x20)==SHOP_ITEM_LOCKED);
 GameFlag_Set(0x21,1);
 CHECK(Shop_HardCampaign(0x20)==SHOP_ITEM_FOR_SALE);
 GameFlag_Set(0x20,1);
 CHECK(Shop_HardCampaign(0x20)==SHOP_ITEM_BOUGHT);

 for(unsigned id=PORT_CAMPAIGN_FIRST;id<=PORT_CAMPAIGN_LAB_LAST;++id){
  if(!port_campaign_map(id))continue;
  CHECK(!port_battle_prepare_hard_campaign(id));
  unsigned maps[2]={id,port_battle_campaign_second_map(id)};
  for(unsigned front=0;front<1u+(maps[1]!=0);++front){
   data_027c0284=front;
   CHECK(MAP_STATE->gameMode==GAME_MODE_CAMPAIGN && MAP_STATE->coSelectPhase==1);
   CHECK(MAP_STATE->unk_1c4->mapId==maps[front]);
   CHECK(port_battle_hard_map_size(maps[front],MAP_STATE->unk_1c4->mapWidth,
                                 MAP_STATE->unk_1c4->mapHeight));
   if(Ov000_gMapHeaders[maps[front]].hardUnits){
    unsigned units=0;
    for(unsigned i=1;i<MAP_UNIT_COUNT;++i)units+=MAP_STATE->units[i].type!=0;
    CHECK(units>0);
   }
  }
  data_027c0284=0;
 }
 CHECK(port_battle_prepare_hard_campaign(1)==-1);
 CHECK(!port_battle_prepare(1) && MAP_STATE->gameMode==GAME_MODE_VERSUS && !MAP_STATE->coSelectPhase);
 CHECK(!runtime.failed);
 puts("PASS: Hard Campaign retail unlock states and every original Hard battlefield");
 return 0;
}

#ifdef AWDS_RETAIL_AI_INTEGRATION
static int ring_of_fire_view_checks(void)
{
 static u32 background[256*192];
 CHECK(!port_map_view_init_pair());
 MAP_STATE->cursorX=9;
 MAP_STATE->cursorY=10;
 port_map_camera_follow(1);
 port_map_animation_tick(0);
 CHECK(!port_map_camera_draw_current(pixels));
 memcpy(background,pixels,sizeof(background));
 dump("build/native/ring-of-fire-volcano.ppm");
 MapObject *object=&MAP_STATE->objects[0];
 CHECK(object->kind==MAP_OBJECT_VOLCANO);
 object->kind=0;
 CHECK(!port_map_camera_draw_current(pixels));
 object->kind=MAP_OBJECT_VOLCANO;
 CHECK(memcmp(background,pixels,sizeof(background)));
 Unk_02080440_48 *other=data_027c027c->unk_48[1];
 other->unk_1c4->scrollX=0;
 other->unk_1c4->scrollY=0;
 CHECK(!port_map_view_draw_other(pixels,0));
 memcpy(background,pixels,sizeof(background));
 dump("build/native/ring-of-fire-volcano-other.ppm");
 CHECK(other->objects[0].kind==MAP_OBJECT_VOLCANO);
 other->objects[0].kind=0;
 CHECK(!port_map_view_draw_other(pixels,0));
 other->objects[0].kind=MAP_OBJECT_VOLCANO;
 CHECK(memcmp(background,pixels,sizeof(background)));

 extern TilePointU16 *data_02167e98[];
 PortVolcano_Start(0,8,8,data_02167e98[0]);
 PortVolcano_Start(1,7,3,data_02167e98[0]);
 unsigned lower=0,upper=0,frames=0;
 while(PortVolcano_Pending()){
  CHECK(++frames<1000);
  port_map_camera_follow(0);
  port_camera_prepare(-1);
  memset(pixels,0,sizeof(background));
  CHECK(!PortRetailAi_CaptureViewDraw(pixels));
  for(unsigned i=0;i<256*192;++i)if(pixels[i]){++lower;break;}
  if(lower==10){
   CHECK(!port_map_camera_draw_current(pixels));
   CHECK(!PortRetailAi_CaptureViewDraw(pixels));
   dump("build/native/ring-of-fire-eruption.ppm");
   ++lower;
  }
  data_027c0284=1;
  memset(pixels,0,sizeof(background));
  CHECK(!PortVolcano_DrawOther(pixels,other->unk_1c4->scrollX,other->unk_1c4->scrollY));
  data_027c0284=0;
  for(unsigned i=0;i<256*192;++i)if(pixels[i]){++upper;break;}
 }
 CHECK(lower>12 && upper>12);
 return 0;
}
#endif

static int campaign_finale_checks(void)
{
 void LinkPlayer_MarkDefeated(int player, int code);
 void CurrentPlayer_SyncState(void);
 const unsigned picks[] = {6, 4, 2, 4, 6, 2};
 port_front_intro_enable(0);
 port_front_dual(1);
 port_campaign_enable_linked(1);
 port_campaign_progress_open(0);
 CHECK(!port_front_init());

 for (unsigned mission = 20; mission <= 25; ++mission) {
  fprintf(stderr, "Checking campaign mission %u\n", mission);
  CHECK(!launch_later_campaign_mission(mission, picks[mission - 20]));
  unsigned map = PORT_CAMPAIGN_FIRST + mission - 1;
  CHECK(MAP_STATE->unk_1c4->mapId == map);
  CHECK(port_two_front_active() == (mission == 22 || mission == 25));
  CHECK(port_campaign_draw(pixels) >= 0 && port_campaign_draw_upper(pixels) >= 0);
  if (mission == 20) {
   CHECK(MAP_STATE->unk_1c4->weather == WEATHER_SNOW);
   port_match_set_property(8, 2, TERRAIN_BASE, 1);
   port_match_set_property(8, 15, TERRAIN_BASE, 1);
   MAP_STATE->units[1].flags |= MAP_UNIT_WAITED;
   CHECK(!campaign_drain() && GameFlag_IsSet(0));
  }
  if (mission == 21) {
   MAP_STATE->currentPlayer = 3;
   CurrentPlayer_SyncState();
   port_campaign_turn();
   CHECK(!campaign_drain());
   CHECK(MAP_STATE->players[3].back.id == CO_CLONE_DRAKE);
   MAP_STATE->day = 3;
   MAP_STATE->currentPlayer = 1;
   CurrentPlayer_SyncState();
   port_campaign_turn();
   CHECK(!campaign_drain() && MAP_STATE->unk_1c4->weather == WEATHER_RAIN);
  }
  if (mission == 22) {
   CHECK(MAP_STATE->secondMapId == 0xff);
   CHECK(port_two_front_auto_co() == 1);
   CHECK(port_two_front_toggle_auto_co() && port_two_front_auto_co() == 0);
   CHECK(port_two_front_toggle_auto_co() && port_two_front_auto_co() == 1);
   CHECK(MAP_STATE->objects[0].kind == MAP_OBJECT_VOLCANO);
#ifdef AWDS_RETAIL_AI_INTEGRATION
   CHECK(!ring_of_fire_view_checks());
#endif
   for (unsigned x = 7; x <= 12; x += 5)
    for (unsigned y = 7; y <= 12; y += 5)
     port_match_set_property(x, y, TERRAIN_BASE, 1);
   MAP_STATE->units[1].flags |= MAP_UNIT_WAITED;
   CHECK(!campaign_drain());
   CHECK(data_027c027c->unk_48[1]->objects[0].kind == MAP_OBJECT_VOLCANO);
   CHECK(data_027c027c->unk_48[1]->objects[0].variant == 0);
  }
  if (mission == 23) {
   const unsigned towers[][2] = {{1, 4}, {16, 1}, {4, 16}, {19, 13}};
   for (unsigned i = 0; i < 4; ++i)
    port_match_set_property(towers[i][0], towers[i][1], TERRAIN_COM_TOWER, 1);
   MAP_STATE->units[1].flags |= MAP_UNIT_WAITED;
   CHECK(!campaign_drain() && port_match_finished() && port_match_winner() == 1);
  }
  if (mission == 24) {
   CHECK(MAP_STATE->objects[0].kind == MAP_OBJECT_BLACK_OBELISK);
   CHECK(!campaign_destroy_object(&MAP_STATE->objects[0]));
   CHECK(port_match_finished() && port_match_winner() == 1);
  }
  if (mission == 25) {
   unsigned port_map_ground_model(unsigned cell);
   /* Check selection of the two independently extracted model banks. */
   extern u16 art_data_02157f84_u16[480], art_data_02157bc4_u16[480];
   const u16 *finale_models=art_data_02157f84_u16, *normal_models=art_data_02157bc4_u16;
   CHECK(port_map_ground_model(0x0e) == finale_models[0x0e]);
   CHECK(port_map_ground_model(0x0e) != normal_models[0x0e]);
   CHECK(port_map_view_init_pair() == 0);
   MAP_STATE->cursorX = 9;
   MAP_STATE->cursorY = 3;
   port_map_camera_follow(1);
   CHECK(!port_map_camera_draw_current(pixels));
   dump("build/native/campaign-grand-bolt.ppm");
   CHECK(MAP_STATE->secondMapId == 0x100);
   CHECK(MAP_STATE->objects[0].kind == MAP_OBJECT_GRAND_BOLT_WEAK_POINT);
   CHECK(MAP_STATE->objects[1].kind == MAP_OBJECT_GRAND_BOLT_WEAK_POINT+2);
   CHECK(MAP_STATE->objects[2].kind == MAP_OBJECT_GRAND_BOLT_WEAK_POINT+1);
   CHECK(data_027c027c->unk_48[1]->objects[0].kind == MAP_OBJECT_BLACK_CRYSTAL);
   MAP_STATE->day = 6;
   MAP_STATE->currentPlayer = 2;
   CurrentPlayer_SyncState();
   port_campaign_turn();
   CHECK(!campaign_drain());
   CHECK(MAP_STATE->units[MAP_STATE->mapTiles->unitAt[MAP_TILE_INDEX(3, 10)]].type == UNIT_OOZIUM);
   int Mission_HasPendingEvent(int event);
   CHECK(Mission_HasPendingEvent(MAP_OBJECT_GRAND_BOLT_WEAK_POINT));
   data_027c0284 = 1;
   CHECK(port_map_ground_model(0x0e) == normal_models[0x0e]);
   CHECK(!port_map_view_init());
   MAP_STATE->currentPlayer = 1;
   CurrentPlayer_SyncState();
   for (unsigned i = 0; i < 3; ++i) {
    CHECK(MAP_STATE->objects[0].kind == MAP_OBJECT_BLACK_CRYSTAL);
    CHECK(!campaign_destroy_object(&MAP_STATE->objects[0]));
   }
   CHECK(port_match_finished() && port_match_winner() == 1);
   CHECK(port_two_front_resolve() && port_two_front_current() == 0);
   CHECK(!campaign_drain());
   CHECK(!Mission_HasPendingEvent(MAP_OBJECT_GRAND_BOLT_WEAK_POINT));
   void Unit_Remove(int, int);
   const unsigned spawn[][2] = {{3, 10}, {9, 12}, {15, 10}};
   for (unsigned i = 0; i < ARRAY_COUNT(spawn); ++i) {
    unsigned slot = MAP_STATE->mapTiles->unitAt[MAP_TILE_INDEX(spawn[i][0], spawn[i][1])];
    if (slot && MAP_STATE->units[slot].type == UNIT_OOZIUM) Unit_Remove(slot, 1);
   }
   Map_RebuildUnitTiles();
   for (unsigned i = 0; i < 3; ++i)
    CHECK(!campaign_destroy_object(&MAP_STATE->objects[0]));
   CHECK(port_match_finished() && port_match_winner() == 1 && GameFlag_IsSet(60));
  }
  if (!port_match_finished()) {
   LinkPlayer_MarkDefeated(MAP_STATE->unk_1c4->playerCount, 128);
   port_match_check();
  }
  if (port_two_front_active()) CHECK(port_two_front_resolve());
  CHECK(!campaign_drain() && port_match_finished() && port_match_winner() == 1);
  CHECK(port_campaign_return() == 1);
  CHECK(port_front_campaign_mission() == (mission == 25 ? 24 : mission));
 }

 CHECK(port_front_music() == 56);
 for(unsigned f=0;f<161;++f){CHECK(!port_front_draw_top(pixels) && !port_front_draw(pixels));}
 CHECK(!port_front_draw_top(pixels));dump("build/native/campaign-clear-top.ppm");
 CHECK(!port_front_draw(pixels));dump("build/native/campaign-clear-bottom.ppm");
 campaign_press(PAD_BUTTON_A);
 CHECK(port_front_campaign_phase() == 11);
 GameFlag_Set(57,0); /* Force first viewing, including when rerunning a test. */
 for (unsigned frame = 0; frame < 12000 && port_front_campaign_phase() >= 11 && port_front_campaign_phase() <= 12; ++frame) {
  CHECK(!port_front_draw_top(pixels) && !port_front_draw(pixels));
  if (!(frame % 8) && port_front_campaign_phase() == 11) campaign_press(PAD_BUTTON_A);
 }
 CHECK(port_front_music() == 0x70000000u);
 unsigned frame=0;
 for (; frame<20000 && port_front_campaign_phase()!=4; ++frame) {
  CHECK(!GameFlag_IsSet(57));
  CHECK(!port_front_draw_top(pixels));
  if(frame==200 || frame==535 || frame==1420 || frame==6030 || frame==16500 || port_front_campaign_phase()==15 && frame%60==0) {
   char name[128]; snprintf(name,sizeof(name),"build/native/campaign-credits-%05u-top.ppm",frame);dump(name);
  }
  CHECK(!port_front_draw(pixels));
  if(frame==200 || frame==535 || frame==1420 || frame==6030 || frame==16500 || port_front_campaign_phase()==15 && frame%60==0) {
   char name[128]; snprintf(name,sizeof(name),"build/native/campaign-credits-%05u-bottom.ppm",frame);dump(name);
  }
  if(frame==200){campaign_press(PAD_BUTTON_START);CHECK(port_front_music()==0x70000000u && !GameFlag_IsSet(57));}
 }
 CHECK(frame>15000 && frame<20000);
 CHECK(port_front_campaign_phase()==4 && GameFlag_IsSet(57));
 CHECK(port_front_campaign_mission()==24);
 GameFlag_Set(57,0);
 port_campaign_progress_open(0);
 CHECK(GameFlag_IsSet(57));
 CHECK((port_campaign_progress_done() & 0x01f80000u)==0x01f80000u);
 /* Later viewing can skip the credits, but still runs the end card. */
 port_front_campaign_return(1);
 for(unsigned f=0;f<161;++f)CHECK(!port_front_draw_top(pixels) && !port_front_draw(pixels));
 campaign_press(PAD_BUTTON_A);
 for(unsigned i=0;i<12000 && port_front_campaign_phase()>=11 && port_front_campaign_phase()<=12;++i){
  CHECK(!port_front_draw_top(pixels) && !port_front_draw(pixels));
  if(!(i%8) && port_front_campaign_phase()==11) campaign_press(PAD_BUTTON_A);
 }
 CHECK(port_front_music()==0x70000000u);
 for(unsigned i=0;i<160;++i) CHECK(!port_front_draw_top(pixels) && !port_front_draw(pixels));
 campaign_press(PAD_BUTTON_START);
 for(unsigned i=0;i<540 && port_front_campaign_phase()!=4;++i) CHECK(!port_front_draw_top(pixels) && !port_front_draw(pixels));
 CHECK(port_front_campaign_phase()==4);
 port_front_close();
 puts("PASS: Missions 20–25, Grand Bolt terrain, victory epilogue, staff credits and campaign return");
 return 0;
}

static int campaign_healing_touch_checks(void)
{
 CHECK(!launch_later_campaign_mission(18,4));
 CHECK(MAP_STATE->unk_1c4->playerCount == 3);
 unsigned crystals = 0;
 for (MapObject *object = MAP_STATE->objects; object->kind; ++object) {
  CHECK(object->kind == MAP_OBJECT_BLACK_CRYSTAL && object->hp == 99);
  ++crystals;
 }
 CHECK(crystals == 6);
 MapObject *crystal = &MAP_STATE->objects[0];
 MapUnit *enemy = &MAP_STATE->units[129];
 CHECK(enemy->type && enemy->type != UNIT_OOZIUM);
 for (unsigned i = 1; i <= 4; ++i) {
  int x = crystal->x + (i == 1) - (i == 2);
  int y = crystal->y + (i == 3) - (i == 4);
  if (x < 0 || y < 0 || x >= MAP_STATE->unk_1c4->mapWidth ||
      y >= MAP_STATE->unk_1c4->mapHeight ||
      MAP_TILE_TERRAIN(MAP_TILE_AT(x,y)) != TERRAIN_ROAD ||
      MAP_STATE->mapTiles->unitAt[MAP_TILE_INDEX(x,y)]) continue;
  enemy->x = x;
  enemy->y = y;
  break;
 }
 CHECK(abs(enemy->x-crystal->x) + abs(enemy->y-crystal->y) == 1);
 enemy->hp = 40;
 enemy->fuel = 20;
 Map_RebuildUnitTiles();
 CHECK(port_turn_end() && !campaign_drain() && MAP_STATE->currentPlayer == 2);
 MAP_STATE->visualMode = VISUAL_A;
 CHECK(port_turn_end() && MAP_STATE->currentPlayer == 3);
 CHECK(enemy->hp == 40 && PortRetailAi_CaptureViewPending());
 unsigned effect_frames = 0, healing_frames = 0;
 while (PortRetailAi_CaptureViewPending()) {
  CHECK(++healing_frames < 2000);
  port_map_camera_follow(0);
  port_camera_prepare(-1);
  for (unsigned i = 0; i < 256*192; ++i) pixels[i] = 0xff123456;
  CHECK(PortRetailAi_CaptureViewDraw(pixels) >= 0);
  for (unsigned i = 0; i < 256*192; ++i)
   if (pixels[i] != 0xff123456) { ++effect_frames; break; }
  if (effect_frames == 12) {
   static u32 overlay[256*192];
   memcpy(overlay,pixels,sizeof(overlay));
   CHECK(!port_map_camera_draw_current(pixels));
   for (unsigned i = 0; i < 256*192; ++i)
    if (overlay[i] != 0xff123456) pixels[i] = overlay[i];
   dump("build/native/campaign-crystal-heal.ppm");
  }
  CHECK(!port_task_frame(&runtime));
  if (enemy->hp >= 60 && effect_frames >= 12) break;
 }
 CHECK(effect_frames >= 12 && !campaign_drain());
 CHECK(enemy->hp >= 60 && enemy->fuel == Ov000_gUnitStats[enemy->type].fuel);
 CHECK(port_turn_end() && !campaign_drain() && MAP_STATE->currentPlayer == 1);
 CHECK(port_battle_save_write() && port_battle_save_load() && port_campaign_resume());
 for (unsigned i = 1; i < crystals; ++i) MAP_STATE->objects[i].hp = 0;
 CHECK(!campaign_destroy_object(crystal));
 CHECK(port_match_finished() && port_match_winner() == 1);
 CHECK(port_campaign_return() == 1 && port_front_map_id() == PORT_CRYSTAL_CALAMITY);
 return 0;
}

static int campaign_crystal_calamity_checks(void)
{
 CHECK(!launch_later_campaign_mission(19,6));
 CHECK(MAP_STATE->unk_1c4->playerCount == 4 && MAP_STATE->timeLimitFrames == 180000);
 CHECK(port_satellite_view_draw(pixels) == 1);
 dump("build/native/campaign-black-onyx.ppm");
 static u32 satellite_frame[256*192];
 memcpy(satellite_frame,pixels,sizeof(satellite_frame));
 CHECK(port_satellite_view_draw(pixels) == 1 && !memcmp(satellite_frame,pixels,sizeof(satellite_frame)));
 unsigned cannons = 0;
 MapObject *obelisk = NULL;
 for (MapObject *object = MAP_STATE->objects; object->kind; ++object) {
  if (object->kind == MAP_OBJECT_BLACK_CANNON) ++cannons;
  if (object->kind == MAP_OBJECT_BLACK_OBELISK) obelisk = object;
 }
 CHECK(cannons && obelisk && obelisk->hp == 99);
 unsigned hp_before = 0, hp_after = 0;
 for (unsigned slot = 1; slot < MAP_UNIT_COUNT; ++slot)
  if (MAP_STATE->units[slot].type) hp_before += MAP_STATE->units[slot].hp;
 port_campaign_satellite_restore(PORT_SATELLITE_MISSILES, PORT_SATELLITE_CHARGE_FRAMES);
 CHECK(!campaign_drain());
 for (unsigned slot = 1; slot < MAP_UNIT_COUNT; ++slot)
  if (MAP_STATE->units[slot].type) hp_after += MAP_STATE->units[slot].hp;
 CHECK(hp_after < hp_before && port_campaign_satellite_charge_frames() < PORT_SATELLITE_CHARGE_FRAMES);

 unsigned fired = 0;
 for (unsigned y = 0; y < MAP_STATE->unk_1c4->mapHeight; ++y) {
  for (unsigned x = 0; x < MAP_STATE->unk_1c4->mapWidth; ++x) {
   if (MAP_TILE_TERRAIN(MAP_TILE_AT(x,y)) != TERRAIN_SILO) continue;
   CHECK(!MAP_STATE->mapTiles->unitAt[MAP_TILE_INDEX(x,y)]);
   MapUnit *infantry = Unit_Create(x,y,UNIT_INFANTRY);
   CHECK(infantry);
   Map_RebuildUnitTiles();
   CHECK(port_battle_select(x,y) && !campaign_drain());
   CHECK(port_battle_support_available(12));
   if (!fired) {
    MAP_STATE->cursorX = x;
    MAP_STATE->cursorY = y;
    tap(PAD_BUTTON_A);
    CHECK(port_menu_active());
    choose(port_battle_destination_can_fire() ? 1 : 0);
   } else {
    CHECK(port_battle_support_action(12));
   }
   CHECK(MAP_TILE_TERRAIN(MAP_TILE_AT(x,y)) == TERRAIN_SILO_USED);
   CHECK(++fired <= PORT_SATELLITE_MISSILES);
   CHECK(port_campaign_satellite_missiles_left() == PORT_SATELLITE_MISSILES-fired);
   CHECK(port_campaign_satellite_charge_frames() == 0);
   if (fired == 1) {
    CHECK(port_satellite_view_busy());
    for (unsigned frame = 0; frame < 12; ++frame) port_campaign_tick(0);
    CHECK(port_satellite_view_draw(pixels) == 1);
    CHECK(memcmp(satellite_frame,pixels,sizeof(satellite_frame)));
    dump("build/native/campaign-onyx-launch.ppm");
   }
   CHECK(!campaign_drain());
   if (fired == 1) {
    unsigned charge = port_campaign_satellite_charge_frames();
    CHECK(charge && port_battle_save_write() && port_battle_save_load() && port_campaign_resume());
    CHECK(port_campaign_satellite_missiles_left() == 8);
    CHECK(port_campaign_satellite_charge_frames() == charge);
   }
  }
 }
 CHECK(fired == PORT_SATELLITE_MISSILES);
 CHECK(port_campaign_satellite_destroyed() && !MAP_STATE->timeLimitFrames);
 CHECK(!campaign_destroy_object(obelisk));
 CHECK(port_match_finished() && port_match_winner() == 1 && port_campaign_return() == 1);

 CHECK(!launch_later_campaign_mission(19,6));
 MAP_STATE->players[1].playTimeFrames = MAP_STATE->timeLimitFrames;
 CHECK(!campaign_drain());
 CHECK(port_match_finished() && port_match_winner() == 4 && port_campaign_return() == 1);
 return 0;
}

static int hard_campaign_flow_checks(void)
{
 const char *save="build/native/hard-campaign-flow.sav";
 remove(save);
#ifdef _WIN32
 CHECK(!_putenv_s("AWDS_SAVE_FORMAT","retail"));
 CHECK(!_putenv_s("AWDS_RETAIL_SAVE",save));
#else
 CHECK(!setenv("AWDS_SAVE_FORMAT","retail",1));
 CHECK(!setenv("AWDS_RETAIL_SAVE",save,1));
#endif
 CHECK(port_retail_save_prepare());
 port_campaign_progress_open(0);
 GameFlag_Set(0x20,0);
 GameFlag_Set(0x21,0);
 gPlayRecords.points=1500;
 CHECK(!port_campaign_buy_hard());
 GameFlag_Set(0x21,1);
 CHECK(port_campaign_buy_hard() && gPlayRecords.points==500);
 CHECK(!port_campaign_buy_hard());
 CHECK(port_retail_progress_load(0) && GameFlag_IsSet(0x20) && gPlayRecords.points==500);

 port_front_intro_enable(0);
 port_front_dual(1);
 CHECK(!port_front_init());
 port_front_resume();
 void MainMenu_StartPageFlip(int,int);
 MainMenu_StartPageFlip(1,1);
 for(unsigned frame=0;frame<24;++frame)CHECK(!port_front_draw(pixels));
 CHECK(port_front_page()==1);
 front_tap(PAD_BUTTON_A);
 CHECK(port_front_screen()==PORT_FRONT_CAMPAIGN_DIFFICULTY);
 CHECK(!port_front_draw(pixels));
 front_tap(PAD_KEY_DOWN);
 front_tap(PAD_BUTTON_A);
 CHECK(port_front_screen()==PORT_FRONT_CAMPAIGN && port_front_campaign_hard());
 campaign_check_map=PORT_CAMPAIGN_FIRST;
 port_front_campaign_loaded(campaign_check_map);
 CHECK(!port_task_start(&runtime,campaign_prepare_fixture));
 CHECK(port_campaign_setup_active() && !port_campaign_active());
 port_menu_open_battle();
 port_menu_choose_row(0,1);
 CHECK(port_front_hard_picker_active());
 CHECK(!port_front_hard_picker_draw(pixels,0));
 CHECK(!port_front_hard_picker_draw(pixels,1));
 CHECK(!port_front_hard_picker_input(PAD_BUTTON_A));
 CHECK(!port_front_hard_picker_input(0));
 CHECK(!port_front_hard_picker_input(PAD_BUTTON_A));
 CHECK(!port_front_hard_picker_input(0));
 CHECK(port_front_hard_picker_input(PAD_BUTTON_START)==1);
 CHECK(port_campaign_apply_setup());
 unsigned co=MAP_STATE->players[1].front.id;
 unsigned partner=MAP_STATE->players[1].back.id;
 CHECK(co && partner && co!=partner);
 port_battle_save_select(1);
 CHECK(port_battle_save_write());
 CHECK(port_campaign_profile_state(0)==PORT_CAMPAIGN_PROFILE_HARD);
 CHECK(port_retail_progress_load(0));
 CHECK(port_battle_save_load() && port_campaign_resume() && port_campaign_setup_active());
 CHECK(MAP_STATE->players[1].front.id==co && MAP_STATE->players[1].back.id==partner);
 port_menu_open_battle();
 port_menu_choose_row(5,1);
 CHECK(port_campaign_active() && !port_campaign_setup_active());
 CHECK(!campaign_drain());
 CHECK(port_battle_save_write() && port_battle_save_load() && port_campaign_resume());
 CHECK(data_02290118.hardMode && !port_campaign_setup_active() && port_campaign_active());

 port_campaign_enable_linked(1);
 campaign_check_map=MAP_RING_OF_FIRE;
 port_front_campaign_loaded(campaign_check_map);
 CHECK(!port_task_start(&runtime,campaign_prepare_fixture));
 CHECK(port_campaign_setup_active() && MAP_STATE->secondMapId==0xff);
 CHECK(port_battle_save_write() && port_battle_save_load() && port_campaign_resume());
 CHECK(port_campaign_setup_active() && MAP_STATE->unk_1c4->mapId==MAP_RING_OF_FIRE &&
       MAP_STATE->secondMapId==0xff);
 CHECK(port_campaign_deploy() && port_two_front_active());
 CHECK(!campaign_drain());
 CHECK(port_battle_save_write() && port_battle_save_load() && port_campaign_resume());
 CHECK(port_campaign_active() && port_two_front_active() && !port_campaign_setup_active());
 remove(save);
 puts("PASS: Hard purchase, Setup CO picker, Deploy, and retail suspend before and after deployment");
 return 0;
}

static int retail_campaign_special_suspend_checks(void)
{
 const char *path="build/native/retail-special-suspend.sav";
 const char *progress="build/native/retail-special-suspend.progress";
 remove("build/native/retail-special-suspend.progress.1");
 remove(path);
#ifdef _WIN32
 CHECK(!_putenv_s("AWDS_SAVE_FORMAT","retail"));
 CHECK(!_putenv_s("AWDS_RETAIL_SAVE",path));
 CHECK(!_putenv_s("AWDS_CAMPAIGN_SAVE",progress));
#else
 CHECK(!setenv("AWDS_SAVE_FORMAT","retail",1));
 CHECK(!setenv("AWDS_RETAIL_SAVE",path,1));
 CHECK(!setenv("AWDS_CAMPAIGN_SAVE",progress,1));
#endif
 CHECK(port_retail_save_prepare());
 port_front_intro_enable(0);
 port_front_dual(1);
 port_campaign_enable_linked(1);
 port_campaign_progress_open(0);
 CHECK(!port_front_init());
 port_battle_save_select(1);

 /* Reclaim the Skies has a plain time limit without the satellite scene. */
 campaign_check_map=227;
 CHECK(!port_task_start(&runtime,campaign_prepare_fixture));
 CHECK(port_campaign_begin() && !campaign_drain());
 unsigned budget=MAP_STATE->timeLimitFrames;
 CHECK(budget>600);
 MAP_STATE->players[1].playTimeFrames=budget-600;
 CHECK(port_battle_save_write() && port_battle_save_load() && port_campaign_resume());
 u32 TimeLimit_GetFramesLeft(void);
 CHECK(MAP_STATE->timeLimitFrames==budget && TimeLimit_GetFramesLeft()==600);

 CHECK(!launch_later_campaign_mission(19,6));
 unsigned limit=MAP_STATE->timeLimitFrames;
 CHECK(limit>600);
 MAP_STATE->players[1].playTimeFrames=limit-600;
 unsigned used_cell=MAP_TILE_INDEX(0,0);
 for(unsigned i=0;i<MAP_STATE->unk_1c4->mapWidth*MAP_STATE->unk_1c4->mapHeight;++i)
  if(MAP_TILE_TERRAIN(MAP_TILES->tiles[i])==TERRAIN_SILO){used_cell=i;break;}
 CHECK(MAP_TILE_TERRAIN(MAP_TILES->tiles[used_cell])==TERRAIN_SILO);
 MAP_TILES->tiles[used_cell]=TERRAIN_SILO_USED;
 MAP_TILES->mapCells[used_cell]=0x1a0;
 port_campaign_satellite_restore(8,12345);
 CHECK(port_battle_save_write());
 CHECK(port_battle_save_map_for(1)==PORT_CRYSTAL_CALAMITY);
 CHECK(port_battle_save_load() && port_campaign_resume());
 CHECK(MAP_STATE->timeLimitFrames==limit && MAP_STATE->players[1].playTimeFrames==limit-600);
 CHECK(port_campaign_satellite_missiles_left()==8 && port_campaign_satellite_charge_frames()==12345);
 CHECK(MAP_TILE_TERRAIN(MAP_TILES->tiles[used_cell])==TERRAIN_SILO_USED);
 CHECK(TimeLimit_GetFramesLeft()==600);
 MAP_STATE->players[1].playTimeFrames=limit;
 CHECK(!campaign_drain() && port_match_finished());

 CHECK(!launch_later_campaign_mission(25,2));
 unsigned primary=MAP_STATE->unk_1c4->mapId,secondary=MAP_STATE->secondMapId;
 MAP_STATE->day=3;
 MAP_STATE->players[1].funds=23100;
 MAP_STATE->players[1].playTimeFrames=9876;
 data_027c0284=1;
 MAP_STATE->day=2;
 MAP_STATE->currentPlayer=1;
 MAP_STATE->players[1].controller=PLAYER_CONTROLLER_HUMAN;
 MAP_STATE->slotControllers[1]=PLAYER_CONTROLLER_HUMAN;
 MAP_STATE->players[1].funds=7800;
 MAP_STATE->players[1].playTimeFrames=4567;
 unsigned x=MAP_STATE->cursorX,y=MAP_STATE->cursorY;
 if(!port_battle_save_write()){
  fprintf(stderr,"Two-front suspend: %s\n",port_battle_save_message());
  return 1;
 }
 CHECK(port_two_front_current()==1 && port_battle_save_map_for(1)==primary);
 BattleSaveRecord record;
 CHECK(port_retail_battle_read(&record,1));
 CHECK(record.screen==1 && record.maps[0].unk_6c.mapId==primary &&
       record.maps[1].unk_6c.mapId==secondary &&
       record.maps[1].settings.secondMapId==secondary);
 CHECK(port_battle_save_load() && port_campaign_resume());
 CHECK(port_two_front_active() && port_campaign_linked() && port_two_front_can_act());
 CHECK(port_two_front_current()==1 && MAP_STATE->unk_1c4->mapId==secondary);
 CHECK(MAP_STATE->day==2 && MAP_STATE->players[1].funds==7800 &&
       MAP_STATE->players[1].playTimeFrames==4567 && MAP_STATE->cursorX==x && MAP_STATE->cursorY==y);
 CHECK(!port_map_view_init_pair() && !port_map_camera_draw_current(pixels));
 data_027c0284=0;
 CHECK(MAP_STATE->unk_1c4->mapId==primary && MAP_STATE->day==3 &&
       MAP_STATE->players[1].funds==23100 && MAP_STATE->players[1].playTimeFrames==9876);
 /* A closed companion stays closed and its merge is not replayed. */
 data_027c0284=1;
 MAP_STATE->unk_1c4->unk_30=1;
 data_027c0284=0;
 CHECK(port_battle_save_write() && port_battle_save_load() && port_campaign_resume());
 CHECK(port_two_front_active() && !port_two_front_other_open() && !port_two_front_resolve());

 port_campaign_reset();
 CHECK(!port_battle_prepare_two_maps(1,2));
 for(unsigned index=0;index<2;++index){
  data_027c0284=index;
  MAP_STATE->gameMode=GAME_MODE_VERSUS;
  CHECK(port_co_set_pair(1,CO_JAKE,CO_NONE) && port_co_set_pair(2,CO_OLAF,CO_NONE));
  MAP_STATE->day=1;
  MAP_STATE->currentPlayer=1;
  MAP_STATE->players[1].controller=PLAYER_CONTROLLER_HUMAN;
  MAP_STATE->players[1].funds=1000+index;
 }
 CHECK(port_two_front_restore(0));
 port_battle_save_select(0);
 CHECK(port_battle_save_write() && port_battle_save_load());
 CHECK(port_two_front_active() && port_two_front_current()==0 && MAP_STATE->players[1].funds==1000);
 data_027c0284=1;
 CHECK(MAP_STATE->unk_1c4->mapId==2 && MAP_STATE->players[1].funds==1001);
 data_027c0284=0;
 CHECK(!runtime.failed);
 remove(path);
 remove("build/native/retail-special-suspend.progress.1");
 port_front_close();
 puts("PASS: retail timed mission and Crystal Calamity state, active and closed Campaign fronts, and two-front Versus suspend");
 return 0;
}

static int campaign_after_omens_checks(void)
{
 void LinkPlayer_MarkDefeated(int player, int code);
 port_front_intro_enable(0);
 port_front_dual(1);
 CHECK(!port_front_init());
 CHECK(!launch_later_campaign_mission(16,4));
 CHECK(MAP_STATE->unk_1c4->fog && MAP_STATE->players[3].front.id == CO_KINDLE);
 unsigned oozium = 0;
 for (unsigned slot = 129; slot < 179; ++slot) {
  MapUnit *unit = &MAP_STATE->units[slot];
  if (unit->type != UNIT_OOZIUM) continue;
  unsigned at = MAP_TILE_INDEX(unit->x,unit->y);
  /* Arrange a visible tile as it would be after a scouting action. */
  MAP_STATE->mapTiles->unk_2338[at] = 1;
  MAP_STATE->mapTiles->unitAt[at] = slot;
  ++oozium;
 }
 BOOL Map_HasOoziumOnMarkedTile(void);
 CHECK(oozium == 2 && MAP_STATE->units[1].type && Map_HasOoziumOnMarkedTile());
 MAP_STATE->units[1].flags |= MAP_UNIT_WAITED;
 port_campaign_tick(0);
 CHECK(!campaign_drain() && GameFlag_IsSet(0));
 LinkPlayer_MarkDefeated(3,128);
 port_match_check();
 CHECK(!campaign_drain() && port_campaign_return() == 1 && port_front_map_id() == 0xf0);

 CHECK(!launch_later_campaign_mission(17,2));
 CHECK(MAP_STATE->unk_1c4->weather == WEATHER_SAND);
 CHECK(MAP_STATE->players[2].front.id == CO_HAWKE && MAP_STATE->players[2].back.id == CO_LASH);
 CHECK(MAP_STATE->players[3].front.id == CO_KOAL);
 unsigned hq = MAP_TILE_AT(14,1);
 CHECK(MAP_TILE_TERRAIN(hq) == TERRAIN_HQ);
 port_match_set_property(14,1,TERRAIN_HQ,1);
 CHECK(MAP_STATE->units[1].type);
 MAP_STATE->units[1].flags |= MAP_UNIT_WAITED;
 CHECK(!campaign_drain());
 CHECK(port_match_finished() && port_match_winner() == 1);
 CHECK(port_campaign_return() == 1 && port_front_map_id() == 0xf1);

 CHECK(!campaign_healing_touch_checks());
 CHECK(!campaign_crystal_calamity_checks());
 CHECK(!runtime.failed);
 port_front_close();
 puts("PASS: Missions 16–19, Oozium and HQ events, crystal healing, obelisk and satellite objectives, suspend and timeout");
 return 0;
}
#endif

/* Verify the original day-one tutorial callbacks, not a guessed mission
 * threshold in the renderer. Draw real HUDs with the live script flag and
 * compare against both forced states. The opposite flag must alter pixels,
 * but the portrait and funds must remain visible in the hidden state. */
static int campaign_power_meter_checks(void){
 static u32 live[256*192],hidden[256*192],shown[256*192];
 port_front_intro_enable(0);port_front_dual(1);CHECK(!port_front_init());
 for(unsigned scenario=0;scenario<6;++scenario){
  unsigned hard=scenario==5,mission=hard?1:scenario+1;
  campaign_check_map=223+mission;
  port_campaign_reset();port_task_init(&runtime);port_event_prepare();
  data_02290118.hardMode=hard;
  port_front_campaign_loaded(campaign_check_map);
  CHECK(port_front_campaign_preview(mission));
  CHECK(!port_task_start(&runtime,campaign_prepare_fixture));
  CHECK(MAP_STATE->day==1);
  CHECK(hard?port_campaign_deploy():port_campaign_begin());CHECK(!campaign_drain());
  CHECK(MAP_STATE->unk_5c==(hard || mission==5));
  for(unsigned screen=0;screen<2;++screen){
   unsigned saved=MAP_STATE->unk_5c;
   u32 *images[]={live,hidden,shown};
   for(unsigned state=0;state<3;++state){
    MAP_STATE->unk_5c=state?state-1:saved;
    memset(images[state],0,sizeof(live));
    if(screen)port_power_draw_upper_hud(images[state],1,128,32,0);
    else port_power_draw_banner(images[state],1,0,0);
   }
   MAP_STATE->unk_5c=saved;
   CHECK(!memcmp(live,saved?shown:hidden,sizeof(live)));
   CHECK(memcmp(hidden,shown,sizeof(live)));
   /* Both states retain a panel/portrait; differences must not erase them. */
   unsigned unchanged=0,changed=0;
   for(unsigned i=0;i<256*192;++i){
    unchanged+=hidden[i] && hidden[i]==shown[i];
    changed+=hidden[i]!=shown[i];
   }
   CHECK(unchanged>changed && changed>0);
  }
  /* Capture the opening playable field and both displays for comparison. */
  CHECK(!port_map_camera_draw_current(pixels));port_battle_draw_field_hud(pixels,1);
  {char shot[100];snprintf(shot,sizeof(shot),"build/native/campaign-power-%s-m%u-lower.ppm",hard?"hard":"normal",mission);dump(shot);}
  port_battle_draw_top(pixels);
  {char shot[100];snprintf(shot,sizeof(shot),"build/native/campaign-power-%s-m%u-upper.ppm",hard?"hard":"normal",mission);dump(shot);}
  printf("PASS: %s mission %u day-one power meter %s on both HUDs\n",hard?"Hard":"Normal",mission,MAP_STATE->unk_5c?"visible":"hidden");
 }
 port_front_close();return 0;
}

/* Fresh process per mission: day-one smoke test, not a full playthrough. */
static int campaign_opening_audit(unsigned mission, unsigned hard){
 CHECK(mission>=1 && mission<=28 && hard<=1);
 port_front_dual(1);port_front_intro_enable(0);port_campaign_enable_linked(1);
 CHECK(!port_front_init());
 campaign_check_map=PORT_CAMPAIGN_FIRST+mission-1;
 data_02290118.hardMode=hard;
 port_front_campaign_loaded(campaign_check_map);
 CHECK(port_front_campaign_preview(mission));
 CHECK(port_front_campaign_hard()==(int)hard);
 CHECK(!port_task_start(&runtime,campaign_prepare_fixture));
 unsigned second=port_battle_campaign_second_map(campaign_check_map);
 CHECK(MAP_STATE->gameMode==GAME_MODE_CAMPAIGN && MAP_STATE->day==1);
 CHECK(port_campaign_setup_active()==(int)hard);
 CHECK(MAP_STATE->unk_1c4->mapId==campaign_check_map);
 CHECK((MAP_STATE->twoMaps!=0)==(second!=0));
 for(unsigned front=0;front<1u+(second!=0);++front){
  data_027c0284=front;
  unsigned id=front?second:campaign_check_map;
  CHECK(MAP_STATE->unk_1c4->mapId==id);
  CHECK(hard?port_battle_hard_map_size(id,MAP_STATE->unk_1c4->mapWidth,MAP_STATE->unk_1c4->mapHeight):port_battle_map_size(id,MAP_STATE->unk_1c4->mapWidth,MAP_STATE->unk_1c4->mapHeight));
  CHECK(Ov000_gMapHeaders[id].script);
  printf("SETUP map=%u width=%u height=%u players=%u fog=%u weather=%u\n",id,MAP_STATE->unk_1c4->mapWidth,MAP_STATE->unk_1c4->mapHeight,Ov000_gMapHeaders[id].playerCount,MAP_STATE->unk_1c4->fog,MAP_STATE->unk_1c4->weather);
 }
 data_027c0284=0;
 CHECK(hard?port_campaign_deploy():port_campaign_begin());
 CHECK(!campaign_drain());
 CHECK(!runtime.failed && port_campaign_active() && !port_campaign_busy());
 CHECK(MAP_STATE->day==1 && MAP_STATE->currentPlayer==1 && !port_match_finished());
 CHECK(MAP_STATE->unk_5c==(hard || mission>=5));
 CHECK(MAP_STATE->timeLimitFrames==(mission==4?108000u:mission==19?180000u:0u));
 CHECK(!port_map_camera_draw_current(pixels));port_battle_draw_field_hud(pixels,1);
 {char name[128];snprintf(name,sizeof(name),"build/native/campaign-audit-%s-%02u-lower.ppm",hard?"hard":"normal",mission);dump(name);}
 port_battle_draw_top(pixels);
 {char name[128];snprintf(name,sizeof(name),"build/native/campaign-audit-%s-%02u-upper.ppm",hard?"hard":"normal",mission);dump(name);}
 printf("PASS opening difficulty=%u mission=%u second=%u power=%u timer=%u\n",hard,mission,second,MAP_STATE->unk_5c,MAP_STATE->timeLimitFrames);
 port_front_close();return 0;
}

static int campaign_battle_checks(void){
 void port_front_event_text(unsigned,unsigned);int port_front_event_input(unsigned);void port_front_event_close(void);
 port_front_event_text(CO_RACHEL,0x3d000000);CHECK(!port_front_campaign_text_visible());CHECK(!port_front_event_input(0));CHECK(!port_front_event_input(0));CHECK(!port_front_campaign_text_visible());CHECK(!port_front_event_input(0));CHECK(port_front_campaign_text_visible()==1);CHECK(!port_front_event_input(0));CHECK(port_front_campaign_text_visible()==1);CHECK(!port_front_event_input(0));CHECK(port_front_campaign_text_visible()==2);port_front_event_close();
 {int port_front_event_draw(u32*);port_front_event_text(CO_RACHEL,0x3d000000);memset(pixels,0,sizeof(pixels));CHECK(!port_front_event_draw(pixels));for(unsigned x=56;x<256;++x){u32 a=pixels[145*256+x],b=pixels[190*256+x];CHECK(a==b && (a>>16&255)>200 && (a>>8&255)<100 && (a&255)<100);}dump("build/native/campaign-dialogue-red-frame.ppm");port_front_event_close();}
 puts("PASS: source two-frame glyph cadence and continuous full-width red dialogue borders");
 port_front_event_text(CO_RACHEL,0x3d000000);CHECK(!port_front_event_input(PAD_BUTTON_A));CHECK(port_front_event_input(PAD_BUTTON_A));port_front_event_close();
 port_front_event_text(CO_RACHEL,0x3d000005);CHECK(!port_front_event_input(PAD_BUTTON_A));CHECK(!port_front_event_input(PAD_BUTTON_A));CHECK(!port_front_event_input(PAD_BUTTON_A));CHECK(port_front_event_input(PAD_BUTTON_A));port_front_event_close();
 puts("PASS: trailing dialogue WAIT adds no blank page; genuine two-page mission text still needs two page confirmations");
 static const unsigned counts[10][2]={{3,3},{5,3},{10,7},{8,5},{2,7},{10,7},{9,9},{0,1},{0,0},{12,12}};
 for(unsigned mission=0;mission<10;++mission){
  if(mission==8){CHECK(port_campaign_prepare(232)==-1);continue;}
  campaign_branch_mask=0;campaign_check_map=224+mission;port_campaign_reset();port_task_init(&runtime);port_event_prepare();
  CHECK(port_front_campaign_preview(mission + 1));
  if(mission==4)port_front_campaign_restore_co(CO_MAX);
  CHECK(!port_task_start(&runtime,campaign_prepare_fixture));
  CHECK(MAP_STATE->gameMode==GAME_MODE_CAMPAIGN && MAP_STATE->day==1);
  CHECK(port_battle_map_size(campaign_check_map,MAP_STATE->unk_1c4->mapWidth,MAP_STATE->unk_1c4->mapHeight));
  CHECK(MAP_STATE->players[1].controller==PLAYER_CONTROLLER_HUMAN && MAP_STATE->players[2].controller==PLAYER_CONTROLLER_AI);
  for(unsigned p=1;p<=2;++p){unsigned n=0;for(unsigned i=(p-1)*64+1;i<(p-1)*64+51;++i)n+=MAP_STATE->units[i].type!=0;CHECK(n==counts[mission][p-1]);}
  if(mission==1)CHECK(MAP_STATE->units[1].type==UNIT_INFANTRY && MAP_STATE->units[1].hp==10);
  CHECK(port_campaign_begin());CHECK(!campaign_drain());
  if(mission==6){
   CHECK(MAP_STATE->unk_1c4->fog==1 && MAP_STATE->players[1].front.id==CO_SASHA && MAP_STATE->players[2].front.id==CO_KOAL);
   CHECK(!port_turn_end() && port_campaign_busy());CHECK(!campaign_drain());
  }
  if(mission==9){CHECK(MAP_STATE->players[1].back.id && MAP_STATE->players[1].back.id!=MAP_STATE->players[1].front.id);}
  if(mission==7){
   BOOL Campaign_CanPlayerBuildUnit(int,int);
   CHECK(MAP_STATE->players[2].front.id==CO_JUGGER && MAP_STATE->players[2].back.id==CO_LASH);
   CHECK(!port_match_finished() && !MAP_STATE->units[1].type && MAP_STATE->units[65].type==UNIT_PIPERUNNER);
   CHECK(Campaign_CanPlayerBuildUnit(1,UNIT_TANK) && !Campaign_CanPlayerBuildUnit(1,UNIT_MEGATANK) && !Campaign_CanPlayerBuildUnit(1,UNIT_PIPERUNNER));
   unsigned bought=0;
   for(unsigned y=0;y<MAP_STATE->unk_1c4->mapHeight && !bought;++y)for(unsigned x=0;x<MAP_STATE->unk_1c4->mapWidth && !bought;++x){
    unsigned tile=MAP_TILE_AT(x,y);if(MAP_TILE_OWNER(tile)==1 && MAP_TILE_TERRAIN(tile)==TERRAIN_BASE){
     CHECK(port_production_open(x,y));for(unsigned j=0;j<(unsigned)gBuildMenuCount;++j)if(gBuildMenuEntries[j].unitType==UNIT_INFANTRY){CHECK(port_production_buy(j));bought=1;break;}
    }
   }CHECK(bought && MAP_STATE->units[1].type==UNIT_INFANTRY);port_match_check();CHECK(!port_match_finished());
  }
  if(mission==1){
   /* Exact mission-2 regression: load at the bottom, preview APC movement,
    * then unload onto the HQ. Move commit resets menu state, not cargo identity. */
   CHECK(port_battle_select(3,3));CHECK(!campaign_drain());MAP_STATE->cursorX=3;MAP_STATE->cursorY=6;tap(PAD_BUTTON_A);
   {unsigned f=0;while(port_battle_motion_active() && ++f<240)port_battle_input_ai(0);CHECK(f<240);}
   port_menu_close();CHECK(port_battle_support_action(2));CHECK(MAP_STATE->units[3].cargo[0]==1);port_campaign_tick(0);CHECK(!campaign_drain());
   CHECK(port_battle_select(3,6));CHECK(!campaign_drain());MAP_STATE->cursorX=3;MAP_STATE->cursorY=4;tap(PAD_BUTTON_A);
   {unsigned f=0;while(port_battle_motion_active() && ++f<240)port_battle_input_ai(0);CHECK(f<240);}
   unsigned fuel=MAP_STATE->units[3].fuel,unloads=gPlayRecords.unitsUnloaded;port_menu_close();CHECK(port_battle_support_action(6));
   int origin_x,origin_y;
   unsigned directions;
   CHECK(port_battle_unload_range(&origin_x,&origin_y,&directions));
   CHECK(origin_x==3 && origin_y==4 && (directions&PORT_DROP_UP));
   const u32 ground=0xff679a53;
   int MainLoop_GetFrameCount(void);
   u32 port_feedback_range_colour(u32,unsigned,unsigned,unsigned,int);
   unsigned frame=(unsigned)MainLoop_GetFrameCount();
   MAP_STATE->cursorX=3;MAP_STATE->cursorY=3;
   port_feedback_prepare();
   for(unsigned y=0;y<MAP_STATE->unk_1c4->mapHeight;++y)
    for(unsigned x=0;x<MAP_STATE->unk_1c4->mapWidth;++x){
     unsigned bit=y==4?(x==2?PORT_DROP_LEFT:x==4?PORT_DROP_RIGHT:0):
                         x==3?(y==3?PORT_DROP_UP:y==5?PORT_DROP_DOWN:0):0;
     for(unsigned py=0;py<16;++py)
      for(unsigned px=0;px<16;++px)
       CHECK(port_feedback_ground(x*16+px,y*16+py,ground)==
             port_feedback_range_colour(ground,frame,px,py,(directions&bit)!=0));
    }
   tap(PAD_BUTTON_B);
   CHECK(!port_battle_unload_range(&origin_x,&origin_y,&directions) && port_menu_active());
   port_menu_close();
   CHECK(port_battle_support_action(6));
   MAP_STATE->cursorX=3;MAP_STATE->cursorY=3;tap(PAD_BUTTON_A);
   CHECK(MAP_STATE->units[3].x==3 && MAP_STATE->units[3].y==4 && MAP_STATE->units[3].fuel<fuel);
   CHECK(!MAP_STATE->units[3].cargo[0] && !(MAP_STATE->units[3].flags&MAP_UNIT_CARRYING));
   CHECK(MAP_STATE->units[1].x==3 && MAP_STATE->units[1].y==3 && !(MAP_STATE->units[1].flags&MAP_UNIT_CARRIED));
   CHECK(gPlayRecords.unitsUnloaded==unloads+1);port_campaign_tick(0);CHECK(!campaign_drain());CHECK(MAP_STATE->units[3].y==4);
   puts("PASS: mission 2 APC move/unload onto HQ preserves transport coordinates, fuel, cargo and source unload counter");
  }
  if(mission==4){CHECK(campaign_branch_mask==4);CHECK(MAP_STATE->players[1].front.id==CO_MAX && MAP_STATE->unk_1c4->tileset==2);CHECK(Ov000_gMapHeaders[228].coList[0]==CO_JAKE && Ov000_gMapHeaders[228].coList[1]==CO_RACHEL && Ov000_gMapHeaders[228].coList[2]==CO_MAX && Ov000_gMapHeaders[228].coList[3]==0);}
  if(mission==3){
   CHECK(MAP_STATE->timeLimitFrames==108000);u32 before=MAP_STATE->players[1].playTimeFrames;
   port_campaign_terms();for(unsigned f=0;f<90;++f)port_campaign_tick(0);CHECK(MAP_STATE->players[1].playTimeFrames==before);CHECK(!campaign_drain());
   port_campaign_tick(0);CHECK(MAP_STATE->players[1].playTimeFrames>before);
   CHECK(!port_turn_end() && port_campaign_busy());CHECK(!campaign_drain());
   CHECK(!port_map_camera_draw_current(pixels));CHECK(!port_campaign_draw_upper(pixels));dump("build/native/campaign-timer.ppm");
  }
  if(mission==5){CHECK(!port_turn_end() && port_campaign_busy());CHECK(!campaign_drain());}

  CHECK(!port_map_camera_draw_current(pixels));CHECK(port_campaign_draw(pixels)>=0);
  {char shot[80];snprintf(shot,sizeof(shot),"build/native/campaign-playable-%u.ppm",mission+1);dump(shot);}
  if(!mission){
   CHECK(!port_turn_end() && MAP_STATE->currentPlayer==1 && port_campaign_busy());CHECK(!campaign_drain());
   CHECK(port_battle_select(3,6));CHECK(port_campaign_busy());CHECK(!campaign_drain());CHECK(GameFlag_IsSet(1));
   MAP_STATE->cursorX=5;MAP_STATE->cursorY=5;tap(PAD_BUTTON_A);
   {unsigned f=0;while(port_battle_motion_active() && ++f<200)port_battle_input_ai(0);CHECK(f<200 && port_menu_active());}
   choose(0);CHECK(port_campaign_busy());CHECK(!campaign_drain());
   CHECK(GameFlag_IsSet(5) && MAP_STATE->units[1].captureProgress==10 && (MAP_STATE->units[1].flags&MAP_UNIT_WAITED));
   CHECK(port_battle_select(5,7));CHECK(!campaign_drain());port_cutscene_enable(0);
   CHECK(port_combat_attack_from(3,67,7,6));port_battle_cancel();port_campaign_tick(0);CHECK(!campaign_drain());
   CHECK(port_battle_select(6,7));CHECK(!campaign_drain());CHECK(port_battle_move(6,6));port_campaign_tick(0);CHECK(!campaign_drain());
   CHECK(port_turn_end() && MAP_STATE->currentPlayer==2);CHECK(!campaign_drain());
   {unsigned f=0;while(MAP_STATE->currentPlayer==2 && ++f<8000){
     if(port_campaign_tick(0)){CHECK(!campaign_drain());}else{port_battle_input_ai(0);if(!port_camera_busy())port_cpu_step();}
     CHECK(!port_task_frame(&runtime));CHECK(!campaign_views());port_match_check();CHECK(!runtime.failed);
    }CHECK(f<8000 && MAP_STATE->currentPlayer==1 && MAP_STATE->day==2);CHECK(!campaign_drain());}

  }
  if(mission==5){
   CHECK(port_battle_select(2,2));CHECK(!campaign_drain());MAP_STATE->cursorX=2;MAP_STATE->cursorY=3;tap(PAD_BUTTON_A);
   {unsigned f=0;while(port_battle_motion_active() && ++f<200)port_battle_input_ai(0);CHECK(f<200 && port_menu_active());}
   choose(0);CHECK(!campaign_drain());CHECK((MAP_STATE->units[1].flags&MAP_UNIT_CARRIED) && MAP_STATE->units[9].cargo[0]==1);
   CHECK(port_battle_select(5,8));CHECK(!campaign_drain());CHECK(port_battle_support_action(4));port_campaign_tick(0);CHECK(!campaign_drain());CHECK(MAP_STATE->units[10].flags&MAP_UNIT_DIVED);
  }
  if(mission>=3){
   for(unsigned i=1;i<51;++i)if(MAP_STATE->units[i].type)MAP_STATE->units[i].flags|=MAP_UNIT_WAITED;
   port_campaign_tick(0);CHECK(!campaign_drain());port_cutscene_enable(0);CHECK(port_turn_end());CHECK(!campaign_drain());
   unsigned f=0;while(MAP_STATE->currentPlayer==2 && ++f<12000){
    if(port_campaign_tick(0)){CHECK(!campaign_drain());}else {port_battle_input_ai(0);if(!port_camera_busy())port_cpu_step();}
    CHECK(!port_task_frame(&runtime));CHECK(!campaign_views());port_match_check();CHECK(!runtime.failed);
   }
   if(f>=12000 || MAP_STATE->currentPlayer!=1 || MAP_STATE->day!=2)fprintf(stderr,"campaign CPU guard: mission=%u player=%u day=%u menuDepth=%u busy=%u camera=%d motion=%d power=%d state=%d step=%d pending=%u\n",mission+1,MAP_STATE->currentPlayer,MAP_STATE->day,MAP_STATE->menuDepth,MAP_STATE->unk_0a,port_camera_busy(),port_battle_motion_active(),port_power_present_active(),gAiTurnState->state,gAiTurnState->actionStep,gUnitAction.pending);
   CHECK(f<12000 && MAP_STATE->currentPlayer==1 && MAP_STATE->day==2);CHECK(!campaign_drain());
  }
  /* Suspends at a safe event boundary; restore flags and HP without replaying
   * the turn-start dialogue or applying starting deployment twice. */
  unsigned saved_day=MAP_STATE->day;port_battle_cancel();port_menu_close();CHECK(port_battle_save_write());
  CHECK(port_battle_save_map()==224+mission);port_campaign_reset();
  port_task_init(&runtime);port_event_prepare();CHECK(!port_task_start(&runtime,load));
  CHECK(port_campaign_resume() && !port_campaign_busy());CHECK(MAP_STATE->day==saved_day);
  if(mission==1)CHECK(MAP_STATE->units[1].hp==10);
  if(mission==3){
   MAP_STATE->players[1].playTimeFrames=MAP_STATE->timeLimitFrames;port_campaign_tick(0);CHECK(!campaign_drain());port_match_check();
   CHECK(port_match_finished() && port_match_winner()==2 && MAP_STATE->players[1].defeatCode==128);CHECK(port_campaign_return());CHECK(port_front_campaign_mission()==3);
   port_task_init(&runtime);port_event_prepare();CHECK(!port_task_start(&runtime,campaign_prepare_fixture));CHECK(port_campaign_begin());CHECK(!campaign_drain());
  }
  /* Exercise the source-scripted survival defeat while other friendly units
   * remain: ordinary annihilation must not be the reason for defeat. */
  if(mission==1){
   void Unit_Remove(int,int);Unit_Remove(1,1);Map_RebuildUnitTiles();
   port_campaign_tick(0);CHECK(!campaign_drain());port_match_check();
   CHECK(port_match_finished() && port_match_winner()==2 && MAP_STATE->players[1].defeatCode==128);
   port_campaign_tick(0);CHECK(!campaign_drain());CHECK(port_campaign_return());
   CHECK(port_front_campaign_mission()==1);
   port_task_init(&runtime);port_event_prepare();CHECK(!port_task_start(&runtime,campaign_prepare_fixture));CHECK(port_campaign_begin());CHECK(!campaign_drain());
  }
  if(mission==9){
   void Unit_Remove(int,int);Unit_Remove(11,1);Map_RebuildUnitTiles();port_campaign_tick(0);CHECK(!campaign_drain());port_match_check();
   if(!port_match_finished() || port_match_winner()!=2)fprintf(stderr,"lander defeat: type11=%u day=%u camera=%d code=%u flag1=%d\n",MAP_STATE->units[11].type,MAP_STATE->day,port_camera_busy(),MAP_STATE->players[1].defeatCode,GameFlag_IsSet(1));
   CHECK(port_match_finished() && port_match_winner()==2);CHECK(port_campaign_return());
   port_task_init(&runtime);port_event_prepare();CHECK(!port_task_start(&runtime,campaign_prepare_fixture));CHECK(port_campaign_begin());CHECK(!campaign_drain());
   port_match_set_property(9,1,TERRAIN_CITY,1);MAP_STATE->units[1].flags|=MAP_UNIT_WAITED;port_campaign_tick(0);CHECK(!campaign_drain());CHECK(GameFlag_IsSet(0));
  }
  /* Original defeat predicate and end-map trigger/debrief path on a win. */
  if(mission==2){unsigned x=MAP_STATE->players[2].hqX&0x7f,y=MAP_STATE->players[2].hqY&0x7f;CHECK(!(MAP_STATE->players[2].hqX&0x80));port_match_capture(2,1,x,y);}
  else {void Unit_Remove(int,int);for(unsigned i=65;i<115;++i)if(MAP_STATE->units[i].type)Unit_Remove(i,1);Map_RebuildUnitTiles();}
  port_match_check();CHECK(port_match_finished() && port_match_winner()==1);
  port_campaign_tick(0);CHECK(!campaign_drain());CHECK(port_campaign_return());
  CHECK(port_front_screen()==PORT_FRONT_CAMPAIGN && port_front_campaign_phase()==4);
  /* The Mission 10 fixture captured the city with the Black Boat lab map. */
  unsigned destination = mission == 9 ? PORT_CAMPAIGN_LAB_FIRST_INDEX : mission + 1;
  CHECK(port_front_campaign_mission() == destination);
  CHECK(!runtime.failed);
  printf("PASS: campaign mission %u source events, CPU turn, safe save and result\n",mission+1);
  fflush(stdout);
 }
 for(unsigned pick=0;pick<2;++pick){campaign_check_map=228;campaign_branch_mask=0;port_front_campaign_loaded(228);port_front_campaign_restore_co(pick?CO_RACHEL:CO_JAKE);
  port_task_init(&runtime);port_event_prepare();CHECK(!port_task_start(&runtime,campaign_prepare_fixture));CHECK(port_campaign_begin());CHECK(!campaign_drain());CHECK(campaign_branch_mask==(1u<<pick));
 }
 for(unsigned pick=0;pick<5;++pick){static const unsigned cos[]={CO_JAKE,CO_RACHEL,CO_MAX,CO_COLIN,CO_SASHA};campaign_check_map=231;campaign_tag_mask=0;port_front_campaign_loaded(231);port_front_campaign_restore_co(cos[pick]);
  port_task_init(&runtime);port_event_prepare();CHECK(!port_task_start(&runtime,campaign_prepare_fixture));CHECK(port_campaign_begin());CHECK(!campaign_drain());CHECK(campaign_tag_mask==(1u<<pick));CHECK(MAP_STATE->players[1].front.id==cos[pick]);
 }
 port_campaign_reset();port_match_reset();
 puts("PASS: original supported campaign deployments through mission 10 (mission 9 two-front battle blocked), restricted CO choice, timer pause/expiry, tutorial restrictions, scripted capture, movement/combat and full retail CPU turn, infantry-survival defeat, suspend/resume, annihilation/HQ wins, source debrief and map progression");
 return 0;
}
