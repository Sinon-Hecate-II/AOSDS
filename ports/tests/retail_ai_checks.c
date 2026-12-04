/* Real retail service transactions with an explicitly headless observer.
 * This tests gameplay/completion only; it does not certify presentation. */
#include "task_runtime.h"
#include "turn_state.h"
#include "event_state.h"
#include "battle_state.h"
#include "battle_actions.h"
#include "host_input.h"
#include "camera_state.h"
#include "map_view.h"
#include "co_state.h"
#include "game/co_data.h"
#include "retail_ai_host.h"
#include "service.h"
#include "dive_view.h"
#include "sprite_view.h"
#include "capture_view.h"
#include "cargo_view.h"
#include "game/visual_mode.h"
#include "native_audio.h"
#include "cutscene.h"
#include "game/weather.h"
#include "game/unit_stats.h"
#include "game/rng.h"
#include "game/player.h"
#include "game/terrain.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* Optional deterministic visual review output; never part of normal save data. */
static void dump_view(const char *name,const u32 *pixels){
 const char *dir=getenv("AWDS_AI_CAPTURE_DIR");char path[1024];FILE *f;
 if(!dir)return;
 if(snprintf(path,sizeof(path),"%s/%s.ppm",dir,name)>=(int)sizeof(path))return;
 f=fopen(path,"wb");if(!f)return;fprintf(f,"P6\n256 192\n255\n");
 for(unsigned i=0;i<256*192;++i){unsigned c=pixels[i];u8 rgb[3]={c>>16,c>>8,c};fwrite(rgb,1,3,f);}fclose(f);
}
static PortTaskRuntime runtime;
static unsigned popups,updates,closed,sound,order[4];
static int begin(const ServiceCostPopupSlot *s){order[popups++]=(unsigned)s->tileX;return 1;}
static int update(const ServiceCostPopupSlot *s){(void)s;++updates;return 1;}
static void end(void){++closed;}
static void counting(int enabled){sound=enabled;}
static unsigned effect_id,effect_count;
static void audio_observe(uint32_t id,int channel){if(!channel){effect_id=id;++effect_count;}}
void Combat_CalcDamageToTarget(int,int,s16*);
extern s16 data_02297774;
static unsigned live_actions,live_turns;
static void trace_live(const PortRetailAiTrace *t,void *ctx){(void)ctx;live_actions+=t->event==PORT_AI_TRACE_ACTION_DONE;live_turns+=t->event==PORT_AI_TRACE_TURN_END;}
static UnitAction observed;
static int decision_busy(void){return port_camera_busy();}
static int observe_action(const UnitAction *a,unsigned *next){(void)next;observed=*a;return PORT_RETAIL_AI_WAIT;}
static int unexpected_end(void){return 0;}
static unsigned completed_turns,completed_actions;
static int finish_fixture_turn(void){++completed_turns;return 1;}
static int play_fixture_action(const UnitAction *a,unsigned *next){int r=PortRetailAi_PlayAction(a,next);if(r==PORT_RETAIL_AI_DONE)++completed_actions;return r;}
static void prepare(void){port_battle_prepare(1);}
MapUnit *Unit_Create(int,int,int);
int Unit_GetValuePerHp(int,int);
extern s16 data_021684d8[];
void Map_RebuildUnitTiles(void);
void Rng_SetState(u32);
void CurrentPlayer_SyncState(void);
#define CHECK(x) do{if(!(x)){fprintf(stderr,"retail AI check failed line %d: %s\n",__LINE__,#x);return 1;}}while(0)
int main(int argc,char **argv){
 PortRetailAiServicePresentation observer={begin,update,end,counting};
 UnitAction action={0};unsigned resume=99,frame;int result=0,funds;u32 rng;
 MapUnit *apc,*one,*two;
 {u8 texture[512]={0};
  /* Known linear texture coordinates crossing 8x8 character boundaries.
   * Tiled OBJ sampling reads different bytes at these locations. */
  texture[4]=0x21;texture[128]=0x43;texture[511]=0x65;
  CHECK(PortRetailAiSprite_TextureIndex(texture,512,0,32,32,8,0)==1);
  CHECK(PortRetailAiSprite_TextureIndex(texture,512,0,32,32,9,0)==2);
  CHECK(PortRetailAiSprite_TextureIndex(texture,512,0,32,32,0,8)==3);
  CHECK(PortRetailAiSprite_TextureIndex(texture,512,0,32,32,31,31)==6);
  CHECK(PortRetailAiSprite_TextureIndex(texture,512,16,32,32,0,0)==-1);
 }
 port_task_init(&runtime);port_event_prepare();CHECK(!port_task_start(&runtime,prepare));
 port_battle_no_co_init();CurrentPlayer_SyncState();port_input_init();port_camera_reset();
 if(argc==2 && (!strcmp(argv[1],"--activation") || !strcmp(argv[1],"--activation-no-co"))){
  int PortRetailAi_ServiceViewDraw(u32*);int PortRetailAi_HeldDraw(u32*);
  memset(MAP_STATE->units,0,sizeof(*MAP_STATE->units)*MAP_UNIT_COUNT);
  MAP_STATE->players[1].unitCount=MAP_STATE->players[2].unitCount=0;
  MAP_STATE->currentPlayer=1;MAP_STATE->currentUnitBase=0;MAP_STATE->players[1].controller=PLAYER_CONTROLLER_AI;MAP_STATE->players[1].aiBehaviour=0;
  CHECK(Unit_Create(2,2,UNIT_INFANTRY));MAP_STATE->currentPlayer=2;MAP_STATE->currentUnitBase=64;MAP_STATE->players[2].controller=PLAYER_CONTROLLER_HUMAN;CHECK(Unit_Create(14,8,UNIT_INFANTRY));
  MAP_STATE->currentPlayer=1;MAP_STATE->currentUnitBase=0;MAP_STATE->players[1].funds=10000;
  if(!strcmp(argv[1],"--activation")){CHECK(port_co_set_pair(1,CO_JAKE,CO_MAX));CHECK(port_co_set_pair(2,CO_ANDY,CO_OLAF));}
  port_turn_start_battle();CHECK(!port_map_view_init() && !port_map_camera_init());
  PortRetailAi_LiveMapReset();PortRetailAi_SetTrace(trace_live,NULL);unsigned ticks=0;static u32 pixels[256*192];
  while(ticks++<30000 && MAP_STATE->currentPlayer==1){
   port_battle_input_ai(0);port_camera_follow(0);port_cpu_step();
   if(runtime.failed)break;
   CHECK(!port_map_camera_draw_current(pixels));CHECK(PortRetailAi_ServiceViewDraw(pixels)>=0);CHECK(PortRetailAi_DiveViewDraw(pixels)>=0);CHECK(PortRetailAi_HeldDraw(pixels)>=0);CHECK(!PortRetailAi_CaptureViewDraw(pixels));
  }
  if(runtime.failed)fprintf(stderr,"Activation fault: %s; action=%u unit=%u pos=%u,%u from=%u,%u target=%u arg=%u pending=%u\n",runtime.failed_callback,gUnitAction.action,gUnitAction.unitIndex,gUnitAction.x,gUnitAction.y,gUnitAction.fromX,gUnitAction.fromY,gUnitAction.target,gUnitAction.unk_07,gUnitAction.pending);
  fprintf(stderr,"Activation ticks=%u actions=%u turns=%u current=%u missing=%u\n",ticks,live_actions,live_turns,MAP_STATE->currentPlayer,PortRetailAi_MissingFeatures());
  CHECK(!runtime.failed && ticks<30000 && live_actions>0 && live_turns==1 && MAP_STATE->currentPlayer==2 && !PortRetailAi_MissingFeatures());
  puts("PASS: real live CPU entry, native service binding, original planner/actions and actual end-turn lifecycle");return 0;
 }
 if(argc==2 && !strcmp(argv[1],"--objects")){
  const unsigned kinds[]={4,9,11,12,13,3,10,6,6};
  CHECK(!port_map_view_init() && !port_map_camera_init());CHECK(PortRetailAi_CaptureViewInit());
  for(unsigned c=0;c<9;++c)for(unsigned kill=0;kill<2;++kill){
   PortRetailAi_ResetPlayback();memset(MAP_STATE->units,0,sizeof(*MAP_STATE->units)*MAP_UNIT_COUNT);memset(MAP_STATE->objects,0,sizeof(MAP_STATE->objects));
   MAP_STATE->players[1].unitCount=MAP_STATE->players[2].unitCount=0;MAP_STATE->players[1].team=1;MAP_STATE->players[2].team=2;
   MAP_STATE->currentPlayer=1;MAP_STATE->currentUnitBase=0;MAP_STATE->players[1].controller=PLAYER_CONTROLLER_AI;
   MapUnit *actor=Unit_Create(6,6,UNIT_TANK);CHECK(actor);unsigned ammo=actor->ammo;
   MAP_STATE->currentPlayer=2;MAP_STATE->currentUnitBase=64;CHECK(Unit_Create(14,8,UNIT_INFANTRY));
   MAP_STATE->currentPlayer=1;MAP_STATE->currentUnitBase=0;
   unsigned at=MAP_TILE_INDEX(6,5),hp=kill?1:200,kind=kinds[c];
   MAP_STATE->mapTiles->tiles[MAP_TILE_INDEX(6,6)]=TERRAIN_PLAIN;
   if(kind==6){MAP_STATE->mapTiles->tiles[at]=TERRAIN_PIPE_SEAM;MAP_STATE->mapTiles->mapCells[at]=c==7?0x162:0x163;MAP_STATE->tileHp[at]=(kill?1:100)|128;}
   else {MapObject *o=&MAP_STATE->objects[0];o->kind=kind;o->width=o->height=(kind==3 || kind==10)?3:1;o->x=o->width==3?5:6;o->y=o->height==3?3:5;o->hp=hp;}
   MapObject *sentinel=&MAP_STATE->objects[kind==6?0:1];sentinel->kind=4;sentinel->width=sentinel->height=1;sentinel->x=12;sentinel->y=7;sentinel->hp=99;
   Map_RebuildUnitTiles();memset(MAP_STATE->mapTiles->unk_2338,1,sizeof(MAP_STATE->mapTiles->unk_2338));
   s16 pos[2]={6,6};Rng_SetState(1234);Combat_CalcDamageToTarget(actor-MAP_STATE->units,kind,pos);u32 expected_rng=gRngState;unsigned expected_ammo=MAP_STATE->combatants[0].ammo;
   memset(MAP_STATE->players[1].destroyedCounts,98,sizeof(MAP_STATE->players[1].destroyedCounts));
   UnitAction packet={0};packet.action=AI_ACTION_ATTACK_TILE;packet.unitIndex=actor-MAP_STATE->units;packet.x=packet.fromX=6;packet.y=packet.fromY=6;packet.target=6;packet.unk_07=5;packet.fuelLeft=actor->fuel;packet.rngState=1234;memset(packet.packed,0x44,sizeof(packet.packed));
   unsigned ticks=0,waiting=0,next=0;int r=0;static u32 pixels[256*192];
   while(ticks++<1500){port_battle_input_ai(0);port_camera_follow(0);r=PortRetailAi_PlayAction(&packet,&next);waiting+=PortRetailAi_CaptureViewPending();if(kind==6 && waiting==1)CHECK(MAP_STATE->tileHp[at]&128);CHECK(!port_map_camera_draw_current(pixels));CHECK(!PortRetailAi_CaptureViewDraw(pixels));
    if(ticks==60){char name[80];snprintf(name,sizeof(name),"build/native/object-%u-%u.ppm",c,kill);FILE *f=fopen(name,"wb");CHECK(f);fprintf(f,"P6\n256 192\n255\n");for(unsigned j=0;j<256*192;++j){unsigned v=pixels[j];fputc(v>>16,f);fputc(v>>8,f);fputc(v,f);}fclose(f);}
    if(r!=PORT_RETAIL_AI_WAIT)break;}

   if(runtime.failed)fprintf(stderr,"Object fault: %s\n",runtime.failed_callback);
   fprintf(stderr,"Object kind=%u kill=%u r=%d ticks=%u wait=%u ammo=%u/%u menu=%u\n",kind,kill,r,ticks,waiting,actor->ammo,ammo,MAP_STATE->menuDepth);
   fprintf(stderr,"flags=%u busy=%d rng=%u\n",actor->flags,data_02297774,gRngState);
   CHECK(!runtime.failed && r==PORT_RETAIL_AI_DONE && ticks<1500 && waiting>2 && actor->ammo==expected_ammo && (actor->flags&MAP_UNIT_WAITED) && !MAP_STATE->menuDepth && !data_02297774 && gRngState==expected_rng);
   if(kind==3 || kind==4 || kind==6 || kind==9){unsigned counter=kind==3?0:kind==4?1:kind==6?2:4;CHECK(MAP_STATE->players[1].destroyedCounts[counter]==(kill?99:98));}
   if(kind==6){CHECK(kill?(MAP_STATE->mapTiles->mapCells[at]==(c==7?0x122:0x123)):(MAP_STATE->tileHp[at]&127)>0);}
   else if(kill && (kind==4 || kind==9 || kind>=11)){CHECK(MAP_STATE->objects[0].x==12 && MAP_STATE->objects[0].hp==99);CHECK(MAP_STATE->mapTiles->tiles[at]==(kind>=11?TERRAIN_GRAND_BOLT:TERRAIN_PLAIN));}
   else CHECK(kill?MAP_STATE->objects[0].hp==0:MAP_STATE->objects[0].hp>0 && MAP_STATE->objects[0].hp<hp);
   printf("PASS: object kind %u %s, source hit/destruction and completion, %u ticks\n",kind,kill?"destroyed":"survives",ticks);
  }
  return 0;
 }
 if(argc==2 && !strcmp(argv[1],"--blast")){
  CHECK(!port_map_view_init() && !port_map_camera_init());CHECK(PortRetailAi_CaptureViewInit());
  for(unsigned bomb=0;bomb<2;++bomb){
   PortRetailAi_ResetPlayback();memset(MAP_STATE->units,0,sizeof(*MAP_STATE->units)*MAP_UNIT_COUNT);
   MAP_STATE->players[1].unitCount=MAP_STATE->players[2].unitCount=0;
   MAP_STATE->players[1].team=1;MAP_STATE->players[2].team=2;
   MAP_STATE->currentPlayer=1;MAP_STATE->currentUnitBase=0;MAP_STATE->players[1].controller=PLAYER_CONTROLLER_AI;
   MapUnit *actor=Unit_Create(2,2,bomb?UNIT_BLACK_BOMB:UNIT_INFANTRY);CHECK(actor);
   MAP_STATE->currentPlayer=2;MAP_STATE->currentUnitBase=64;
   MapUnit *victim=Unit_Create(6,5,UNIT_INFANTRY);CHECK(victim);victim->hp=100;
   MapUnit *edge=Unit_Create(7,5,UNIT_INFANTRY);CHECK(edge);edge->hp=10;
   MapUnit *far=Unit_Create(14,8,UNIT_INFANTRY);CHECK(far);far->hp=100;
   MapUnit *immune=Unit_Create(6,6,UNIT_OOZIUM);CHECK(immune);immune->hp=100;
   MAP_STATE->currentPlayer=1;MAP_STATE->currentUnitBase=0;MAP_STATE->players[1].visionGrids=2;
   if(bomb){actor->x=6;actor->y=5;victim->x=5;victim->y=5;}
   unsigned at=MAP_TILE_INDEX(2,2);MAP_STATE->mapTiles->tiles[at]=TERRAIN_SILO;MAP_STATE->mapTiles->mapCells[at]=384;
   Map_RebuildUnitTiles();memset(MAP_STATE->mapTiles->unk_2338,1,sizeof(MAP_STATE->mapTiles->unk_2338));
   UnitAction packet={0};packet.action=bomb?23:AI_ACTION_LAUNCH_SILO;packet.unitIndex=actor-MAP_STATE->units;
   packet.x=packet.fromX=actor->x;packet.y=packet.fromY=actor->y;packet.target=6;packet.unk_07=5;packet.fuelLeft=actor->fuel;packet.rngState=1234;memset(packet.packed,0x44,sizeof(packet.packed));
   unsigned ticks=0,waiting=0,hit=0;int r=0;unsigned next=0;static u32 pixels[256*192];
   while(ticks++<1500){port_battle_input_ai(0);port_camera_follow(0);r=PortRetailAi_PlayAction(&packet,&next);
    waiting+=PortRetailAi_CaptureViewPending();CHECK(!port_map_camera_draw_current(pixels));CHECK(!PortRetailAi_CaptureViewDraw(pixels));
    if(victim->hp<100 && !hit)hit=ticks;
    if(ticks==(bomb?2:20))CHECK(victim->hp==100);
    if(ticks==10 || ticks==20 || ticks==50 || ticks==150 || ticks==160){char name[80];snprintf(name,sizeof(name),"build/native/%s-effect-%u.ppm",bomb?"black-bomb":"silo",ticks);FILE *f=fopen(name,"wb");CHECK(f);fprintf(f,"P6\n256 192\n255\n");for(unsigned j=0;j<256*192;++j){unsigned c=pixels[j];fputc(c>>16,f);fputc(c>>8,f);fputc(c,f);}fclose(f);}
    if(r!=PORT_RETAIL_AI_WAIT)break;
   }
   if(runtime.failed)fprintf(stderr,"Blast fault: %s\n",runtime.failed_callback);
   fprintf(stderr,"Blast result kind=%u r=%d ticks=%u wait=%u hit=%u hp=%u edge=%u immune=%u menu=%u\n",bomb,r,ticks,waiting,hit,victim->hp,edge->hp,immune->hp,MAP_STATE->menuDepth);
   CHECK(!runtime.failed && r==PORT_RETAIL_AI_DONE && ticks<1500 && waiting>60 && hit>(bomb?2:20) && victim->hp==(bomb?50:70) && edge->hp==1 && far->hp==100 && immune->hp==100 && !MAP_STATE->menuDepth && gRngState==1234);
   CHECK(bomb?!actor->type:(actor->flags&MAP_UNIT_WAITED) && MAP_STATE->mapTiles->mapCells[at]==416);
   printf("PASS: %s original queued sequence, impact damage at frame %u, completion frame %u\n",bomb?"Black Bomb":"silo",hit,ticks);
  }
  return 0;
 }
 if(argc==2 && !strcmp(argv[1],"--oozium")){
  CHECK(!port_map_view_init() && !port_map_camera_init());CHECK(PortRetailAi_CaptureViewInit());
  for(unsigned army=1;army<=5;++army){
   PortRetailAi_ResetPlayback();memset(MAP_STATE->units,0,sizeof(*MAP_STATE->units)*MAP_UNIT_COUNT);
   MAP_STATE->players[1].unitCount=MAP_STATE->players[2].unitCount=0;
   MAP_STATE->currentPlayer=1;MAP_STATE->currentUnitBase=0;MAP_STATE->players[1].controller=PLAYER_CONTROLLER_AI;
   MAP_STATE->players[1].team=1;MAP_STATE->players[2].team=2;
   MapUnit *ooze=Unit_Create(1,2,UNIT_OOZIUM);CHECK(ooze);
   MAP_STATE->currentPlayer=2;MAP_STATE->currentUnitBase=64;MapUnit *victim=Unit_Create(2,2,UNIT_INFANTRY);CHECK(victim);MAP_STATE->players[2].armyColour=army;
   MAP_STATE->currentPlayer=1;MAP_STATE->currentUnitBase=0;MAP_STATE->players[1].visionGrids=2;
   Map_RebuildUnitTiles();memset(MAP_STATE->mapTiles->unk_2338,1,sizeof(MAP_STATE->mapTiles->unk_2338));
   UnitAction packet={0};packet.action=AI_ACTION_OOZIUM_EAT;packet.unitIndex=ooze-MAP_STATE->units;packet.x=2;packet.fromX=1;packet.y=packet.fromY=2;packet.fuelLeft=ooze->fuel;packet.rngState=1234;memset(packet.packed,0x44,sizeof(packet.packed));packet.packed[0]=0x14;
   unsigned ticks=0,waiting=0,next=0;int r=0;static u32 pixels[256*192];
   while(ticks++<1000){port_battle_input_ai(0);port_camera_follow(0);r=PortRetailAi_PlayAction(&packet,&next);
    waiting+=PortRetailAi_CaptureViewPending();CHECK(!port_map_camera_draw_current(pixels));CHECK(!PortRetailAi_CaptureViewDraw(pixels));if(r!=PORT_RETAIL_AI_WAIT)break;
   }
   if(runtime.failed)fprintf(stderr,"Oozium fault: %s\n",runtime.failed_callback);
   CHECK(!runtime.failed && r==PORT_RETAIL_AI_DONE && ticks<1000 && waiting>1 && !victim->type && ooze->type==UNIT_OOZIUM && (ooze->flags&MAP_UNIT_WAITED) && !MAP_STATE->menuDepth && gRngState==1234);
   printf("PASS: Oozium packet army %u, %u ticks, %u waiting frames\n",army,ticks,waiting);
  }
  return 0;
 }

 /* Exercise the real live entry before fixture services are installed.
  * A human turn must neither initialise an incomplete backend nor fault. */
 {unsigned seed=gRngState,old_player=MAP_STATE->currentPlayer;
  unsigned old_controller=MAP_STATE->players[1].controller;
  MAP_STATE->currentPlayer=1;MAP_STATE->players[1].controller=PLAYER_CONTROLLER_HUMAN;
  for(unsigned i=0;i<60;++i)port_cpu_step();
  CHECK(!runtime.failed && gRngState==seed && !gUnitAction.pending);
  MAP_STATE->currentPlayer=0;port_cpu_step();CHECK(!runtime.failed);
  MAP_STATE->currentPlayer=old_player;MAP_STATE->players[1].controller=old_controller;
 }

 memset(MAP_STATE->units,0,sizeof(*MAP_STATE->units)*MAP_UNIT_COUNT);MAP_STATE->players[1].unitCount=0;
 apc=Unit_Create(2,2,UNIT_APC);one=Unit_Create(1,2,UNIT_TANK);two=Unit_Create(3,2,UNIT_INFANTRY);
 CHECK(apc && one && two);one->fuel=0;one->ammo=0;two->fuel=0;
 Map_RebuildUnitTiles();memset(MAP_STATE->mapTiles->unk_2338,1,sizeof(MAP_STATE->mapTiles->unk_2338));
 CHECK(PortRetailAi_BindServicePresentation(&observer));
 action.action=AI_ACTION_SUPPLY;action.unitIndex=(u8)(apc-MAP_STATE->units);
 action.x=action.fromX=2;action.y=action.fromY=2;action.fuelLeft=apc->fuel;action.rngState=1234;
 memset(action.packed,0x44,sizeof(action.packed));funds=MAP_STATE->players[1].funds;
 for(frame=0;frame<1000;++frame){
  port_camera_follow(0);result=PortRetailAi_PlayAction(&action,&resume);
  if(result!=PORT_RETAIL_AI_WAIT)break;
 }
 CHECK(result==PORT_RETAIL_AI_DONE && frame<1000 && !runtime.failed);
 CHECK(one->fuel==Ov000_gUnitStats[UNIT_TANK].fuel && one->ammo==Ov000_gUnitStats[UNIT_TANK].ammo);
 CHECK(two->fuel==Ov000_gUnitStats[UNIT_INFANTRY].fuel);
 CHECK(MAP_STATE->players[1].funds==funds && popups==2 && closed==2 && updates>0 && !sound);
 CHECK(order[0]!=order[1] && resume==AI_STATE_RUN_QUEUE && gRngState==1234);
 CHECK(apc->x==2 && apc->y==2 && (apc->flags&MAP_UNIT_WAITED));
 CHECK(popups==2);
 {static u32 pixels[256*192],before[256*192];unsigned changed=0,i;
  PortRetailAi_ResetPlayback();CHECK(port_map_view_init()==0);
  CHECK(PortRetailAi_ServiceViewBind(counting));one->fuel=0;apc->flags=0;
  for(i=0;i<1000;++i){
   port_camera_follow(0);result=PortRetailAi_PlayAction(&action,&resume);
   CHECK(port_map_camera_draw_current(pixels)==0);memcpy(before,pixels,sizeof(pixels));
   CHECK(PortRetailAi_ServiceViewDraw(pixels)==0);
   if(memcmp(before,pixels,sizeof(pixels)))++changed;
   if(result!=PORT_RETAIL_AI_WAIT)break;
  }
  CHECK(result==PORT_RETAIL_AI_DONE && changed>0 && !runtime.failed);
  printf("PASS: original-asset service renderer changed pixels on %u frames\n",changed);
  CHECK(PortRetailAi_BindServicePresentation(&observer));
 }
 popups=updates=closed=sound=0;PortRetailAi_ResetPlayback();
 apc->type=UNIT_BLACK_BOAT;apc->flags=0;one->hp=31;one->ammo=0;one->fuel=0;
 MAP_STATE->players[1].funds=5000;funds=5000-Unit_GetValuePerHp(1,UNIT_TANK);
 action.action=AI_ACTION_REPAIR;
 {unsigned dir;for(dir=0;dir<4;++dir)if(data_021684d8[dir*2]==-1 && data_021684d8[dir*2+1]==0)break;
 CHECK(dir<4);action.target=(u8)(dir+1);}
 for(frame=0;frame<1000;++frame){port_camera_follow(0);result=PortRetailAi_PlayAction(&action,&resume);if(result!=PORT_RETAIL_AI_WAIT)break;}
 CHECK(result==PORT_RETAIL_AI_DONE && !runtime.failed);
 CHECK(one->hp==50 && one->fuel==Ov000_gUnitStats[UNIT_TANK].fuel && one->ammo==Ov000_gUnitStats[UNIT_TANK].ammo);
 CHECK(MAP_STATE->players[1].funds==funds && popups==1 && closed==1 && !sound);
 rng=gRngState;PortRetailAi_ResetPlayback();CHECK(gRngState==rng);
 {
  PortRetailAiServices engine={decision_busy,observe_action,unexpected_end,port_task_fault};
  unsigned i;
  memset(MAP_STATE->units,0,sizeof(*MAP_STATE->units)*MAP_UNIT_COUNT);
  MAP_STATE->units[1]=(MapUnit){.type=UNIT_TANK,.x=1,.y=2,.hp=100,.fuel=99,.ammo=9};
  MAP_STATE->units[65]=(MapUnit){.type=UNIT_INFANTRY,.x=3,.y=2,.hp=100,.fuel=99};
  MAP_STATE->players[1].controller=PLAYER_CONTROLLER_AI;MAP_STATE->players[1].unitCount=1;MAP_STATE->players[2].unitCount=1;
  MAP_STATE->players[1].aiBehaviour=AI_BEHAVIOUR_GENERAL;
  for(i=0;i<16*15;++i){MAP_STATE->mapTiles->tiles[i]=TERRAIN_PLAIN;MAP_STATE->mapTiles->mapCells[i]=4;}
  CHECK(port_co_set_pair(1,CO_JAKE,0));
  Map_RebuildUnitTiles();CHECK(PortRetailAi_Bind(&engine));CHECK(PortRetailAi_BeginMap());
  for(i=0;i<10000 && !observed.pending && !runtime.failed;++i){port_camera_follow(0);PortRetailAi_Tick();}
  fprintf(stdout,"Original AI observed action=%u target=%u after %u ticks\n",observed.action,observed.target,i);
  /* With all unit slots actually cleared, the source planner attacks the
   * adjacent infantry. Previous pointer-sized clearing polluted this fixture. */
  CHECK(!runtime.failed && observed.pending && observed.action==AI_ACTION_ATTACK_UNIT && observed.target==65);
  CHECK(observed.unitIndex==1 && observed.fromX==1 && observed.fromY==2);
  CHECK(observed.x!=observed.fromX || observed.y!=observed.fromY);
  {PortRetailAiPath route;CHECK(PortRetailAi_DecodePath(&observed,&route));CHECK(route.count>1);}
  port_cutscene_enable(0); /* Gameplay fixture; visual completion is tested separately. */
  for(i=0;i<1000;++i){port_battle_input_ai(0);port_camera_follow(0);result=PortRetailAi_PlayAction(&observed,&resume);if(result!=PORT_RETAIL_AI_WAIT)break;}
  CHECK(result==PORT_RETAIL_AI_DONE && !runtime.failed && i<1000);
  CHECK(MAP_STATE->units[1].x==observed.x && MAP_STATE->units[1].y==observed.y);
  CHECK(MAP_STATE->units[1].fuel==observed.fuelLeft && (MAP_STATE->units[1].flags&MAP_UNIT_WAITED));
 }
 {static u32 pixels[256*192],before[256*192];
  static const unsigned types[]={UNIT_SUB,UNIT_SUB,UNIT_STEALTH,UNIT_STEALTH};
  static const unsigned durations[]={44,30,27,27};unsigned c,i,changed;
  CHECK(PortRetailAi_DiveViewInit());port_audio_set_sink(audio_observe);
  MAP_STATE->actingUnitDestX=2;MAP_STATE->actingUnitDestY=2;
  MAP_STATE->unk_1c4->scrollX=MAP_STATE->unk_1c4->scrollY=0;
  MAP_STATE->players[1].visionGrids=2;
  for(c=0;c<4;++c){
   effect_count=changed=0;PortRetailAi_DiveViewReset();
   CHECK(PortRetailAi_DiveViewStart(types[c],c&1));
   CHECK(effect_count==1 && effect_id==((c&1)?158:157));
   for(i=0;i<1000 && PortRetailAi_DiveViewPending();++i){
    CHECK(port_map_camera_draw_current(pixels)==0);memcpy(before,pixels,sizeof(pixels));
    CHECK(PortRetailAi_DiveViewDraw(pixels)==0);
    if(memcmp(before,pixels,sizeof(pixels)))++changed;
   }
   CHECK(i==durations[c] && changed>0 && !runtime.failed);
   printf("PASS: %s %s original script completes in %u draws (%u visible)\n",c<2?"Sub":"Stealth",(c&1)?"emerge":"hide",i,changed);
  }
  /* Exercise the actual action queue boundary, not only the renderer API. */
  {
   UnitAction dive={0};MapUnit *sub=&MAP_STATE->units[1];unsigned frames=0;
   PortRetailAi_ResetPlayback();*sub=(MapUnit){.type=UNIT_SUB,.x=2,.y=2,.hp=100,.fuel=60,.ammo=6};
   dive.action=AI_ACTION_HIDE;dive.unitIndex=1;dive.x=dive.fromX=2;dive.y=dive.fromY=2;dive.fuelLeft=60;dive.rngState=6789;
   memset(dive.packed,0x44,sizeof(dive.packed));Map_RebuildUnitTiles();
   for(i=0;i<1000;++i){
    port_battle_input_ai(0);port_camera_follow(0);result=PortRetailAi_PlayAction(&dive,&resume);
    if(PortRetailAi_DiveViewPending()){CHECK(result==PORT_RETAIL_AI_WAIT);++frames;}
    CHECK(port_map_camera_draw_current(pixels)==0);CHECK(PortRetailAi_DiveViewDraw(pixels)==0);
    if(result!=PORT_RETAIL_AI_WAIT)break;
   }
   CHECK(result==PORT_RETAIL_AI_DONE && frames==44 && !runtime.failed);
   CHECK((sub->flags&(MAP_UNIT_DIVED|MAP_UNIT_WAITED))==(MAP_UNIT_DIVED|MAP_UNIT_WAITED));
   CHECK(sub->fuel==60 && gRngState==6789);
   puts("PASS: dive action retains queue ownership until source FREE command");
  }
  effect_count=0;MAP_STATE->players[1].visionGrids=0;
  MAP_STATE->mapTiles->unk_2338[MAP_TILE_INDEX(2,2)]=0;
  CHECK(PortRetailAi_DiveViewStart(UNIT_SUB,0));
  CHECK(!PortRetailAi_DiveViewPending() && effect_count==0);
  MAP_STATE->players[1].visionGrids=2;MAP_STATE->actingUnitDestX=16;
  CHECK(PortRetailAi_DiveViewStart(UNIT_SUB,0));
  CHECK(!PortRetailAi_DiveViewPending() && effect_count==0);
  port_audio_set_sink(NULL);
 }
 {
  static u32 pixels[256*192],before[256*192];unsigned c,i,changed,waited;
  CHECK(PortRetailAi_CaptureViewInit());
  for(c=0;c<10;++c){
   UnitAction capture={0};MapUnit *u=&MAP_STATE->units[1];unsigned terrain=c==2?TERRAIN_BASE:c==3?TERRAIN_HQ:TERRAIN_CITY,owner=c==2 || c==3?2:0,at=MAP_TILE_INDEX(2,2);
   PortRetailAi_ResetPlayback();memset(MAP_STATE->units,0,sizeof(*MAP_STATE->units)*MAP_UNIT_COUNT);
   MAP_STATE->currentPlayer=1;CurrentPlayer_SyncState();
   MAP_STATE->players[1].controller=PLAYER_CONTROLLER_AI;MAP_STATE->players[2].controller=PLAYER_CONTROLLER_HUMAN;MAP_STATE->players[1].visionGrids=c==4?0:2;
   MAP_STATE->players[1].armyStyle=c>=6?c-4:1;
   MAP_STATE->players[1].unitCount=1;MAP_STATE->players[2].unitCount=0;
   MAP_STATE->unk_1c4->weather=c==4?WEATHER_RAIN:WEATHER_CLEAR;MAP_STATE->unk_1c4->fog=0;
   MAP_STATE->visualMode=c==5?VISUAL_NONE:VISUAL_A;
   for(i=0;i<16*15;++i){MAP_STATE->mapTiles->tiles[i]=TERRAIN_PLAIN;MAP_STATE->mapTiles->mapCells[i]=4;}
   MAP_STATE->mapTiles->tiles[at]=MAP_TILE(terrain,owner);
   MAP_STATE->mapTiles->mapCells[at]=(terrain==TERRAIN_HQ?0x1c0:terrain==TERRAIN_BASE?0x1c1:0x1c2)+owner*5;
   MAP_STATE->mapTiles->unk_2338[at]=c==4?0:1;
   *u=(MapUnit){.type=UNIT_INFANTRY,.x=2,.y=2,.hp=100,.fuel=99,.captureProgress=c==1 || c==3 || c==5?10:0};
   size_t task_baseline=port_task_active(&runtime);
   capture.action=AI_ACTION_CAPTURE;capture.unitIndex=1;capture.x=capture.fromX=2;capture.y=capture.fromY=2;capture.fuelLeft=99;capture.rngState=4567;
   memset(capture.packed,0x44,sizeof(capture.packed));Map_RebuildUnitTiles();changed=waited=0;
   for(i=0;i<1000;++i){
    port_battle_input_ai(0);port_camera_follow(0);result=PortRetailAi_PlayAction(&capture,&resume);
    if(PortRetailAi_CaptureViewPending()){CHECK(result==PORT_RETAIL_AI_WAIT);++waited;}
    CHECK(port_map_camera_draw_current(pixels)==0);memcpy(before,pixels,sizeof(pixels));
    CHECK(PortRetailAi_CaptureViewDraw(pixels)==0);
    if(memcmp(before,pixels,sizeof(pixels)))++changed;
    if(c==0 && waited==30)dump_view("capture-partial",pixels);
    if(c==1 && waited==125)dump_view("capture-complete",pixels);
    if(result!=PORT_RETAIL_AI_WAIT)break;
   }
   if(runtime.failed)fprintf(stderr,"capture case %u fault %s\n",c,runtime.failed_callback);
   CHECK(result==PORT_RETAIL_AI_DONE && !runtime.failed && !PortRetailAi_CaptureViewPending() && MAP_STATE->menuDepth==0 && port_task_active(&runtime)==task_baseline);
   CHECK(u->captureProgress==((c==1 || c==3 || c==5)?0:10));
   CHECK(MAP_TILE_OWNER(MAP_STATE->mapTiles->tiles[at])==((c==1 || c==3 || c==5)?1:owner));
   CHECK((u->flags&MAP_UNIT_WAITED) && u->fuel==99 && gRngState==4567);
   if(c<4 || c>=6)CHECK(changed>0 && waited>0);else CHECK(changed==0 && waited==0);
   printf("PASS: capture case %u owns original tasks for %u frames (%u visible)\n",c,waited,changed);
  }
  {size_t tasks=port_task_active(&runtime);PortCapture_StartDisplay(2,2,0,10,1);
   for(unsigned n=0;n<12;++n)CHECK(PortRetailAi_CaptureViewDraw(pixels)==0);
   CHECK(PortRetailAi_CaptureViewPending());PortRetailAi_CaptureViewReset();
   CHECK(port_task_active(&runtime)==tasks && !MAP_STATE->menuDepth && !PortRetailAi_CaptureViewPending());
  }
  MAP_STATE->visualMode=VISUAL_A;
 }
 {
  static u32 pixels[256*192];unsigned c,i,animation_frames,peak;
  for(c=0;c<15;++c){
   UnitAction unload={0};MapUnit *u=&MAP_STATE->units[1];
   PortRetailAi_ResetPlayback();memset(MAP_STATE->units,0,sizeof(*MAP_STATE->units)*MAP_UNIT_COUNT);
   MAP_STATE->currentPlayer=1;MAP_STATE->players[1].controller=PLAYER_CONTROLLER_AI;MAP_STATE->players[2].controller=PLAYER_CONTROLLER_HUMAN;
   CurrentPlayer_SyncState();MAP_STATE->players[1].unitCount=3;MAP_STATE->players[2].unitCount=0;
   MAP_STATE->visualMode=c==1?VISUAL_NONE:VISUAL_A;
   MAP_STATE->unk_1c4->weather=c==5?WEATHER_RAIN:WEATHER_CLEAR;MAP_STATE->unk_1c4->fog=0;
   for(i=0;i<16*15;++i){MAP_STATE->mapTiles->tiles[i]=TERRAIN_PLAIN;MAP_STATE->mapTiles->mapCells[i]=4;}
   MAP_STATE->mapTiles->tiles[MAP_TILE_INDEX(4,4)]=MAP_TILE(TERRAIN_PORT,1);MAP_STATE->mapTiles->mapCells[MAP_TILE_INDEX(4,4)]=0x1c9;
   *u=(MapUnit){.type=UNIT_LANDER,.x=4,.y=4,.hp=100,.fuel=99,.flags=MAP_UNIT_CARRYING,.cargo={2,3}};
   MAP_STATE->units[2]=(MapUnit){.type=UNIT_INFANTRY,.x=4,.y=4,.hp=100,.fuel=99,.flags=MAP_UNIT_CARRIED|MAP_UNIT_WAITED|MAP_UNIT_SELECTED};
   MAP_STATE->units[3]=(MapUnit){.type=UNIT_TANK,.x=4,.y=4,.hp=100,.fuel=99,.ammo=9,.flags=MAP_UNIT_CARRIED|MAP_UNIT_WAITED|MAP_UNIT_SELECTED};
   MAP_STATE->players[1].armyStyle=c==11?5:c==12?3:c==13?4:c==14?2:1;
   if(c==6 || c==12){u->type=UNIT_T_COPTER;u->cargo[1]=0;MAP_STATE->units[3].type=0;}
   if(c==7){u->type=UNIT_CARRIER;MAP_STATE->units[2].type=UNIT_FIGHTER;MAP_STATE->units[3].type=UNIT_BOMBER;}
   if(c==8 || c==13){u->type=UNIT_CRUISER;MAP_STATE->units[2].type=UNIT_B_COPTER;MAP_STATE->units[3].type=UNIT_T_COPTER;}
   if(c==9){u->type=UNIT_APC;u->cargo[1]=0;MAP_STATE->units[2].type=UNIT_MECH;MAP_STATE->units[3].type=0;}
   if(c==10){MAP_STATE->units[2].type=UNIT_MEGATANK;MAP_STATE->units[3].type=UNIT_RECON;}
   unload.action=AI_ACTION_UNLOAD;unload.unitIndex=1;unload.x=unload.fromX=4;unload.y=unload.fromY=4;unload.fuelLeft=99;unload.rngState=8910;
   unload.target=c==2 || c==4?5:1;unload.unk_07=c==3 || c==6 || c==9 || c==12?0:c==4?5:2;
   memset(unload.packed,0x44,sizeof(unload.packed));Map_RebuildUnitTiles();animation_frames=peak=0;
   for(i=0;i<1000;++i){
    unsigned poses=0,type,owner,direction,clock;int x,y;
    port_battle_input_ai(0);port_camera_follow(0);result=PortRetailAi_PlayAction(&unload,&resume);
    if(PortRetailAi_CargoPending()){CHECK(result==PORT_RETAIL_AI_WAIT);++animation_frames;}
    PortRetailAi_CargoTick();
    for(unsigned k=0;k<2;++k)if(PortRetailAi_CargoPose(k,&type,&owner,&x,&y,&direction,&clock))++poses;
    if(poses>peak)peak=poses;
    CHECK(port_map_camera_draw_current(pixels)==0);CHECK(PortRetailAi_HeldDraw(pixels)==0);
    if(c==0 && animation_frames==5)dump_view("unload-two",pixels);
    if(c==2 && animation_frames==25)dump_view("unload-blocked",pixels);
    if(result!=PORT_RETAIL_AI_WAIT)break;
   }
   if(runtime.failed)fprintf(stderr,"unload %u fault %s\n",c,runtime.failed_callback);
   CHECK(result==PORT_RETAIL_AI_DONE && !runtime.failed && !PortRetailAi_CargoPending() && !PortRetailAi_HeldPending() && !MAP_STATE->menuDepth && !MAP_STATE->unk_0a);
   CHECK((u->flags&MAP_UNIT_WAITED) && u->fuel==99 && gRngState==8910);
   if(c==0 || c==1 || c==5 || c==7 || c==8 || c==10 || c==11 || c==13 || c==14){CHECK(!u->cargo[0] && !u->cargo[1]);CHECK(MAP_STATE->units[2].x==4 && MAP_STATE->units[2].y==3);CHECK(MAP_STATE->units[3].x==5 && MAP_STATE->units[3].y==4);CHECK(animation_frames==(c==1?6:10));}
   if(c==2){CHECK(u->cargo[0]==2 && !u->cargo[1] && (MAP_STATE->units[2].flags&MAP_UNIT_CARRIED));CHECK(animation_frames>60);}
   if(c==3){CHECK(u->cargo[0]==3 && !u->cargo[1] && (MAP_STATE->units[3].flags&MAP_UNIT_CARRIED));}
   if(c==4){CHECK(u->cargo[0]==2 && u->cargo[1]==3 && animation_frames>60);}
   if(c==6 || c==9 || c==12){CHECK(!u->cargo[0] && !u->cargo[1] && MAP_STATE->units[2].x==4 && MAP_STATE->units[2].y==3 && animation_frames==10);}
   CHECK(peak==(c==5?0:c==3 || c==6 || c==9 || c==12?1:2));
   printf("PASS: unload case %u retains queue for %u animation frames (%u visible actors)\n",c,animation_frames,peak);
  }
  {UnitAction a={.unitIndex=1,.target=1,.unk_07=2};unsigned t,o,d,k;int x,y;
   MAP_STATE->actingUnit=&MAP_STATE->units[1];MAP_STATE->actingUnit->cargo[0]=2;MAP_STATE->actingUnit->cargo[1]=3;
   MAP_STATE->units[2].flags|=MAP_UNIT_CARRIED;MAP_STATE->units[3].flags|=MAP_UNIT_CARRIED;
   CHECK(PortRetailAi_CargoStart(&a));PortRetailAi_CargoTick();PortRetailAi_CargoReset();
   CHECK(!PortRetailAi_CargoPose(0,&t,&o,&x,&y,&d,&k) && !PortRetailAi_CargoPending() && !PortRetailAi_HeldPending() && !MAP_STATE->unk_0a && !MAP_STATE->menuDepth);
  }
  CHECK(!(PortRetailAi_MissingFeatures()&(PORT_AI_MISSING_CAPTURE|PORT_AI_MISSING_UNLOAD|PORT_AI_MISSING_DIVE|PORT_AI_MISSING_SERVICE)));
  MAP_STATE->visualMode=VISUAL_A;
 }
 {
  /* Execute complete original phase/queue passes. The end callback observes
   * planner completion only; it deliberately does not certify turn weather,
   * production, capture or effects absent from this no-property scenario. */
  PortRetailAiServices engine={decision_busy,play_fixture_action,finish_fixture_turn,port_task_fault};
  unsigned profile,condition,tick,k;
  for(profile=0;profile<4;++profile)for(condition=0;condition<6;++condition){
   PortRetailAi_ResetPlayback();
   memset(MAP_STATE->units,0,sizeof(*MAP_STATE->units)*MAP_UNIT_COUNT);
   MAP_STATE->units[1]=(MapUnit){.type=UNIT_TANK,.x=1,.y=2,.hp=100,.fuel=99,.ammo=9};
   MAP_STATE->units[2]=(MapUnit){.type=UNIT_INFANTRY,.x=1,.y=4,.hp=100,.fuel=99};
   MAP_STATE->units[65]=(MapUnit){.type=UNIT_INFANTRY,.x=3,.y=2,.hp=100,.fuel=99};
   MAP_STATE->units[66]=(MapUnit){.type=UNIT_TANK,.x=6,.y=4,.hp=100,.fuel=99,.ammo=9};
   port_camera_reset();MAP_STATE->unk_1c4->scrollX=MAP_STATE->unk_1c4->scrollY=MAP_STATE->unk_1c4->scrollFlags=0;MAP_STATE->cursorX=1;MAP_STATE->cursorY=2;
   MAP_STATE->players[1].unk_34=MAP_STATE->players[2].unk_34=0;
   MAP_STATE->currentPlayer=1;MAP_STATE->day=1;
   MAP_STATE->players[1].controller=PLAYER_CONTROLLER_AI;MAP_STATE->players[2].controller=PLAYER_CONTROLLER_HUMAN;
   MAP_STATE->players[1].aiBehaviour=profile;
   MAP_STATE->players[1].funds=MAP_STATE->players[2].funds=0;
   MAP_STATE->players[1].unitCount=MAP_STATE->players[2].unitCount=2;
   MAP_STATE->players[1].visionGrids=MAP_STATE->players[2].visionGrids=2;
   MAP_STATE->unk_1c4->weather=condition>=4?WEATHER_CLEAR:condition;
   MAP_STATE->unk_1c4->fog=condition==4;
   for(k=0;k<16*15;++k){MAP_STATE->mapTiles->tiles[k]=TERRAIN_PLAIN;MAP_STATE->mapTiles->mapCells[k]=4;MAP_STATE->mapTiles->unk_2338[k]=1;}
   if(condition==5){
    unsigned x,y;
    MAP_STATE->players[1].funds=90000;
    for(y=0;y<9;++y)for(x=8;x<16;++x)MAP_STATE->mapTiles->tiles[MAP_TILE_INDEX(x,y)]=TERRAIN_SEA;
    MAP_STATE->mapTiles->tiles[MAP_TILE_INDEX(2,0)]=TERRAIN_BASE|(1<<5);
    MAP_STATE->mapTiles->tiles[MAP_TILE_INDEX(5,0)]=TERRAIN_AIRPORT|(1<<5);
    MAP_STATE->mapTiles->tiles[MAP_TILE_INDEX(8,0)]=TERRAIN_PORT|(1<<5);
    MAP_STATE->units[65].type=UNIT_FIGHTER;
    MAP_STATE->units[66].type=UNIT_BATTLESHIP;MAP_STATE->units[66].x=12;MAP_STATE->units[66].y=4;
   }
   CHECK(port_co_set_pair(1,CO_JAKE,0));CHECK(port_co_set_pair(2,CO_JAKE,0));
   CurrentPlayer_SyncState();Map_RebuildUnitTiles();Rng_SetState(1234);completed_turns=completed_actions=0;
   CHECK(PortRetailAi_Bind(&engine));CHECK(PortRetailAi_BeginMap());
   for(tick=0;tick<30000 && !completed_turns && !runtime.failed;++tick){port_battle_input_ai(0);port_camera_follow(0);PortRetailAi_Tick();}
   if(runtime.failed)fprintf(stderr,"profile %u condition %u fault: %s\n",profile,condition,runtime.failed_callback);
   if(tick>=30000)fprintf(stderr,"CPU timeout: profile=%u condition=%u state=%u phase=%u actionStep=%u pending=%u action=%u buildStep=%u step=%u camera=%d scrollFlags=%u menuDepth=%u unk0a=%u actions=%u\n",profile,condition,gAiTurnState->state,gAiTurnState->phase,gAiTurnState->actionStep,gUnitAction.pending,gUnitAction.action,data_021619c0->buildStep,data_021619c0->step,port_camera_busy(),MAP_STATE->unk_1c4->scrollFlags,MAP_STATE->menuDepth,MAP_STATE->unk_0a,completed_actions);
   CHECK(!runtime.failed && completed_turns==1 && (completed_actions>0 || condition==5) && tick<30000);
   if(condition==5){
    unsigned bought=0;int spent=0;
    for(k=3;k<=MAP_UNITS_MAX;++k)if(MAP_STATE->units[k].type){
     MapUnit *u=&MAP_STATE->units[k];unsigned terrain=MAP_TILE_TERRAIN(MAP_STATE->mapTiles->tiles[MAP_TILE_INDEX(u->x,u->y)]),group=Ov000_gUnitStats[u->type].moveGroup;
     CHECK(u->flags&MAP_UNIT_WAITED);
     CHECK((terrain==TERRAIN_BASE && (group&(MOVE_GROUP_FOOT|MOVE_GROUP_TIRES|MOVE_GROUP_TREAD))) || (terrain==TERRAIN_AIRPORT && (group&MOVE_GROUP_AIR)) || (terrain==TERRAIN_PORT && (group&MOVE_GROUP_SEA)));
     spent+=Unit_GetValuePerHp(1,u->type)*10;++bought;
     printf("Observed retail production: profile %u type %u at (%u,%u)\n",profile,u->type,u->x,u->y);
    }
    if(!bought)fprintf(stderr,"No buys: sites=%u domains=%u funds=%d ownerbits=%u\n",data_021619c0->recordCount,gAiTurnState->domainsOwn,MAP_STATE->players[1].funds,MAP_STATE->unk_04);
    CHECK(bought>0 && MAP_STATE->players[1].funds==90000-spent);
   }
   printf("PASS: CPU profile %u condition %u completes phase/queue pass: %u ticks, %u actions\n",profile,condition,tick,completed_actions);
  }
 }
 printf("PASS: original supply/repair callbacks, serialized popups, one repair charge, waited actor, RNG preserved (%u frames)\n",frame);
 return 0;
}
