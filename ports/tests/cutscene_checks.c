#include "task_runtime.h"
#include "event_state.h"
#include "battle_state.h"
#include "battle_actions.h"
#include "native_memory.h"
#include "cutscene.h"
#include "battle_flash.h"
#include "battle_actor.h"
#include "battle_timeline.h"
#include "battle_cell.h"
#include "battle_camera.h"
#include "battle_effects.h"
#include "battle_fighter.h"
#include "battle_transition.h"
#include "camera_state.h"
#include "map_view.h"
#include "game/rng.h"
#include "game/battle_scene.h"
#include "co_state.h"
#include "native_audio.h"
#include "unit_audio.h"
#include "combat_state.h"
#include "turn_state.h"
#include "game/co_data.h"
#include "game/unit_stats.h"
#include "game/terrain.h"
#include "game/keypad.h"
#include <stdio.h>
#include <limits.h>
#include "battle_reaction.h"
int Battle_GetStartMood(int);int Battle_GetSideMood(int);u32 Battle_PickAngryQuote(int);u32 Battle_PickHappyQuote(int);
#include <stdlib.h>
#include <string.h>
static PortTaskRuntime runtime;
static unsigned shot_sounds,hit_sounds,death_sounds,stops;
static void audio_event(u32 id,int music){if(music)return;if(id==0x30008)++shot_sounds;if(id==0x20006 || id==0x20000)++hit_sounds;if(id==0x2000c)++death_sounds;if(id==0xffffffff)++stops;}
static u32 pixels[256*192],first[256*192];
static void prepare(void){port_battle_prepare(1);}
MapUnit *Unit_Create(int,int,int);
void Map_RebuildUnitTiles(void);
#define CHECK(x) do {if(!(x)){fprintf(stderr,"cutscene check line %d (%s)\n",__LINE__,runtime.failed_callback?runtime.failed_callback:"assertion");return 1;}}while(0)
static void dump(unsigned type,unsigned frame){
 char path[100];FILE *f;unsigned i;
 snprintf(path,sizeof(path),"build/native/battle-%02u-%03u.ppm",type,frame);
 f=fopen(path,"wb");if(!f)return;fprintf(f,"P6\n256 192\n255\n");
 for(i=0;i<256*192;++i){unsigned char rgb[]={pixels[i]>>16,pixels[i]>>8,pixels[i]};fwrite(rgb,1,3,f);}fclose(f);
}
typedef struct ActorFixture {u16 words[32];unsigned counts[6];} ActorFixture;
static u16 test_actor_word(void *context,u32 p){ActorFixture *f=context;return p>=0x1000 && p<0x1040?f->words[(p-0x1000)/2]:0xff00;}
static u32 test_actor_frame(void *context,u32 p){(void)context;return 0xabc0+(p-0x2000)/4;}
static void test_actor_cue(void *context,unsigned side,unsigned cue){ActorFixture *f=context;(void)side;unsigned index=cue==2?0:cue==0x20?1:cue==0x21?2:cue==0x22?3:cue==0x23?4:5;++f->counts[index];}
static PortBattleActor test_actor(ActorFixture *f){return (PortBattleActor){.unk_2c=0x2000,.unk_30=0x1000,.script=0x1000,.unk_5b=0xff,.unk_5d=1,.read16=test_actor_word,.read32=test_actor_frame,.cue=test_actor_cue,.context=f};}
static int check_actor(void){
 BattleScene saved=*Ov002_gBattleScene;ActorFixture f={{0xfc20,0x0102,0xfc04,0x0201,0xfe00},{0}};PortBattleActor a=test_actor(&f);
 port_battle_actor_tick(&a);CHECK(!a.draws && a.frame==0xabc1 && a.entryFrames==1 && f.counts[1]==1);
 port_battle_actor_tick(&a);CHECK(a.draw_frame==0xabc1 && a.entryFrames==2);
 port_battle_actor_tick(&a);CHECK(a.draw_frame==0xabc1 && a.script==0x1004 && a.entryFrames==1);
 port_battle_actor_tick(&a);CHECK(a.draw_frame==0xabc1 && a.frame==0xabc2 && a.unk_5b==4);
 for(unsigned i=0;i<3;++i){port_battle_actor_tick(&a);CHECK(a.draw_frame==0xabc2 && a.unk_5c && !a.stopped && a.script==0x1008);}
 f.words[4]=0xff00;port_battle_actor_tick(&a);CHECK(a.draw_frame==0xabc2 && a.stopped && !a.unk_5d);
 port_battle_actor_tick(&a);CHECK(!a.draw_frame && !a.draws);
 f=(ActorFixture){{0x0101,0xfd00},{0}};a=test_actor(&f);
 for(unsigned i=0;i<9;++i){port_battle_actor_tick(&a);CHECK(a.frame==0xabc1 && !a.stopped && a.reads<=4);}
 f=(ActorFixture){{0xfc25,0xfc29,0xfc2e,0xfc2a,0xfc2f,0xfc23,0xfc02,0xfc22,0xfc05,0x0101},{0}};a=test_actor(&f);
 Ov002_gBattleScene->attackerSide=0;Ov002_gBattleScene->sides[0].hpBefore=100;Ov002_gBattleScene->sides[0].hpAfter=60;Ov002_gBattleScene->sides[1].hpBefore=100;Ov002_gBattleScene->sides[1].hpAfter=20;BATTLE_SIDE_UNIT_TYPE(0)=UNIT_INFANTRY;
 port_battle_actor_tick(&a);CHECK(a.cues==6 && a.unk_5b==5);for(unsigned i=0;i<6;++i)CHECK(f.counts[i]==1);
 memset(f.counts,0,sizeof(f.counts));a=test_actor(&f);BATTLE_SIDE_UNIT_TYPE(0)=UNIT_OOZIUM;port_battle_actor_tick(&a);CHECK(a.cues==5 && !f.counts[5]);
 a=test_actor(&f);a.suppress_cues=1;port_battle_actor_tick(&a);CHECK(!a.cues);
 f=(ActorFixture){{0xfe00},{0}};a=test_actor(&f);a.frame=0xabc3;a.unk_57=1;a.unk_3c=12;a.unk_42=34;a.unk_48=0xffff;port_battle_actor_tick(&a);
 CHECK(a.draws==2 && a.draw_calls[0].args[0]==12 && a.draw_calls[1].args[0]==34 && a.draw_calls[0].args[3]==-1);
 *Ov002_gBattleScene=saved;return 0;
}
typedef struct CameraTrace {PortCameraVertex q[4];unsigned calls;} CameraTrace;
static void trace_quad(void *context,const PortCameraVertex q[4],unsigned sw,unsigned sh,unsigned tex,unsigned palette,int fx,int fy){CameraTrace *t=context;memcpy(t->q,q,sizeof(t->q));++t->calls;(void)sw;(void)sh;(void)tex;(void)palette;(void)fx;(void)fy;}
static int ground_uv[5];
static void trace_ground(void *context,const PortCameraVertex q[4],unsigned kind,int u0,int v0,int u1,int v1){(void)context;(void)q;ground_uv[0]=kind;ground_uv[1]=u0;ground_uv[2]=v0;ground_uv[3]=u1;ground_uv[4]=v1;}
static int check_camera_motion(void){
 BattleLayout layout={0};u16 words[]={1,0,0,0};CameraTrace t={0};
 for(unsigned side=0;side<2;++side){
  PortBattleCamera_State(side)->battle.sway[0]=(PortBattleSway){0};
  port_battle_camera_begin(side,&layout,0,trace_quad,&t);int args[12]={64,0,0,0,0,0,256,256,0,0,0,side};port_battle_camera_cells(words,args);
  CHECK(t.calls && t.q[0].w>0);double x=side?192:56;CHECK(t.q[0].x>x-1 && t.q[0].x<x+1 && t.q[0].y>135 && t.q[0].y<137);
  double width=t.q[1].x-t.q[0].x;CHECK(width>7 && width<9);
  args[2]=128;port_battle_camera_cells(words,args);CHECK(t.q[1].x-t.q[0].x<width);
 }
 port_battle_camera_ground_sink(trace_ground,NULL);
 /* Retail Gx_SendQuadXZ maps v0 to z+depth and v1 to z. */
 PortBattleCamera_GroundXZ(0,1,-448,704,1024,0,0,352,512);
 CHECK(ground_uv[0]==2 && ground_uv[1]==0 && ground_uv[2]==512 && ground_uv[3]==352 && ground_uv[4]==0);
 PortBattleCamera_GroundXZ(24,-1,-448,64,1024,64,0,0,512);
 CHECK(ground_uv[0]==3 && ground_uv[1]==64 && ground_uv[2]==512 && ground_uv[3]==0 && ground_uv[4]==0);
 port_battle_camera_ground_sink(NULL,NULL);
 PortBattleActor sprite={0};PortBattleCell cell={.posX=50,.pos2X=178,.moving=1,.velX=-256,.scale=256};cell.sprites[0]=&sprite;
 for(unsigned i=0;i<50;++i)PortBattleCell_Move(&cell);
 CHECK(cell.posX==0 && cell.pos2X==128 && sprite.unk_3c==0 && sprite.unk_42==128);
 cell.posX=0;cell.velX=-128;cell.accelX=-128;PortBattleCell_Move(&cell);CHECK(cell.posX==-1);PortBattleCell_Move(&cell);CHECK(cell.posX==-3);
 port_battle_camera_reset();return 0;
}
typedef struct CellTrace {unsigned events[32],count;} CellTrace;
static void cell_trace(void *context,PortBattleCell *cell,unsigned event){CellTrace *t=context;(void)cell;if(t->count<32)t->events[t->count++]=event;}
static int check_cell(void){
 CellTrace trace={0};PortBattleCell cell={.context=&trace,.event=cell_trace};
 for(unsigned i=0;i<6;++i)CHECK(!port_battle_cell_push(&cell,i));
 port_battle_cell_tick(&cell);CHECK(cell.unk_50==1 && cell.stepIndex==cell.unk_5a_lo && trace.count==14);
 for(unsigned i=0;i<14;++i)CHECK(trace.events[i]==i);
 for(unsigned n=0;n<20;++n){trace.count=0;CHECK(!port_battle_cell_push(&cell,3));port_battle_cell_tick(&cell);CHECK(trace.count==9 && trace.events[0]==3 && trace.events[8]==13);}
 cell.unk_50=-1;port_battle_cell_tick(&cell);CHECK(cell.unk_50==0);
 return 0;
}
static int check_timeline(void){
 BattleScene saved=*Ov002_gBattleScene;
 const u8 profiles[2][20]={{0,0,50,0,60,0,110,0,111,0,0,5,10,15,20,40,45,50,55,60},{0,0,50,0,60,0,110,0,111,0,0,5,10,15,20,40,45,50,55,60}};
 const u8 combined[2]={0,0},effects[2][9]={{0},{0}};
 Ov002_gBattleScene->attackerSide=0;
 for(unsigned s=0;s<2;++s){Ov002_gBattleScene->sides[s].hpBefore=100;Ov002_gBattleScene->sides[s].hpAfter=s?40:80;Ov002_gBattleScene->sides[s].counters=1;}
 port_battle_timeline_begin(profiles,combined,effects);
 CHECK(port_battle_timeline.moveStart==0 && port_battle_timeline.moveStop==50);
 CHECK(port_battle_timeline.battle.hitLists[0].count==5 && port_battle_timeline.battle.hitLists[1].count==2);
 for(unsigned i=0;i<5;++i)CHECK(port_battle_timeline.battle.hitLists[0].key[i]==60+i*5);
 for(unsigned i=0;i<2;++i)CHECK(port_battle_timeline.battle.hitLists[1].key[i]==100+i*5);
 unsigned attacked[2]={0},destroyed[2]={0},hits[2]={0};
 for(unsigned frame=0;frame<300;++frame){port_battle_timeline_tick(frame);for(unsigned s=0;s<2;++s){attacked[s]|=port_battle_timeline.attack[s];destroyed[s]|=port_battle_timeline.destroy[s];hits[s]|=port_battle_timeline.hit[s];}}
 CHECK(attacked[0]==31 && attacked[1] && hits[0] && hits[1]);
 CHECK(port_battle_timeline.battle.hpStart[0]==80 && port_battle_timeline.battle.hpStart[1]==40);
 for(unsigned s=0;s<2;++s){unsigned lost=0;for(unsigned i=0;i<5;++i){PortBattleHpCell *cell=&port_battle_timeline.battle.unk_310[s][i];CHECK(cell->fillShown==cell->fillAfter);if(cell->fillBefore && !cell->fillAfter)lost|=1u<<i;}CHECK(destroyed[s]==lost);}
 /* Repeated hits must retain the cell until its final step. */
 BattleHitList *steps=&port_battle_timeline.battle.stepLists[0];
 memset(steps,0,sizeof(*steps));steps->count=2;steps->flags[0].cell=steps->flags[1].cell=0;
 port_battle_timeline.battle.unk_310[0][0]=(PortBattleHpCell){2,0,2};
 BattleCell_ApplyStep(0,0);CHECK(port_battle_timeline.battle.unk_310[0][0].fillShown==1);
 BattleCell_ApplyStep(0,1);CHECK(!port_battle_timeline.battle.unk_310[0][0].fillShown);
 /* Partial HP, both roles, combined formations and optional incoming effects. */
 for(unsigned role=0;role<2;++role)for(unsigned group=0;group<2;++group)for(unsigned effect=0;effect<2;++effect)
 for(unsigned before=1;before<=10;++before)for(unsigned after=0;after<=before;++after){
  u8 groups[2]={group,group},fx[2][9]={{0},{0}};fx[0][4]=fx[1][4]=effect;
  Ov002_gBattleScene->attackerSide=role;
  for(unsigned side=0;side<2;++side){BattleSide *b=&Ov002_gBattleScene->sides[side];b->hpBefore=side==role?100:before*10;b->hpAfter=side==role?(after?80:100):after*10;b->counters=side==role || after;}
  port_battle_timeline_begin(profiles,groups,fx);
  unsigned destroyed[2]={0};
  for(unsigned frame=0;frame<300;++frame){port_battle_timeline_tick(frame);for(unsigned side=0;side<2;++side)destroyed[side]|=port_battle_timeline.destroy[side];}
  for(unsigned side=0;side<2;++side){unsigned lost=0;CHECK(port_battle_timeline.battle.hpStart[side]==Ov002_gBattleScene->sides[side].hpAfter);
   CHECK(port_battle_timeline.battle.hitLists[side].count<=5 && port_battle_timeline.battle.stepLists[side].count<=5 && port_battle_timeline.battle.unk_2ec[side].count<=5);
   for(unsigned cell=0;cell<5;++cell){PortBattleHpCell *c=&port_battle_timeline.battle.unk_310[side][cell];CHECK(c->fillShown==c->fillAfter);if(c->fillBefore && !c->fillAfter)lost|=1u<<cell;}
   CHECK(destroyed[side]==(group?(Ov002_gBattleScene->sides[side].hpAfter?0u:1u):lost));
  }
 }
 *Ov002_gBattleScene=saved;return 0;
}
static int check_weapon_variants(MapUnit *a,MapUnit *b){
 const unsigned types[]={UNIT_INFANTRY,UNIT_MECH,UNIT_MEGATANK,UNIT_CRUISER};
 const unsigned records[]={27,28,UNIT_MEGATANK,UNIT_CRUISER};
 for(unsigned style=1;style<=5;++style)for(unsigned n=0;n<4;++n){
  Combatant ca={0},cb={0};unsigned frame;MapUnit before_a,before_b;
  a->type=types[n];b->type=n==3?UNIT_B_COPTER:UNIT_TANK;a->hp=b->hp=100;a->flags=b->flags=0;
  MAP_STATE->actingUnit=a;MAP_STATE->players[1].armyStyle=MAP_STATE->players[2].armyStyle=style;
  ca.hp=100;cb.hp=60;ca.weapon=n<2?COMBAT_WEAPON_PRIMARY:COMBAT_WEAPON_SECONDARY;cb.weapon=COMBAT_WEAPON_NONE;
  ca.terrain=n<2?TERRAIN_RIVER:n==3?TERRAIN_SEA:TERRAIN_ROAD;cb.terrain=TERRAIN_ROAD;
  before_a=*a;before_b=*b;CHECK(!port_cutscene_begin(a,b,&ca,&cb));CHECK(BATTLE_SIDE_UNIT_TYPE(0)==records[n]);
  for(frame=0;port_cutscene_active() && frame<1000;++frame)CHECK(port_cutscene_draw(pixels)==1 && !runtime.failed);
  CHECK(frame<1000 && port_battle_timeline.battle.hpStart[1]==60);
  if(n>=2)CHECK(port_battle_fighters[0].started && !port_battle_fighters[0].active);
  CHECK(!memcmp(a,&before_a,sizeof(*a)) && !memcmp(b,&before_b,sizeof(*b)));
  printf("PASS: river/secondary full playback: unit %u record %u style %u\n",types[n],records[n],style);
 }
 return 0;
}
void Rng_SetState(u32); /* Deterministic recorded-case fixture. */
#include "reaction_checks.inc.c"
#include "reference_capture.inc.c" /* Full recorded animation roster. */
int main(int argc,char **argv){
 unsigned type,style,frame,changed=0,effects_seen=0,roster_style=argc==3 && !strcmp(argv[1],"--roster-style")?(unsigned)atoi(argv[2]):0,all=(argc>1 && !strcmp(argv[1],"--all")) || roster_style;MapUnit *a,*b;
 setvbuf(stdout,NULL,_IONBF,0);CHECK(!roster_style || roster_style<=5);
 port_task_init(&runtime);port_event_prepare();CHECK(port_task_start(&runtime,prepare)==0);port_battle_no_co_init();
 MAP_STATE->currentPlayer=1;a=Unit_Create(2,2,UNIT_INFANTRY);MAP_STATE->currentPlayer=2;b=Unit_Create(3,2,UNIT_INFANTRY);
 CHECK(a && b);CHECK(!check_actor());CHECK(!check_timeline());MAP_STATE->actingUnit=a;CHECK(port_co_select(1,CO_JAKE));CHECK(port_co_select(2,CO_OLAF));port_cutscene_enable(1);port_audio_set_sink(audio_event);
 if(argc==2 && !strcmp(argv[1],"--reactions")){CHECK(!check_reaction_cases(a,b));port_cutscene_reset();port_task_destroy_all(&runtime);port_memory_reset();return 0;}
 if(argc==3 && !strcmp(argv[1],"--reference-case")){CHECK(!capture_reference_case(a,b,(unsigned)atoi(argv[2])));port_cutscene_reset();port_task_destroy_all(&runtime);port_memory_reset();return 0;}
 if(argc>1 && !strcmp(argv[1],"--reference-arty")){CHECK(!capture_reference_arty(a,b,argc>2?(unsigned)atoi(argv[2]):1,argc>3?(unsigned)atoi(argv[3]):31));port_cutscene_reset();port_task_destroy_all(&runtime);port_memory_reset();return 0;}
 if(argc>1 && !strcmp(argv[1],"--variants")){
  CHECK(!check_weapon_variants(a,b));port_cutscene_reset();port_task_destroy_all(&runtime);port_memory_reset();return 0;
 }
 for(style=roster_style?roster_style:1;style<=(roster_style?roster_style:all?5u:1u);++style)for(type=1;type<=(all?26u:1u);++type){
  Combatant ca={0},cb={0};MapUnit saved_a,saved_b;
  a->type=(u8)type;b->type=(u8)type;a->hp=b->hp=100;
  MAP_STATE->players[1].armyStyle=MAP_STATE->players[2].armyStyle=(u8)style;
  ca.unit=a;cb.unit=b;ca.hp=80;cb.hp=40;ca.terrain=cb.terrain=TERRAIN_PLAIN;ca.weapon=cb.weapon=COMBAT_WEAPON_PRIMARY;
  saved_a=*a;saved_b=*b;
  CHECK(port_cutscene_begin(a,b,&ca,&cb)==0 && port_cutscene_active());
  for(unsigned s=0;s<2;++s)if(!port_battle_effects.sides[s].unk_48)for(unsigned n=0;n<5;++n){
   PortBattleCell *c=port_battle_effects.battle.unk_310[s][n].unk_00;
   CHECK(c->hasPos2==(port_battle_timeline.battle.unk_310[s][n].fillBefore==2));
   if(c->hasPos2)CHECK(c->pos2Index==((port_battle_timeline.battle.unk_298[s]>>(n*3))&7));
  }
  if(type==1 && style==1){CHECK(!check_cell());CHECK(!check_camera_motion());}
  for(frame=0;port_cutscene_active() && frame<1000;++frame){
   u32 previous_frames[2][5][3]={0};
   for(unsigned side=0;side<2;++side)for(unsigned n=0;n<5;++n){PortBattleCell *c=port_battle_effects.battle.unk_310[side][n].unk_00;if(c)for(unsigned l=0;l<3;++l)if(c->sprites[l])previous_frames[side][n][l]=((PortBattleActor*)c->sprites[l])->frame;}
   CHECK(port_cutscene_draw(pixels)==1 && !runtime.failed);
   if(port_cutscene_phase()==2)for(unsigned side=0;side<2;++side)if(!port_battle_fighter_managed(side))for(unsigned n=0;n<5;++n){PortBattleCell *c=port_battle_effects.battle.unk_310[side][n].unk_00;if(c)for(unsigned l=0;l<3;++l){PortBattleActor *a=c->sprites[l];if(a && !a->stopped && previous_frames[side][n][l])CHECK(a->draws>0);}}
   effects_seen|=port_cutscene_effects_active()!=0;
   /* Actual source draw records must survive actor creation and cell callbacks. */
   for(unsigned s=0;s<2;++s)for(unsigned cell=0;cell<5;++cell){
    PortBattleCell *c=port_battle_effects.battle.unk_310[s][cell].unk_00;
    if(!c)continue;
    for(unsigned layer=0;layer<3;++layer){PortBattleActor *actor=c->sprites[layer];
     if(!actor || !actor->draws)continue;
     CHECK(actor->draws==(actor->unk_57?2u:1u));
     CHECK(actor->draw_calls[0].args[0]==actor->unk_3c && actor->draw_calls[0].args[1]==actor->unk_3e);
     CHECK(actor->draw_calls[0].args[6]==actor->unk_4e && actor->draw_calls[0].args[7]==actor->unk_50 && actor->unk_4e && actor->unk_50);
     if(actor->unk_57)CHECK(actor->draw_calls[1].args[0]==actor->unk_42 && actor->draw_calls[1].args[1]==actor->unk_44);
    }
   }
   if(!frame)memcpy(first,pixels,sizeof(first));else if(memcmp(first,pixels,sizeof(first)))++changed;
   if(style==1 && (frame==20 || frame==60 || frame==120 || frame==210))dump(type,frame);
  }
  CHECK(frame>40 && frame<1000);if(type==UNIT_PIPERUNNER)CHECK(port_cutscene_rail_pixels());if(type==1 && style==1){CHECK(shot_sounds && hit_sounds && death_sounds && stops);}CHECK(!memcmp(a,&saved_a,sizeof(*a)) && !memcmp(b,&saved_b,sizeof(*b)));
  CHECK(port_cutscene_begin(a,b,&ca,&cb)==0);port_cutscene_input(PAD_BUTTON_A);CHECK(port_cutscene_active());
  for(frame=0;frame<14;++frame)CHECK(port_cutscene_draw(pixels)==1);
  port_cutscene_input(PAD_BUTTON_A);CHECK(!port_cutscene_active());
  printf("PASS: battle assets, playback, skip and unchanged units: type %u style %u\n",type,style);
 }
 CHECK(changed);
 if(roster_style)return 0;
 (void)effects_seen;
 {
  Combatant ca={0},cb={0};unsigned co,i;
  a->type=b->type=UNIT_INFANTRY;a->hp=b->hp=100;
  ca.hp=80;cb.hp=40;ca.terrain=cb.terrain=TERRAIN_PLAIN;
  ca.weapon=cb.weapon=COMBAT_WEAPON_PRIMARY;
  for(co=1;co<CO_COUNT;++co){
   CHECK(port_co_select(1,co));CHECK(!port_cutscene_begin(a,b,&ca,&cb));
   CHECK(port_cutscene_draw(pixels)==1 && !runtime.failed);port_cutscene_reset();
  }
  CHECK(port_co_select(1,CO_JAKE));
  for(i=0;i<256*192;++i)first[i]=0xffe03070;
  port_cutscene_capture_map(first);CHECK(!port_cutscene_begin(a,b,&ca,&cb));
  CHECK(port_cutscene_draw(pixels)==1 && !memcmp(first,pixels,sizeof(first)));
  for(frame=1;frame<=12;++frame)CHECK(port_cutscene_draw(pixels)==1);
  CHECK(memcmp(first,pixels,sizeof(first)));port_cutscene_input(PAD_BUTTON_B);CHECK(!port_cutscene_active());
 }

 {
  static const unsigned matchups[][3]={{UNIT_TANK,UNIT_INFANTRY,1},{UNIT_MECH,UNIT_TANK,0},{UNIT_ANTI_AIR,UNIT_B_COPTER,0},{UNIT_FIGHTER,UNIT_B_COPTER,0},{UNIT_CRUISER,UNIT_B_COPTER,1},{UNIT_BATTLESHIP,UNIT_TANK,0},{UNIT_STEALTH,UNIT_TANK,0},{UNIT_SUB,UNIT_BATTLESHIP,0},{UNIT_PIPERUNNER,UNIT_TANK,0},{UNIT_B_COPTER,UNIT_TANK,0}};
  unsigned entry;
  for(entry=0;entry<32+sizeof(matchups)/sizeof(matchups[0]);++entry){
   Combatant ca={0},cb={0};
   a->type=b->type=UNIT_INFANTRY;a->hp=b->hp=100;a->flags=b->flags=0;
   ca.hp=80;cb.hp=40;ca.weapon=cb.weapon=COMBAT_WEAPON_PRIMARY;
   ca.terrain=cb.terrain=entry<32?(s16)entry:TERRAIN_PLAIN;
   if(entry>=32){unsigned n=entry-32;a->type=(u8)matchups[n][0];b->type=(u8)matchups[n][1];if(matchups[n][2])ca.weapon=COMBAT_WEAPON_SECONDARY;if(a->type==UNIT_SUB)a->flags|=MAP_UNIT_DIVED;}
   CHECK(!port_cutscene_begin(a,b,&ca,&cb));
   for(frame=0;port_cutscene_active() && frame<180;++frame)CHECK(port_cutscene_draw(pixels)==1 && !runtime.failed);
   port_cutscene_input(PAD_BUTTON_A);CHECK(!port_cutscene_active());
  }
 }
 {
  MapUnit before_a,before_b;unsigned day;
  a->type=b->type=UNIT_INFANTRY;a->hp=b->hp=100;a->flags=b->flags=0;
  MAP_STATE->currentPlayer=1;MAP_STATE->actingUnit=a;
  CHECK(port_combat_attack((unsigned)(a-MAP_STATE->units),(unsigned)(b-MAP_STATE->units)));
  CHECK(port_cutscene_active());before_a=*a;before_b=*b;day=MAP_STATE->day;
  CHECK(!port_turn_end() && (unsigned)MAP_STATE->day==day);
  CHECK(!port_combat_attack((unsigned)(a-MAP_STATE->units),(unsigned)(b-MAP_STATE->units)));
  for(frame=0;frame<14;++frame)CHECK(port_cutscene_draw(pixels)==1);
  port_cutscene_input(PAD_BUTTON_A);CHECK(!port_cutscene_active());
  CHECK(!memcmp(a,&before_a,sizeof(*a)) && !memcmp(b,&before_b,sizeof(*b)));
 }
 {
  Combatant ca={0},cb={0};MapUnit before_a,before_b;unsigned seen=0;
  a->type=UNIT_TANK;b->type=UNIT_RECON;a->hp=b->hp=100;
  ca.hp=100;cb.hp=0;ca.weapon=COMBAT_WEAPON_PRIMARY;cb.weapon=COMBAT_WEAPON_NONE;
  ca.terrain=cb.terrain=TERRAIN_ROAD;before_a=*a;before_b=*b;
  CHECK(!port_cutscene_begin(a,b,&ca,&cb));
  for(frame=0;port_cutscene_active() && frame<1000;++frame){CHECK(port_cutscene_draw(pixels)==1);if(port_cutscene_effects_active() && !seen)dump(99,100);seen|=port_cutscene_effects_active()!=0;}
  CHECK(frame<1000 && seen && !runtime.failed);
  CHECK(!memcmp(a,&before_a,sizeof(*a)) && !memcmp(b,&before_b,sizeof(*b)));
 }
 {
  Combatant ca={0},cb={0};unsigned flashes=0;
  a->type=b->type=UNIT_RECON;a->hp=b->hp=100;
  ca.hp=cb.hp=91;ca.weapon=cb.weapon=COMBAT_WEAPON_PRIMARY;
  ca.terrain=cb.terrain=TERRAIN_ROAD;
  CHECK(!port_cutscene_begin(a,b,&ca,&cb));CHECK(port_cutscene_reply_ticks()<=120);
  for(frame=0;port_cutscene_active() && frame<1000;++frame){
   unsigned side;CHECK(port_cutscene_draw(pixels)==1);CHECK(!port_cutscene_destroyed(0) && !port_cutscene_destroyed(1));
   for(side=0;side<2;++side){unsigned mask=port_cutscene_flash_mask(side);CHECK(!(mask&~31u));flashes|=mask;}
  }
  CHECK(flashes && frame<1000);
  CHECK(port_battle_flash_colour(0)==0x3def && port_battle_flash_colour(0x7fff)==0x7fff && port_battle_flash_colour(0x001f)==0x3dff && port_battle_flash_colour(0x7c00)==0x7def);
  for(unsigned side=0;side<2;++side){PortBattleFlash flash={.side=side};unsigned expected=PortBattle_FlashKind(side^1)==2?12:1;
   BattleCellTask_StartFlash(&flash);CHECK(flash.flashCount==expected && flash.flashTimer==0);
   for(unsigned tick=0;tick<expected*6;++tick){BattleCellTask_Flash(&flash);CHECK(flash.palette==(tick%6<4?(side?6:4):(side?2:0)));}
   BattleCellTask_Flash(&flash);CHECK(!flash.flashing && !flash.flashCount && flash.palette==(side?2:0));
  }
 }
 {
  static const unsigned types[]={UNIT_FIGHTER,UNIT_STEALTH,UNIT_B_COPTER,UNIT_BOMBER,UNIT_SUB,UNIT_ROCKETS};unsigned n;
  for(n=0;n<sizeof(types)/sizeof(types[0]);++n){
   Combatant ca={0},cb={0};a->type=(u8)types[n];b->type=UNIT_TANK;a->hp=b->hp=100;a->flags=b->flags=0;
   ca.hp=100;cb.hp=60;ca.weapon=COMBAT_WEAPON_PRIMARY;cb.weapon=COMBAT_WEAPON_NONE;
   if(types[n]==UNIT_SUB)a->flags|=MAP_UNIT_DIVED;
   ca.terrain=types[n]==UNIT_SUB?TERRAIN_SEA:TERRAIN_PLAIN;cb.terrain=TERRAIN_PLAIN;
   CHECK(!port_cutscene_begin(a,b,&ca,&cb));
   for(frame=0;port_cutscene_active() && frame<1000;++frame){CHECK(port_cutscene_draw(pixels)==1 && !runtime.failed);if(!port_battle_effects.arrivals[1])CHECK(port_battle_timeline.battle.hpStart[1]==100);if(types[n]==UNIT_ROCKETS && port_cutscene_frame()<=12u+port_battle_timeline.battle.hitLists[0].key[0]+48u)CHECK(!port_cutscene_projectile_pixels());if(port_cutscene_projectile_pixels() && frame%12==0)dump(types[n],frame);}
   CHECK(port_cutscene_projectile_pixels()>0 && port_cutscene_incoming_pixels()>0 && frame<1000);
   CHECK(port_battle_effects.launches[0] && port_battle_effects.arrivals[1] && port_battle_timeline.battle.hpStart[1]==60);
   printf("PASS: original projectile playback: unit %u\n",types[n]);
  }
 }
 {
  const unsigned types[]={UNIT_MEGATANK,UNIT_CRUISER};
  for(unsigned n=0;n<2;++n){Combatant ca={0},cb={0};a->type=types[n];b->type=n?UNIT_B_COPTER:UNIT_TANK;a->hp=b->hp=100;a->flags=b->flags=0;ca.hp=100;cb.hp=60;ca.weapon=COMBAT_WEAPON_PRIMARY;cb.weapon=COMBAT_WEAPON_NONE;ca.terrain=n?TERRAIN_SEA:TERRAIN_ROAD;cb.terrain=TERRAIN_ROAD;
   CHECK(!port_cutscene_begin(a,b,&ca,&cb));for(frame=0;port_cutscene_active() && frame<1000;++frame)CHECK(port_cutscene_draw(pixels)==1 && !runtime.failed);
   CHECK(frame<1000 && port_battle_fighters[0].started && !port_battle_fighters[0].active && port_battle_fighters[0].step==port_battle_timeline.battle.hitLists[0].count  );if(port_battle_effects.battle.unk_48[0])CHECK(port_battle_effects.launches[0]>0);
  }
 }
 {
  Combatant ca={0},cb={0};MapUnit before_a,before_b;
  a->type=UNIT_TANK;b->type=UNIT_RECON;a->hp=b->hp=100;a->flags=b->flags=0;MAP_STATE->cursorX=b->x;MAP_STATE->cursorY=b->y;Map_RebuildUnitTiles();
  CHECK(!port_map_view_init());port_map_camera_follow(1);CHECK(!port_map_camera_draw_current(first));
  Camera normal=*port_camera_data();s16 cx=MAP_STATE->cursorX,cy=MAP_STATE->cursorY;
  ca.hp=100;cb.hp=0;ca.weapon=COMBAT_WEAPON_PRIMARY;cb.weapon=COMBAT_WEAPON_NONE;ca.terrain=cb.terrain=TERRAIN_ROAD;
  port_cutscene_map_transitions(1);port_cutscene_capture_map(first);CHECK(!port_cutscene_begin(a,b,&ca,&cb));CHECK(port_cutscene_phase()==1);
  b->type=0;Map_RebuildUnitTiles();before_a=*a;before_b=*b;
  CHECK(port_cutscene_draw(pixels)==1 && !memcmp(first,pixels,sizeof(first)));CHECK(!memcmp(a,&before_a,sizeof(*a)) && !memcmp(b,&before_b,sizeof(*b)));
  unsigned entry=1;while(port_cutscene_phase()==1 && entry<40){CHECK(port_cutscene_draw(pixels)==1 && !runtime.failed);++entry;if(entry==9)dump(98,8);CHECK(port_cutscene_frame()==0);}
  CHECK(entry==17 && port_cutscene_phase()==2 && port_camera_data()->z<normal.z);
  for(unsigned n=0;n<13;++n)CHECK(port_cutscene_draw(pixels)==1);
  port_cutscene_input(PAD_BUTTON_B);CHECK(port_cutscene_active() && port_cutscene_phase()==4);
  unsigned fade=0;while(port_cutscene_phase()==4 && fade<30){CHECK(port_cutscene_draw(pixels)==1);++fade;}CHECK(fade==16 && port_cutscene_phase()==3);
  unsigned exit=0;while(port_cutscene_active() && exit<40){CHECK(port_cutscene_draw(pixels)==1 && !runtime.failed);++exit;if(exit==17)dump(98,48);}
  CHECK(exit==33 && !port_cutscene_active());CHECK(port_camera_data()->x==normal.x && port_camera_data()->y==normal.y && port_camera_data()->z==normal.z);
  CHECK(MAP_STATE->cursorX==cx && MAP_STATE->cursorY==cy && !memcmp(a,&before_a,sizeof(*a)) && !memcmp(b,&before_b,sizeof(*b)));
  b->type=UNIT_RECON;b->hp=100;Map_RebuildUnitTiles();cb.hp=60;
  CHECK(!port_map_camera_draw_current(first));port_cutscene_capture_map(first);CHECK(!port_cutscene_begin(a,b,&ca,&cb));unsigned phases=0;
  for(frame=0;port_cutscene_active() && frame<1000;++frame){phases|=1u<<port_cutscene_phase();CHECK(port_cutscene_draw(pixels)==1 && !runtime.failed);}
  CHECK(frame<1000 && (phases&30)==30 && port_camera_data()->z==normal.z);
  CHECK(!port_cutscene_begin(a,b,&ca,&cb));CHECK(port_cutscene_phase()==1);port_cutscene_reset();CHECK(!port_cutscene_active() && port_camera_data()->z==normal.z);
  port_cutscene_map_transitions(0);
  printf("PASS: original map zoom/fades, natural return, skip return and camera/unit restoration\n");
 }
 port_cutscene_reset();CHECK(!port_cutscene_effects_active());port_task_destroy_all(&runtime);port_memory_reset();return 0;
}
