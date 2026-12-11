#include "native_data.h"
#include "native_presentation.h"
/* Direct-map preparation only; no substitute gameplay or rendering loop. */
#include "task_runtime.h"
#include "battle_state.h"
#include "campaign_battle.h"
#include "design_terrain.h"
#include "two_front.h"
#include "battle_actions.h"
#include "game/map_header.h"
#include "game/terrain.h"
#include "game/map_object.h"
#include "game/battle_save.h"
#include "day_banner.h"
#include "corner_panel.h"
#include "match_state.h"
#include "native_memory.h"
#include "host_files.h"
#include "game/map_data.h"
#include "game/save_progress.h"
#include "game/screen_other_map.h"
void Screen_SetCurrentBoth(void *state);
#include "game/camera_pan.h"
#include "game/Unk_02290118.h"
#include "native_map_data.h"
#include <stddef.h>
#include <string.h>
Unk_02290118 data_02290118;
Camera data_022a7d5c;
int gCameraPresetIndex;
MapData *data_0229eadc;
void Game_ResetSettings(void);
void VersusTask_SetDefaultRules(void);
void TileCodeTable_Load(void);
void Map_LoadIntoState(int id);
void Map_LoadPredeployedUnits(void);
void Map_LoadHeaderSetup(int mapId);
void Map_SetCoSelectPhase(u8 value);
void SetupMapRules(void);
void PortNative_ValidateMapData(void) {
  unsigned i, count;
  if (!data_0229eadc || !data_0229eadc->width || !data_0229eadc->height ||
      data_0229eadc->height>40 ||
      (count=data_0229eadc->width*data_0229eadc->height)>0x508) {
    port_task_fault("invalid native map dimensions"); return;
  }
  for(i=0;i<count;++i) if(data_0229eadc->tileCodes[i]>=MAP_TILE_CODE_COUNT) {
    port_task_fault("invalid native map tile code"); return;
  }
}
static int design_battle;

int port_battle_is_design(void){return design_battle;}

static void design_rebuild_sites(void)
{
 void func_020c4448(void);
 memset(MAP_STATE->objects,0,sizeof(MAP_STATE->objects));
 memset(MAP_STATE->tileHp,0,sizeof(MAP_STATE->tileHp));
 MAP_STATE->unk_6088=MAP_STATE->unk_6088Buf;
 func_020c4448();
 design_battle=1;
}

int port_battle_apply_design_cells(const u16 *codes,const u8 *tiles,
                                  unsigned width,unsigned height)
{
 if(!width || !height || width>40 || height>40 || width*height>0x508)return 0;
 for(unsigned cell=0;cell<width*height;++cell)
  if(codes[cell]>=MAP_TILE_CODE_COUNT || MAP_TILE_OWNER(tiles[cell])>=ARMY_SLOT_COUNT)return 0;
 MAP_STATE->unk_1c4->mapWidth=width;
 MAP_STATE->unk_1c4->mapHeight=height;
 void Map_BuildRowStarts(void);
 Map_BuildRowStarts();
 memcpy(MAP_STATE->mapTiles->mapCells,codes,width*height*sizeof(*codes));
 memcpy(MAP_STATE->mapTiles->tiles,tiles,width*height*sizeof(*tiles));
 design_rebuild_sites();
 return 1;
}

int port_battle_apply_design_terrain(const u8 *tiles,const unsigned *terrain,
                                     unsigned terrain_count,unsigned width,unsigned height)
{
 u16 codes[32];
 void Map_BuildRowStarts(void);
 if(!terrain_count || terrain_count>32 || !width || !height || width>40 ||
    height>40 || width*height>0x508)return 0;
 for(unsigned cell=0;cell<width*height;++cell)
  if(tiles[cell]>=terrain_count)return 0;
 for(unsigned index=0;index<terrain_count;++index){
  unsigned code=terrain[index]==TERRAIN_SEA?PORT_DESIGN_SEA_CELL:0;
  while(code<MAP_TILE_CODE_COUNT && MAP_STATE->tileCodeTerrain[code]!=terrain[index])++code;
  if(code==MAP_TILE_CODE_COUNT)return 0;
  codes[index]=(u16)code;
 }
 MAP_STATE->unk_1c4->mapWidth=width;
 MAP_STATE->unk_1c4->mapHeight=height;
 for(unsigned cell=0;cell<width*height;++cell){
  MAP_STATE->mapTiles->mapCells[cell]=codes[tiles[cell]];
  MAP_STATE->mapTiles->tiles[cell]=terrain[tiles[cell]];
 }
 Map_BuildRowStarts();
 port_design_refit_map();
 design_rebuild_sites();
 return 1;
}

