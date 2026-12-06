#include "native_data.h"
/* Host services for the original opening campaign event/trigger records.
 * Gameplay predicates and trigger dispatch remain the original C functions.
 * Dialogue/OBJ transfers are transported to the native dual-screen renderer.
 */
#include "task_runtime.h"
#ifdef AWDS_RETAIL_AI_INTEGRATION
#include "retail_ai/blast_effects.h"
#endif
#include "campaign_battle.h"
#include "campaign_dialogue_skip.h"
#include "campaign_skills.h"
#include "campaign_experience.h"
#include "campaign_objects.h"
#include "campaign_finale.h"
#include "campaign_healing_view.h"
#include "campaign_satellite.h"
#include "campaign_satellite_view.h"
#include "battle_save.h"
#include "day_banner.h"
#include "battle_state.h"
#include "battle_actions.h"
#include "battle_menu.h"
#include "turn_state.h"
#include "two_front.h"
#include "match_state.h"
#include "camera_state.h"
#include "map_view.h"
#include "move_route.h"
#include "co_state.h"
#include "cutscene.h"
#include "unit_audio.h"
#include "native_audio.h"
#include "frontend.h"
#include "game/event_script.h"
#include "game/map_script.h"
#include "game/map_header.h"
#include "game/co_data.h"
#include "game/Unk_02290118.h"
#include "game/unlocks.h"
#include "game/keypad.h"
#include <string.h>
#include <stdio.h>
static int active,debrief,dialogue,window,armed,survival_events,survival_intro;
static unsigned survival_intro_age;
static int linked_campaign_enabled;

void port_campaign_enable_linked(int enabled)
{
#ifdef AWDS_RETAIL_AI_INTEGRATION
 linked_campaign_enabled = enabled;
#else
 (void)enabled;
#endif
}

static void linked_story_completed(unsigned won,void *context)
{
 (void)context;
 port_front_campaign_return(won);
}
static unsigned picture,song,last_keys,text_id,window_screen,window_army=1,fade_left,muted_song;
typedef struct CampaignUnitHistory {
    unsigned waited[MAP_UNIT_COUNT];
    unsigned type[MAP_UNIT_COUNT];
} CampaignUnitHistory;

static CampaignUnitHistory unit_history[2];
static PortLinkedCampaign linked_mission;

static CampaignUnitHistory *current_unit_history(void) {
    unsigned front = port_two_front_active() ? port_two_front_current() : 0;
    return &unit_history[front];
}

static void remember_units(void) {
    CampaignUnitHistory *history = current_unit_history();
    for (unsigned slot = 0; slot < MAP_UNIT_COUNT; ++slot) {
        const MapUnit *unit = &MAP_STATE->units[slot];
        history->waited[slot] = (unit->flags & MAP_UNIT_WAITED) != 0;
        history->type[slot] = unit->type;
    }
}
static struct {int x,y,style;} helpers[10];
static unsigned helper_count,timer_scene;
BOOL TimeLimit_GetRemaining(u32*);
void Counter_IncrementCapped(u32*);
BOOL EventScript_SkipUnlessCo(int);
BOOL EventScript_JumpIfCos(s16);
BOOL EventScript_SetTimeLimit(s16);
BOOL EventScript_ClearTimeLimit(s16);
BOOL EventTriggers_Run(const EventTrigger*,MapUnit*,int,BOOL);
BOOL EventScript_IsRunning(void);
void EventScript_StartOrQueue(const EventScriptCommand*);
void EventScript_StepSlot(s16);
void SetupMapRules(void);
void Map_LoadHeaderSetup(int);
void Map_LoadPredeployedUnits(void);
void Map_RebuildUnitTiles(void);
void LinkPlayers_DefeatOtherTeams(int,int);
void Game_EnterState20(void);
void port_front_event_text(unsigned,unsigned);
int port_front_event_input(unsigned);
int port_front_event_draw(u32*);
void port_front_event_close(void);
void port_feedback_marker(u32*,int,int,unsigned);
extern u8 gGameFlagsLow[4];
extern s16 gEventScriptOwnsInput;extern u16 gEventScriptKeys;
const void *Text_Get(u32);

