/* Native suspend keeps all bounded tile cells. Retail Normal Battle uses
 * the original StoreMap and LoadMap with explicit format capacity checks. */
#include "task_runtime.h"
#include "battle_save.h"
#include "campaign_battle.h"
#include "campaign_satellite.h"
#include "retail_save.h"
#include "battle_state.h"
#include "native_map_data.h"
#include "battle_actions.h"
#include "move_route.h"
#include "cutscene.h"
#include "power_state.h"
#include "weather_state.h"
#include "match_state.h"
#include "two_front.h"
#include "game/Unk_021694c0.h"
#include "game/co_data.h"
#include "game/unit_stats.h"
#include "game/map_data.h"
#include "game/map_header.h"
#include "game/terrain.h"
#include "game/play_records.h"
#include "game/battle_save.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <errno.h>
#define SETTINGS_SIZE 100
#define TILE_COUNT 0x508
#define SAVE_VERSION 3
/* These original records contain no native pointers; their compile-time size
 * checks cover GCC's DS-compatible bitfields on both host widths. */
typedef char SavePlayerSize[sizeof(Player)==0x98?1:-1];
typedef char SaveSettingsSize[(offsetof(Unk_02080440_48,sidePanelRight)-offsetof(Unk_02080440_48,gameMode))==SETTINGS_SIZE?1:-1];
typedef struct NativeBattleSave {
 u8 magic[8];u32 version,size,checksum,rng;
 u16 map,width,height,day,current,cursor_x,cursor_y,reserved;
 u8 settings[SETTINGS_SIZE];
 Unk_02080440_1c4 rules;
 Unk_02080440_5c weather;
 Player players[ARMY_SLOT_COUNT];
 BattleSaveSkillSet lent_skills[ARMY_SLOT_COUNT][PLAYER_CO_COUNT];u8 game_flags[4];
 MapUnit units[MAP_UNIT_COUNT];
 MapObject objects[16];
 u16 cells[TILE_COUNT];u8 tiles[TILE_COUNT],hp[TILE_COUNT];
 Unk_02080440_6088 sites[MAP_SITE_COUNT];
 Unk_02080440_608c urban[MAP_SITE_COUNT];s8 site_index[TILE_COUNT];
 /* Keep a battle's identity when its suspend file is rewritten. */
 u32 campaign_checkpoint;
 u32 satellite_charge;
 u8 satellite_missiles_left;
 u8 satellite_padding[3];
} NativeBattleSave;
enum {
 NATIVE_SAVE_V1_SIZE = offsetof(NativeBattleSave, campaign_checkpoint),
 NATIVE_SAVE_V2_SIZE = offsetof(NativeBattleSave, satellite_charge),
};
static const u8 magic[8]={'A','W','D','S','N','B',0,1};
static const char *message="";
enum { RETAIL_CAMPAIGN_CHECKPOINT = 1 };
static u32 campaign_save_checkpoint;
static int campaign_retail_checkpoint;

void port_battle_campaign_checkpoint_reset(void)
{
 campaign_save_checkpoint = 0;
 campaign_retail_checkpoint = 0;
}

u32 port_battle_campaign_checkpoint(void) { return campaign_save_checkpoint; }
int port_battle_campaign_retail_checkpoint(void) { return campaign_retail_checkpoint; }
extern u32 gRngState;
extern BattleSaveSkillSet data_022a72c8[ARMY_SLOT_COUNT][PLAYER_CO_COUNT];
extern u8 gGameFlagsLow[4];
void Map_RebuildUnitTiles(void);
static const char *save_path_for(int campaign,unsigned profile)
{
 const char *base=getenv("AWDS_SAVE");
 if(!base || !*base)base="awds-versus.save";
 if(campaign==PORT_SUSPEND_WAR_ROOM){
  static char war_filename[1024];
  int length=snprintf(war_filename,sizeof(war_filename),"%s.war",base);
  return length>=0 && length<(int)sizeof(war_filename)?war_filename:"";
 }
 if(!campaign || !profile)return base;
 static char filename[1024];
 int length=snprintf(filename,sizeof(filename),"%s.%u",base,profile+1);
 return length>=0 && length<(int)sizeof(filename)?filename:"";
}
const char *port_battle_save_message(void){return message;}
/* Retail result persistence deletes record 5 atomically with progress. Native
 * progress is already durable when we remove the separate suspend file. */
int port_battle_save_clear_war(void){
 if(port_retail_save_enabled())return 1;
 const char *filename=save_path_for(PORT_SUSPEND_WAR_ROOM,0);
 return *filename && (!remove(filename) || errno==ENOENT);
}
static u32 checksum(const NativeBattleSave *s){
 const u8 *p=(const u8 *)s;size_t i;u32 crc=0xffffffff;
 for(i=0;i<s->size;++i){unsigned bit;u8 b=i>=offsetof(NativeBattleSave,checksum) && i<offsetof(NativeBattleSave,checksum)+4?0:p[i];crc^=b;for(bit=0;bit<8;++bit)crc=(crc>>1)^(0xedb88320u& (0u-(crc&1)));}
 return ~crc;
}
static unsigned suspend_game_mode(int mode){return mode==PORT_SUSPEND_SURVIVAL?GAME_MODE_SURVIVAL:mode==PORT_SUSPEND_WAR_ROOM?GAME_MODE_WAR_ROOM:mode==PORT_SUSPEND_CAMPAIGN?GAME_MODE_CAMPAIGN:GAME_MODE_VERSUS;}
/* The native suspend already contains all map cells and units. Use a temporary
 * DesignMapRecord only for initial map setup; the full battle state follows. */
