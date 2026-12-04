#include "game/screen_other_map.h"
void Screen_SetCurrentBoth(void *state);
static void two_maps_prepare(void){if(port_battle_prepare_two_maps(232,252))port_task_fault("two-map setup failed");}
static int two_maps_checks(void){
 void Player_SetCo(int,int,int);
 port_task_init(&runtime);port_event_prepare();CHECK(!port_task_start(&runtime,two_maps_prepare));
 Unk_02080440 *saved=data_027c027c;Unk_027c0280 *gfx=data_027c0280;
 Unk_02080440_48 *fronts[2];unsigned maps[]={232,252};
 for(unsigned i=0;i<2;++i){Screen_SetCurrentBoth((&data_027c0288.unk_00)[i]);fronts[i]=MAP_STATE;
  CHECK(MAP_STATE->unk_1c4->mapId==maps[i] && MAP_STATE->secondMapId==maps[i^1] && MAP_STATE->twoMaps);
  CHECK(port_battle_map_size(maps[i],MAP_STATE->unk_1c4->mapWidth,MAP_STATE->unk_1c4->mapHeight));
 }
 CHECK(port_battle_campaign_second_map(232)==252 && !port_battle_campaign_second_map(224));
 CHECK(port_battle_versus_ds_map(1) && !port_battle_versus_ds_map(232) && !port_battle_versus_ds_map(252));
 for(unsigned f=0;f<2;++f){unsigned n=0;for(unsigned u=1;u<MAP_UNIT_COUNT;++u)n+=fronts[f]->units[u].type!=0;CHECK(n>0);}
 CHECK(fronts[0]!=fronts[1] && fronts[0]->mapTiles!=fronts[1]->mapTiles && fronts[0]->units!=fronts[1]->units && fronts[0]->players!=fronts[1]->players);
 Screen_SetCurrentBoth(data_027c0288.unk_00);Player_SetCo(1,0,3);Player_SetCo(1,1,7);
 CHECK(data_027c027c==data_027c0288.unk_00 && fronts[0]->players[1].front.id==3 && fronts[1]->players[1].front.id==7);
 unsigned tile=fronts[1]->mapTiles->tiles[0];fronts[0]->mapTiles->tiles[0]^=1;CHECK(fronts[1]->mapTiles->tiles[0]==tile);
 CHECK(port_battle_prepare_two_maps(0,252)==-1 && port_battle_prepare_two_maps(232,999)==-1);
 Screen_SetCurrent(saved);Screen_SetCurrentGfx(gfx);CHECK(!runtime.failed);
 Screen_SetCurrentBoth(data_027c0288.unk_04);saved=data_027c027c;gfx=data_027c0280;
 CHECK(!port_battle_prepare_two_maps(1,2));
 CHECK(data_027c027c==saved && data_027c0280==gfx);
 for(unsigned f=0;f<2;++f){Screen_SetCurrentBoth((&data_027c0288.unk_00)[f]);for(unsigned u=1;u<MAP_UNIT_COUNT;++u)CHECK(!MAP_STATE->units[u].type);}
 Screen_SetCurrentBoth(data_027c0288.unk_00);
 CHECK(!port_battle_prepare(1) && !MAP_STATE->secondMapId && !MAP_STATE->twoMaps);
 puts("PASS: original campaign two-front map pair, separate terrain/units/players, original cross-front CO assignment, invalid-pair rejection");return 0;
}
