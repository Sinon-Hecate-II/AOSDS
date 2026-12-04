static int ds_selector_checks(void){
 port_front_setup_enable(1);port_front_dual(1);port_front_intro_enable(0);
 CHECK(!port_front_init());CHECK(port_front_map_count()==187 && !port_front_prepare_two_maps());
 front_tap(PAD_BUTTON_A);for(unsigned i=0;i<20;++i)CHECK(!port_front_draw(pixels));
 front_tap(PAD_KEY_DOWN);front_tap(PAD_KEY_DOWN);front_tap(PAD_BUTTON_A);for(unsigned i=0;i<20;++i)CHECK(!port_front_draw(pixels));
 front_tap(PAD_BUTTON_A);front_tap(PAD_KEY_DOWN);front_tap(PAD_BUTTON_A);
 CHECK(port_front_screen()==PORT_FRONT_MAPS && port_front_two_maps() && !port_front_first_map());
 unsigned eligible=0;for(unsigned id=1;id<MAP_COUNT;++id)eligible+=port_battle_versus_ds_map(id)!=0;
 CHECK(port_front_map_count()==eligible && eligible>0 && eligible<187);
 for(unsigned i=0;i<12;++i){CHECK(port_front_map_players()==2 && port_battle_versus_ds_map(port_front_map_id()));front_tap(PAD_BUTTON_R);}
 unsigned first=port_front_map_id();CHECK(!port_front_draw(pixels));dump("build/native/ds-selector-first.ppm");
 CHECK(!port_front_click(16,48));CHECK(port_front_screen()==PORT_FRONT_MAPS && port_front_first_map()==first);
 CHECK(!port_front_draw(pixels));dump("build/native/ds-selector-second.ppm");
 CHECK(!port_front_click(240,176));CHECK(!port_front_first_map() && port_front_map_id()==first);
 front_tap(PAD_BUTTON_A);front_tap(PAD_KEY_RIGHT);unsigned second=port_front_map_id();
 CHECK(port_front_first_map()==first && port_front_second_map()==second && port_battle_versus_ds_map(second));
 front_tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_CO_SETUP);
 unsigned cos[2][2];for(unsigned p=1;p<=2;++p)for(unsigned slot=0;slot<2;++slot){cos[p-1][slot]=port_front_setup_co(p,slot);CHECK(cos[p-1][slot]);}
 CHECK(!port_front_draw_top(pixels));dump("build/native/ds-setup-upper.ppm");
 front_tap(PAD_BUTTON_START);CHECK(port_front_screen()==PORT_FRONT_RULES);CHECK(port_front_input(PAD_BUTTON_START)==PORT_FRONT_LAUNCH_TWO_FRONTS);port_front_input(0);CHECK(port_front_screen()==PORT_FRONT_RULES);CHECK(!port_front_draw_top(pixels));
 CHECK(port_front_prepare_two_maps());
 for(unsigned f=0;f<2;++f){data_027c0284=f;CHECK(MAP_STATE->unk_1c4->mapId==(f?second:first) && MAP_STATE->twoMaps);
  for(unsigned p=1;p<=2;++p){CHECK(MAP_STATE->players[p].front.id==cos[p-1][f] && !MAP_STATE->players[p].back.id);CHECK(MAP_STATE->players[p].controller==(f?PLAYER_CONTROLLER_AI:port_front_setup_cpu(p)?PLAYER_CONTROLLER_AI:PLAYER_CONTROLLER_HUMAN));CHECK(!MAP_STATE->players[p].funds);}
  for(unsigned p=3;p<ARMY_SLOT_COUNT;++p)CHECK(MAP_STATE->players[p].controller==PLAYER_CONTROLLER_NONE);
  CHECK(MAP_STATE->fundsPerProperty==port_front_setup_option(3) && MAP_STATE->visualMode==port_front_setup_option(7));
 }
 data_027c0284=0;
 front_tap(PAD_BUTTON_B);front_tap(PAD_BUTTON_B);CHECK(port_front_screen()==PORT_FRONT_MAPS && port_front_first_map()==first);
 front_tap(PAD_BUTTON_B);CHECK(!port_front_first_map());front_tap(PAD_BUTTON_B);CHECK(port_front_screen()==PORT_FRONT_START_VERSUS);
 front_tap(PAD_KEY_UP);front_tap(PAD_BUTTON_A);CHECK(!port_front_two_maps() && port_front_map_count()==187 && !port_front_first_map());
 CHECK(!runtime.failed);port_front_close();
 puts("PASS: original two-player DS map filtering and two-pick flow, original first/second title art, keyboard/mouse backtracking, DS CO heading, separate front CO/rules with source secondary CPU defaults, no duplicate income, launch request and normal selector restoration");return 0;
}