static int prepare_map(unsigned map_id,int hard_campaign) {
  design_battle=0;
  if(!port_battle_map_supported(map_id)) { port_task_fault("direct battle supports unsupported native Versus map ID"); return -1; }
  if(!port_native_maps_load() || !port_native_presentation_load()){
    port_task_fault("original map or presentation data are missing or invalid");
    return -1;
  }
  if((Ov000_gMapHeaders[map_id].mapCase==MAP_CASE_CAMPAIGN || Ov000_gMapHeaders[map_id].mapCase==MAP_CASE_SURVIVAL) && !port_native_campaign_load()){
    port_task_fault("original campaign event data is missing or invalid");
    return -1;
  }
  data_027c0284=0;
  Screen_SetCurrentBoth(data_027c0288.unk_00);
  port_two_front_reset();
  port_day_banner_reset();port_corner_panel_reset();port_match_reset();
  port_memory_reset();
  port_native_register_map_tiles();
  Game_ResetSettings();
  Map_SetCoSelectPhase(0);
  VersusTask_SetDefaultRules();
  MAP_STATE->twoMaps=0;
  MAP_STATE->secondMapId=0;
  MAP_STATE->unk_1c4->mapId=(u16)map_id;
  /* The original tile-code loader tests campaign mode before selecting the
   * Grand Bolt's dedicated terrain table. */
  if (hard_campaign || map_id == MAP_MEANS_TO_AN_END)
    MAP_STATE->gameMode = GAME_MODE_CAMPAIGN;
  data_02290118.hardMode=hard_campaign;
  TileCodeTable_Load();
  Map_LoadIntoState((int)map_id);
  data_0229eadc=NULL; /* Original Map_LoadIntoState frees the temporary buffer. */
  return MAP_STATE->unk_1c4->mapWidth && MAP_STATE->unk_1c4->mapHeight?0:-1;
}
int port_battle_prepare(unsigned map_id)
{
  return prepare_map(map_id,0);
}

/* Use the original two screen contexts; never reset the heap between loads.
 * Rule/CO setup and turn activation remain separate from roster loading.
 * Live activation remains guarded by the turn, AI and result services. */
unsigned port_battle_campaign_second_map(unsigned map) {
  if(!port_battle_map_supported(map) || Ov000_gMapHeaders[map].mapCase!=MAP_CASE_CAMPAIGN)return 0;
  unsigned second=Ov000_gMapHeaders[map].variantMapIds[0];
  return port_battle_map_supported(second)?second:0;
}
int port_battle_versus_ds_map(unsigned map) {
  if(!port_battle_map_supported(map))return 0;
  unsigned category=Ov000_gMapHeaders[map].mapCase;
  return ((category>=MAP_CASE_VERSUS_FIRST && category<=MAP_CASE_VERSUS_LAST) || category==MAP_CASE_DESIGN) && port_battle_map_players(map)==2;
}
static void prepare_deployment(int hard_campaign)
{
  memset(MAP_STATE->units,0,MAP_UNIT_COUNT*sizeof(*MAP_STATE->units));
  memset(MAP_STATE->players,0,ARMY_SLOT_COUNT*sizeof(*MAP_STATE->players));
  if(hard_campaign){
    SetupMapRules();
    Map_LoadHeaderSetup(MAP_STATE->unk_1c4->mapId);
  }
  Map_SetCoSelectPhase(hard_campaign);
  port_battle_no_co_init();
  Map_LoadPredeployedUnits();
}

