/* Normal Battle result adapter over original defeat/capture rules.
 * Retail result, removal/transfer task graphics and linked play are not run. */
#include "task_runtime.h"
#include "retail_ai/capture_view.h"
#include "match_state.h"
#include "battle_state.h"
#include "frontend.h"
#include "campaign_experience.h"
#include "battle_menu.h"
#include "battle_actions.h"
#include "cutscene.h"
#include "game/player.h"
#include "game/map_header.h"
#include "game/terrain.h"
#include "game/unit_stats.h"
#include "game/keypad.h"
#include <string.h>
#include <stdio.h>
extern Unk_02080440_48 data_02189cd8;
typedef struct PortMatchState {int enabled,is_finished,armed;unsigned winner,reason,captor[5],hq_x[5],hq_y[5];} PortMatchState;
static PortMatchState matches[2];
static int result_enabled,result_started;
static PortMatchState *current_match(void){return &matches[MAP_STATE==&data_02189cd8];}
#define enabled (current_match()->enabled)
#define finished (current_match()->is_finished)
#define armed (current_match()->armed)
#define winner (current_match()->winner)
#define reason (current_match()->reason)
#define captor (current_match()->captor)
#define hq_x (current_match()->hq_x)
#define hq_y (current_match()->hq_y)
#ifdef AWDS_NATIVE
extern u16 port_direct_gOwnerCellCodes[36];
#define cells port_direct_gOwnerCellCodes
#else
static const u16 cells[]={
#include "data/main/gOwnerCellCodes.inc.c"
};
#endif
#ifdef AWDS_NATIVE
extern s8 port_direct_Ov000_gUrbanTerrain[32];
#define urban port_direct_Ov000_gUrbanTerrain
#else
static const s8 urban[]={
#include "data/ov000/Ov000_gUrbanTerrain.inc.c"
};
#endif
BOOL Player_IsInGame(u8);
void LinkPlayer_MarkDefeated(int,int);
void Unit_Remove(int,int);
void Map_CountPlayerProperties(void);
void Map_RebuildUnitTiles(void);
void port_match_result_enable(int value){result_enabled=value!=0;}
void port_match_reset(void){
 memset(matches,0,sizeof(matches));
 result_started=0;
 port_front_result_reset();
}
static int result_start(void){
 if (!result_enabled) return 0;
 if (!result_started) {
  if (port_front_result_start(winner)) {
   port_task_fault("result screen initialization failed");
   return 0;
  }
  result_started=1;
 }
 return 1;
}
int port_match_enabled(void){return enabled;}
int port_match_finished(void){return finished;}
int port_match_front_finished(unsigned front){return front < 2 && matches[front].is_finished;}
unsigned port_match_winner(void){return winner;}