static int native_custom_snapshot(const NativeBattleSave *s,DesignMapRecord *map)
{
 if(s->map<MAP_CUSTOM_FIRST || s->map>=MAP_CUSTOM_FIRST+LINK_DESIGN_MAPS_PER_PLAYER ||
    s->settings[0]!=GAME_MODE_VERSUS || !s->width || !s->height ||
    s->width>30 || s->height>20 || s->rules.playerCount<2 || s->rules.playerCount>4)return 0;
 memset(map,0,sizeof *map);
 map->width=s->width;map->height=s->height;map->playerCount=s->rules.playerCount;
 memcpy(map->name,s->rules.pad_00,sizeof map->name);
 memcpy(map->tileCodes,s->cells,s->width*s->height*sizeof(u16));
 for(unsigned p=1;p<=map->playerCount;++p)map->armyColours[p]=s->players[p].armyColour;
 return port_custom_map_valid(map);
}
static int valid_map(const NativeBattleSave *s,int retail,int human_turn,int hard){
 unsigned i,j;const unsigned count=s->width*s->height;
 int custom=MAP_IS_CUSTOM(s->map);
 if(custom){DesignMapRecord snapshot;if(!native_custom_snapshot(s,&snapshot))return 0;}
 else if(!(hard?port_battle_hard_map_size:port_battle_map_size)(s->map,s->width,s->height))return 0;
 if (s->satellite_charge > PORT_SATELLITE_CHARGE_FRAMES ||
     s->satellite_missiles_left > PORT_SATELLITE_MISSILES) return 0;
 if(!s->width || !s->height || s->height>40 || count>TILE_COUNT || s->current<1 || s->current>s->rules.playerCount || (!s->day && !((hard || s->settings[0]==GAME_MODE_WAR_ROOM || s->settings[0]==GAME_MODE_SURVIVAL) && s->settings[0x62]==1)) || s->cursor_x>=s->width || s->cursor_y>=s->height)return 0;
 if(s->rules.mapId!=s->map || s->rules.mapWidth!=s->width || s->rules.mapHeight!=s->height || (!custom && s->rules.playerCount!=port_battle_map_players(s->map)) || s->rules.weather>3 || s->rules.nextWeather>3 || s->rules.defaultWeather>3 || s->rules.randomWeather>1 || s->rules.fog>1 || s->rules.tileset>3)return 0;
 if(!retail && port_campaign_map(s->map)!=(s->settings[0]==GAME_MODE_CAMPAIGN))return 0;
 if(s->settings[0]==GAME_MODE_WAR_ROOM){
  unsigned kind=Ov000_gMapHeaders[s->map].mapCase;
  if(s->settings[1]>=4 || (kind!=MAP_CASE_WAR_ROOM && !(retail && kind==MAP_CASE_WAR_ROOM_DS)) || (!retail && Ov000_gMapHeaders[s->map].variantMapIds[0]) || s->settings[0x62]>1 || (s->settings[0x62] && s->day))return 0;
 }
 if(s->settings[0]==GAME_MODE_SURVIVAL && (!retail || Ov000_gMapHeaders[s->map].mapCase!=MAP_CASE_SURVIVAL || s->settings[0x62]>1 || (s->settings[0x62] && s->day)))return 0;
 if((s->settings[0]!=GAME_MODE_SURVIVAL && s->settings[0]!=GAME_MODE_VERSUS && s->settings[0]!=GAME_MODE_CAMPAIGN && s->settings[0]!=GAME_MODE_WAR_ROOM) ||
    s->settings[0x2a]>4 || s->settings[0x2b]>1)return 0;
 if(human_turn && s->players[s->current].controller!=PLAYER_CONTROLLER_HUMAN)return 0;
 for(i=0;i<ARMY_SLOT_COUNT;++i)if((s->players[i].controller && (!s->players[i].armyColour || !s->players[i].armyStyle)) || s->players[i].aiBehaviour>3 || s->players[i].front.powerState>2 || s->players[i].back.powerState>2 || s->players[i].controller>2 || (s->players[i].front.id&CO_ID_MASK)>=CO_COUNT || (s->players[i].back.id&CO_ID_MASK)>=CO_COUNT || s->players[i].armyColour>5 || s->players[i].armyStyle>5)return 0;
 for(i=0;i<count;++i)if(s->cells[i]>=MAP_TILE_CODE_COUNT || MAP_TILE_OWNER(s->tiles[i])>4 || (s->site_index[i]>=MAP_SITE_COUNT))return 0;
 for(i=0;i<MAP_UNIT_COUNT;++i){const MapUnit *u=&s->units[i];
  if(!u->type)continue;
  if(u->type>=UNIT_TYPE_COUNT || u->x>=s->width || u->y>=s->height || !u->hp || u->hp>100 || (u->flags&(MAP_UNIT_SELECTED|MAP_UNIT_LOCKED)) || (i&63)>50 || !(i&63))return 0;
  for(j=0;j<2;++j)if(u->cargo[j] && (u->cargo[j]==i || !s->units[u->cargo[j]].type || (u->cargo[j]>>6)!=(i>>6) || !(s->units[u->cargo[j]].flags&MAP_UNIT_CARRIED)))return 0;
 }
 return 1;
}
static int valid(const NativeBattleSave *s)
{
 int known_format = (s->version == 1 && s->size == NATIVE_SAVE_V1_SIZE) ||
                    (s->version == 2 && s->size == NATIVE_SAVE_V2_SIZE) ||
                    (s->version == SAVE_VERSION && s->size == sizeof(*s));
 return known_format && !memcmp(s->magic,magic,8) && checksum(s)==s->checksum &&
        !port_battle_campaign_second_map(s->map) &&
        !s->settings[0x30] && !s->settings[0x31] && !s->settings[0x32] &&
        valid_map(s,0,1,0);
}
static int read_save(NativeBattleSave *s,const char *filename){
 FILE *f=fopen(filename,"rb");size_t n;int extra,read_error;if(!f){message="No saved battle found.";return 0;}
 memset(s,0,sizeof(*s));
 n=fread(s,1,sizeof(*s),f);extra=fgetc(f);read_error=ferror(f);fclose(f);
 if((n!=sizeof(*s) && n!=NATIVE_SAVE_V1_SIZE && n!=NATIVE_SAVE_V2_SIZE) || n!=s->size || extra!=EOF || read_error || !valid(s)){message="Saved battle is invalid or incompatible.";return 0;}
 return 1;
}
static int restore_retail_battle(const BattleSaveRecord *record,int validate_only,int hard,const DesignMapRecord maps[2],unsigned mask);

