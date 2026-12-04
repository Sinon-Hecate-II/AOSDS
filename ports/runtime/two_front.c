#include "two_front.h"
#include "task_runtime.h"
#include "turn_state.h"
#include "match_state.h"
#include "battle_actions.h"
#include "campaign_battle.h"
#include "move_route.h"
#include "battle_menu.h"
#include "camera_state.h"
#include "cutscene.h"
#include "power_state.h"
#include "day_banner.h"
#include "corner_panel.h"
#include "retail_ai/capture_view.h"
#include "retail_ai/service.h"
#ifdef AWDS_RETAIL_AI_INTEGRATION
#include "retail_ai/retail_ai_host.h"
#endif
#include "game/screen_other_map.h"
#include "game/Unk_021694c0.h"
#include "game/player.h"
#include "game/map_header.h"
void Screen_SetCurrentBoth(void*);
BOOL Map_IsThisMapsTurn(void);
void TwoMaps_MergeOtherFront(void);
void CurrentPlayer_SyncState(void);
static int enabled,merged;
static Unk_021694c0 scene;
Unk_021694c0 *data_021694c0=&scene;
void port_two_front_reset(void){enabled=merged=0;scene=(Unk_021694c0){.mode=4,.requestedMode=4};}
int port_two_front_active(void){return enabled;}
int port_two_front_other_open(void){return enabled && !data_027c027c->unk_48[(data_027c0284&1)^1]->unk_1c4->unk_30;}
/* Retail only offers Auto CO in Lightning Strikes and Ring of Fire. */
int port_two_front_auto_co(void)
{
#ifdef AWDS_RETAIL_AI_INTEGRATION
 unsigned map = MAP_STATE->unk_1c4->mapId;
 if (port_two_front_current() != 0 || !port_campaign_linked() ||
     !port_two_front_other_open() || MAP_STATE->currentPlayer != 1 ||
     (map != MAP_LIGHTNING_STRIKES && map != MAP_RING_OF_FIRE)) return -1;
 return data_027c027c->unk_48[1]->players[1].controller == PLAYER_CONTROLLER_AI;
#else
 return -1;
#endif
}

int port_two_front_toggle_auto_co(void)
{
#ifdef AWDS_RETAIL_AI_INTEGRATION
 int automatic = port_two_front_auto_co();
 if (automatic < 0) return 0;
 Unk_02080440_48 *other = data_027c027c->unk_48[1];
 unsigned controller = automatic ? PLAYER_CONTROLLER_HUMAN : PLAYER_CONTROLLER_AI;
 other->players[1].controller = other->slotControllers[1] = controller;
 if (!automatic) {
  void Player_ResetUnitsAiState(int player);
  data_027c0284 = 1;
  Player_ResetUnitsAiState(1);
  data_027c0284 = 0;
 }
 return 1;
#else
 return 0;
#endif
}

int port_two_front_can_act(void){return enabled && !MAP_STATE->unk_1c4->unk_30 && Map_IsThisMapsTurn();}
unsigned port_two_front_current(void){return (unsigned)data_027c0284;}
int port_two_front_busy(void){
 return port_battle_selection_active() || port_battle_motion_active() || port_menu_active() || port_camera_busy() ||
        port_cutscene_active() || port_power_present_active() || port_day_banner_active() ||
        port_campaign_busy() || PortRetailAi_CaptureViewPending()
#ifdef AWDS_RETAIL_AI_INTEGRATION
        || PortRetailAi_DailyPending()
#endif
        ;
}
static void select_front(unsigned front){
 data_027c0284=(int)front;Screen_SetCurrentBoth(data_027c0288.unk_00);
 CurrentPlayer_SyncState();port_player_ui_dirty=1;port_corner_panel_reset();
}
int port_two_front_focus(unsigned front){
 unsigned old=(unsigned)data_027c0284;
 if(!enabled || front>1 || port_two_front_busy() || port_match_finished())return 0;
 select_front(front);
 if(MAP_STATE->unk_1c4->unk_30 || !Map_IsThisMapsTurn()){select_front(old);return 0;}
 return 1;
}
void port_two_front_after_advance(void){
 if(!enabled)return;
 /* The original routine has already synchronized the player slots. Decide
  * the front by original day priority, not by alternating after each player. */
 if(Map_IsThisMapsTurn() && !MAP_STATE->unk_1c4->unk_30)return;
 select_front((unsigned)data_027c0284^1u);
}
int port_two_front_begin(void){
 unsigned old=(unsigned)data_027c0284;
 if(!data_027c0288.unk_00 || !((Unk_02080440*)data_027c0288.unk_00)->unk_48[0]->twoMaps ||
    !((Unk_02080440*)data_027c0288.unk_00)->unk_48[1]->twoMaps)return 0;
 port_two_front_reset();
 for(unsigned f=0;f<2;++f){
  select_front(f);MAP_STATE->day=1;MAP_STATE->currentPlayer=1;CurrentPlayer_SyncState();
  if(!MAP_STATE->secondMapId || MAP_STATE->unk_1c4->unk_30 || !port_match_start()){select_front(old);return 0;}
  for(unsigned p=MAP_STATE->unk_1c4->playerCount+1;p<ARMY_SLOT_COUNT;++p)MAP_STATE->players[p].controller=PLAYER_CONTROLLER_NONE;
 }
 enabled=1;select_front(0);port_turn_start_battle();return 1;
}
int port_two_front_restore(unsigned front)
{
 /* Start the native result trackers without running day-one or daily tasks. */
 for(unsigned index=0;index<2;++index){
  select_front(index);
  if(!port_match_start())return 0;
 }
 merged=MAP_STATE->unk_1c4->unk_30!=0;
 enabled=1;
 select_front(front);
 return 1;
}

int port_two_front_resolve(void) {
    if (!enabled || port_two_front_busy()) {
        return 0;
    }
    if (port_match_front_finished(0)) {
        if (port_two_front_current() != 0) {
            select_front(0);
        }
        MAP_STATE->unk_1c4->unk_30 = 1;
        return 1;
    }
    if (merged || !port_match_front_finished(1)) {
        return 0;
    }

    select_front(1);
    MAP_STATE->unk_1c4->unk_30 = 1;
#ifdef AWDS_RETAIL_AI_INTEGRATION
    /* Result handling can end an action phase before the planner reaches End. */
    PortRetailAi_Reset();
#endif
    select_front(0);
    TwoMaps_MergeOtherFront();
    merged = 1;
    port_turn_resume_front();
    return 1;
}