static unsigned result_winner(unsigned player)
{
 /* Campaign debrief and progression are based on player 1's team. */
 if (player && MAP_STATE->gameMode == GAME_MODE_CAMPAIGN &&
     MAP_STATE->players[player].team == MAP_STATE->players[1].team)
  return 1;
 return player;
}
int port_match_start(void){result_started=0;port_front_result_reset();memset(current_match(),0,sizeof(*current_match()));if(MAP_STATE->unk_1c4->playerCount<2 || MAP_STATE->unk_1c4->playerCount>4)return 0;enabled=1;return 1;}
void port_match_set_property(unsigned x,unsigned y,unsigned terrain,unsigned owner){
 unsigned at=MAP_STATE->mapTiles->rowStart[y]+x,i,row=35,old=MAP_STATE->mapTiles->tiles[at]&31;
 for(i=0;i<35;++i)if(cells[i]==MAP_STATE->mapTiles->mapCells[at]){row=(i/5)*5;break;}
 if(old!=terrain || row==35){switch(terrain){case TERRAIN_HQ:row=0;break;case TERRAIN_BASE:row=5;break;case TERRAIN_CITY:row=10;break;case TERRAIN_AIRPORT:row=15;break;case TERRAIN_PORT:row=20;break;case TERRAIN_LAB:row=25;break;case TERRAIN_COM_TOWER:row=30;break;default:break;}}
 if(row<35 && owner<5)MAP_STATE->mapTiles->mapCells[at]=cells[row+owner];
 MAP_STATE->mapTiles->tiles[at]=(u8)(terrain|(owner<<5));
}
static int has_units_left(unsigned p){
 unsigned i,total=0,base=(p-1)*64;
 /* Original Player_HasUnitsLeft: no unit built yet is not a defeat. */
 for(i=0;i<UNIT_TYPE_COUNT;++i)total+=MAP_STATE->players[p].unitsBuilt[i];
 if(!total)return 1;
 for(i=base+1;i<base+51;++i)if(MAP_STATE->units[i].type)return 1;
 return 0;
}
static void defeat(unsigned p,unsigned code,unsigned new_owner){
 unsigned x,y,i,base=(p-1)*64;
 LinkPlayer_MarkDefeated((int)p,(int)code);
 for(i=base+1;i<base+51;++i)if(MAP_STATE->units[i].type)Unit_Remove((int)i,1);
 for(y=0;y<MAP_STATE->unk_1c4->mapHeight;++y)for(x=0;x<MAP_STATE->unk_1c4->mapWidth;++x){unsigned at=MAP_STATE->mapTiles->rowStart[y]+x,tile=MAP_STATE->mapTiles->tiles[at],terrain=MAP_TILE_TERRAIN(tile),slot;
  if(!(urban[terrain] && MAP_TILE_OWNER(tile)==p) && !(code==2 && x==hq_x[p] && y==hq_y[p]))continue;
  if(terrain==TERRAIN_HQ)terrain=TERRAIN_CITY;
  port_match_set_property(x,y,terrain,new_owner);
  slot=MAP_STATE->mapTiles->unk_508[at];
  if(slot && new_owner && MAP_STATE->players[(slot>>6)+1].team==MAP_STATE->players[new_owner].team)MAP_STATE->units[slot].captureProgress=0;
 }
 reason=code;
}
void port_match_capture(unsigned old_owner,unsigned new_owner,unsigned x,unsigned y){
 if(!enabled || old_owner<1 || old_owner>MAP_STATE->unk_1c4->playerCount || old_owner==new_owner)return;
 MAP_STATE->players[old_owner].unk_34=1;captor[old_owner]=new_owner;hq_x[old_owner]=x;hq_y[old_owner]=y;
}
void port_match_check(void){
 if(PortRetailAi_CaptureViewPending())return;
 unsigned p,standing=0,last=0,changed=0;
 if(!enabled || finished || port_cutscene_active())return;
 if(MAP_STATE->gameMode==GAME_MODE_SURVIVAL && port_survival_budget_spent())MAP_STATE->players[1].unk_33=1;
 for(p=0;p<5;++p)MAP_STATE->players[p].propertyCount=0;
 for(p=0;p<MAP_STATE->unk_1c4->mapHeight;++p){unsigned x;for(x=0;x<MAP_STATE->unk_1c4->mapWidth;++x){unsigned tile=MAP_STATE->mapTiles->tiles[MAP_STATE->mapTiles->rowStart[p]+x];if(urban[MAP_TILE_TERRAIN(tile)])++MAP_STATE->players[MAP_TILE_OWNER(tile)].propertyCount;}}
 for(p=1;p<=MAP_STATE->unk_1c4->playerCount;++p)if(Player_IsInGame((u8)p)){
  if(MAP_STATE->players[p].unk_33){defeat(p,8,0);changed=1;}
  else if((MAP_STATE->unk_1c4->unk_37&1) && !has_units_left(p)){defeat(p,1,0);changed=1;}
  else if((MAP_STATE->unk_1c4->unk_37&2) && MAP_STATE->players[p].unk_34 && captor[p]){defeat(p,2,captor[p]);changed=1;}
 }
 if(changed){Map_CountPlayerProperties();for(p=0;p<5;++p)MAP_STATE->players[p].propertyCount=0;for(p=0;p<MAP_STATE->unk_1c4->mapHeight;++p){unsigned x;for(x=0;x<MAP_STATE->unk_1c4->mapWidth;++x){unsigned tile=MAP_STATE->mapTiles->tiles[MAP_STATE->mapTiles->rowStart[p]+x];if(urban[MAP_TILE_TERRAIN(tile)])++MAP_STATE->players[MAP_TILE_OWNER(tile)].propertyCount;}}Map_RebuildUnitTiles();}
 {int team=-1;for(p=1;p<=MAP_STATE->unk_1c4->playerCount;++p)if(Player_IsInGame((u8)p)){if(team<0){team=MAP_STATE->players[p].team;last=p;standing=1;}else if(team!=MAP_STATE->players[p].team)standing=2;}}
 if(standing>=2 && MAP_STATE->propertyGoal){for(p=1;p<=MAP_STATE->unk_1c4->playerCount;++p)if(Player_IsInGame(p) && MAP_STATE->players[p].propertyCount>=MAP_STATE->propertyGoal){unsigned other;for(other=1;other<=MAP_STATE->unk_1c4->playerCount;++other)if(Player_IsInGame(other) && MAP_STATE->players[other].team!=MAP_STATE->players[p].team)LinkPlayer_MarkDefeated(other,32);reason=32;standing=1;last=p;break;}}

 if(standing<2){finished=1;winner=standing?result_winner(last):0;armed=0;port_menu_close();port_battle_cancel();}
}
int port_match_end_day(void){
 unsigned p,most=0,count=0,last=0;int team=-1;BOOL Turn_NextPlayerWrapsAround(void);
 if(!enabled || finished || !MAP_STATE->dayLimit || MAP_STATE->day!=MAP_STATE->dayLimit || !Turn_NextPlayerWrapsAround())return 0;
 port_match_check();if(finished)return 1;
 for(p=1;p<=MAP_STATE->unk_1c4->playerCount;++p)if(Player_IsInGame(p) && MAP_STATE->players[p].propertyCount>most)most=MAP_STATE->players[p].propertyCount;
 for(p=1;p<=MAP_STATE->unk_1c4->playerCount;++p)if(Player_IsInGame(p)){if(MAP_STATE->players[p].propertyCount<most)LinkPlayer_MarkDefeated(p,32);else{if(team<0){team=MAP_STATE->players[p].team;last=p;count=1;}else if(team!=MAP_STATE->players[p].team)count=2;}}
 finished=1;winner=count==1?result_winner(last):0;reason=33;armed=0;port_menu_close();port_battle_cancel();return 1;
}
int port_match_yield(void){
 if(!enabled || finished || port_cutscene_active())return 0;
 MAP_STATE->players[MAP_STATE->currentPlayer].unk_33=1;
 port_match_check();return 1;
}
int port_match_input(unsigned held){
 if(!finished)return 0;
 if(result_start())return port_front_result_input(held);
 if(!held)armed=1;
 return armed && (held&(PAD_BUTTON_A|PAD_BUTTON_B|PAD_BUTTON_START));
}
static void result_background(u32 *pixels,u32 accent)
{
 for(unsigned y=0;y<192;++y){
  u32 colour=y<5?accent:y<51?0xff172d42:0xff20384c;
  for(unsigned x=0;x<256;++x)pixels[y*256+x]=colour;
 }
}