static unsigned read_retail_battle(int campaign,unsigned profile,int validate_only)
{
 BattleSaveRecord record;
 DesignMapRecord maps[2];unsigned mask=0;
 int hard=0;
 if(!port_retail_battle_read_with_maps(&record,campaign,profile,&hard,maps,&mask))return 0;
 if(((const u8 *)&record.maps[0].settings)[0]!=suspend_game_mode(campaign))return 0;
 if(!restore_retail_battle(&record,validate_only,hard,maps,mask))return 0;
 return record.maps[0].unk_6c.mapId;
}

static int use_imported_battle(const char *filename)
{
 if(port_retail_save_enabled())return 1;
 const char *format=getenv("AWDS_SAVE_FORMAT");
 if(!format || strcmp(format,"native"))return 0;
 FILE *file=fopen(filename,"rb");
 if(file){fclose(file);return 0;}
 return errno==ENOENT;
}

static int continue_campaign;
void port_battle_save_select(int campaign){continue_campaign=campaign;}

static unsigned native_save_map(const char *filename,int mode)
{
 NativeBattleSave *s=malloc(sizeof(*s));
 unsigned id=s && read_save(s,filename) && s->settings[0]==suspend_game_mode(mode)?s->map:0;
 free(s);
 return id;
}

unsigned port_battle_save_map_for_profile(int campaign,unsigned profile)
{
 const char *filename=save_path_for(campaign,profile);
 if(campaign==PORT_SUSPEND_SURVIVAL || use_imported_battle(filename))return read_retail_battle(campaign,profile,1);
 return native_save_map(filename,campaign);
}

unsigned port_battle_save_map_for(int campaign)
{
 return port_battle_save_map_for_profile(campaign,port_campaign_active_profile());
}

unsigned port_battle_save_map(void)
{
 unsigned profile=port_campaign_active_profile();
 const char *filename=save_path_for(continue_campaign,profile);
 if(continue_campaign==PORT_SUSPEND_SURVIVAL || use_imported_battle(filename))return read_retail_battle(continue_campaign,profile,1);
 return native_save_map(filename,continue_campaign);
}

static Unk_02080440_1c4 retail_map_rules(const BattleSaveMap *map)
{
 Unk_02080440_1c4 rules;
 _Static_assert(sizeof(rules)<=sizeof(map->unk_6c),"retail map rules layout");
 memcpy(&rules,&map->unk_6c,sizeof(rules));
 return rules;
}

static int store_retail_map(BattleSaveMap *map)
{
 void Map_LoadData(u32 id);
 void func_020c3e5c(void);
 void TileHp_Pack(u8 *);
 void BattleSave_StoreMap(BattleSaveMap *);
 for(unsigned player=0;player<PLAYER_SLOT_LAST;++player)
  for(unsigned slot=BATTLE_SAVE_UNITS_PER_PLAYER;slot<MAP_UNITS_PER_PLAYER;++slot)
   if(MAP_STATE->units[player*MAP_UNITS_PER_PLAYER+slot].type){
    message="This battle exceeds the retail unit-slot limit.";
    return 0;
   }
 unsigned count=MAP_STATE->unk_1c4->mapWidth*MAP_STATE->unk_1c4->mapHeight;
 if(!MAP_IS_CUSTOM(MAP_STATE->unk_1c4->mapId)){
  Map_LoadData(MAP_STATE->unk_1c4->mapId);
  unsigned changed=0;
  for(unsigned cell=0;cell<count;++cell)
   changed+=MAP_TILES->mapCells[cell]!=data_0229eadc->tileCodes[cell];
  func_020c3e5c();
  if(changed>=BATTLE_SAVE_TILE_COUNT){
   message="This battle exceeds the retail changed-tile limit.";
   return 0;
  }
 }else map->tiles[0].cell=BATTLE_SAVE_TILES_END;
 u8 packed_hp[sizeof(MAP_STATE->tileHp)+1];
 for(unsigned cell=0;cell<count;++cell)if((MAP_STATE->tileHp[cell]&0x7f)==0x7f){
  message="This battle contains tile HP the retail save cannot encode.";
  return 0;
 }
 TileHp_Pack(packed_hp);
 if(!memchr(packed_hp,0xff,sizeof(map->unk_102e))){
  message="This battle exceeds the retail tile-HP limit.";
  return 0;
 }
 BattleSave_StoreMap(map);
 return 1;
}

