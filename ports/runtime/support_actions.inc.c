/* Native command adapter; eligibility uses the original transport/movement tables. */
#include "game/unit_stats.h"
#include "cross_front.h"
#include "game/visual_mode.h"
#include "game/co_data.h"
#include "game/play_records.h"
#include "campaign_satellite.h"
static int dropping=-1,repairing;
BOOL Unit_CanJoin(MapUnit *,MapUnit *);
BOOL Tile_HasUnitToRepair(s16,s16);
int Unit_GetValuePerHp(int,int);
void Player_AddFunds(int,int);
void Unit_Remove(int,int);
int Unit_Repair(MapUnit *,s16,BOOL);
BOOL Tile_HasTransportToBoard(int,int);
BOOL Transport_CanUnloadCargo(MapUnit *,int,int,int);
BOOL Tile_IsFreeForUnitType(s16,s16,int,BOOL);
/* Human-only native enhancement. Keep the original retail CPU engine,
 * incapacitated units, cargo eligibility and save flags unchanged. */
static int free_transport_for(const MapUnit *unit){
 return port_free_transport_enabled() && unit->type &&
  !(unit->flags&(MAP_UNIT_PARALYSED|MAP_UNIT_CARRIED)) &&
  MAP_STATE->players[MAP_STATE->currentPlayer].controller==PLAYER_CONTROLLER_HUMAN;
}
static unsigned dest_x(void){return pending_move?pending_x:MAP_STATE->actingUnit->x;}
static unsigned dest_y(void){return pending_move?pending_y:MAP_STATE->actingUnit->y;}
static int adjacent(unsigned x,unsigned y,MapUnit *u){return abs((int)x-u->x)+abs((int)y-u->y)==1;}
static int supply_target(unsigned slot){
 MapUnit *u=&MAP_STATE->units[slot];UnitStats *s=&Ov000_gUnitStats[u->type];
 return u->type && !(u->flags&MAP_UNIT_CARRIED) && (slot>>6)==(MAP_STATE->actingUnitIndex>>6) && adjacent(dest_x(),dest_y(),u) && (u->ammo<s->ammo || u->fuel<s->fuel);
}
#ifdef AWDS_NATIVE
extern s8 port_direct_Ov000_gUrbanTerrain[32];
#define capturable port_direct_Ov000_gUrbanTerrain
#else
static const s8 capturable[]={
#include "data/ov000/Ov000_gUrbanTerrain.inc.c"
};
#endif
int Player_GetCaptureRate(int);
int CaptureIncrease(int,int);
void Map_CountPlayerProperties(void);
int port_battle_support_available(int action){
 MapUnit *u;unsigned i,x,y;
 if(!selected || (port_battle_drop_only() && action!=6 && action!=7))return 0;
 u=MAP_STATE->actingUnit;x=dest_x();y=dest_y();
 if (action == 12)
  return (u->type == UNIT_INFANTRY || u->type == UNIT_MECH) &&
         port_campaign_satellite_can_launch(x, y);
 if(action==11)return dropping<0 && !repairing && port_cross_front_can_transfer(MAP_STATE->actingUnitIndex,x,y);
 if(action==9){unsigned slot=MAP_STATE->mapTiles->unitAt[MAP_STATE->mapTiles->rowStart[y]+x];return slot && slot!=MAP_STATE->actingUnitIndex && MAP_STATE->rangeMap[y][x]>=0 && MAP_STATE->rangeMap[y][x]<=110 && Unit_CanJoin(u,&MAP_STATE->units[slot]);}
 if(action==10){if(u->type!=UNIT_BLACK_BOAT)return 0;for(i=1;i<MAP_UNIT_COUNT;++i){MapUnit *v=&MAP_STATE->units[i];if(v->type && adjacent(x,y,v) && Tile_HasUnitToRepair(v->x,v->y))return 1;}return 0;}
 if (action == 8) {
  unsigned tile = MAP_TILE_AT(x, y);
  unsigned owner = MAP_TILE_OWNER(tile), terrain = MAP_TILE_TERRAIN(tile);
  if (u->type != UNIT_INFANTRY && u->type != UNIT_MECH) return 0;
  if (!capturable[terrain]) return 0;
  if (terrain == TERRAIN_HQ && !port_match_enabled()) return 0;
  if (terrain == TERRAIN_LAB &&
      (!port_campaign_active() || !port_match_enabled())) return 0;
  return !owner || MAP_STATE->players[owner].team != MAP_STATE->players[MAP_STATE->currentPlayer].team;
 }
 if(action==2)return MAP_STATE->rangeMap[y][x]>=0 && MAP_STATE->rangeMap[y][x]<=110 && Tile_HasTransportToBoard(x,y);
 if(action==3){if(u->type!=UNIT_APC)return 0;for(i=1;i<MAP_UNIT_COUNT;++i)if(supply_target(i))return 1;return 0;}
 if(action==4 || action==5)return (u->type==UNIT_SUB || u->type==UNIT_STEALTH) && !!(u->flags&MAP_UNIT_DIVED)==(action==5);
 if(action==6 || action==7)return u->cargo[action-6] && Transport_CanUnloadCargo(u,x,y,action-6);
 return 0;
}
static int support_commit(int action){
 MapUnit *u=MAP_STATE->actingUnit;unsigned x=dest_x(),y=dest_y(),i;
 if(!port_battle_support_available(action))return 0;
 if((action==2 || action==9) && (MAP_STATE->unk_1c4->fog || MAP_STATE->unk_1c4->weather==WEATHER_RAIN) && !port_battle_path_clear(x,y))return 0;
 if(action==11){
  unsigned slot=MAP_STATE->actingUnitIndex;int MapScript_RunList10(int,MapUnit*);
  if(pending_move && (x!=u->x || y!=u->y)){if(!port_battle_move(x,y))return 0;}else{u->flags|=MAP_UNIT_WAITED;port_battle_cancel();}
  if(!port_cross_front_transfer(slot))return 0;
  MapScript_RunList10(46,NULL);port_match_check();return 1;
 }
 if(action==10){repairing=1;MAP_STATE->cursorX=x;MAP_STATE->cursorY=y;return 1;}
 if(action==9){
  unsigned slot=MAP_STATE->mapTiles->unitAt[MAP_STATE->mapTiles->rowStart[y]+x];MapUnit *v=&MAP_STATE->units[slot];unsigned hp=(u->hp+9)/10+(v->hp+9)/10,sum;UnitStats *stats=&Ov000_gUnitStats[u->type];
  Unit_SubtractMoveFuel(u,MAP_STATE->rangeMap[y][x]);
  if(hp>10){Player_AddFunds(MAP_STATE->currentPlayer,(hp-10)*Unit_GetValuePerHp(MAP_STATE->currentPlayer,u->type));hp=10;}
  u->hp=hp*10;u->captureProgress=v->captureProgress;sum=u->ammo+v->ammo;u->ammo=sum>stats->ammo?stats->ammo:sum;sum=u->fuel+v->fuel;u->fuel=sum>stats->fuel?stats->fuel:sum;
  Unit_Remove(slot,0);u->x=x;u->y=y;u->flags|=MAP_UNIT_WAITED;port_battle_cancel();Map_RebuildUnitTiles();return 1;
 }
 if(action==6 || action==7){dropping=action-6;MAP_STATE->cursorX=x;MAP_STATE->cursorY=y;return 1;}
 if(action==2){
  MapUnit *carrier=&MAP_STATE->units[MAP_STATE->mapTiles->unitAt[MAP_STATE->mapTiles->rowStart[y]+x]];
  int cost=MAP_STATE->rangeMap[y][x];carrier->cargo[carrier->cargo[0]?1:0]=(u8)MAP_STATE->actingUnitIndex;
  carrier->flags|=MAP_UNIT_CARRYING;u->flags|=MAP_UNIT_CARRIED|MAP_UNIT_WAITED;u->captureProgress=0;
  Unit_SubtractMoveFuel(u,cost);u->x=x;u->y=y;
 }else{
  if(pending_move && (x!=u->x || y!=u->y)){if(!port_battle_move(x,y))return 0;}
  if (action == 12) port_campaign_satellite_launch(x, y);
  if(action==8){
   unsigned at=MAP_STATE->mapTiles->rowStart[y]+x,progress=u->captureProgress+((u->hp+9)/10)*Player_GetCaptureRate(MAP_STATE->currentPlayer)/100+CaptureIncrease(MAP_STATE->currentPlayer,0);
   unsigned old=MAP_STATE->mapTiles->tiles[at];
   if(progress>20)progress=20;
   if((!MAP_STATE->unk_1c4->fog && MAP_STATE->unk_1c4->weather!=WEATHER_RAIN) || (MAP_STATE->players[MAP_STATE->currentPlayer].visionGrids&2) || MAP_STATE->mapTiles->unk_2338[at]){
    if(MAP_STATE->visualMode!=VISUAL_NONE &&
       (MAP_STATE->visualMode==VISUAL_A || MAP_STATE->visualMode==VISUAL_B ||
        MAP_TILE_TERRAIN(old)==TERRAIN_HQ || MAP_TILE_TERRAIN(old)==TERRAIN_LAB)){
     if(!PortRetailAi_CaptureViewInit())return 0;
     PortCapture_StartDisplay(x,y,u->captureProgress,progress,MAP_STATE->currentPlayer);
    }else if(progress==20)PortCapture_CompleteSound(MAP_STATE->currentPlayer,old);
   }
   if(MAP_STATE->players[MAP_STATE->currentPlayer].controller==PLAYER_CONTROLLER_HUMAN){
    if(!u->captureProgress && gPlayRecords.capturesStarted<999999)++gPlayRecords.capturesStarted;
    if(progress>=20 && gPlayRecords.capturesCompleted<999999)++gPlayRecords.capturesCompleted;
   }
   if(progress>=20){
    unsigned old=MAP_STATE->mapTiles->tiles[at],old_owner=MAP_TILE_OWNER(old),terrain=MAP_TILE_TERRAIN(old);
    port_match_set_property(x,y,terrain,MAP_STATE->currentPlayer);u->captureProgress=0;
    if (terrain == TERRAIN_HQ || terrain == TERRAIN_LAB)
     port_match_capture(old_owner, MAP_STATE->currentPlayer, x, y);
    Map_CountPlayerProperties();
   }else u->captureProgress=progress;
  }
  if(action==3)for(i=1;i<MAP_UNIT_COUNT;++i)if(supply_target(i)){MapUnit *v=&MAP_STATE->units[i];v->ammo=Ov000_gUnitStats[v->type].ammo;v->fuel=Ov000_gUnitStats[v->type].fuel;}
  if(action==4)u->flags|=MAP_UNIT_DIVED;
  if(action==5)u->flags&=~MAP_UNIT_DIVED;
  u->flags|=MAP_UNIT_WAITED;
 }
 port_battle_cancel();Map_RebuildUnitTiles();port_match_check();return 1;
}
int port_battle_support_action(int action){return support_commit(action);}
static int drop_target_legal(int x,int y,int origin_x,int origin_y,unsigned cargo)
{
 if(!cargo || abs(x-origin_x)+abs(y-origin_y)!=1 ||
    !Tile_IsFreeForUnitType(x,y,MAP_STATE->units[cargo].type,TRUE))return 0;
 return !MAP_STATE->mapTiles->unk_508[MAP_STATE->mapTiles->rowStart[y]+x];
}