static void result_line(u32 *pixels,int y,const char *label,const char *value)
{
 port_ui_text(pixels,16,y,label,0xffc6d3df);
 port_ui_text(pixels,168,y,value,0xfffaf4df);
}

static int count_units(const u8 counts[UNIT_TYPE_COUNT])
{
 int total=0;
 for(unsigned type=0;type<UNIT_TYPE_COUNT;++type)total+=counts[type];
 return total;
}

int Player_CountUnitsBuilt(int player)
{
 return count_units(MAP_STATE->players[player].unitsBuilt);
}

int Player_CountUnitsLost(int player)
{
 return count_units(MAP_STATE->players[player].unitsLost);
}

static void campaign_scorecard(u32 *pixels)
{
 int BattleScore_Power(int player);
 int BattleScore_Technique(int player);
 int Score_ToRank(int value);
 int BattleScore_Speed(int player);
 int Player_GetCurrentOrFirstInGame(void);
 const int player=Player_GetCurrentOrFirstInGame();
 const int speed=BattleScore_Speed(player);
 const int power=BattleScore_Power(player);
 const int technique=BattleScore_Technique(player);
 const int total=speed+power+technique;
 const char *ranks[]={"C","B","A","S"};
 const char *labels[]={"Speed","Power","Technique","Total"};
 const int scores[]={speed,power,technique,total};
 char value[32];
 for(unsigned row=0;row<4;++row){
  snprintf(value,sizeof(value),"%d pts",scores[row]);
  result_line(pixels,60+20*(int)row,labels[row],value);
 }
 result_line(pixels,140,"Rank",ranks[Score_ToRank(total)-2]);
}

