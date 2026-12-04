#include "cross_front.h"
#include "task_runtime.h"
#include "game/screen_other_map.h"
#include "game/tile_point.h"
#include "game/player.h"
#include "game/unit_stats.h"
extern Unk_02080440_48 data_02183b08;
BOOL Map_CanSendToOtherMapFrom(MapUnit*,int,int);
BOOL Unit_LacksOtherMapSlots(MapUnit*);
BOOL Unit_FindOtherMapTile(MapUnit*,TilePoint*);
void UnitAction_MoveToOtherMap(void);
void Screen_SetCurrentBoth(void*);
static int cargo_tree(unsigned slot,unsigned owner,unsigned depth,u8 seen[MAP_UNIT_COUNT]){
 if(!slot || slot>=MAP_UNIT_COUNT || !(slot&63) || (slot&63)>50 || (slot>>6)+1!=owner || seen[slot] || depth>2)return 0;
 MapUnit *u=&MAP_STATE->units[slot];
 if(!u->type || u->type>=UNIT_TYPE_COUNT || (!depth && (u->flags&MAP_UNIT_CARRIED)))return 0;
 seen[slot]=1;
 for(unsigned i=0;i<2;++i)if(u->cargo[i] && !cargo_tree(u->cargo[i],owner,depth+1,seen))return 0;
 return 1;
}
int port_cross_front_can_transfer(unsigned slot,unsigned x,unsigned y){
 u8 seen[MAP_UNIT_COUNT]={0};TilePoint pos={(s16)x,(s16)y};
 /* AiUnit_MoveToOtherMap excludes the second world. Keep the source's
  * canonical first-screen/index-zero context for its other-map helpers. */
 if(MAP_STATE!=&data_02183b08 || data_027c0284!=0 || data_027c027c!=data_027c0288.unk_00 ||
    !MAP_STATE->secondMapId || !MAP_STATE->twoMaps || MAP_STATE->unk_1c4->unk_30 ||
    x>=MAP_STATE->unk_1c4->mapWidth || y>=MAP_STATE->unk_1c4->mapHeight ||
    !cargo_tree(slot,MAP_STATE->currentPlayer,0,seen))return 0;
 MapUnit *u=&MAP_STATE->units[slot],*saved=MAP_STATE->actingUnit;
 unsigned at=MAP_STATE->mapTiles->rowStart[y]+x,occupant=MAP_STATE->mapTiles->unitAt[at];
 if(occupant && occupant!=slot)return 0;
 MAP_STATE->actingUnit=u;
 /* Match the planner's actor-free occupancy test; never hide another unit. */
 if(occupant==slot)MAP_STATE->mapTiles->unitAt[at]=0;
 int allowed=Map_CanSendToOtherMapFrom(u,x,y) && !Unit_LacksOtherMapSlots(u) && Unit_FindOtherMapTile(u,&pos);
 MAP_STATE->mapTiles->unitAt[at]=(u8)occupant;MAP_STATE->actingUnit=saved;
 return allowed;
}
int port_cross_front_transfer(unsigned slot){
 if(!slot || slot>=MAP_UNIT_COUNT)return 0;
 MapUnit *u=&MAP_STATE->units[slot];
 if(!port_cross_front_can_transfer(slot,u->x,u->y))return 0;
 MAP_STATE->actingUnitIndex=slot;MAP_STATE->actingUnit=u;
 UnitAction_MoveToOtherMap();return !PortTask_IsHalted();
}
int port_cross_front_set_ai(unsigned player,unsigned behaviour){
 if(!player || player>=ARMY_SLOT_COUNT || behaviour>3)return 0;
 Unk_02080440 *game=data_027c027c;Unk_027c0280 *gfx=data_027c0280;
 int index=data_027c0284;data_027c0284=0;
 for(unsigned i=0;i<2;++i){Screen_SetCurrentBoth((&data_027c0288.unk_00)[i]);MAP_STATE->players[player].aiBehaviour=(u8)behaviour;}
 data_027c0284=index;Screen_SetCurrent(game);Screen_SetCurrentGfx(gfx);return 1;
}
#ifndef AWDS_RETAIL_AI_INTEGRATION
/* Original MapUnit_ResetAiState (ai_turn_state.c). The retail source set
 * exports it; legacy builds omit that translation unit. */
void MapUnit_ResetAiState(MapUnit *unit){
 unit->aiTargetX=MAP_UNIT_NO_TARGET;unit->aiTargetY=MAP_UNIT_NO_TARGET;
 unit->serviceWanted=0;unit->transportWanted=0;unit->unk_08_7=0;
 unit->unk_0c_5=0;unit->unk_0c_6=0;unit->claimedLandmass=0;
}
#endif