int port_battle_unload_range(int *x,int *y,unsigned *directions)
{
 if(dropping<0 || dropping>=MAP_UNIT_CARGO_COUNT)return 0;
 unsigned cargo=MAP_STATE->actingUnit->cargo[dropping];
 *x=dest_x();
 *y=dest_y();
 *directions=0;
 if(drop_target_legal(*x,*y-1,*x,*y,cargo))*directions|=PORT_DROP_UP;
 if(drop_target_legal(*x,*y+1,*x,*y,cargo))*directions|=PORT_DROP_DOWN;
 if(drop_target_legal(*x-1,*y,*x,*y,cargo))*directions|=PORT_DROP_LEFT;
 if(drop_target_legal(*x+1,*y,*x,*y,cargo))*directions|=PORT_DROP_RIGHT;
 return 1;
}

static int drop_confirm(unsigned x,unsigned y){
 if(dropping<0 || dropping>=MAP_UNIT_CARGO_COUNT)return 0;
 unsigned cargo_index=(unsigned)dropping; /* move commit cancels the menu/drop state */
 MapUnit *u=MAP_STATE->actingUnit,*cargo;unsigned slot=u->cargo[cargo_index],dx=dest_x(),dy=dest_y();
 if(!drop_target_legal(x,y,dx,dy,slot))return 0;
 /* Dropping at the current tile is free. A drop after previewing movement
  * commits that movement normally; it must not grant a second move. */
 int free_drop=free_transport_for(u) && !(pending_move && (dx!=u->x || dy!=u->y));
 if(pending_move && (dx!=u->x || dy!=u->y)){if(!port_battle_move(dx,dy))return 0;}
 cargo=&MAP_STATE->units[slot];cargo->x=x;cargo->y=y;cargo->flags&=~(MAP_UNIT_CARRIED|MAP_UNIT_SELECTED);cargo->flags|=MAP_UNIT_WAITED;
 if(MAP_STATE->players[MAP_STATE->currentPlayer].controller==PLAYER_CONTROLLER_HUMAN && gPlayRecords.unitsUnloaded<999999)++gPlayRecords.unitsUnloaded;
 u->cargo[cargo_index]=0;if(!u->cargo[0]){u->cargo[0]=u->cargo[1];u->cargo[1]=0;}if(!u->cargo[0])u->flags&=~MAP_UNIT_CARRYING;
 if(!free_drop)u->flags|=MAP_UNIT_WAITED;
 dropping=-1;port_battle_cancel();Map_RebuildUnitTiles();return 1;
}

static int repair_confirm(unsigned x,unsigned y){
 MapUnit *u=MAP_STATE->actingUnit,*v;unsigned slot,dx=dest_x(),dy=dest_y();
 if(abs((int)x-(int)dx)+abs((int)y-(int)dy)!=1 || !Tile_HasUnitToRepair(x,y))return 0;
 slot=MAP_STATE->mapTiles->unitAt[MAP_STATE->mapTiles->rowStart[y]+x];if(!slot)return 0;v=&MAP_STATE->units[slot];
 if(pending_move && (dx!=u->x || dy!=u->y)){if(!port_battle_move(dx,dy))return 0;}
 v->ammo=Ov000_gUnitStats[v->type].ammo;v->fuel=Ov000_gUnitStats[v->type].fuel;Unit_Repair(v,1,TRUE);
 u->flags|=MAP_UNIT_WAITED;port_battle_cancel();Map_RebuildUnitTiles();return 1;
}