int port_campaign_map(unsigned map)
{
 return (map >= PORT_CAMPAIGN_FIRST && map <= PORT_CAMPAIGN_LAST) ||
        (map >= PORT_CAMPAIGN_LAB_FIRST && map <= PORT_CAMPAIGN_LAB_LAST);
}
int port_campaign_playable(unsigned map)
{
 if (!port_campaign_map(map)) return 0;
#ifndef AWDS_RETAIL_AI_INTEGRATION
 /* These missions require native object effects. */
 if (map == 0xed || map == 0xf1 || map == 0xf2 || map == 0xfb) return 0;
#endif
 unsigned second = Ov000_gMapHeaders[map].variantMapIds[0];
 return !second || (linked_campaign_enabled && port_battle_campaign_second_map(map));
}
void port_campaign_reset(void){
 port_campaign_finale_reset();port_satellite_view_reset();port_campaign_experience_reset();linked_mission=(PortLinkedCampaign){0};active=debrief=dialogue=window=armed=survival_events=survival_intro=0;survival_intro_age=0;timer_scene=0;window_screen=window_army=1;helper_count=last_keys=text_id=0;song=UINT32_MAX;fade_left=muted_song=0;port_audio_music_fade(127,127,0);memset(data_022977f0,0,sizeof(data_022977f0));memset(gEventScriptQueue,0,sizeof(gEventScriptQueue));gEventScriptOwnsInput=0;gEventSkipState=PORT_EVENT_SKIP_READY;port_front_event_close();}
int port_campaign_active(void){return active && !survival_events;}
int port_campaign_linked(void){return active && linked_mission.completed != NULL;}
int port_campaign_busy(void){
 if(!active)return 0;
 if(port_campaign_satellite_busy() || port_satellite_view_busy() || port_campaign_heal_view_pending())return 1;
#ifdef AWDS_RETAIL_AI_INTEGRATION
 if(PortBlast_ScriptedMissilePending())return 1;
#endif
 return EventScript_IsRunning() || gEventScriptQueue[0];
}
int port_survival_intro_active(void){return survival_intro;}
unsigned port_campaign_text_id(void){return dialogue?text_id:0;}
unsigned port_campaign_music(unsigned fallback){return active && muted_song?UINT32_MAX:active && song!=UINT32_MAX?song:fallback;}
static void campaign_set_song(unsigned track)
{
 song = track;
 fade_left = muted_song = 0;
 port_audio_music_fade(127,127,0);
}

/* The two headers and shared script are already loaded from the project's
 * campaign catalog. Apply native presentation and controller setup to them. */
