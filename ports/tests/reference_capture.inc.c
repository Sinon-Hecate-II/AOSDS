/* Deterministic source-resolution fixture for the user-provided recording. */
static int capture_reference_arty(MapUnit *a,MapUnit *b,unsigned defender_style,unsigned target_hp){
 Combatant ca={0},cb={0};FILE *csv;unsigned frame,muzzle_peak=0,effect_peak=0;
 CHECK(defender_style>=1 && defender_style<=5 && target_hp<=100);
 port_cutscene_map_transitions(0);MAP_STATE->actingUnit=a;
 a->type=UNIT_ARTILLERY;b->type=UNIT_APC;a->hp=b->hp=100;a->flags=b->flags=0;
 MAP_STATE->players[1].armyStyle=1;MAP_STATE->players[2].armyStyle=defender_style;
 ca.hp=100;cb.hp=target_hp; /* Explicit fixture input; never inferred from a shown digit. */ca.weapon=COMBAT_WEAPON_PRIMARY;cb.weapon=COMBAT_WEAPON_NONE;
 ca.terrain=cb.terrain=TERRAIN_PLAIN;ca.terrainDefense=cb.terrainDefense=1;
 Rng_SetState(0);CHECK(!port_cutscene_begin(a,b,&ca,&cb));
 char path[160];snprintf(path,sizeof(path),"build/native/reference-arty-style%u-hp%u.csv",defender_style,target_hp);csv=fopen(path,"w");CHECK(csv);
 fprintf(csv,"frame,launches,arrivals,hp,flash,dead,shot_cues,projectile_pixels\n");
 for(frame=0;port_cutscene_active() && frame<1000;++frame){
  CHECK(port_cutscene_draw(pixels)==1 && !runtime.failed);
  unsigned yellow=0;for(unsigned y=75;y<180;++y)for(unsigned x=0;x<126;++x){u32 c=pixels[y*256+x];yellow+=((c>>16&255)>210 && (c>>8&255)>170 && (c&255)<130);}if(yellow>muzzle_peak)muzzle_peak=yellow;unsigned effects=port_cutscene_effects_active();if(effects>effect_peak)effect_peak=effects;
  fprintf(csv,"%u,%u,%u,%u,%u,%u,%u,%u\n",frame,port_battle_effects.launches[0],port_battle_effects.arrivals[1],port_battle_timeline.battle.hpStart[1],port_cutscene_flash_mask(1),port_cutscene_destroyed(1),port_cutscene_script_cues(0,1),port_cutscene_projectile_pixels());
  snprintf(path,sizeof(path),"build/native/reference-arty-style%u-hp%u-%03u.ppm",defender_style,target_hp,frame);
  FILE *f=fopen(path,"wb");CHECK(f);fprintf(f,"P6\n256 192\n255\n");for(unsigned i=0;i<256*192;++i){unsigned char rgb[]={pixels[i]>>16,pixels[i]>>8,pixels[i]};fwrite(rgb,1,3,f);}fclose(f);
 }
 fclose(csv);CHECK(frame<1000 && muzzle_peak>100 && effect_peak>=2);printf("PASS: muzzle palette and concurrent impact effects, peaks %u/%u\n",muzzle_peak,effect_peak);printf("PASS: deterministic Artillery/APC reference capture, style %u, %u frames\n",defender_style,frame);return 0;
}