static int prepare_two_maps(unsigned main_map,unsigned second_map,int hard_campaign) {
  Unk_02080440 *saved=data_027c027c;
  Unk_027c0280 *saved_gfx=data_027c0280;
  unsigned i,saved_index=(unsigned)data_027c0284;
  if (!main_map || !second_map ||
      !port_battle_map_supported(main_map) || !port_battle_map_supported(second_map) ||
      port_battle_map_players(main_map)!=2 || port_battle_map_players(second_map)!=2) return -1;
  Screen_SetCurrentBoth(data_027c0288.unk_00);
  if(prepare_map(main_map,hard_campaign)) goto failed;
  Screen_SetCurrentBoth(data_027c0288.unk_04);
  /* Reset only this front's rules; Game_ResetSettings would reset main state. */
  { void MapRules_SetDefaults(void); MapRules_SetDefaults(); }
  if(hard_campaign)MAP_STATE->gameMode=GAME_MODE_CAMPAIGN;
  MAP_STATE->unk_1c4->mapId=(u16)second_map;
  TileCodeTable_Load();
  Map_LoadIntoState((int)second_map);
  data_0229eadc=NULL;
  if(!MAP_STATE->unk_1c4->mapWidth || !MAP_STATE->unk_1c4->mapHeight) goto failed;
  for(i=0;i<2;++i){
    Screen_SetCurrentBoth((&data_027c0288.unk_00)[i]);
    prepare_deployment(hard_campaign);
    MAP_STATE->unk_1c4->mapId=(u16)(i?second_map:main_map);
    MAP_STATE->secondMapId=(u16)(i?main_map:second_map);
    MAP_STATE->twoMaps=1;
    MAP_STATE->unk_1c4->unk_30=0;
  }
  data_027c0284=(int)saved_index;
  Screen_SetCurrent(saved);Screen_SetCurrentGfx(saved_gfx);
  return 0;
failed:
  data_027c0284=(int)saved_index;
  Screen_SetCurrent(saved);Screen_SetCurrentGfx(saved_gfx);
  return -1;
}
int port_battle_prepare_two_maps(unsigned main_map,unsigned second_map)
{
  return prepare_two_maps(main_map,second_map,0);
}

/* Setup and save restore both need the original Hard tile data before
 * loading a deployment or applying retail tile deltas. */
int port_battle_prepare_hard_campaign(unsigned map_id)
{
  if(!port_battle_map_supported(map_id) ||
     Ov000_gMapHeaders[map_id].mapCase!=MAP_CASE_CAMPAIGN)return -1;
  unsigned second=port_battle_campaign_second_map(map_id);
  if(second)return prepare_two_maps(map_id,second,1);
  if(prepare_map(map_id,1))return -1;
  prepare_deployment(1);
  return 0;
}

/* Native adapter for DesignMap_UnpackRecord and Map_LoadCustomIntoState.
 * Spawn units later via Map_LoadPredeployedUnits, after player setup, just as
 * the host does for built-in maps (including either linked front). */
void Map_LoadCustomIntoState(int id)
{
 const DesignMapRecord *r=port_custom_map_record(id);
 if(!r){port_task_fault("custom map slot unavailable");return;}
 u8 tiles[600];unsigned count=r->width*r->height,sites=0;
 extern s8 Ov000_gUrbanTerrain[];
 for(unsigned cell=0;cell<count;++cell){
  unsigned tile=MAP_STATE->tileCodeTerrain[r->tileCodes[cell]];
  if(MAP_TILE_OWNER(tile)>r->playerCount){port_task_fault("invalid custom map owner");return;}
  tiles[cell]=tile;
  sites+=Ov000_gUrbanTerrain[MAP_TILE_TERRAIN(tile)] || MAP_TILE_TERRAIN(tile)==16;
 }
 if(sites>=MAP_SITE_COUNT){port_task_fault("too many custom map properties");return;}
 if(!port_battle_apply_design_cells(r->tileCodes,tiles,r->width,r->height)){
  port_task_fault("invalid custom map cells");return;
 }
 /* This is a normal Versus battle, not the editor's disposable Test Battle. */
 design_battle=0;
 MAP_STATE->unk_1c4->playerCount=r->playerCount;
 memset(MAP_STATE->unk_1c4->pad_00,0,sizeof MAP_STATE->unk_1c4->pad_00);
 memcpy(MAP_STATE->unk_1c4->pad_00,r->name,sizeof r->name);
 void Camera_ResetToPreset0(void *);
 Camera_ResetToPreset0(&data_022a7d5c);
 MAP_STATE->unk_1c4->scrollX=MAP_STATE->unk_1c4->scrollY=0;
 MAP_STATE->unk_1c4->unk_22=MAP_STATE->unk_1c4->unk_24=0;
 MAP_STATE->unk_1c4->unk_26=MAP_STATE->unk_1c4->unk_28=0;
 MAP_STATE->unk_1c4->scrollFlags=0;
 for(unsigned p=1;p<ARMY_SLOT_COUNT;++p){
  MAP_STATE->army[p]=p<=r->playerCount?r->armyColours[p]:p;
  if(p>r->playerCount)MAP_STATE->slotControllers[p]=PLAYER_CONTROLLER_NONE;
 }
}

/* War Room keeps its own header rules and CO picks. The linked maps use
 * the same two-front lifecycle as Versus but each CO commands one front. */