static int prepare_linked_story(unsigned main_map,unsigned second_map)
{
 int hard=port_front_campaign_hard();
 if(hard?port_battle_prepare_hard_campaign(main_map):
         port_battle_prepare_two_maps(main_map,second_map))return -1;
 MAP_STATE->gameMode=GAME_MODE_CAMPAIGN;
 port_front_campaign_loaded(main_map);
 SetupMapRules();

 for(unsigned front=0;front<2;++front){
  const unsigned map=front ? second_map : main_map;
  const MapHeader *header=&Ov000_gMapHeaders[map];
  data_027c0284=front;
  MAP_STATE->gameMode=GAME_MODE_CAMPAIGN;
  MAP_STATE->twoMaps=1;
  MAP_STATE->secondMapId=front ? main_map : second_map;
  Map_LoadHeaderSetup(map);
  MAP_STATE->dayLimit=header->unk_30[hard];
  MAP_STATE->coSelectPhase=hard;
  if(hard)MAP_STATE->day=1;
  for(unsigned player=1;player<=header->playerCount;++player){
   unsigned co = port_front_campaign_slot_co(player, front);
   unsigned controller=front || player!=1 ? PLAYER_CONTROLLER_AI : PLAYER_CONTROLLER_HUMAN;
   MAP_STATE->slotControllers[player]=controller;
   MAP_STATE->players[player].controller=controller;
   MAP_STATE->players[player].team=MAP_STATE->team[player];
   MAP_STATE->players[player].armyColour=MAP_STATE->army[player];
   MAP_STATE->players[player].aiBehaviour=AI_BEHAVIOUR_GENERAL;
   if(!port_co_set_pair(player,co,CO_NONE)){data_027c0284=0;return -1;}
  }
  port_campaign_objects_setup();
  MAP_STATE->luckOnRequestOnly=1;
  Map_RebuildUnitTiles();
 }
 data_027c0284=0;
 for (unsigned player = 1; player <= MAP_STATE->unk_1c4->playerCount; ++player) {
  port_campaign_skill_apply(player, 0);
 }
 port_co_refresh();
 memset(gGameFlagsLow,0,4);
 return 0;
}
int port_campaign_prepare(unsigned map){
 if(!port_campaign_playable(map))return -1;
 port_battle_campaign_checkpoint_reset();
 port_campaign_reset();
 unsigned second=port_battle_campaign_second_map(map);
 if(second)return prepare_linked_story(map,second);
 int hard=port_front_campaign_hard();
 if(hard?port_battle_prepare_hard_campaign(map):port_battle_prepare(map))return -1;
 /* The retail setup clears the rosters between battles. A linked mission
  * can leave defeated slots and units in the same primary context. */
 memset(MAP_STATE->players, 0, ARMY_SLOT_COUNT * sizeof(*MAP_STATE->players));
 memset(MAP_STATE->units, 0, MAP_UNIT_COUNT * sizeof(*MAP_STATE->units));
 MAP_STATE->gameMode=GAME_MODE_CAMPAIGN;
 port_campaign_satellite_reset();
 port_front_campaign_loaded(map);SetupMapRules();Map_LoadHeaderSetup(map);
 port_battle_no_co_init();
 MAP_STATE->coEffectsOn=1;MAP_STATE->unk_5c=1;
 for(unsigned p=1;p<=MAP_STATE->unk_1c4->playerCount;++p){
  unsigned co = port_front_campaign_slot_co(p, 0);
  unsigned partner = port_front_campaign_slot_co(p, 1);
  if (!port_co_set_pair(p, co, partner)) {
   port_diagnostic("Campaign map %u rejected player %u CO pair %u/%u", map, p, co, partner);
   port_task_fault("campaign CO pair initialization");
   return -1;
  }
  MAP_STATE->players[p].aiBehaviour=AI_BEHAVIOUR_GENERAL;
 }
 for (unsigned player = 1; player <= MAP_STATE->unk_1c4->playerCount; ++player) {
  port_campaign_skill_apply(player, 0);
  port_campaign_skill_apply(player, 1);
 }
 Map_LoadPredeployedUnits();
 port_campaign_objects_setup();
 MAP_STATE->luckOnRequestOnly=1; /* final callback of each opening briefing */
 memset(gGameFlagsLow,0,4);
 if(hard){MAP_STATE->coSelectPhase=1;MAP_STATE->day=1;}
 else port_turn_start_battle();
 return 0;
}
int port_campaign_resume(void){
 unsigned front=port_two_front_current();
 unsigned map=front?MAP_STATE->secondMapId:MAP_STATE->unk_1c4->mapId;
 if(!port_campaign_map(map) || MAP_STATE->gameMode!=GAME_MODE_CAMPAIGN)return 0;
 port_campaign_reset();
 if(data_02290118.hardMode && MAP_STATE->coSelectPhase){
  port_front_campaign_loaded(map);
  for(unsigned player=1;player<MAP_STATE->unk_1c4->playerCount;++player){
   port_front_campaign_restore_slot(player,0,MAP_STATE->players[player].front.id);
   unsigned partner=MAP_STATE->twoMaps?data_027c027c->unk_48[1]->players[player].front.id:
                    MAP_STATE->players[player].back.id;
   port_front_campaign_restore_slot(player,1,partner);
  }
  return 1;
 }
 active=1;
 if(port_two_front_active()){
  linked_mission=(PortLinkedCampaign){
   .primary_script=Ov000_gMapHeaders[map].script,
   .secondary_script=Ov000_gMapHeaders[port_battle_campaign_second_map(map)].script,
   .completed=linked_story_completed
  };
 }else port_match_start();
 campaign_set_song(UINT32_MAX);
 port_front_campaign_loaded(map);
 for(unsigned index=0;index<1u+port_two_front_active();++index){
  data_027c0284=index;
  remember_units();
  if(index==0)
   for(unsigned player=1;player<=MAP_STATE->unk_1c4->playerCount;++player){
    port_front_campaign_restore_slot(player,0,MAP_STATE->players[player].front.id);
    port_front_campaign_restore_slot(player,1,MAP_STATE->players[player].back.id);
   }
 }
 data_027c0284=front;

 timer_scene = MAP_STATE->timeLimitFrames != 0;
 if (MAP_STATE->unk_1c4->mapId == PORT_CRYSTAL_CALAMITY &&
     timer_scene && !port_campaign_satellite_destroyed()) port_satellite_view_show();
 return 1;
}
static const MapScript *script(void) {
    if (!active) {
        return NULL;
    }
    if (linked_mission.completed) {
        return port_two_front_current() == 0 ? linked_mission.primary_script :
                                             linked_mission.secondary_script;
    }
    return Ov000_gMapHeaders[MAP_STATE->unk_1c4->mapId].script;
}
static void run(const EventTrigger *list,MapUnit *unit,int id){if(list)EventTriggers_Run(list,unit,id,TRUE);}
/* Retail OV001 helpers request a camera scroll before their next text panel. */
void func_020f5878(int x, int y)
{
 port_camera_scroll_tile(x,y,1);
}

void port_campaign_turn(void){
 if(survival_events)return;
 if (linked_mission.completed) {
    helper_count = 0;
 }
 const MapScript *s=script();if(!s)return;
 remember_units();
 port_campaign_objects_turn();
 run(s->list00,NULL,0);run(s->list04,NULL,0);
 campaign_set_song(UINT32_MAX);
}
/* Survival has only day-one introductory triggers and optional Intel hints.
 * Do not activate Campaign scoring, timers, or debrief lifecycle. */