/* Retail BattleSave_Save writes the full custom battlefield to record 10/11,
 * then stores units, rules and HP through the normal BattleSave_StoreMap. */
static int store_custom_snapshot(DesignMapRecord *map)
{
 unsigned width=MAP_STATE->unk_1c4->mapWidth,height=MAP_STATE->unk_1c4->mapHeight;
 if(!width || !height || width>30 || height>20)return 0;
 memset(map,0,sizeof *map);
 map->width=width;map->height=height;map->playerCount=MAP_STATE->unk_1c4->playerCount;
 memcpy(map->name,MAP_STATE->unk_1c4->pad_00,sizeof map->name);
 for(unsigned p=1;p<=map->playerCount && p<ARMY_SLOT_COUNT;++p)
  map->armyColours[p]=MAP_STATE->players[p].armyColour;
 memcpy(map->tileCodes,MAP_TILES->mapCells,width*height*sizeof(u16));
 extern s8 Ov000_gUrbanTerrain[];
 unsigned properties[ARMY_SLOT_COUNT]={0},maximum=0;
 for(unsigned i=0;i<width*height;++i){
  unsigned tile=MAP_TILES->tiles[i],owner=MAP_TILE_OWNER(tile),unit=MAP_TILES->unitAt[i];
  if(owner>=ARMY_SLOT_COUNT)return 0;
  if(Ov000_gUrbanTerrain[MAP_TILE_TERRAIN(tile)]){
   ++map->propertyCount;if(++properties[owner]>maximum)maximum=properties[owner];
  }
  if(unit && MAP_STATE->units[unit].type)map->units[i]=((unit>>6)<<6)|MAP_STATE->units[unit].type;
 }
 map->unk_4ca=maximum+1;
 return port_custom_map_valid(map);
}

static int write_retail_battle(void)
{
 BattleSaveRecord record={0};
 DesignMapRecord snapshots[2]={{0}};unsigned mask=0;
 const int campaign=MAP_STATE->gameMode==GAME_MODE_CAMPAIGN;
 const int war=MAP_STATE->gameMode==GAME_MODE_WAR_ROOM;
 const int survival=MAP_STATE->gameMode==GAME_MODE_SURVIVAL;
 if(!campaign && !war && !survival && MAP_STATE->gameMode!=GAME_MODE_VERSUS){
  message="This battle requires native save format.";
  return 0;
 }
 unsigned fronts=MAP_STATE->secondMapId?2:1;
 record.screen=data_027c0284;
 /* The existing native two-front suspend adapter assumes canonical order.
  * Do not write a custom-map record in the opposite retail ordering. */
 if(record.screen && (MAP_IS_CUSTOM(MAP_STATE->unk_1c4->mapId) || MAP_IS_CUSTOM(MAP_STATE->secondMapId))){
  message="Switch to the primary battlefield before suspending a custom DS Battle.";return 0;
 }
 for(unsigned front=0;front<fronts;++front){
  data_027c0284=front;
  int stored=store_retail_map(&record.maps[front]);
  if(stored && MAP_IS_CUSTOM(MAP_STATE->unk_1c4->mapId)){
   stored=store_custom_snapshot(&snapshots[front]);
   if(stored)mask|=1u<<front;
  }
  data_027c0284=record.screen;
  if(!stored)return 0;
 }
 /* func_020f3ee4 copies the primary settings to the other screen. */
 if(fronts==2)record.maps[1].settings.secondMapId=record.maps[0].settings.secondMapId;
 extern Unk_021694c0 *data_021694c0;
 Unk_021694c0 scene=*data_021694c0;
 if(campaign){
#ifdef AWDS_NATIVE
  extern int port_direct_data_02169ba4[8][5];
#define scene_kinds port_direct_data_02169ba4
#else
  static const int scene_kinds[][5]={
#include "data/main/data_02169ba4.inc.c"
  };
#endif
  for(unsigned i=0;scene_kinds[i][0]>=0;++i)
   if(scene_kinds[i][0]==record.maps[0].unk_6c.mapId){
    scene.sceneKind=scene_kinds[i][1];
    break;
   }
 }else if(survival && fronts==1){
  /* Retail Map_InitBattle -> func_020f368c -> func_020f4990(5)
   * starts the single-front information screen. A native-only scene
   * mode 4 leaves the retail upper screen in the previous menu. */
  scene.sceneKind=0;scene.previousMode=1;
  scene.mode=scene.requestedMode=5;
 }else if(fronts==2 && !retail_map_rules(&record.maps[1]).unk_30)scene.sceneKind=4;
 if(campaign && record.maps[0].unk_6c.mapId==PORT_CRYSTAL_CALAMITY){
  scene.sceneKind=2;
  scene.unk_14=port_campaign_satellite_missiles_left();
  scene.unk_18=PORT_SATELLITE_MISSILES;
  scene.unk_38=PORT_SATELLITE_CHARGE_FRAMES;
  scene.unk_3c=port_campaign_satellite_charge_frames();
  scene.effectMode=scene.unk_14?1:0;
 }
 memcpy(&record.unk_98,&scene,sizeof(record.unk_98));
 record.rngState=gRngState;
 record.eventScript=data_022977a4;
 memcpy(record.gameFlagsLow,gGameFlagsLow,sizeof(record.gameFlagsLow));
 memcpy(record.lentSkills,&data_022a72c8[1],sizeof(record.lentSkills));
 int ok=restore_retail_battle(&record,1,campaign && data_02290118.hardMode,snapshots,mask) && (survival?port_survival_save_battle(&record):port_retail_battle_write_with_maps(&record,war?PORT_SUSPEND_WAR_ROOM:campaign,snapshots,mask));
 message=ok?"Battle saved to retail file.":"Could not write a compatible retail battle.";
 return ok;
}

