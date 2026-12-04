/* Source rule oracles and full rendering/lifecycle cases for the reaction port. */
#include "game/play_records.h"
static int check_reaction_rules(void){
 BattleScene saved=*Ov002_gBattleScene;
 for(unsigned s=0;s<2;++s){Ov002_gBattleScene->sides[s].coId=s?CO_OLAF:CO_JAKE;Ov002_gBattleScene->sides[s].hpBefore=100;Ov002_gBattleScene->sides[s].hpAfter=100;Ov002_gBattleScene->sides[s].counters=1;}
 CHECK(Battle_GetStartMood(0)==0 && Battle_GetSideMood(0)==0);
 Ov002_gBattleScene->sides[0].hpAfter=31;Ov002_gBattleScene->sides[1].hpAfter=70;CHECK(Battle_GetSideMood(0)==0);
 Ov002_gBattleScene->sides[0].hpAfter=30;CHECK(Battle_GetSideMood(0)==2);
 Ov002_gBattleScene->sides[0].hpAfter=0;CHECK(Battle_GetSideMood(0)==2 && Battle_GetSideMood(1)==1);
 Ov002_gBattleScene->sides[0].coId=CO_NONE;CHECK(Battle_GetSideMood(0)==0);
 Ov002_gBattleScene->sides[0].coId=CO_JAKE;Ov002_gBattleScene->sides[0].counters=0;CHECK(Battle_GetStartMood(0)==2);
 for(unsigned seed=0;seed<32;++seed){Rng_SetState(seed);CHECK(Battle_PickAngryQuote(0)==0x13b8);Ov002_gBattleScene->sides[0].coId=CO_EAGLE;unsigned q=Battle_PickHappyQuote(0);CHECK(q==0xe28 || q==0x13b8);Ov002_gBattleScene->sides[0].coId=CO_JAKE;}
 *Ov002_gBattleScene=saved;puts("PASS: original CO mood boundaries and CO-specific quote rules");return 0;
}
static int check_reaction_cases(MapUnit *a,MapUnit *b){
 CHECK(!check_reaction_rules());
 static const unsigned types[][2]={{UNIT_TANK,UNIT_APC},{UNIT_TANK,UNIT_TANK},{UNIT_INFANTRY,UNIT_MEGATANK},{UNIT_FIGHTER,UNIT_T_COPTER},{UNIT_CARRIER,UNIT_T_COPTER},{UNIT_TANK,UNIT_APC},{UNIT_TANK,UNIT_APC},{UNIT_TANK,UNIT_APC},{UNIT_TANK,UNIT_APC}};
 unsigned saved_picture=gPlayRecords.coRecords[CO_JAKE].pictureVariant,saved_palette=gPlayRecords.coRecords[CO_JAKE].paletteVariant;
 for(unsigned n=0;n<9;++n){Combatant ca={0},cb={0};unsigned finished=UINT_MAX,visible=UINT_MAX,frame;MapUnit before_a,before_b;
  port_cutscene_map_transitions(0);MAP_STATE->actingUnit=a;a->type=types[n][0];b->type=types[n][1];a->flags=b->flags=0;a->hp=b->hp=100;
  MAP_STATE->players[1].armyStyle=1;MAP_STATE->players[2].armyStyle=2;
  MAP_STATE->players[1].controller=n==5?PLAYER_CONTROLLER_AI:PLAYER_CONTROLLER_HUMAN;
  MAP_STATE->players[1].front.id=n==6?CO_NONE:n==7?CO_CLONE_ANDY:CO_JAKE;MAP_STATE->players[2].front.id=n==6?CO_NONE:CO_OLAF;
  gPlayRecords.coRecords[CO_JAKE].pictureVariant=n==8;gPlayRecords.coRecords[CO_JAKE].paletteVariant=n==8?1:0;
  ca.hp=100;cb.hp=0;ca.weapon=COMBAT_WEAPON_PRIMARY;cb.weapon=COMBAT_WEAPON_NONE;
  ca.terrain=n==4?TERRAIN_SEA:TERRAIN_PLAIN;cb.terrain=TERRAIN_PLAIN;
  if(n==2){a->hp=10;b->hp=10;ca.hp=10;}
  before_a=*a;before_b=*b;Rng_SetState(n);CHECK(!port_cutscene_begin(a,b,&ca,&cb));
  CHECK(port_cutscene_reaction_mood(0)==(n==6?0u:1u) && port_cutscene_reaction_mood(1)==(n==6?0u:2u));
  CHECK(port_cutscene_reaction_start_mood(1)==(n==6?0u:2u));
  if(n==5)CHECK(!port_cutscene_reaction_kind());
  else if(n==1)CHECK(port_cutscene_reaction_kind()==3);
  else if(n==2)CHECK(port_cutscene_reaction_kind()==2);
  else CHECK(port_cutscene_reaction_kind()==1);
  for(frame=0;port_cutscene_active() && frame<1000;++frame){CHECK(port_cutscene_draw(pixels)==1 && !runtime.failed);
   if(port_cutscene_reaction_started() && finished==UINT_MAX)finished=frame;
   if(port_cutscene_reaction_visible() && visible==UINT_MAX)visible=frame;
   if(finished!=UINT_MAX && frame==finished+30){char path[100];snprintf(path,sizeof(path),"build/native/reaction-%02u.ppm",n);FILE *f=fopen(path,"wb");CHECK(f);fprintf(f,"P6\n256 192\n255\n");for(unsigned p=0;p<256*192;++p){unsigned char rgb[]={pixels[p]>>16,pixels[p]>>8,pixels[p]};fwrite(rgb,1,3,f);}fclose(f);}
  }
  CHECK(frame<1000 && finished!=UINT_MAX && visible==finished+16 && frame==finished+75);
  CHECK(!memcmp(a,&before_a,sizeof(*a)) && !memcmp(b,&before_b,sizeof(*b)));
  printf("PASS: CO reaction case %u, original result %u, completion %u, overlay %u, end %u\n",n,port_cutscene_reaction_kind(),finished,visible,frame);
 }
 gPlayRecords.coRecords[CO_JAKE].pictureVariant=saved_picture;gPlayRecords.coRecords[CO_JAKE].paletteVariant=saved_palette;
 return 0;
}