int port_survival_events_begin(int intro){
 if(MAP_STATE->gameMode!=GAME_MODE_SURVIVAL || !port_native_campaign_load())return 0;
 const MapScript *s=Ov000_gMapHeaders[MAP_STATE->unk_1c4->mapId].script;
 if(!s || !s->list00)return 0;
 port_campaign_reset();active=survival_events=1;
 if(intro){
  /* Retail plays the introduction before the opening Day 1 banner. */
  port_day_banner_reset();survival_intro=1;survival_intro_age=0;
  run(s->list00,NULL,0);
 }
 return 1;
}
int port_campaign_begin(void){
 if(!port_native_campaign_load())return 0;
 unsigned map=MAP_STATE->unk_1c4->mapId;if(!port_campaign_map(map) || MAP_STATE->gameMode!=GAME_MODE_CAMPAIGN)return 0;
 if(MAP_STATE->twoMaps){
  const PortLinkedCampaign mission={
   .primary_script=Ov000_gMapHeaders[map].script,
   .secondary_script=Ov000_gMapHeaders[MAP_STATE->secondMapId].script,
   .completed=linked_story_completed
  };
  return port_campaign_begin_linked(&mission);
 }
 active=1;debrief=0;last_keys=0;port_front_campaign_loaded(map);port_match_start();port_campaign_turn();return 1;
}
int port_campaign_begin_linked(const PortLinkedCampaign *mission) {
 if(!port_native_campaign_load())return 0;
#ifndef AWDS_RETAIL_AI_INTEGRATION
    (void)mission;
    return 0;
#else
    if (!mission || !mission->completed || port_two_front_active() ||
        (MAP_STATE->gameMode != GAME_MODE_VERSUS &&
         MAP_STATE->gameMode != GAME_MODE_CAMPAIGN)) {
        return 0;
    }
    PortLinkedCampaign config = *mission;
    port_campaign_reset();
    if (!port_two_front_begin()) {
        return 0;
    }
    linked_mission = config;
    active = 1;
    const MapScript *current_script = script();
    if (linked_mission.completed == linked_story_completed &&
        (MAP_STATE->unk_1c4->mapId == MAP_RING_OF_FIRE ||
         MAP_STATE->unk_1c4->mapId == MAP_MEANS_TO_AN_END)) {
        /* These maps run a day-zero introduction before the day-one dialogue. */
        MAP_STATE->day = 0;
        run(current_script->list00, NULL, 0);
        MAP_STATE->day = 1;
    }
    port_campaign_turn();
    return 1;
#endif
}

void port_campaign_selected(MapUnit *unit){const MapScript *s=script();if(s && unit && unit-MAP_STATE->units<64)run(s->list08,unit,0);}
int port_campaign_menu(unsigned id,MapUnit *unit){const MapScript *s=script();return s && s->list10?EventTriggers_Run(s->list10,unit,id,TRUE):0;}
void port_campaign_terms(void){if(!active || (linked_mission.completed && linked_mission.completed!=linked_story_completed))return;
 unsigned map=port_two_front_current() ? MAP_STATE->secondMapId : MAP_STATE->unk_1c4->mapId;
 EventScript_StartOrQueue(Ov000_gMapHeaders[map].termsScript);}
int port_campaign_has_intel_script(int hint)
{
 if(!active || (linked_mission.completed && linked_mission.completed!=linked_story_completed))return 0;
 unsigned map=port_two_front_current()?MAP_STATE->secondMapId:MAP_STATE->unk_1c4->mapId;
 return (hint?Ov000_gMapHeaders[map].hintScript:Ov000_gMapHeaders[map].termsScript)!=NULL;
}

void port_campaign_hint(void)
{
 if(!port_campaign_has_intel_script(1))return;
 unsigned map=port_two_front_current()?MAP_STATE->secondMapId:MAP_STATE->unk_1c4->mapId;
 EventScript_StartOrQueue(Ov000_gMapHeaders[map].hintScript);
}

/* Native counterpart of func_02014b28: only campaign map events, never
 * Survival/War Room, the protected final-mission choice, or requested intel.
 * The three original global event scripts are not hosted by this interpreter;
 * its loaded map scripts have their own explicit protected choice callback. */
static int campaign_dialogue_skip_allowed(void)
{
 if (survival_events || MAP_STATE->gameMode != GAME_MODE_CAMPAIGN ||
     port_campaign_finale_choice(0) >= 0) return 0;
 unsigned map = MAP_STATE->unk_1c4->mapId;
 const MapHeader *header = &Ov000_gMapHeaders[map];
 for (unsigned i = 0; i < EVENT_SCRIPT_SLOTS; ++i) {
  const EventScriptCommand *start = data_022977f0[i].start;
  if (start && (start == header->termsScript || start == header->hintScript)) return 0;
 }
 return 1;
}

