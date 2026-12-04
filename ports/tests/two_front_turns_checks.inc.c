#include "two_front.h"
static int two_front_turns_checks(void){
 port_campaign_reset();port_day_banner_enable(0);PortRetailAi_DailyEnable(0);
 port_task_init(&runtime);port_event_prepare();CHECK(!port_task_start(&runtime,two_maps_prepare));
 for(unsigned f=0;f<2;++f){data_027c0284=f;Screen_SetCurrentBoth(data_027c0288.unk_00);
  for(unsigned p=1;p<=2;++p){MAP_STATE->players[p].controller=PLAYER_CONTROLLER_HUMAN;MAP_STATE->players[p].funds=0;}
 }
 data_027c0284=1;MAP_STATE->unk_1c4->tileset=1;data_027c0284=0;
 void Player_SetCo(int,int,int);Player_SetCo(2,0,CO_ANDY);Player_SetCo(2,1,CO_GRIMM);
 CHECK(!port_map_view_init_pair());
 CHECK(port_two_front_begin());CHECK(port_two_front_current()==0 && MAP_STATE->currentPlayer==1 && MAP_STATE->day==1);
 {Camera before=*port_camera_data();unsigned seed=gRngState;CHECK(!port_map_view_draw_other(pixels,48));
  CHECK(!memcmp(&before,port_camera_data(),sizeof(before)) && gRngState==seed && port_two_front_current()==0);
  dump("build/native/two-front-other-map.ppm");}
 CHECK(!port_two_front_focus(1) && port_two_front_current()==0);
 static const unsigned order[][3]={{0,2,1},{1,1,1},{1,2,1},{0,1,2},{0,2,2},{1,1,2},{1,2,2},{0,1,3}};
 for(unsigned i=0;i<8;++i){CHECK(port_turn_end());CHECK(port_two_front_current()==order[i][0] && MAP_STATE->currentPlayer==order[i][1] && MAP_STATE->day==order[i][2]);CHECK(!runtime.failed);}
 /* Input now addresses the second world's units, with no primary mutation. */
 CHECK(port_turn_end());CHECK(port_turn_end());CHECK(port_two_front_current()==1);
 MapUnit *u=NULL;for(unsigned i=1;i<MAP_UNIT_COUNT;++i)if(MAP_STATE->units[i].type && (i>>6)+1==MAP_STATE->currentPlayer && !(MAP_STATE->units[i].flags&MAP_UNIT_CARRIED)){u=&MAP_STATE->units[i];break;}
 CHECK(u);u->flags&=~MAP_UNIT_WAITED;CHECK(port_battle_select(u->x,u->y));CHECK(!port_two_front_focus(0));CHECK(port_battle_confirm_wait());CHECK(u->flags&MAP_UNIT_WAITED);
 /* Result records must not leak between worlds. A secondary result merges
  * only surviving armies, through the unchanged original merge routine. */
 int Unit_GetChargeForHpLost(int,int,int);int SuperPowerCost(int,int);unsigned transferred=0;
 for(unsigned i=65;i<115;++i)if(MAP_STATE->units[i].type)transferred+=Unit_GetChargeForHpLost(2,(MAP_STATE->units[i].hp+9)/10,MAP_STATE->units[i].type);
 MAP_STATE->players[2].front.id=CO_GRIMM;MAP_STATE->players[2].front.charge=17;
 CHECK(port_match_yield() && port_match_finished() && port_match_winner()==2);
 CHECK(port_two_front_resolve());CHECK(port_two_front_current()==0 && !port_match_finished());
 CHECK(MAP_STATE->players[2].back.id==CO_GRIMM);
 unsigned cap=SuperPowerCost(2,1),expected=17+transferred;if(expected>cap)expected=cap;CHECK(MAP_STATE->players[2].back.charge==expected);
 unsigned funds=MAP_STATE->players[1].funds;CHECK(!port_two_front_resolve() && MAP_STATE->players[1].funds==funds);
 CHECK(port_turn_end() && port_two_front_current()==0);CHECK(port_co_can_swap());CHECK(port_turn_end() && port_two_front_current()==0);
 CHECK(port_match_yield() && port_match_finished());CHECK(port_two_front_resolve());CHECK(port_match_finished() && port_match_winner()==2);CHECK(!port_two_front_focus(1));
 CHECK(!runtime.failed);
 data_027c0284=1;CHECK(!port_battle_prepare_two_maps(1,2) && data_027c0284==1);
 unsigned income[2][3];void Map_CountPlayerProperties(void);
 for(unsigned f=0;f<2;++f){data_027c0284=f;for(unsigned p=1;p<=2;++p){MAP_STATE->players[p].controller=PLAYER_CONTROLLER_HUMAN;MAP_STATE->players[p].funds=0;}Map_CountPlayerProperties();for(unsigned p=1;p<=2;++p)income[f][p]=MAP_STATE->players[p].unk_08;}
 CHECK(port_two_front_begin());for(unsigned i=0;i<8;++i)CHECK(port_turn_end());
 for(unsigned f=0;f<2;++f){data_027c0284=f;for(unsigned p=1;p<=2;++p)CHECK(MAP_STATE->players[p].funds==(s32)(income[f][p]*(f==0 && p==1?3:2)));}
 CHECK(!port_battle_prepare(1) && data_027c0284==0 && MAP_STATE->unk_1c4->mapId==1 && !MAP_STATE->secondMapId && !MAP_STATE->twoMaps);
 CHECK(!port_two_front_active());
 puts("PASS: original linked day/player order over both fronts, second-front selection and busy guards, isolated results, one-time surviving CO merge, closed-front turn routing, main-front match result");return 0;
}
