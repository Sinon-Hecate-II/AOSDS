#include "task_runtime.h"
#include "production.h"
#include "match_state.h"
#include "cutscene.h"
#include "turn_state.h"
#include "game/build_menu.h"
#include "game/terrain.h"
#include "game/unit_stats.h"
#include "game/skills.h"
BOOL DeployCity(u8);
BuildMenuEntry gBuildMenuEntries[32];
int gBuildMenuCount;
#ifdef AWDS_NATIVE
extern s8 data_ov000_022b3834[28];
#else
s8 data_ov000_022b3834[]={
#include "data/ov000/data_ov000_022b3834.inc.c"
};
#endif
static unsigned site_x,site_y;
void BuildMenu_FillList(int);
MapUnit *CurrentPlayer_BuyUnit(int,int,int);
static int groups(unsigned x,unsigned y) {
 unsigned at,tile;
 if(x>=MAP_STATE->unk_1c4->mapWidth || y>=MAP_STATE->unk_1c4->mapHeight) return 0;
 at=MAP_STATE->mapTiles->rowStart[y]+x;tile=MAP_STATE->mapTiles->tiles[at];
 if(MAP_TILE_OWNER(tile)!=MAP_STATE->currentPlayer || MAP_STATE->mapTiles->unk_508[at]) return 0;
 switch(MAP_TILE_TERRAIN(tile)) {
 case TERRAIN_CITY:case TERRAIN_HQ:if(!DeployCity((u8)tile))return 0;
 /* fall through */
 case TERRAIN_BASE:return MOVE_GROUP_FOOT|MOVE_GROUP_TIRES|MOVE_GROUP_TREAD;
 case TERRAIN_AIRPORT:return MOVE_GROUP_AIR;
 case TERRAIN_PORT:return MOVE_GROUP_SEA;
 default:return 0;
 }
}
int port_production_available(unsigned x,unsigned y)
{
 return groups(x,y)!=0;
}

int port_production_open(unsigned x,unsigned y) {
 int allowed;
 if(port_cutscene_active() || port_match_finished())return 0;
 allowed=groups(x,y);if(!allowed)return 0;
 site_x=x;site_y=y;BuildMenu_FillList(allowed);return gBuildMenuCount>0;
}
int port_production_buy(unsigned index) {
 if(port_cutscene_active() || port_match_finished())return 0;
 if(index>=(unsigned)gBuildMenuCount || !groups(site_x,site_y)) return 0;
 if(!CurrentPlayer_BuyUnit((int)site_x,(int)site_y,gBuildMenuEntries[index].unitType)) return 0;
 port_player_ui_dirty=1;return 1;
}