static void campaign_finish_dialogue(int skipping)
{
 dialogue = 0;
 for (unsigned i = 0; i < EVENT_SCRIPT_SLOTS; ++i)
  if (data_022977f0[i].hold == 1) data_022977f0[i].hold = 0;
 if (skipping) {
  window = 0;
  port_front_event_close();
 } else if (gEventSkipState == PORT_EVENT_SKIP_PROTECTED) {
  /* func_020154c4 clears the protected state after the text effect. */
  gEventSkipState = PORT_EVENT_SKIP_READY;
 }
}

static void stop(EventScriptSlot *slot){memset(slot,0,sizeof(*slot));}
static BOOL command(s16 index){
 EventScriptSlot *slot=&data_022977f0[index];const EventScriptCommand *pc=slot->pc++;
 if (port_event_skip_command(gEventSkipState, pc->opcode)) return TRUE;
 switch(pc->opcode){
 case EVENT_OP_JUMP:slot->pc=pc->u.jump;return TRUE;
 case EVENT_OP_JUMP_IF_TRUE:
  if (((int (*)(void))pc->arg)()) slot->pc=pc->u.jump;
  return TRUE;
 case EVENT_OP_JUMP_IF_COS:slot->pc=pc;return EventScript_JumpIfCos(index);
 case EVENT_OP_DEFEAT_TEAM_ON_SECOND_MAP: {
  if (!port_two_front_active()) return TRUE;
  unsigned player = pc->unk_08 == 5 ? MAP_STATE->currentPlayer : (unsigned)pc->unk_08;
  int front = data_027c0284;
  void LinkPlayers_DefeatTeam(int, int);
  data_027c0284 = 1;
  LinkPlayers_DefeatTeam(player,128);
  port_match_check();
  data_027c0284 = front;
  return TRUE;
 }
 case EVENT_OP_DEFEAT_TEAM: {
  void LinkPlayers_DefeatTeam(int, int);
  unsigned player = pc->unk_08 == 5 ? MAP_STATE->currentPlayer : (unsigned)pc->unk_08;
  if (!linked_mission.completed) {
   debrief = 1;
  }
  LinkPlayers_DefeatTeam(player, 128);
  return TRUE;
 }
 case EVENT_OP_SCROLL_MAP_AND_WAIT:port_camera_scroll_tile(pc->unk_08,pc->unk_0a,1);return FALSE;
 case EVENT_OP_SET_MAP_FLAGS:MAP_STATE->unk_1c4->unk_37=pc->unk_08;return TRUE;
 case EVENT_OP_SET_SECOND_SCREEN_MAP_UNK37:
  if(!port_two_front_active()){
   port_task_fault("campaign map flags require a linked battlefield");
   return FALSE;
  }
  data_027c027c->unk_48[1]->unk_1c4->unk_37=pc->unk_08;
  return TRUE;
 case EVENT_OP_SET_TIME_LIMIT:slot->pc=pc;return EventScript_SetTimeLimit(index);
 case EVENT_OP_CLEAR_TIME_LIMIT:slot->pc=pc;return EventScript_ClearTimeLimit(index);
 case EVENT_OP_SKIP_UNLESS_CO:slot->pc=pc;return EventScript_SkipUnlessCo(index);
 case EVENT_OP_PLAY_SE:port_unit_audio_effect(pc->arg);return TRUE;
 case EVENT_OP_REQUEST_SCENE_MODE:
  if (pc->unk_08 == 7 && MAP_STATE->unk_1c4->mapId == PORT_CRYSTAL_CALAMITY)
   port_satellite_view_show();
  else if (pc->unk_08 != 6) {
   port_task_fault("campaign scene mode not implemented");
   return FALSE;
  }
  timer_scene = 1;
  return TRUE;
 case EVENT_OP_FADE_OUT_SONG_HARD_MODE:return FALSE; /* Normal campaign only. */
 case EVENT_OP_SET_FLAG84:
 case EVENT_OP_CLEAR_FLAG84:
  MAP_STATE->unk_84=pc->opcode==EVENT_OP_SET_FLAG84;
  return TRUE;
 case EVENT_OP_WAIT_TASK:
 case EVENT_OP_WAIT_TASK_SCREEN1:
  if (port_campaign_finale_effect_busy()) { --slot->pc; return FALSE; }
  return TRUE;
 case EVENT_OP_CALL_UNLESS_SKIPPING:
 case EVENT_OP_CALL:((void(*)(void))pc->u.ptr)();return slot->start!=NULL;
 case EVENT_OP_END:stop(slot);return FALSE;
 case EVENT_OP_WAIT_UNLESS_SKIPPING:
 case EVENT_OP_WAIT:slot->wait=pc->arg;return FALSE;
 case EVENT_OP_WAIT_WITH_KEYS:gEventScriptKeys=pc->unk_08;slot->wait=pc->arg;return FALSE;
 case EVENT_OP_RELEASE_INPUT:gEventScriptOwnsInput=0;return TRUE;
 case EVENT_OP_SET_VIEW_TARGET_TILE:MAP_STATE->cursorX=pc->unk_08;MAP_STATE->cursorY=pc->unk_0a;port_map_camera_follow(0);return FALSE;
 case EVENT_OP_SET_FLAG:GameFlag_Set(pc->unk_08,1);return TRUE;
 case EVENT_OP_CLEAR_FLAG:GameFlag_Set(pc->unk_08,0);return TRUE;
 case EVENT_OP_JUMP_IF_FLAG_SET:if(GameFlag_IsSet(pc->unk_08))slot->pc=pc->u.jump;return TRUE;
 case EVENT_OP_SHOW_PICTURE:
  window_screen=pc->arg;picture=pc->unk_08;
  if (gEventSkipState == PORT_EVENT_SKIPPING) return FALSE;
  window=1;return FALSE;
 case EVENT_OP_CHANGE_PICTURE:
  picture=pc->unk_08;return gEventSkipState == PORT_EVENT_SKIPPING;
 case EVENT_OP_PRINT_WINDOW_TEXT:
  /* A protected text interrupts the skip, even if Start was pressed in
   * an earlier line of the same event. Keep the original command order. */
  gEventSkipState=port_dialogue_next_state(gEventSkipState,
      !campaign_dialogue_skip_allowed() || pc->arg==0x26000063 ||
      port_dialogue_protected(Text_Get(pc->arg)));
  if (gEventSkipState == PORT_EVENT_SKIPPING) return TRUE;
  text_id=pc->arg;port_front_event_context(window_screen,window_army);port_front_event_text(picture,text_id);dialogue=window=1;slot->hold=1;armed=0;return FALSE;
 case EVENT_OP_SLIDE_IN:window=dialogue=0;port_front_event_close();
  if(gEventSkipState!=PORT_EVENT_SKIPPING)slot->wait=12;return FALSE;
 case EVENT_OP_SET_PALETTE:window_army=pc->unk_08;return TRUE;
 case EVENT_OP_LOAD_ARMY_PALETTE:{unsigned p=pc->unk_08==5?MAP_STATE->currentPlayer:(unsigned)pc->unk_08;window_army=p?MAP_STATE->players[p].armyColour:5;return TRUE;}
 case EVENT_OP_LOAD_CURRENT_ARMY_PALETTE:window_army=MAP_STATE->players[MAP_STATE->currentPlayer].armyColour;return TRUE;
 case EVENT_OP_START_HELPER_SCRIPT:
  if(helper_count>=10){port_task_fault("campaign helper capacity exceeded");return FALSE;}
  helpers[helper_count].x=pc->unk_08;helpers[helper_count].y=pc->unk_0a;helpers[helper_count++].style=pc->arg;return TRUE;
 case EVENT_OP_STOP_HELPER_SCRIPT:helper_count=0;return TRUE;
 case EVENT_OP_PLAY_SONG:
  campaign_set_song(pc->arg);
  return TRUE;
 case EVENT_OP_PLAY_CO_THEME:
  campaign_set_song(UINT32_MAX);
  return FALSE;
 case EVENT_OP_FADE_OUT_SONG:
  fade_left=pc->unk_08*16;
  port_audio_music_fade(127,0,fade_left);
  if (!fade_left) muted_song=1;
  return FALSE;
 case EVENT_OP_FADE_OUT_SONG_AFTER_REQUEST:fade_left=32;port_audio_music_fade(127,0,32);return FALSE;
 case EVENT_OP_STOP_OTHER_SCRIPTS:for(unsigned i=0;i<EVENT_SCRIPT_SLOTS;++i)if(i!=(unsigned)index)stop(&data_022977f0[i]);return FALSE;
 case EVENT_OP_DEFEAT_OTHER_TEAMS: {
  unsigned player = pc->unk_08 == 5 ? MAP_STATE->currentPlayer : (unsigned)pc->unk_08;
  if (!linked_mission.completed) {
   debrief = 1;
  }
  LinkPlayers_DefeatOtherTeams(player, 128);
  return TRUE;
 }

 case 35: /* documented retail opcode: advance only */ return TRUE;
 default:port_task_fault("unimplemented opening campaign event opcode");stop(slot);return FALSE;
 }
}
EventCmdFunc data_021585c0[EVENT_OP_COUNT];
int port_campaign_tick(unsigned held){
 if(!active)return 0;
 if(survival_intro)++survival_intro_age;
 port_satellite_view_tick();
 if(port_day_banner_active())return 1;
#ifdef AWDS_RETAIL_AI_INTEGRATION
 if(PortBlast_ScriptedMissilePending())return 1;
#endif
 if(fade_left && !--fade_left)muted_song=1;
 /* Game_TickPlayerTimer: own-input/freeze/list18 gates. */
 if(!survival_events && !gEventScriptOwnsInput && !MAP_STATE->unk_5b && !port_match_finished()){
  const MapScript *s=script();
  int fired = s && s->list18 && EventTriggers_Run(s->list18,NULL,0,TRUE);
  if (!fired) {
   Counter_IncrementCapped(&MAP_STATE->players[MAP_STATE->currentPlayer].playTimeFrames);
   if (!port_satellite_view_busy() || port_campaign_satellite_busy())
    port_campaign_satellite_tick();
  }
 }
 unsigned pressed=held&~last_keys;last_keys=held;
 if(port_cutscene_active() || port_battle_motion_active() || port_camera_busy())return port_campaign_busy();
 if(!survival_events && !port_campaign_busy() && !port_menu_active()){
  const MapScript *s=script();
  if (s) {
   CampaignUnitHistory *history = current_unit_history();
   for (unsigned slot = 1; slot < MAP_UNIT_COUNT; ++slot) {
    MapUnit *unit = &MAP_STATE->units[slot];
    unsigned waited = (unit->flags & MAP_UNIT_WAITED) != 0;
    if ((unit->type && waited && !history->waited[slot]) ||
        (!unit->type && history->type[slot])) {
     MapUnit *saved_actor = MAP_STATE->actingUnit;
     if (!saved_actor) MAP_STATE->actingUnit = unit;
     run(s->list0c, unit, 0);
     MAP_STATE->actingUnit = saved_actor;
    }
    history->waited[slot] = waited;
    history->type[slot] = unit->type;
   }
  }
 }
 if (!survival_events && port_match_finished() && !debrief && !port_campaign_busy()) {
  if (!linked_mission.completed) {
   debrief = 1;
   Game_EnterState20();
  } else if (port_two_front_current() == 0) {
   debrief = 1;
   const MapScript *current_script = script();
   if (current_script) {
    run(current_script->list14, NULL, 0);
   }
  }
 }
 int consumed=port_campaign_busy();
 if(dialogue){
  if(!held)armed=1;
  if(port_dialogue_start_requested(gEventSkipState,armed?pressed:0,
                                  campaign_dialogue_skip_allowed())){
   gEventSkipState=PORT_EVENT_SKIPPING;
   campaign_finish_dialogue(1);
  }else if(port_front_event_input(armed?pressed:0)){
   campaign_finish_dialogue(0);
  }
 }
 for(unsigned i=0;i<EVENT_OP_COUNT;++i)data_021585c0[i]=command;
 gEventScriptKeys=0;
 for(s16 i=0;i<EVENT_SCRIPT_SLOTS;++i)EventScript_StepSlot(i);
 if(!EventScript_IsRunning()){
  if(gEventSkipState==PORT_EVENT_SKIPPING)campaign_finish_dialogue(1);
  gEventSkipState=PORT_EVENT_SKIP_READY;
  gEventScriptOwnsInput=0;
  if(gEventScriptQueue[0]){const EventScriptCommand *next=gEventScriptQueue[0];memmove(gEventScriptQueue,gEventScriptQueue+1,(EVENT_SCRIPT_QUEUE_SIZE-1)*sizeof(*gEventScriptQueue));gEventScriptQueue[EVENT_SCRIPT_QUEUE_SIZE-1]=NULL;EventScript_Start(next);}
 }
 if(gEventScriptKeys){port_battle_input_ai(0);port_battle_input(gEventScriptKeys);}
 /* Script cues can fade to silence, including on the same turn. Return
  * the music channel to battle control when the last event hands it back. */
 if (!port_campaign_busy() && !port_match_finished() &&
     (fade_left || muted_song || song != UINT32_MAX)) {
  campaign_set_song(UINT32_MAX);
 }
 if (!survival_events && port_match_finished() && !port_campaign_busy() &&
     (!port_two_front_active() || port_two_front_current() == 0)) {
  port_campaign_experience_prepare();
 }
 if(survival_intro && !port_campaign_busy()){
  survival_intro=0;port_day_banner_start();return 1;
 }
 return consumed || port_campaign_busy();
}
int port_campaign_draw(u32 *pixels){
 if(!active)return 0;
 for(unsigned i=0;i<helper_count;++i)port_feedback_marker(pixels,helpers[i].x,helpers[i].y,helpers[i].style);
 return window?port_front_event_draw(pixels):0;
}
int port_campaign_draw_field_scene(u32 *pixels)
{
 return active && port_satellite_view_busy() ? port_satellite_view_draw(pixels) : 0;
}
int port_campaign_draw_upper(u32 *pixels)
{
 if (!active) return 0;
 if (survival_intro) return port_front_survival_intro_wall(pixels,survival_intro_age);
 if ((!port_menu_active() || port_satellite_view_busy()) &&
     port_satellite_view_draw(pixels) < 0) return -1;
 u32 frames;
 if (!timer_scene || !MAP_STATE->timeLimitFrames ||
     !TimeLimit_GetRemaining(&frames)) return 0;

 char text[24];
 unsigned seconds = frames / 60;
 unsigned satellite = MAP_STATE->unk_1c4->mapId == PORT_CRYSTAL_CALAMITY;
 unsigned top = satellite ? 152 : 168;
 for (unsigned y = top; y < 190; ++y)
  for (unsigned x = 184; x < 254; ++x)
   pixels[y*256+x] = y < top+2 ? 0xffff3038 : 0xfffbfdfb;

 if (satellite) {
  snprintf(text,sizeof(text),"Onyx %u/%u",port_campaign_satellite_missiles_left(),
           PORT_SATELLITE_MISSILES);
  u32 color = port_campaign_satellite_nearly_charged() ? 0xffff3038 : 0xff101010;
  port_ui_text(pixels,188,157,text,color);
 }
 snprintf(text,sizeof(text),"%02u:%02u",seconds/60,seconds%60);
 port_ui_text(pixels,188,173,text,seconds < 60 ? 0xffff3038 : 0xff101010);
 return 0;
}
int port_campaign_return(void) {
    if (!active || survival_events) {
        return 0;
    }
    if (linked_mission.completed) {
        if (port_two_front_current() != 0 || !port_match_finished() || port_campaign_busy()) {
            return 0;
        }
        PortLinkedCampaign completed_mission = linked_mission;
        unsigned won = port_match_winner() == 1;
        if (completed_mission.completed == linked_story_completed &&
            !port_campaign_experience_commit(won)) return -1;
        port_campaign_reset();
        completed_mission.completed(won, completed_mission.context);
        return 1;
    }
    if (!port_match_finished() || port_campaign_busy()) return 0;
    unsigned won = port_match_winner() == 1;
    if (!port_campaign_experience_commit(won)) return -1;
    port_campaign_reset();
    port_front_campaign_return(won);
    return 1;
}

