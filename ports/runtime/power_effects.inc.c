/* Task-independent applications of original power effects. */
#include "game/strike_target.h"
#include "game/tile_offset.h"
StrikeUnitScoreFunc gStrikeUnitScore;
StrikeSiteScoreFunc gStrikeSiteScore;
#ifdef AWDS_NATIVE
extern TileOffset data_02166720[14];
#else
TileOffset data_02166720[]={
#include "data/main/data_02166720.inc.c"
};
#endif
#ifdef AWDS_NATIVE
extern TileOffset data_021669b0[26];
#else
TileOffset data_021669b0[]={
#include "data/main/data_021669b0.inc.c"
};
#endif
#ifdef AWDS_NATIVE
extern TileOffset data_02166c08[42];
#else
TileOffset data_02166c08[]={
#include "data/main/data_02166c08.inc.c"
};
#endif
/* func_020f38ac: retain all original lists, including Black Bomb list 3. */
TileOffset *data_0216638c[]={NULL,data_02166720,data_02166720,data_021669b0,data_02166c08};
BOOL Map_AddTileOffset(int *,int *,int,int);
void Unit_ParalyseAtTile(int,int,int);
int DamageFromSilos(int,int);
BOOL Player_IsInGame(u8);
MapUnit *Unit_Create(int,int,int);
static void strike_apply(int x,int y,int paralyse){
 unsigned i;int tx,ty;
 for(i=0;;++i){unsigned at,slot;int damage=30;tx=x;ty=y;if(!Map_AddTileOffset(&tx,&ty,paralyse?2:1,i))break;
  if(tx<0||ty<0||tx>=MAP_STATE->unk_1c4->mapWidth||ty>=MAP_STATE->unk_1c4->mapHeight)continue;
  at=MAP_STATE->mapTiles->rowStart[ty]+tx;slot=MAP_STATE->mapTiles->unk_508[at];
  if(!paralyse && slot)damage-=DamageFromSilos((slot>>6)+1,0);
  Unit_DamageAtTile(tx,ty,damage);
  if(paralyse)Unit_ParalyseAtTile(tx,ty,MAP_STATE->currentPlayer);
 }
 power_field_add(x,y,paralyse?FIELD_BOLT:FIELD_MISSILE);
}
void CoveringFire(void){
 static const int modes[]={STRIKE_MODE_INFANTRY,STRIKE_MODE_FUNDS,STRIKE_MODE_HP};
 s16 site[2];unsigned i;
 /* Each missile scores the already-damaged board, in the script's order. */
 for(i=0;i<3;++i)if(Strike_FindBestSite(site,MAP_STATE->currentPlayer,0,modes[i]))strike_apply(site[0],site[1],0);
}
void ExMachina(void){s16 site[2];if(Strike_FindBestSite(site,MAP_STATE->currentPlayer,0,STRIKE_MODE_RANDOM))strike_apply(site[0],site[1],1);}
void MarketCrash(void){
 unsigned p,slot,player=MAP_STATE->currentPlayer;int percent=MAP_STATE->players[player].funds/500;
 if(percent>100)percent=100;
 for(p=1;p<=MAP_STATE->unk_1c4->playerCount;++p){
  Player *enemy=&MAP_STATE->players[p];if(!Player_IsInGame((u8)p) || enemy->team==MAP_STATE->players[player].team)continue;
  for(slot=0;slot<2;++slot){PlayerCo *co=slot?&enemy->back:&enemy->front;unsigned reduction;if(!(co->id&CO_ID_MASK))continue;
   reduction=SuperPowerCost(p,slot)*percent/100;co->charge=co->charge>reduction?co->charge-reduction:0;
   co->powerReady=0;
  }
 }
 port_unit_audio_effect(227);
}
void UrbanBlight(void){
 unsigned p,i,player=MAP_STATE->currentPlayer;
 for(p=1;p<=MAP_STATE->unk_1c4->playerCount;++p)if(MAP_STATE->players[p].team!=MAP_STATE->players[player].team){
  for(i=(p-1)*64+1;i<(p-1)*64+51;++i){MapUnit *u=&MAP_STATE->units[i];if(u->type && !(u->flags&MAP_UNIT_CARRIED) && Ov000_gUnitStats[u->type].unitClass!=UNIT_CLASS_ALL && Ov000_gUrbanTerrain[MAP_TILE_TERRAIN(MAP_STATE->mapTiles->tiles[MAP_STATE->mapTiles->rowStart[u->y]+u->x])]){Unit_DamageAtTile(u->x,u->y,30);power_field_add(u->x,u->y,FIELD_HIGHLIGHT);}}
 }
}
static void drop_units(unsigned type){
 unsigned x,y,player=MAP_STATE->currentPlayer;
 for(y=0;y<(unsigned)MAP_STATE->unk_1c4->mapHeight;++y)for(x=0;x<(unsigned)MAP_STATE->unk_1c4->mapWidth;++x){unsigned at=MAP_STATE->mapTiles->rowStart[y]+x;MapUnit *u;
  if(MAP_STATE->mapTiles->tiles[at]!=MAP_TILE(TERRAIN_CITY,player) || MAP_STATE->mapTiles->unk_508[at])continue;
  u=Unit_Create(x,y,type);if(!u)return;u->hp=90;Map_RebuildUnitTiles();power_field_add(x,y,FIELD_HIGHLIGHT);
 }
}
void CopterCommand(void){drop_units(UNIT_INFANTRY);}
void AirborneAssault(void){drop_units(UNIT_MECH);}