/* Complete recorded roster. HP is a declared animation-fixture input. */
static int capture_reference_case(MapUnit *red,MapUnit *blue,unsigned index){
 static const unsigned cases[][8]={
 {1,7,90,0,0,1,1,COMBAT_WEAPON_SECONDARY}, /* 00 Infantry */
 {2,7,30,0,0,1,1,1}, /* 01 Mech */
 {6,7,30,0,0,1,1,COMBAT_WEAPON_SECONDARY}, /* 02 Recon */
 {5,7,30,0,0,1,1,1}, /* 03 Tank */
 {3,7,0,0,0,1,1,1}, /* 04 Medium Tank */
 {8,7,0,0,0,1,1,1}, /* 05 Neotank */
 {4,7,0,0,0,1,1,1}, /* 06 Megatank */
 {10,7,30,0,0,1,1,1}, /* 07 Artillery */
 {11,7,20,0,0,1,1,1}, /* 08 Rockets */
 {9,7,30,0,0,15,1,1}, /* 09 Piperunner */
 {14,7,30,0,0,1,1,1}, /* 10 Anti-Air */
 {16,20,0,0,0,1,1,1}, /* 11 Fighter */
 {17,7,0,0,0,1,1,1}, /* 12 Bomber */
 {19,7,40,0,0,1,1,1}, /* 13 B-Copter */
 {12,7,20,0,0,1,1,1}, /* 14 Stealth */
 {21,7,10,1,0,7,1,1}, /* 15 Battleship */
 {24,23,0,0,0,7,7,1}, /* 16 Sub surfaced */
 {25,20,0,0,0,7,7,1}, /* 17 Carrier */
 {24,23,10,0,1,7,7,1}, /* 18 Sub dived */
 };
 CHECK(index<sizeof(cases)/sizeof(*cases));const unsigned *c=cases[index];
 Combatant attack={0},defend={0};MapUnit saved_red,saved_blue;
 port_cutscene_map_transitions(0);MAP_STATE->actingUnit=red;
 red->type=c[0];blue->type=c[1];red->hp=blue->hp=100;red->flags=c[4]?MAP_UNIT_DIVED:0;blue->flags=0;
 MAP_STATE->players[1].armyStyle=1;MAP_STATE->players[2].armyStyle=2;
 attack.hp=100;defend.hp=c[2];attack.weapon=c[7];defend.weapon=COMBAT_WEAPON_NONE;
 attack.terrain=c[5];defend.terrain=c[6];attack.terrainDefense=c[5]==TERRAIN_PLAIN && c[0]!=UNIT_FIGHTER && c[0]!=UNIT_BOMBER && c[0]!=UNIT_B_COPTER && c[0]!=UNIT_STEALTH?10:0;defend.terrainDefense=c[6]==TERRAIN_PLAIN && c[1]!=UNIT_T_COPTER?10:0;
 saved_red=*red;saved_blue=*blue;Rng_SetState(0);
 CHECK(!port_cutscene_begin(c[3]?blue:red,c[3]?red:blue,c[3]?&defend:&attack,c[3]?&attack:&defend));
 CHECK(Ov002_gBattleScene->sides[c[3]].armyStyle==1 && Ov002_gBattleScene->sides[c[3]^1].armyStyle==2);
 char path[192];snprintf(path,sizeof(path),"build/native/reference-case-%02u.csv",index);FILE *csv=fopen(path,"w");CHECK(csv);
 fprintf(csv,"frame,launches,arrivals,hp,flash,dead,shot_cues,projectile_pixels,effects\n");
 unsigned frame;for(frame=0;port_cutscene_active() && frame<1500;++frame){
  CHECK(port_cutscene_draw(pixels)==1 && !runtime.failed);
  fprintf(csv,"%u,%u,%u,%u,%u,%u,%u,%u,%u\n",frame,port_battle_effects.launches[c[3]],port_battle_effects.arrivals[c[3]^1],port_battle_timeline.battle.hpStart[c[3]^1],port_cutscene_flash_mask(c[3]^1),port_cutscene_destroyed(c[3]^1),port_cutscene_script_cues(c[3],1),port_cutscene_projectile_pixels(),port_cutscene_effects_active());
  snprintf(path,sizeof(path),"build/native/reference-case-%02u-%03u.ppm",index,frame);FILE *f=fopen(path,"wb");CHECK(f);fprintf(f,"P6\n256 192\n255\n");for(unsigned i=0;i<256*192;++i){unsigned char rgb[]={pixels[i]>>16,pixels[i]>>8,pixels[i]};fwrite(rgb,1,3,f);}fclose(f);
 }
 fclose(csv);CHECK(frame<1500 && !memcmp(red,&saved_red,sizeof(*red)) && !memcmp(blue,&saved_blue,sizeof(*blue)));
 printf("PASS: reference case %02u, %u frames, attacker side %u\n",index,frame,c[3]);return 0;
}