void port_campaign_leave(void) {
    int return_to_mission_map = port_campaign_setup_active() || (active && (!linked_mission.completed || linked_mission.completed==linked_story_completed));
    port_campaign_reset();
    if (return_to_mission_map) {
        port_front_campaign_return(0);
    } else {
        port_front_resume();
    }
}

/* Native jump transport for the original two-CO branch handler. */
BOOL EventCmd_Jump(s16 index){data_022977f0[index].pc=data_022977f0[index].pc->u.jump;return TRUE;}
void func_020eee1c(int x,int y,int damage,void *parent){
#ifdef AWDS_RETAIL_AI_INTEGRATION
 if(PortBlast_ScriptedMissileStart(x,y,damage,parent))return;
#else
 (void)x;(void)y;(void)damage;(void)parent;
#endif
 port_task_fault("campaign scripted missile task unavailable");
}

int port_campaign_check_pointer(void){if(!active)return 0;for(unsigned i=0;i<helper_count;++i)if(helpers[i].style==12 || helpers[i].style==13)return 1;return 0;}

void LinkPlayerDefeatTask_Create(int player, int reason)
{
 void LinkPlayer_MarkDefeated(int player, int reason);
 LinkPlayer_MarkDefeated(player, reason);
 port_match_check();
}

int port_campaign_setup_active(void)
{
 return MAP_STATE->gameMode==GAME_MODE_CAMPAIGN &&
        data_02290118.hardMode && MAP_STATE->coSelectPhase;
}

int port_campaign_apply_setup(void)
{
 unsigned front=data_027c0284;
 unsigned fronts=MAP_STATE->twoMaps?2:1;
 for(unsigned i=0;i<fronts;++i){
  data_027c0284=i;
  for(unsigned player=1;player<MAP_STATE->unk_1c4->playerCount;++player){
   unsigned first=port_front_campaign_slot_co(player,fronts==2?i:0);
   unsigned second=fronts==2?CO_NONE:port_front_campaign_slot_co(player,1);
   if(!port_co_set_pair(player,first,second)){data_027c0284=front;return 0;}
   port_campaign_skill_apply(player,0);
   if(second)port_campaign_skill_apply(player,1);
  }
 }
 data_027c0284=front;
 return 1;
}

int port_campaign_deploy(void)
{
 if(!port_campaign_setup_active() || !port_campaign_apply_setup())return 0;
 unsigned front=data_027c0284;
 unsigned fronts=MAP_STATE->twoMaps?2:1;
 for(unsigned i=0;i<fronts;++i){
  data_027c0284=i;
  MAP_STATE->coSelectPhase=0;
 }
 data_027c0284=front;
 if(fronts==1)port_turn_start_battle();
 return port_campaign_begin();
}