#include "co_state.h"
#include "turn_state.h"
#include "game/play_records.h"
#include "game/unlocks.h"
#include "game/co_data.h"
#include "campaign_skills.h"
#include "game/battle_save.h"
#include "retail_save.h"
#include "battle_save.h"
#include "game/Unk_022a7a9c.h"
#include "game/Unk_022a7b80.h"
extern Unk_022a7b80 data_022a7b80;
int Survival_GetModeBudget(int);
int Survival_GetMapId(int,int);
int Survival_GetMapCount(int);
int Survival_GetMapCost(int);
int Survival_GetRecordIndex(int,int);
u32 Survival_GetExperienceBonus(void);
void Survival_SaveRecord(void);
void Survival_AwardCoExperience(void);
u32 Survival_GetTimeLeft(void);
BOOL Survival_IsBudgetSpent(void);
void Survival_LoadFunds(void);
void Survival_RecordMapResult(void);
void Counter_IncrementCapped(u32*);
static int survival_session,survival_waiting;
static PortSurvivalSummary survival_summary;
const PortSurvivalSummary *port_survival_summary(void){return &survival_summary;}
static PlayRecords survival_original_records;
static SaveGameFlagsMid survival_original_flags;
extern u8 gGameFlagsLow[GAME_FLAGS_LOW_SIZE];
static u8 survival_original_low[GAME_FLAGS_LOW_SIZE];
static Unk_022a7b80 survival_original_run;
int port_survival_active(void){return survival_session;}
unsigned port_survival_course_mode(void){return data_022a7b80.mode;}
unsigned port_survival_map_index(void){return data_022a7b80.mapIndex;}
unsigned port_survival_current_map(void){return survival_session?Survival_GetMapId(data_022a7b80.mode,data_022a7b80.mapIndex):0;}
static void survival_snapshot_progress(void){
 survival_original_records=gPlayRecords;survival_original_run=data_022a7b80;
 survival_original_flags=gGameFlagsMid;memcpy(survival_original_low,gGameFlagsLow,sizeof(survival_original_low));
}
void port_survival_saved(void){if(survival_session)survival_snapshot_progress();}
static int survival_read_checkpoint(Unk_022a7b80 *run){
 int battle=0;
 if(!port_survival_progress_read(run,&battle) || run->mode>=6 || !run->coIds[0] ||
    run->coIds[0]>=CO_COUNT || run->coIds[1]>=CO_COUNT || run->coIds[0]==run->coIds[1] ||
    run->budget!=Survival_GetModeBudget(run->mode) || run->budgetLeft<=0 || run->budgetLeft>run->budget ||
    run->points<0 || run->points>9999 || run->mapIndex==255 ||
    (run->mode<3 && run->mapIndex>=Survival_GetMapCount(run->mode)))return 0;
 if(battle && port_battle_save_map_for(PORT_SUSPEND_SURVIVAL)!=(unsigned)Survival_GetMapId(run->mode,run->mapIndex))return 0;
 return battle?2:1;
}
int port_survival_can_resume(void){Unk_022a7b80 run;return survival_read_checkpoint(&run);}
int port_survival_resume(void){
 Unk_022a7b80 run;int kind=survival_read_checkpoint(&run);
 if(!kind || survival_session)return 0;
 survival_snapshot_progress();data_022a7b80=run;survival_session=1;survival_waiting=kind==1;
 return kind;
}
int port_survival_save_battle(const BattleSaveRecord *battle){
 if(!survival_session || survival_waiting || MAP_STATE->gameMode!=GAME_MODE_SURVIVAL)return 0;
 Unk_022a7b80 before=data_022a7b80;
 data_022a7b80.coIds[0]=MAP_STATE->players[1].front.id&CO_ID_MASK;
 data_022a7b80.coIds[1]=MAP_STATE->players[1].back.id&CO_ID_MASK;
 if(!port_survival_progress_commit(battle,1)){data_022a7b80=before;return 0;}
 port_survival_saved();return 1;
}
int port_survival_start(unsigned mode){
 static const unsigned unlock[]={47,49,48};
 if(mode>=6 || survival_session || (mode>=3 && !GameFlag_IsSet(unlock[mode%3])))return 0;
 survival_snapshot_progress();
 memset(&data_022a7b80,0,sizeof(data_022a7b80));
 data_022a7b80.mode=mode;data_022a7b80.budget=data_022a7b80.budgetLeft=Survival_GetModeBudget(mode);
 data_022a7b80.coIds[0]=CO_JAKE;survival_session=1;survival_waiting=1;return 1;
}
void port_survival_abandon(void){
 if(survival_session){gPlayRecords=survival_original_records;data_022a7b80=survival_original_run;
  gGameFlagsMid=survival_original_flags;memcpy(gGameFlagsLow,survival_original_low,sizeof(survival_original_low));
  port_campaign_reset();}
 survival_session=survival_waiting=0;
}
unsigned port_survival_remaining(void){
 if(!survival_session)return 0;
 if(survival_waiting || MAP_STATE->gameMode!=GAME_MODE_SURVIVAL || MAP_STATE->coSelectPhase || port_match_finished())return data_022a7b80.budgetLeft;
 if(data_022a7b80.mode%3==0)return Survival_GetTimeLeft();
 if(data_022a7b80.mode%3==1)return MAP_STATE->players[1].funds>0?(unsigned)MAP_STATE->players[1].funds:0;
 unsigned cost=Survival_GetMapCost(data_022a7b80.mode);return cost<(unsigned)data_022a7b80.budgetLeft?data_022a7b80.budgetLeft-cost:0;
}
void port_survival_tick(void){
 if(survival_session && MAP_STATE->gameMode==GAME_MODE_SURVIVAL && !MAP_STATE->coSelectPhase && MAP_STATE->day && MAP_STATE->currentPlayer==1 && !MAP_STATE->unk_5b && !port_campaign_busy() && !port_match_finished())Counter_IncrementCapped(&MAP_STATE->players[1].playTimeFrames);
}
int port_survival_budget_spent(void){return survival_session && MAP_STATE->gameMode==GAME_MODE_SURVIVAL && !MAP_STATE->coSelectPhase && MAP_STATE->day && MAP_STATE->currentPlayer==1 && Survival_IsBudgetSpent();}
int port_survival_prepare(void){
 unsigned map=port_survival_current_map();
 if(!survival_waiting || !map || !port_battle_map_supported(map) || Ov000_gMapHeaders[map].mapCase!=MAP_CASE_SURVIVAL || port_battle_prepare(map))return -1;
 const MapHeader *h=&Ov000_gMapHeaders[map];
 memset(MAP_STATE->players,0,ARMY_SLOT_COUNT*sizeof(*MAP_STATE->players));
 memset(MAP_STATE->units,0,MAP_UNIT_COUNT*sizeof(*MAP_STATE->units));
 MAP_STATE->gameMode=GAME_MODE_SURVIVAL;MAP_STATE->unk_59=0;
 SetupMapRules();Map_LoadHeaderSetup(map);port_battle_no_co_init();
 for(unsigned p=1;p<ARMY_SLOT_COUNT;++p){
  if(p>h->playerCount){MAP_STATE->players[p].controller=MAP_STATE->slotControllers[p]=PLAYER_CONTROLLER_NONE;continue;}
  if(p==1){if(!port_co_set_pair(1,data_022a7b80.coIds[0],data_022a7b80.coIds[1]))return -1;
   MAP_STATE->players[1].front.charge=data_022a7b80.powerCharge[0];MAP_STATE->players[1].back.charge=data_022a7b80.powerCharge[1];}
  else if(!port_co_set_pair(p,h->co[p][0],h->co[p][1]))return -1;
  MAP_STATE->players[p].aiBehaviour=AI_BEHAVIOUR_GENERAL;
 }
 Map_LoadPredeployedUnits();
 /* Retail Map_DrawSpecialTerrain registers the 4x4 decorative blocked
  * object at its anchor. It has no HP or attack target. Do not change
  * terrain cells or the shared battle rules. */
 void Map_AddBlockedObject(int,int,int,int);
 MapObject *Map_FindObjectCovering(int,int);
 memset(MAP_STATE->objects,0,BATTLE_SAVE_OBJECT_COUNT*sizeof(MapObject));
 unsigned objects=0;
 for(unsigned y=0;y<MAP_STATE->unk_1c4->mapHeight;++y)
  for(unsigned x=0;x<MAP_STATE->unk_1c4->mapWidth;++x)
   if(MAP_TILE_TERRAIN(MAP_TILE_AT(x,y))==TERRAIN_BLOCKED && !Map_FindObjectCovering(x,y)){
    if(objects>=BATTLE_SAVE_OBJECT_COUNT-1 || x<1 || y<2 ||
       x+BLOCKED_SIZE-1>MAP_STATE->unk_1c4->mapWidth || y+BLOCKED_SIZE-2>MAP_STATE->unk_1c4->mapHeight)return -1;
    Map_AddBlockedObject(x,y,BLOCKED_SIZE,BLOCKED_SIZE);++objects;
   }
 void Map_CountPlayerProperties(void);void CurrentPlayer_SyncState(void);
 Map_CountPlayerProperties();CurrentPlayer_SyncState();
 MAP_STATE->day=0;MAP_STATE->coSelectPhase=1;MAP_STATE->visualMode=gPlayRecords.visualMode;
 MAP_STATE->cursorX=MAP_STATE->players[1].hqX&0x7f;MAP_STATE->cursorY=MAP_STATE->players[1].hqY&0x7f;
 survival_waiting=0;return 0;
}
/* BattleRecord_SaveWin's Survival case, using the actual packed global
 * record instead of the DS-only overlapping symbol aliases. */