int port_battle_save_write(void){
 NativeBattleSave *s;FILE *f;char temp[1100],backup[1100];int ok,had_old;
 if(port_battle_is_design()){message="Design Room test battles cannot be suspended.";return 0;}
 if ((MAP_STATE->twoMaps || MAP_STATE->secondMapId) && !port_retail_save_enabled()) {
  message = "Two-front battles require retail save format.";
  return 0;
 }
 if(port_campaign_busy() || port_battle_selection_active() || port_battle_motion_active() || port_cutscene_active() || port_power_present_active() || port_match_finished() || MAP_STATE->players[MAP_STATE->currentPlayer].controller!=PLAYER_CONTROLLER_HUMAN){message="Finish the current action before saving.";return 0;}
 if(MAP_STATE->gameMode==GAME_MODE_SURVIVAL || port_retail_save_enabled())return write_retail_battle();
 if(MAP_STATE->gameMode==GAME_MODE_CAMPAIGN && data_02290118.hardMode){
  message="Hard Campaign suspends require retail save format.";
  return 0;
 }
 const char *filename=save_path_for(MAP_STATE->gameMode==GAME_MODE_WAR_ROOM?PORT_SUSPEND_WAR_ROOM:MAP_STATE->gameMode==GAME_MODE_CAMPAIGN,port_campaign_active_profile());
 if(!*filename){message="Save path is too long.";return 0;}
 s=calloc(1,sizeof(*s));if(!s){message="Not enough memory to save.";return 0;}
 memcpy(s->magic,magic,8);s->version=SAVE_VERSION;s->size=sizeof(*s);s->rng=gRngState;
 s->map=MAP_STATE->unk_1c4->mapId;s->width=MAP_STATE->unk_1c4->mapWidth;s->height=MAP_STATE->unk_1c4->mapHeight;s->day=MAP_STATE->day;s->current=MAP_STATE->currentPlayer;s->cursor_x=MAP_STATE->cursorX;s->cursor_y=MAP_STATE->cursorY;
 memcpy(s->settings,&MAP_STATE->gameMode,SETTINGS_SIZE);s->rules=*MAP_STATE->unk_1c4;s->weather=*data_027c027c->unk_5c[data_027c0284];
 memcpy(s->lent_skills,data_022a72c8,sizeof(s->lent_skills));memcpy(s->game_flags,gGameFlagsLow,4);
 memcpy(s->players,MAP_STATE->players,sizeof(s->players));memcpy(s->units,MAP_STATE->units,sizeof(s->units));memcpy(s->objects,MAP_STATE->objects,sizeof(s->objects));
 memcpy(s->cells,MAP_TILES->mapCells,sizeof(s->cells));memcpy(s->tiles,MAP_TILES->tiles,sizeof(s->tiles));memcpy(s->hp,MAP_STATE->tileHp,sizeof(s->hp));
 memcpy(s->sites,MAP_STATE->unk_6088?MAP_STATE->unk_6088:MAP_STATE->unk_6088Buf,sizeof(s->sites));memcpy(s->urban,MAP_STATE->unk_608c,sizeof(s->urban));memcpy(s->site_index,MAP_TILES->unk_1928,sizeof(s->site_index));
 if (MAP_STATE->gameMode == GAME_MODE_CAMPAIGN && campaign_retail_checkpoint)
  s->reserved = RETAIL_CAMPAIGN_CHECKPOINT;
 if (MAP_STATE->gameMode == GAME_MODE_CAMPAIGN) {
  s->campaign_checkpoint = campaign_save_checkpoint;
  if (!s->campaign_checkpoint) {
   s->campaign_checkpoint = checksum(s);
   if (!s->campaign_checkpoint) s->campaign_checkpoint = 1;
   if (port_campaign_progress_checkpoint_best(s->campaign_checkpoint)) {
    if (!++s->campaign_checkpoint) s->campaign_checkpoint = 1;
   }
  }
 }
 if (s->map == PORT_CRYSTAL_CALAMITY) {
  s->satellite_charge = port_campaign_satellite_charge_frames();
  s->satellite_missiles_left = port_campaign_satellite_missiles_left();
 }
 s->checksum=checksum(s);
 u32 checkpoint = s->campaign_checkpoint;
 if(!valid(s)){free(s);message="This battle cannot be suspended.";return 0;}
 if(snprintf(temp,sizeof(temp),"%s.tmp",filename)>=(int)sizeof(temp) || snprintf(backup,sizeof(backup),"%s.bak",filename)>=(int)sizeof(backup)){free(s);message="Save path is too long.";return 0;}
 f=fopen(temp,"wb");if(!f){free(s);message="Could not open the save file.";return 0;}
 ok=fwrite(s,1,sizeof(*s),f)==sizeof(*s);if(fflush(f))ok=0;if(fclose(f))ok=0;free(s);
 if(!ok){remove(temp);message="Could not write the save file.";return 0;}
 /* C rename cannot replace on Windows: keep the previous file until the
  * completed temporary write is ready, and roll back a failed promotion. */
 f=fopen(filename,"rb");had_old=f!=NULL;if(f)fclose(f);
 if(had_old){remove(backup);if(rename(filename,backup)){remove(temp);message="Could not replace the previous save.";return 0;}}
 if(rename(temp,filename)){if(had_old)rename(backup,filename);remove(temp);message="Could not finish saving.";return 0;}
 if(had_old)remove(backup);
 campaign_save_checkpoint = checkpoint;
 message="Battle saved. Choose Continue to resume.";return 1;
}
int port_battle_save_load(void){
 unsigned profile=port_campaign_active_profile();
 const char *filename=save_path_for(continue_campaign,profile);
 if(continue_campaign==PORT_SUSPEND_SURVIVAL || use_imported_battle(filename))return read_retail_battle(continue_campaign,profile,0)!=0;
 NativeBattleSave *s=malloc(sizeof(*s));int ok=0;if(!s){message="Not enough memory to load.";return 0;}
 if(!read_save(s,filename))goto done;
 if(s->settings[0]!=suspend_game_mode(continue_campaign)){message="Saved battle is for a different mode.";goto done;}
 if(MAP_IS_CUSTOM(s->map)){
  DesignMapRecord snapshot;
  port_custom_maps_refresh();
  if(!native_custom_snapshot(s,&snapshot) || !port_custom_map_install(s->map,&snapshot)){
   message="Saved custom map is invalid.";goto done;
  }
 }
 if(port_battle_prepare(s->map))goto done;
 if(MAP_STATE->unk_1c4->mapWidth!=s->width || MAP_STATE->unk_1c4->mapHeight!=s->height){message="Saved map dimensions do not match.";goto done;}
 port_battle_no_co_init();
 memcpy(&MAP_STATE->gameMode,s->settings,SETTINGS_SIZE);*MAP_STATE->unk_1c4=s->rules;*data_027c027c->unk_5c[data_027c0284]=s->weather;
 port_weather_restore_versus();
 memcpy(data_022a72c8,s->lent_skills,sizeof(s->lent_skills));memcpy(gGameFlagsLow,s->game_flags,4);
 memcpy(MAP_STATE->players,s->players,sizeof(s->players));memcpy(MAP_STATE->units,s->units,sizeof(s->units));memcpy(MAP_STATE->objects,s->objects,sizeof(s->objects));
 memcpy(MAP_TILES->mapCells,s->cells,sizeof(s->cells));memcpy(MAP_TILES->tiles,s->tiles,sizeof(s->tiles));memcpy(MAP_STATE->tileHp,s->hp,sizeof(s->hp));
 if(!MAP_STATE->unk_6088)MAP_STATE->unk_6088=MAP_STATE->unk_6088Buf;
 memcpy(MAP_STATE->unk_6088,s->sites,sizeof(s->sites));memcpy(MAP_STATE->unk_608c,s->urban,sizeof(s->urban));memcpy(MAP_TILES->unk_1928,s->site_index,sizeof(s->site_index));
 MAP_STATE->day=s->day;MAP_STATE->currentPlayer=s->current;MAP_STATE->currentUnitBase=(s->current-1)*64;MAP_STATE->unk_04=s->current<<5;MAP_STATE->unk_1e=s->current;
 MAP_STATE->unk_1c4->scrollFlags=0; /* transient scroll requests have no saved task */
 MAP_STATE->cursorX=s->cursor_x;MAP_STATE->cursorY=s->cursor_y;MAP_STATE->cursorPixelX=s->cursor_x*16;MAP_STATE->cursorPixelY=s->cursor_y*16;
 gPlayRecords.visualMode=MAP_STATE->visualMode;gPlayRecords.unk_0e=MAP_STATE->musicReady;
 campaign_save_checkpoint = 0;
 if (port_campaign_map(s->map))
  campaign_save_checkpoint = s->campaign_checkpoint ? s->campaign_checkpoint : s->checksum;
 campaign_retail_checkpoint = campaign_save_checkpoint && s->reserved == RETAIL_CAMPAIGN_CHECKPOINT;
 if (s->map == PORT_CRYSTAL_CALAMITY)
  port_campaign_satellite_restore(s->satellite_missiles_left, s->satellite_charge);
 gRngState=s->rng;Map_RebuildUnitTiles();port_cutscene_enable(MAP_STATE->visualMode!=0);if(!port_war_setup_active())port_match_start();ok=1;message="Battle continued.";
 done:free(s);return ok;
}

