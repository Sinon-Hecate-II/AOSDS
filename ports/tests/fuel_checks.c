#include "task_runtime.h"
#include "event_state.h"
#include "battle_state.h"
#include "battle_actions.h"
#include "native_memory.h"
#include "turn_state.h"
#include "co_state.h"
#include "game/unit_stats.h"
#include "game/co_data.h"
#include "game/skills.h"
#include "game/rng.h"
#include <stdio.h>
#include <string.h>
static PortTaskRuntime runtime;
static void prepare(void){port_battle_prepare(1);}
MapUnit *Unit_Create(int,int,int);
void Map_RebuildUnitTiles(void);
void CurrentPlayer_SyncState(void);
void port_turn_supply(void);
void port_turn_repair(void);
#define CHECK(x) do{if(!(x)){fprintf(stderr,"Fuel check line %d: %s\n",__LINE__,runtime.failed_callback?runtime.failed_callback:#x);return 1;}}while(0)
static MapUnit *spawn(unsigned type,unsigned fuel,unsigned flags){MapUnit *u=Unit_Create(5,5,type);if(u){u->fuel=fuel;u->flags=flags;}return u;}
static void clear(void){memset(MAP_STATE->units,0,MAP_UNIT_COUNT*sizeof(MapUnit));MAP_STATE->players[1].unitCount=0;MAP_STATE->players[2].unitCount=0;memset(MAP_STATE->mapTiles->tiles,TERRAIN_PLAIN,240);Map_RebuildUnitTiles();}
int main(void){
 MapUnit *u,*cargo;unsigned type,seed;int before;
 port_task_init(&runtime);port_event_prepare();CHECK(!port_task_start(&runtime,prepare));port_battle_no_co_init();port_turn_start_battle();
 MAP_STATE->currentPlayer=1;MAP_STATE->currentUnitBase=0;CurrentPlayer_SyncState();CHECK(port_co_select(1,CO_NONE));CHECK(port_co_select(2,CO_NONE));
 for(type=1;type<UNIT_TYPE_COUNT;++type){unsigned tile=Ov000_gUnitStats[type].moveGroup&MOVE_GROUP_SEA?TERRAIN_SEA:TERRAIN_PLAIN,amount=Ov000_gUnitStats[type].dailyFuel[tile];
  clear();MAP_STATE->mapTiles->tiles[5*16+5]=tile;u=spawn(type,80,0);CHECK(u);MAP_STATE->day=1;port_turn_burn_fuel();CHECK(u->fuel==80);
  MAP_STATE->day=2;port_turn_burn_fuel();CHECK(u->fuel==80-amount && u->type==type);
 }
 clear();u=spawn(UNIT_SUB,50,MAP_UNIT_DIVED);CHECK(u);port_turn_burn_fuel();CHECK(u->fuel==45);
 clear();u=spawn(UNIT_STEALTH,50,MAP_UNIT_DIVED);CHECK(u);port_turn_burn_fuel();CHECK(u->fuel==42);
 clear();u=spawn(UNIT_FIGHTER,50,0);CHECK(u);CHECK(port_co_select(1,CO_EAGLE));port_turn_burn_fuel();CHECK(u->fuel==47);CHECK(port_co_select(1,CO_NONE));
 clear();u=spawn(UNIT_TANK,0,0);CHECK(u);port_turn_burn_fuel();CHECK(u->type==UNIT_TANK && !u->fuel);
 /* Owned airport/port protects a stranded unit before the service phase. */
 clear();u=spawn(UNIT_FIGHTER,0,0);CHECK(u);MAP_STATE->mapTiles->tiles[5*16+5]=TERRAIN_AIRPORT|0x20;port_turn_burn_fuel();CHECK(u->type==UNIT_FIGHTER && !u->fuel);port_turn_repair();CHECK(u->fuel==99);
 clear();u=spawn(UNIT_SUB,0,MAP_UNIT_DIVED);CHECK(u);MAP_STATE->mapTiles->tiles[5*16+5]=TERRAIN_PORT|0x20;port_turn_burn_fuel();CHECK(u->type==UNIT_SUB);port_turn_repair();CHECK(u->fuel==60);
 /* Enemy property doesn't spare fuel; actual Unit_Remove updates occupancy/counts. */
 clear();u=spawn(UNIT_FIGHTER,1,0);CHECK(u);MAP_STATE->mapTiles->tiles[5*16+5]=TERRAIN_AIRPORT|0x40;seed=gRngState;port_turn_burn_fuel();CHECK(!u->type && !MAP_STATE->players[1].unitCount && !MAP_STATE->mapTiles->unitAt[5*16+5] && gRngState==seed);
 clear();u=spawn(UNIT_BATTLESHIP,1,0);CHECK(u);MAP_STATE->mapTiles->tiles[5*16+5]=TERRAIN_SEA;port_turn_burn_fuel();CHECK(!u->type);
 /* Passengers burn no daily fuel; a destroyed carrier removes both cargo slots. */
 clear();u=spawn(UNIT_CARRIER,1,MAP_UNIT_CARRYING);CHECK(u);cargo=Unit_Create(6,5,UNIT_FIGHTER);CHECK(cargo);cargo->flags=MAP_UNIT_CARRIED;cargo->fuel=1;u->cargo[0]=(u8)(cargo-MAP_STATE->units);before=MAP_STATE->players[1].unitCount;port_turn_burn_fuel();CHECK(!u->type && !cargo->type && MAP_STATE->players[1].unitCount==before-2);
 clear();u=spawn(UNIT_FIGHTER,1,MAP_UNIT_CARRIED);CHECK(u);port_turn_burn_fuel();CHECK(u->type==UNIT_FIGHTER && u->fuel==1);
 /* APC supply is after burning, so it can't rescue a plane already out of fuel. */
 clear();u=spawn(UNIT_FIGHTER,1,0);CHECK(u && Unit_Create(6,5,UNIT_APC));port_turn_burn_fuel();port_turn_supply();CHECK(!u->type);
 /* The original Black Hole crystal/obelisk protection flag is retained. */
 {unsigned colour=MAP_STATE->players[1].armyColour;clear();u=spawn(UNIT_FIGHTER,1,0);CHECK(u);MAP_STATE->players[1].armyColour=ARMY_BLACK_HOLE;MAP_STATE->tileHp[5*16+5]=0x80;port_turn_burn_fuel();CHECK(u->type==UNIT_FIGHTER && u->fuel==1);MAP_STATE->tileHp[5*16+5]=0;MAP_STATE->players[1].armyColour=colour;}
 /* Turn integration: day-one P2 spared; only the incoming army burns on day two. */
 clear();MAP_STATE->day=1;u=spawn(UNIT_FIGHTER,80,0);CHECK(u);MAP_STATE->currentPlayer=2;MAP_STATE->currentUnitBase=64;cargo=Unit_Create(8,5,UNIT_FIGHTER);CHECK(cargo);cargo->fuel=80;MAP_STATE->currentPlayer=1;MAP_STATE->currentUnitBase=0;CurrentPlayer_SyncState();
 CHECK(port_turn_end() && MAP_STATE->currentPlayer==2 && MAP_STATE->day==1 && cargo->fuel==80 && u->fuel==80);
 CHECK(port_turn_end());CHECK(MAP_STATE->currentPlayer==1);CHECK(MAP_STATE->day==2);CHECK(u->fuel==75);CHECK(cargo->fuel==80);
 CHECK(port_turn_end() && cargo->fuel==75 && u->fuel==75);
 CHECK(!runtime.failed);puts("PASS: daily fuel tables for all 26 units; day-one exemption, hidden rates, Eagle savings, owned service terrain, fuel exhaustion/cargo removal, APC ordering and turn integration");
 port_task_destroy_all(&runtime);port_memory_reset();return 0;
}