static void survival_record_win(void){
 unsigned mode=data_022a7b80.mode,i=Survival_GetRecordIndex(mode,data_022a7b80.mapIndex);
 if(i>=SURVIVAL_RECORD_COUNT)return;
 u32 words[3];memcpy(words,&gPlayRecords.survivalMaps[i],sizeof(words));
 const Player *p=&MAP_STATE->players[1];
 unsigned co=p->front.id&CO_ID_MASK,tag=p->back.id&CO_ID_MASK;
 if(mode%3==0){unsigned value=p->playTimeFrames/60;if(value>65535)return;
  if(((words[1]>>10)&31) && gPlayRecords.survivalBestTimes[i]<=value)return;
  gPlayRecords.survivalBestTimes[i]=value;words[1]=(words[1]&~(1023u<<10))|(co<<10)|(tag<<15);
 }else if(mode%3==1){unsigned value=p->unk_04;if(value>0xffffff)return;
  if((words[2]&31) && (words[0]&0xffffff)<=value)return;
  words[0]=(words[0]&0xff000000)|value;words[2]=(words[2]&~1023u)|co|(tag<<5);
 }else{unsigned value=MAP_STATE->day;if(value>1023)return;
  if(((words[1]>>20)&31) && (words[1]&1023)<=value)return;
  words[1]=(words[1]&~(1023u|(1023u<<20)))|value|(co<<20)|(tag<<25);
 }
 memcpy(&gPlayRecords.survivalMaps[i],words,sizeof(words));
}
int port_survival_finish(unsigned winner){
 if(!survival_session || survival_waiting || MAP_STATE->gameMode!=GAME_MODE_SURVIVAL || !port_match_finished())return 0;
 PlayRecords previous=gPlayRecords;SaveGameFlagsMid flags=gGameFlagsMid;Unk_022a7b80 run=data_022a7b80;
 void BattleScore_Compute(void);void PlayRecords_AddCoins(u32);BattleScore_Compute();
 unsigned mode=run.mode,won=winner==1;static const unsigned counters[]={0,2,1},unlock[]={44,46,45};
 if(won){survival_record_win();PlayRecords_AddCoins(data_022a7a9c.totalPoints);}
 Survival_RecordMapResult();
 unsigned complete=won && mode<3 && data_022a7b80.mapIndex>=Survival_GetMapCount(mode);
 if(won && gPlayRecords.survivalMapsWon[counters[mode%3]]<999999)++gPlayRecords.survivalMapsWon[counters[mode%3]];
 if(complete){GameFlag_Set(unlock[mode%3],1);if(gPlayRecords.survivalRunsCleared[counters[mode%3]]<999999)++gPlayRecords.survivalRunsCleared[counters[mode%3]];}
 int next=won && !complete && data_022a7b80.budgetLeft>0 && data_022a7b80.mapIndex<255;
 PortSurvivalSummary summary={0};
 if(!next){
  int Survival_GetGrade(int mode,u32 value);
  summary.mode=mode;summary.maps=data_022a7b80.mapIndex;summary.budget=data_022a7b80.budget;
  summary.left=data_022a7b80.budgetLeft;summary.points=data_022a7b80.points;
  summary.bonus=Survival_GetExperienceBonus();summary.gain=summary.points+summary.bonus;
  if(summary.gain>9999)summary.gain=9999;
  summary.completed=complete;summary.grade=Survival_GetGrade(mode,mode<3?summary.left:summary.maps);
  for(unsigned i=0;i<2;++i){summary.co[i]=data_022a7b80.coIds[i];if(summary.co[i]<CO_COUNT)summary.experience_before[i]=gPlayRecords.coRecords[summary.co[i]].experience;}
  if(complete || mode>=3)Survival_SaveRecord();Survival_AwardCoExperience();
  for(unsigned i=0;i<2;++i)if(summary.co[i]<CO_COUNT)summary.experience_after[i]=gPlayRecords.coRecords[summary.co[i]].experience;
 }
 if(!port_survival_progress_commit(NULL,next)){
  gPlayRecords=previous;gGameFlagsMid=flags;data_022a7b80=run;return -1;
 }
 survival_snapshot_progress();survival_waiting=next;
 if(!next){survival_session=0;survival_summary=summary;}
 return next;
}
/* Reuse setup controls/picker only, not the War Room save or ruleset. */
int port_war_setup_active(void){return (MAP_STATE->gameMode==GAME_MODE_WAR_ROOM || (survival_session && MAP_STATE->gameMode==GAME_MODE_SURVIVAL)) && MAP_STATE->coSelectPhase;}
int port_war_co_available(unsigned co){return co>0 && co<CO_COUNT && (co==CO_JAKE || gPlayRecords.coRecords[co].available);}
unsigned port_war_second_map(unsigned map){
 if(!port_battle_map_supported(map) || Ov000_gMapHeaders[map].mapCase!=MAP_CASE_WAR_ROOM)return 0;
 unsigned second=Ov000_gMapHeaders[map].variantMapIds[0];
 return second && port_battle_map_supported(second) && Ov000_gMapHeaders[second].mapCase==MAP_CASE_WAR_ROOM_DS && port_battle_map_players(map)==2 && port_battle_map_players(second)==2?second:0;
}
int port_war_requires_partner(void){return MAP_STATE->twoMaps || MAP_STATE->unk_59>=2;}
unsigned port_war_setup_partner(void){
 return MAP_STATE->twoMaps?data_027c027c->unk_48[1]->players[1].front.id:MAP_STATE->players[1].back.id;
}
int port_war_choose_cos(unsigned co,unsigned partner){
 if(!port_war_setup_active() || !port_war_co_available(co))return 0;
 if(partner && (!port_war_co_available(partner) || co==partner))return 0;
 if(MAP_STATE->gameMode!=GAME_MODE_SURVIVAL && !port_war_requires_partner() && partner)return 0;
 if(!MAP_STATE->twoMaps)return port_co_set_pair(1,co,partner);
 unsigned old=data_027c0284;data_027c0284=0;
 int ok=port_co_set_pair(1,co,0);data_027c0284=1;
 ok=port_co_set_pair(1,partner,0) && ok;data_027c0284=old;
 return ok;
}
int port_war_prepare(unsigned map,unsigned rules){
 if(rules>=4 || !port_battle_map_supported(map) || Ov000_gMapHeaders[map].mapCase!=MAP_CASE_WAR_ROOM)return -1;
 const MapHeader *h=&Ov000_gMapHeaders[map];unsigned second=port_war_second_map(map);
 if(h->variantMapIds[0] && !second)return -1;
#ifndef AWDS_RETAIL_AI_INTEGRATION
 if(second)return -1;
#endif
 if(second?port_battle_prepare_two_maps(map,second):port_battle_prepare(map))return -1;
 for(unsigned f=0;f<=(second!=0);++f){
  data_027c0284=f;
  memset(MAP_STATE->players,0,ARMY_SLOT_COUNT*sizeof(*MAP_STATE->players));
  memset(MAP_STATE->units,0,MAP_UNIT_COUNT*sizeof(*MAP_STATE->units));
  MAP_STATE->gameMode=GAME_MODE_WAR_ROOM;MAP_STATE->unk_59=rules;
  if(!f)SetupMapRules();
  else {
   /* MapRules_SetDefaults resets the active index and both maps' weather.
    * The second front has already received defaults during pair loading. */
   const MapHeader *sh=&Ov000_gMapHeaders[second];
   void SetMapWeather(int weather);
   SetMapWeather(sh->weather);MAP_STATE->unk_1c4->tileset=sh->tileset;
   MAP_STATE->slotControllers[1]=rules<2?PLAYER_CONTROLLER_AI:PLAYER_CONTROLLER_HUMAN;
   MAP_STATE->slotControllers[2]=PLAYER_CONTROLLER_AI;
   MAP_STATE->partnerBoostHuman=MAP_STATE->partnerBoostAi=rules&1;
  }
  MAP_STATE->secondMapId=second?(f?map:second):0;
  MAP_STATE->twoMaps=second!=0;
  Map_LoadHeaderSetup(MAP_STATE->unk_1c4->mapId);
  port_battle_no_co_init();
  for(unsigned p=1;p<ARMY_SLOT_COUNT;++p){
   if(p>h->playerCount){MAP_STATE->players[p].controller=MAP_STATE->slotControllers[p]=PLAYER_CONTROLLER_NONE;continue;}
   if(p==1 && !port_co_set_pair(1,f?(port_war_co_available(CO_RACHEL)?CO_RACHEL:0):CO_JAKE,0))goto failed;
   if(p>1 && !port_co_set_pair(p,h->co[p][f],second?0:h->co[p][1]))goto failed;
   MAP_STATE->players[p].aiBehaviour=p==1?gPlayRecords.warRoomAiBehaviour:AI_BEHAVIOUR_GENERAL;
  }
  Map_LoadPredeployedUnits();
  void Map_CountPlayerProperties(void);void CurrentPlayer_SyncState(void);
  Map_CountPlayerProperties();CurrentPlayer_SyncState();
  MAP_STATE->day=0;MAP_STATE->coSelectPhase=1;
  MAP_STATE->visualMode=gPlayRecords.visualMode;
  MAP_STATE->cursorX=MAP_STATE->players[1].hqX&0x7f;MAP_STATE->cursorY=MAP_STATE->players[1].hqY&0x7f;
 }
 data_027c0284=0;return 0;
 failed:data_027c0284=0;return -1;
}
int port_war_deploy(void){
 if(!port_war_setup_active())return 0;
 Player *p=&MAP_STATE->players[1];unsigned linked=MAP_STATE->twoMaps;
 if(!p->front.id || (port_war_requires_partner() && !port_war_setup_partner()))return 0;
 if(MAP_STATE->gameMode==GAME_MODE_SURVIVAL){
  data_022a7b80.coIds[0]=p->front.id;data_022a7b80.coIds[1]=p->back.id;
  Survival_LoadFunds();MAP_STATE->coSelectPhase=0;
  port_match_start();port_turn_start_battle();
  if(!port_survival_events_begin(1)){port_task_fault("Survival introduction unavailable");return 0;}
  return 1;
 }
 /* Odd rules permit skills. Linked fronts occupy independent skill sets. */
 for(unsigned f=0;f<=linked;++f){
  data_027c0284=f;
  if(MAP_STATE->unk_59&1){port_war_skill_apply(1,0);if(MAP_STATE->players[1].back.id)port_war_skill_apply(1,1);}
  MAP_STATE->coSelectPhase=0;
 }
 data_027c0284=0;
 if(linked)return port_two_front_begin();
 port_match_start();port_turn_start_battle();return 1;
}
int port_war_record_result(unsigned winner){
 if(MAP_STATE->gameMode!=GAME_MODE_WAR_ROOM)return 1;
 unsigned map=MAP_STATE->unk_1c4->mapId,rules=MAP_STATE->unk_59;
 if(map<WAR_ROOM_FIRST_MAP || map>=WAR_ROOM_FIRST_MAP+WAR_ROOM_MAP_COUNT || rules>=4)return 0;
 PlayRecords previous=gPlayRecords;
 void BattleScore_Compute(void);void BattleResults_AwardExperience(void);void PlayRecords_AddCoins(u32);
 BattleScore_Compute();BattleResults_AwardExperience();
 WarRoomRecord *table=gPlayRecords.warRoomRecords[rules][map-WAR_ROOM_FIRST_MAP];
 unsigned score=data_022a7a9c.score,days=MAP_STATE->day;
 if(score>300 || !days || days>1023){gPlayRecords=previous;return 0;}
 if(winner==1)for(unsigned i=0;i<WAR_ROOM_PLACE_COUNT;++i){
  if(score>table[i].score || (score==table[i].score && days<table[i].days)){
   for(unsigned j=WAR_ROOM_PLACE_COUNT-1;j>i;--j)table[j]=table[j-1];
   table[i]=(WarRoomRecord){.frontCo=MAP_STATE->players[1].front.id&CO_ID_MASK,.backCo=MAP_STATE->players[1].back.id&CO_ID_MASK,.score=score,.days=days};break;
  }
 }
 u32 *counter=data_022a7a9c.rank==5?&gPlayRecords.rank5Battles:data_022a7a9c.rank==4?&gPlayRecords.rank4Battles:data_022a7a9c.rank==3?&gPlayRecords.rank3Battles:&gPlayRecords.rank2Battles;
 if(MAP_STATE->players[data_022a7a9c.player].controller==PLAYER_CONTROLLER_HUMAN && *counter<999999)++*counter;
 if(winner==1)PlayRecords_AddCoins(data_022a7a9c.totalPoints);
 if(!port_war_progress_finish()){gPlayRecords=previous;return 0;}
 if(!port_battle_save_clear_war())port_diagnostic("War Room result saved, but native suspend could not be removed");
 return 1;
}