/* Retail BattleSaveRecord has fixed DS-width fields, never native pointers.
 * Validate it before calling the original restore routine, then write the
 * ordinary native suspend through its existing atomic replacement path. */
static int validate_retail_map(const BattleSaveMap *m,int human_turn,int hard,const DesignMapRecord *snapshot)
{
 NativeBattleSave *s=calloc(1,sizeof(*s));
 if(!s){message="Not enough memory for retail battle.";return 0;}
 s->rules=retail_map_rules(m);
 s->map=s->rules.mapId;s->width=s->rules.mapWidth;s->height=s->rules.mapHeight;
 if(MAP_IS_CUSTOM(s->map)){
  if(!snapshot || !port_custom_map_valid(snapshot) || snapshot->width!=s->width ||
     snapshot->height!=s->height || snapshot->playerCount!=s->rules.playerCount){free(s);return 0;}
  memcpy(s->cells,snapshot->tileCodes,s->width*s->height*sizeof(u16));
 }
 s->day=m->day;s->current=m->currentPlayer;s->cursor_x=m->unk_04.x;s->cursor_y=m->unk_04.y;
 memcpy(s->settings,&m->settings,sizeof(s->settings));
 memcpy(&s->players[1],m->players,sizeof(m->players));
 for(unsigned player=0;player<PLAYER_SLOT_LAST;++player)
  memcpy(&s->units[player*MAP_UNITS_PER_PLAYER],&m->units[player*BATTLE_SAVE_UNITS_PER_PLAYER],
         BATTLE_SAVE_UNITS_PER_PLAYER*sizeof(MapUnit));
 int valid=valid_map(s,1,human_turn,hard) && (!human_turn || !s->rules.unk_30);
 free(s);
 if(!valid)return 0;

 Unk_02080440_1c4 rules=retail_map_rules(m);
 unsigned width=rules.mapWidth,height=rules.mapHeight;
 unsigned i=0;
 for(;!MAP_IS_CUSTOM(rules.mapId) && i<BATTLE_SAVE_TILE_COUNT && m->tiles[i].cell!=BATTLE_SAVE_TILES_END;++i){
  const BattleSaveTile *tile=&m->tiles[i];
  if(tile->x>=width || tile->y>=height || tile->cell>=MAP_TILE_CODE_COUNT)return 0;
 }
 if(i==BATTLE_SAVE_TILE_COUNT)return 0;
 unsigned hp=0;
 for(i=0;i<sizeof(m->unk_102e) && m->unk_102e[i]!=0xff;++i){
  unsigned value=m->unk_102e[i];
  if(!value || (hp+=value&0x80?1:value)>width*height)return 0;
 }
 if(i==sizeof(m->unk_102e))return 0;
 int object_end=0;
 for(i=0;i<BATTLE_SAVE_OBJECT_COUNT;++i){
  const MapObject *object=&m->objects[i];
  if(!object->kind)object_end=1;
  else if(object->kind>13 || object->x+object->width>width ||
          object->y+object->height>height || object->x>=width || object->y>=height)return 0;
 }
 return object_end;
}

