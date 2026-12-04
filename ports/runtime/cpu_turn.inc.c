/* Basic native CPU policy over original range, combat, capture and production
 * routines. This is not the original campaign/retail strategic AI. */
#include "game/build_menu.h"
#include "co_state.h"
#include "game/terrain.h"
#include "game/ai_unit_action.h"
/* Production policy is native; original build lists and prices remain authoritative. */
int port_cpu_production_choice(void){
 unsigned counts[UNIT_TYPE_COUNT]={0},slot,i,air=0,sea=0;int best=-100000,choice=-1;
 BOOL Unit_IsVisibleToCurrentPlayer(int);int Unit_GetValuePerHp(int,int);
 for(slot=1;slot<MAP_UNIT_COUNT;++slot){MapUnit *u=&MAP_STATE->units[slot];unsigned owner=(slot>>6)+1,at;
  if(!u->type)continue;
  if(owner==MAP_STATE->currentPlayer){++counts[u->type];continue;}
  if((u->flags&MAP_UNIT_CARRIED) || MAP_STATE->players[owner].team==MAP_STATE->players[MAP_STATE->currentPlayer].team)continue;
  at=MAP_STATE->mapTiles->rowStart[u->y]+u->x;
  if(!MAP_STATE->mapTiles->inSight[at] || !Unit_IsVisibleToCurrentPlayer((int)slot))continue;
  air+=Ov000_gUnitStats[u->type].unitClass==UNIT_CLASS_PLANE || Ov000_gUnitStats[u->type].unitClass==UNIT_CLASS_COPTER;
  sea+=Ov000_gUnitStats[u->type].unitClass==UNIT_CLASS_NAVY;
 }
 for(i=0;i<(unsigned)gBuildMenuCount;++i){unsigned type=gBuildMenuEntries[i].unitType;int score;
  switch(type){
  case UNIT_INFANTRY:score=100;break;case UNIT_MECH:score=80;break;
  case UNIT_TANK:score=90;break;case UNIT_RECON:score=75;break;
  case UNIT_ARTILLERY:score=80;break;case UNIT_MEDIUM_TANK:score=70;break;
  case UNIT_ROCKETS:score=65;break;case UNIT_NEOTANK:score=60;break;
  case UNIT_MEGATANK:score=40;break;case UNIT_ANTI_AIR:score=air?180:70;break;
  case UNIT_MISSILES:score=air?130:20;break;
  case UNIT_B_COPTER:score=100;break;case UNIT_FIGHTER:score=air?180:70;break;
  case UNIT_BOMBER:score=90;break;case UNIT_STEALTH:score=60;break;
  case UNIT_SUB:score=sea?140:80;break;case UNIT_BATTLESHIP:score=100;break;
  case UNIT_CRUISER:score=air?180:90;break;case UNIT_CARRIER:score=air?100:40;break;
  default:continue; /* Transport/bomb delivery planning remains unported. */
  }
  score-=(int)counts[type]*60;if(score>best){best=score;choice=(int)i;}
 }
 /* Save for the chosen role instead of spending every low balance on infantry. */
 if(choice>=0 && Unit_GetValuePerHp(MAP_STATE->currentPlayer,gBuildMenuEntries[choice].unitType)*10>MAP_STATE->players[MAP_STATE->currentPlayer].funds)return -1;
 return choice;
}
static int cpu_distance(unsigned x,unsigned y){
 BOOL Unit_IsVisibleToCurrentPlayer(int);
 unsigned slot,xx,yy;int best=10000;
 for(slot=1;slot<MAP_UNIT_COUNT;++slot){MapUnit *v=&MAP_STATE->units[slot];int d;
  if(!v->type || (v->flags&MAP_UNIT_CARRIED) || MAP_STATE->players[(slot>>6)+1].team==MAP_STATE->players[MAP_STATE->currentPlayer].team)continue;
  if(MAP_STATE->mapTiles->unitAt[MAP_STATE->mapTiles->rowStart[v->y]+v->x]!=slot)continue;
  if(!MAP_STATE->mapTiles->inSight[MAP_STATE->mapTiles->rowStart[v->y]+v->x] || !Unit_IsVisibleToCurrentPlayer((int)slot))continue;
  d=abs((int)x-v->x)+abs((int)y-v->y);if(d<best)best=d;
 }
 if(best<10000 && MAP_STATE->actingUnit->type!=UNIT_INFANTRY && MAP_STATE->actingUnit->type!=UNIT_MECH)return best;
 for(yy=0;yy<MAP_STATE->unk_1c4->mapHeight;++yy)for(xx=0;xx<MAP_STATE->unk_1c4->mapWidth;++xx){unsigned tile=MAP_STATE->mapTiles->tiles[MAP_STATE->mapTiles->rowStart[yy]+xx],owner=MAP_TILE_OWNER(tile),terrain=MAP_TILE_TERRAIN(tile);int d;
  if(!capturable[terrain] || terrain==TERRAIN_LAB || (owner && MAP_STATE->players[owner].team==MAP_STATE->players[MAP_STATE->currentPlayer].team))continue;
  d=abs((int)x-(int)xx)+abs((int)y-(int)yy);if(d<best)best=d;
 }return best;
}
void port_cpu_step(void){
 if(PortRetailAi_CaptureViewPending())return;
 static unsigned pace;unsigned slot,x,y,base=MAP_STATE->currentUnitBase;
 if(port_match_finished() || port_cutscene_active() || port_power_present_active() || port_menu_active() || port_battle_motion_active() || port_battle_selection_active() || MAP_STATE->players[MAP_STATE->currentPlayer].controller!=PLAYER_CONTROLLER_AI)return;
 if(++pace%12)return;
 port_cpu_prepare_profile();
 {int power=port_cpu_choose_power(0);if(power && port_power_activate(power))return;}
 for(slot=base+1;slot<base+51;++slot){MapUnit *u=&MAP_STATE->units[slot];int best;unsigned bx,by;
  if(!u->type || (u->flags&(MAP_UNIT_WAITED|MAP_UNIT_CARRIED)))continue;
  MAP_STATE->cursorX=u->x;MAP_STATE->cursorY=u->y;if(!port_battle_select(u->x,u->y))continue;
  if(port_battle_support_available(8)){port_battle_support_action(8);return;}
  port_cpu_build_threats();
  int plan[5];
  if(port_cpu_plan_attack(plan)){
   if(plan[2]==AI_ACTION_ATTACK_UNIT || plan[2]==AI_ACTION_WAIT){
    pending_x=plan[0];pending_y=plan[1];pending_move=1;pending_target=plan[3];
    MAP_STATE->cursorX=plan[0];MAP_STATE->cursorY=plan[1];
    if(port_battle_queue_action(plan[2]==AI_ACTION_ATTACK_UNIT))return;
   }
  }
  bx=u->x;by=u->y;best=cpu_distance(bx,by);
  for(y=0;y<MAP_STATE->unk_1c4->mapHeight;++y)for(x=0;x<MAP_STATE->unk_1c4->mapWidth;++x){int score;
   if(MAP_STATE->mapTiles->unitAt[MAP_STATE->mapTiles->rowStart[y]+x] || !ActingUnit_CanMoveTo(x,y))continue;
   if(!port_cpu_tile_safe(x,y))continue;
   score=cpu_distance(x,y);if(score<best){best=score;bx=x;by=y;}
  }
  pending_x=bx;pending_y=by;pending_move=1;MAP_STATE->cursorX=bx;MAP_STATE->cursorY=by;
  if(!port_battle_queue_action(0)){port_battle_cancel();}
  return;
 }
 {int power=port_cpu_choose_power(1);if(power && port_power_activate(power))return;}
 for(y=0;y<MAP_STATE->unk_1c4->mapHeight;++y)for(x=0;x<MAP_STATE->unk_1c4->mapWidth;++x){
  int choice;
  if(!port_production_open(x,y))continue;
  choice=port_cpu_production_choice();if(choice>=0)port_production_buy((unsigned)choice);
 }
 if(port_cpu_finish_power()){port_co_swap();return;}
 port_turn_end();
}