static void versus_scorecard(u32 *pixels)
{
 const unsigned count=MAP_STATE->unk_1c4->playerCount;
 for(unsigned slot=1;slot<=count;++slot){
  const Player *player=&MAP_STATE->players[slot];
  if(player->controller==PLAYER_CONTROLLER_NONE)continue;
  char label[32],value[32];
  snprintf(label,sizeof(label),"P%u  %s",slot,
   winner && player->team==MAP_STATE->players[winner].team?"Winner":
   player->defeated?"Defeated":"Standing");
  snprintf(value,sizeof(value),"%d / %d",Player_CountUnitsBuilt(slot),
   Player_CountUnitsLost(slot));
  result_line(pixels,78+20*((int)slot-1),label,value);
 }
 port_ui_text(pixels,168,60,"Built / Lost",0xffc6d3df);
}

void port_match_draw(u32 *pixels)
{
 if(!finished)return;
 if (result_start() && !port_front_result_scorecard()) {
  port_front_result_draw(pixels,0);
  return;
 }
 const int campaign=MAP_STATE->gameMode==GAME_MODE_CAMPAIGN;
 const int war=MAP_STATE->gameMode==GAME_MODE_WAR_ROOM;
 result_background(pixels,campaign?0xffecbf64:0xff6dcbd1);
 port_ui_text(pixels,16,16,campaign?"CAMPAIGN DEBRIEF":war?"WAR ROOM RESULTS":"VERSUS RESULTS",0xffc6d3df);
 const char *heading="Draw";
 if(winner)heading=(campaign||war)?(winner==1?"Victory":"Defeat"):"Victory";
 port_ui_text(pixels,16,34,heading,0xfffaf4df);
 const int animated=port_front_result_scorecard();
 if((campaign||war) && winner==1){
  if(animated)port_front_result_draw_score(pixels);
  else campaign_scorecard(pixels);
 }
 else if(war && animated)port_front_result_draw_score(pixels);
 else if(!campaign && !war)versus_scorecard(pixels);
 else result_line(pixels,72,war?"Battle lost":"Mission incomplete","");
 if (!animated || port_front_result_score_ready()) {
  if (campaign) port_campaign_experience_draw(pixels,0);
  port_ui_text(pixels,16,171,port_battle_is_design()?"Z / X  Return to editor":"Z / X  Continue",0xfffaf4df);
 } else {
  port_ui_text(pixels,16,171,"Z / X  Finish tally",0xfffaf4df);
 }
}

void port_match_draw_upper(u32 *pixels)
{
 if (result_start() && !port_front_result_scorecard()) {
  port_front_result_draw(pixels,1);
  return;
 }
 const int campaign=MAP_STATE->gameMode==GAME_MODE_CAMPAIGN;
 result_background(pixels,campaign?0xffecbf64:0xff6dcbd1);
 char detail[40];
 if(campaign){
  snprintf(detail,sizeof(detail),"Mission %u",(unsigned)MAP_STATE->unk_1c4->mapId-223);
 }else if(winner){
  snprintf(detail,sizeof(detail),"Player %u won",winner);
 }else{
  snprintf(detail,sizeof(detail),"No winner");
 }
 port_ui_text(pixels,16,82,detail,0xfffaf4df);
 snprintf(detail,sizeof(detail),"Day %u",(unsigned)MAP_STATE->day);
 port_ui_text(pixels,16,106,detail,0xffc6d3df);
 if (campaign && (!port_front_result_scorecard() || port_front_result_score_ready()))
  port_campaign_experience_draw(pixels,1);
}