static int apply_retail_map(const BattleSaveMap *map,const DesignMapRecord *snapshot)
{
 void BattleSave_LoadMap(BattleSaveMap *);
 void func_020c4448(void);
 void Map_CountPlayerProperties(void);
 extern s8 Ov000_gUrbanTerrain[];
 Unk_02080440_1c4 rules=retail_map_rules(map);
 unsigned count=rules.mapWidth*rules.mapHeight,sites=0;
 BattleSave_LoadMap((BattleSaveMap *)map);
 if(snapshot){
  void Map_BuildRowStarts(void);Map_BuildRowStarts();
  memcpy(MAP_TILES->mapCells,snapshot->tileCodes,count*sizeof(u16));
  for(unsigned p=1;p<=snapshot->playerCount;++p)MAP_STATE->army[p]=snapshot->armyColours[p];
 }
 for(unsigned i=0;i<count;++i){
  unsigned tile=MAP_STATE->tileCodeTerrain[MAP_TILES->mapCells[i]];
  if(MAP_TILE_OWNER(tile)>4)return 0;
  MAP_TILES->tiles[i]=tile;
  sites+=Ov000_gUrbanTerrain[MAP_TILE_TERRAIN(tile)] || MAP_TILE_TERRAIN(tile)==16;
 }
 if(sites>=MAP_SITE_COUNT)return 0;
 port_weather_restore_versus();
 MAP_STATE->unk_6088=MAP_STATE->unk_6088Buf;
 func_020c4448();Map_CountPlayerProperties();
 MAP_STATE->unk_1c4->scrollFlags=0;
 MAP_STATE->cursorPixelX=map->unk_04.x*16;
 MAP_STATE->cursorPixelY=map->unk_04.y*16;
 Map_RebuildUnitTiles();
 return 1;
}

