#include "task_runtime.h"
#include "event_state.h"
#include "battle_state.h"
#include "battle_actions.h"
#include "combat_state.h"
#include "match_state.h"
#include "turn_state.h"
#include "native_memory.h"
#include "cutscene.h"
#include "retail_ai/capture_view.h"
#include "game/terrain.h"
#include "game/unit_stats.h"
#include "game/keypad.h"
#include "game/rng.h"
#include "game/play_records.h"
#include <stdio.h>
#include <string.h>
static PortTaskRuntime runtime;
static void prepare(void){port_battle_prepare(1);}
MapUnit *Unit_Create(int,int,int);
void Map_RebuildUnitTiles(void);
void Unit_Remove(int,int);
void Map_CountPlayerProperties(void);
#define CHECK(x) do{if(!(x)){fprintf(stderr,"Match check line %d: %s\n",__LINE__,runtime.failed_callback?runtime.failed_callback:#x);return 1;}}while(0)
static void clear(void){unsigned p;port_match_reset();port_battle_cancel();memset(MAP_STATE->units,0,MAP_UNIT_COUNT*sizeof(MapUnit));for(p=1;p<5;++p){memset(MAP_STATE->players[p].unitsBuilt,0,sizeof(MAP_STATE->players[p].unitsBuilt));MAP_STATE->players[p].unitCount=0;MAP_STATE->players[p].defeated=MAP_STATE->players[p].defeatCode=MAP_STATE->players[p].unk_34=0;}MAP_STATE->currentPlayer=1;MAP_STATE->currentUnitBase=0;MAP_STATE->day=1;memset(MAP_STATE->mapTiles->tiles,TERRAIN_PLAIN,240);Map_RebuildUnitTiles();}
int main(void){
 MapUnit *a,*b,*cargo;unsigned seed,started,completed;static u32 pixels[256*192];
 port_task_init(&runtime);port_event_prepare();CHECK(!port_task_start(&runtime,prepare));port_battle_no_co_init();port_turn_start_battle();CHECK((MAP_STATE->unk_1c4->unk_37&3)==3);
 clear();CHECK(port_match_start());port_match_check();CHECK(!port_match_finished()); /* empty production-map start */
 /* Real capture action, two turns' worth of progress; transfer and convert HQ. */
 port_match_set_property(5,5,TERRAIN_HQ,2);port_match_set_property(8,5,TERRAIN_BASE,2);port_match_set_property(9,5,TERRAIN_CITY,2);
 a=Unit_Create(5,5,UNIT_INFANTRY);CHECK(a);MAP_STATE->currentPlayer=2;b=Unit_Create(7,5,UNIT_APC);cargo=Unit_Create(7,6,UNIT_INFANTRY);CHECK(b && cargo);b->cargo[0]=(u8)(cargo-MAP_STATE->units);b->flags=MAP_UNIT_CARRYING;cargo->flags=MAP_UNIT_CARRIED;MAP_STATE->currentPlayer=1;MAP_STATE->currentUnitBase=0;Map_CountPlayerProperties();Map_RebuildUnitTiles();seed=gRngState;started=gPlayRecords.capturesStarted;completed=gPlayRecords.capturesCompleted;
 CHECK(port_battle_select(5,5) && port_battle_support_available(8));CHECK(port_battle_support_action(8));CHECK(a->captureProgress==10 && !port_match_finished() && !MAP_STATE->players[2].defeated);
 while(PortRetailAi_CaptureViewPending())CHECK(!PortRetailAi_CaptureViewDraw(pixels));
 a->flags&=~MAP_UNIT_WAITED;CHECK(port_battle_select(5,5) && port_battle_support_action(8));
 while(PortRetailAi_CaptureViewPending())CHECK(!PortRetailAi_CaptureViewDraw(pixels));
 CHECK(gPlayRecords.capturesStarted==started+1 && gPlayRecords.capturesCompleted==completed+1);
 CHECK(port_match_finished() && port_match_winner()==1 && MAP_STATE->players[2].defeatCode==2 && !b->type && !cargo->type);
 CHECK(MAP_STATE->mapTiles->tiles[5*16+5]==(TERRAIN_CITY|0x20));CHECK(MAP_STATE->mapTiles->mapCells[5*16+5]==0x1c7);
 CHECK(MAP_STATE->mapTiles->tiles[5*16+8]==(TERRAIN_BASE|0x20));CHECK(MAP_STATE->players[1].unk_10[0]==1 && MAP_STATE->players[2].unk_08==0 && gRngState==seed);
 CHECK(!port_battle_select(5,5) && !port_turn_end());CHECK(!port_match_input(PAD_BUTTON_A));CHECK(!port_match_input(0));CHECK(port_match_input(PAD_BUTTON_A));
 memset(pixels,0,sizeof(pixels));port_match_draw(pixels);CHECK(pixels[60*256+24]!=0);port_match_check();CHECK(port_match_winner()==1);
 /* Each mode renders a distinct result on both displays. */
 CHECK(pixels[0]==0xff6dcbd1);
 port_match_draw_upper(pixels);
 CHECK(pixels[0]==0xff6dcbd1);
 const unsigned saved_mode=MAP_STATE->gameMode;
 const unsigned saved_map=MAP_STATE->unk_1c4->mapId;
 MAP_STATE->gameMode=GAME_MODE_CAMPAIGN;
 MAP_STATE->unk_1c4->mapId=224;
 port_match_draw(pixels);
 CHECK(pixels[0]==0xffecbf64);
 port_match_draw_upper(pixels);
 CHECK(pixels[0]==0xffecbf64);
 MAP_STATE->gameMode=saved_mode;
 MAP_STATE->unk_1c4->mapId=saved_map;
 /* Unit elimination doesn't give the victor the loser's properties. */
 clear();a=Unit_Create(5,5,UNIT_TANK);CHECK(a);MAP_STATE->currentPlayer=2;b=Unit_Create(7,5,UNIT_INFANTRY);CHECK(b);MAP_STATE->currentPlayer=1;port_match_set_property(8,5,TERRAIN_BASE,2);CHECK(port_match_start());Unit_Remove((int)(b-MAP_STATE->units),1);Map_RebuildUnitTiles();port_match_check();
 CHECK(port_match_finished() && port_match_winner()==1 && MAP_STATE->players[2].defeatCode==1);CHECK(MAP_STATE->mapTiles->tiles[5*16+8]==TERRAIN_BASE);
 /* Real combat: finish the cutscene before publishing the outcome. */
 clear();a=Unit_Create(5,5,UNIT_TANK);CHECK(a);MAP_STATE->currentPlayer=2;b=Unit_Create(6,5,UNIT_INFANTRY);CHECK(b);b->hp=1;MAP_STATE->currentPlayer=1;Map_RebuildUnitTiles();CHECK(port_match_start());port_cutscene_enable(1);
 CHECK(port_combat_attack((unsigned)(a-MAP_STATE->units),(unsigned)(b-MAP_STATE->units)));CHECK(port_cutscene_active() && !port_match_finished());port_cutscene_reset();port_match_check();CHECK(port_match_finished() && port_match_winner()==1);
 /* Daily-fuel loss also participates in the incoming player's defeat check. */
 clear();a=Unit_Create(5,5,UNIT_FIGHTER);CHECK(a);a->fuel=1;MAP_STATE->currentPlayer=2;b=Unit_Create(7,5,UNIT_INFANTRY);CHECK(b);MAP_STATE->currentPlayer=1;MAP_STATE->currentUnitBase=0;CHECK(port_match_start());CHECK(port_turn_end());CHECK(!port_match_finished());CHECK(port_turn_end());CHECK(port_match_finished() && port_match_winner()==2 && !a->type);
 /* New battle clears the prior result; Labs remain explicitly unavailable. */
 clear();CHECK(port_match_start());port_match_set_property(5,5,TERRAIN_LAB,2);a=Unit_Create(5,5,UNIT_INFANTRY);CHECK(a);Map_RebuildUnitTiles();CHECK(port_battle_select(5,5) && !port_battle_support_available(8));port_battle_cancel();
 CHECK(!port_match_finished() && !runtime.failed);puts("PASS: empty-army start, two-action HQ capture, cargo removal/property transfer/HQ conversion, elimination, cutscene-before-result, result input/lock and reset");
 port_match_reset();port_task_destroy_all(&runtime);port_memory_reset();return 0;
}
