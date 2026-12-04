/* Normal Battle CO pairs; original stat/skill tables and swap routines. */
#include "task_runtime.h"
#include "co_state.h"
#include "campaign_battle.h"
#include "two_front.h"
#include "power_state.h"
#include "match_state.h"
#include "cutscene.h"
#include "battle_actions.h"
#include "turn_state.h"
#include "game/co_data.h"
#include "game/player.h"
#include "game/skills.h"
#include "game/battle_save.h"
#include "game/play_records.h"
#include <string.h>
u32 *GetCoPowerSkills(int,int);
void MovementCost(void);
void port_co_unavailable(void){port_task_fault("CO power callback not integrated");}
BattleSaveSkillSet data_022a72c8[ARMY_SLOT_COUNT][PLAYER_CO_COUNT];
BOOL PartnerBoost1(int);
void PartnerBoost2(u32 *,int);
void port_co_refresh(void){MovementCost();}
int port_co_set_pair(unsigned player,unsigned co,unsigned partner){
 Player *p;
 unsigned base_co=co&CO_ID_MASK,base_partner=partner&CO_ID_MASK;
 if(!player || player>MAP_STATE->unk_1c4->playerCount || co>UINT8_MAX || partner>UINT8_MAX || base_co>=CO_COUNT || base_partner>=CO_COUNT ||
    (co && !base_co) || (partner && (!base_partner || !base_co || partner==co)) || port_cutscene_active() || port_battle_selection_active())return 0;
 p=&MAP_STATE->players[player];
 p->front=(PlayerCo){0};p->back=(PlayerCo){0};p->front.id=co;p->back.id=partner;
 memset(data_022a72c8[player],0,sizeof(data_022a72c8[player]));
 p->armyStyle=co?gCoTable[base_co].armyStyle+1:(u8)player;
 p->tagPowerHalf=0;p->firepowerBonus=p->defenseBonus=0;
 MAP_STATE->coEffectsOn=0;MAP_STATE->unk_5c=1;
 {unsigned i;for(i=1;i<=MAP_STATE->unk_1c4->playerCount;++i)if(MAP_STATE->players[i].front.id)MAP_STATE->coEffectsOn=1;}
 port_co_refresh();port_player_ui_dirty=1;
 return PortTask_IsHalted()?0:1;
}

int port_co_select(unsigned player,unsigned co){return port_co_set_pair(player,co,0);}
int port_co_can_swap(void){
 unsigned player=MAP_STATE->currentPlayer;
 return !port_match_finished() && !port_power_present_active() && player && player<=MAP_STATE->unk_1c4->playerCount && MAP_STATE->players[player].back.id && MAP_STATE->players[player].tagPowerHalf!=TAG_POWER_BACK && ((!MAP_STATE->secondMapId && !MAP_STATE->twoMaps) || (port_two_front_active() && !port_two_front_other_open())) && !port_cutscene_active() && !port_battle_selection_active();
}
/* The AI action queue owns turn advancement for its Change command. */
static int swap_commanders(int human)
{
 void Player_EndPower(int);
 void Player_SwapCos(int);
 void Player_RefreshUnits(void);
 unsigned slot=MAP_STATE->currentPlayer;
 Player *player=&MAP_STATE->players[slot];
 if (!port_co_can_swap()) return 0;
 int handoff=player->tagPowerHalf==TAG_POWER_FRONT;

 Player_EndPower(slot);
 if (handoff) player->tagPowerHalf=TAG_POWER_BACK;
 Player_SwapCos(slot);
 if (human && player->controller==PLAYER_CONTROLLER_HUMAN && gPlayRecords.coSwaps<999999)
  ++gPlayRecords.coSwaps;
 port_player_ui_dirty=1;

 if (port_power_swap_start(human && !handoff,handoff)) return 1;
 if (handoff) {
  Player_RefreshUnits();
  return port_power_activate(POWER_SUPER);
 }
 return human?port_turn_end():1;
}
int port_co_swap(void){return swap_commanders(1);}
int port_co_swap_ai(void){return swap_commanders(0);}

/* Host form of Player_PlayTheme. The original accessors handle the CO ID
 * mask and campaign-specific allegiance when choosing power music. */
unsigned port_battle_music(void)
{
 int Player_GetCoThemeSong(int player);
 BOOL Player_IsAlliedNations(int player);
 unsigned slot = MAP_STATE->currentPlayer;
 const Player *player = &MAP_STATE->players[slot];
 if (!MAP_STATE->musicReady) return UINT32_MAX;

 if (player->front.powerState == POWER_CO)
  return Player_IsAlliedNations(slot) ? 0x1d : 0x1c;
 if (player->front.powerState == POWER_SUPER) {
  if (player->back.id && (player->tagPowerHalf == TAG_POWER_FRONT ||
                           player->tagPowerHalf == TAG_POWER_BACK))
   return Player_IsAlliedNations(slot) ? 0x2e : 0x2f;
  return Player_IsAlliedNations(slot) ? 0x1f : 0x20;
 }

 return port_campaign_music(Player_GetCoThemeSong(slot));
}