static int restore_retail_battle(const BattleSaveRecord *record,int validate_only,int hard,const DesignMapRecord maps[2],unsigned mask)
{
 const BattleSaveMap *primary=&record->maps[0],*secondary=&record->maps[1];
 unsigned main_id=primary->unk_6c.mapId,second_id=primary->settings.secondMapId;
 const DesignMapRecord *first_snapshot=MAP_IS_CUSTOM(main_id) && maps && (mask&1)?&maps[0]:NULL;
 const DesignMapRecord *second_snapshot=MAP_IS_CUSTOM(second_id) && maps && (mask&2)?&maps[1]:NULL;
 if((MAP_IS_CUSTOM(main_id) || MAP_IS_CUSTOM(second_id)) && record->screen){
  message="Secondary-front custom retail suspends are not supported yet.";return 0;
 }
 int campaign=((const u8 *)&primary->settings)[0]==GAME_MODE_CAMPAIGN;
 int two=second_id!=0;
 int war=((const u8 *)&primary->settings)[0]==GAME_MODE_WAR_ROOM;
 int survival=((const u8 *)&primary->settings)[0]==GAME_MODE_SURVIVAL;
 if(record->screen>(unsigned)two || record->unk_00>1 ||
    (!campaign && ((const u8 *)&primary->settings)[0x32]!=two) ||
    campaign!=port_campaign_map(main_id) ||
    (campaign && port_battle_campaign_second_map(main_id)!=second_id) ||
    (survival && (two || !port_battle_map_supported(main_id) || Ov000_gMapHeaders[main_id].mapCase!=MAP_CASE_SURVIVAL)) ||
    (war && (!port_battle_map_supported(main_id) || Ov000_gMapHeaders[main_id].mapCase!=MAP_CASE_WAR_ROOM || port_war_second_map(main_id)!=second_id)) ||
    !validate_retail_map(primary,record->screen==0,hard,first_snapshot)){
  message="Unsupported or invalid retail battlefield.";
  return 0;
 }
 if(two && (secondary->unk_6c.mapId!=second_id ||
    secondary->settings.secondMapId!=second_id ||
    ((const u8 *)&secondary->settings)[0]!=((const u8 *)&primary->settings)[0] ||
    (!campaign && ((const u8 *)&secondary->settings)[0x32]>1) ||
    (!campaign && !war && (!(first_snapshot?first_snapshot->playerCount==2:port_battle_versus_ds_map(main_id)) || !(second_snapshot?second_snapshot->playerCount==2:port_battle_versus_ds_map(second_id)))) ||
    !validate_retail_map(secondary,record->screen==1,hard,second_snapshot))){
  message="Invalid retail second battlefield.";
  return 0;
 }
 Unk_021694c0 scene;
 memcpy(&scene,&record->unk_98,sizeof(scene));
 if(main_id==PORT_CRYSTAL_CALAMITY &&
    (scene.unk_14<0 || scene.unk_14>PORT_SATELLITE_MISSILES ||
     scene.unk_3c<0 || scene.unk_3c>PORT_SATELLITE_CHARGE_FRAMES)){
  message="Invalid retail satellite state.";
  return 0;
 }
 if(validate_only)return 1;
 if(first_snapshot || second_snapshot){
  port_custom_maps_refresh();
  if((first_snapshot && !port_custom_map_install(main_id,first_snapshot)) ||
     (second_snapshot && !port_custom_map_install(second_id,second_snapshot)))return 0;
 }
 int prepared=hard?port_battle_prepare_hard_campaign(main_id):
     two?port_battle_prepare_two_maps(main_id,second_id):port_battle_prepare(main_id);
 if(prepared)return 0;
 if(!two)port_battle_no_co_init();
 for(unsigned front=0;front<=(unsigned)two;++front){
  data_027c0284=front;
  if(!apply_retail_map(&record->maps[front],front?second_snapshot:first_snapshot)){
   data_027c0284=0;
   message="Invalid retail property data.";
   return 0;
  }
 }
 if(two){
  /* The retail settings copy can keep the companion map ID on both fronts.
   * Native routing uses reciprocal IDs and an explicit two-front flag. */
  data_027c0284=0;
  MAP_STATE->secondMapId=second_id;MAP_STATE->twoMaps=1;
  data_027c0284=1;
  MAP_STATE->secondMapId=main_id;MAP_STATE->twoMaps=1;
  if(MAP_STATE->coSelectPhase && (hard || war))data_027c0284=0;
  else if(!port_two_front_restore(record->screen))return 0;
 }
 if(main_id==PORT_CRYSTAL_CALAMITY)
  port_campaign_satellite_restore(scene.unk_14,scene.unk_3c);
 extern Unk_021694c0 *data_021694c0;
 *data_021694c0=scene;
 data_022977a4=record->eventScript;
 memcpy(gGameFlagsLow,record->gameFlagsLow,4);gRngState=record->rngState;
 memcpy(&data_022a72c8[1],record->lentSkills,sizeof(record->lentSkills));
 port_cutscene_enable(MAP_STATE->visualMode!=0);
 port_battle_campaign_checkpoint_reset();
 campaign_retail_checkpoint=campaign;
 if(!two && !port_campaign_setup_active() && !port_war_setup_active())port_match_start();
 message="Battle continued.";
 return 1;
}

int port_battle_save_import_retail(const BattleSaveRecord *record)
{
 if(record->maps[0].settings.secondMapId && !port_retail_save_enabled()){
  message="Two-front battles require retail save format.";
  return 0;
 }
 return restore_retail_battle(record,0,0,NULL,0) && port_battle_save_write();
}
