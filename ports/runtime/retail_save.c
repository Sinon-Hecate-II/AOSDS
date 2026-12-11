/* Cartridge record transport. Slot validity and complete-copy selection use
 * the original routines; all byte ranges are checked before copying. */
#include "retail_save.h"
#include "combat_mode_setup.h"
#include "battle_save.h"
#include "campaign_battle.h"
#include "game/save_data.h"
#include "game/map_data.h"
#include "game/unit_stats.h"
#include "game/visual_mode.h"
#include "game/campaign_map.h"
#include "game/unlocks.h"
#include <stdio.h>
#include <stddef.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
SaveBuffer data_02298050;
extern SaveSlotTable data_02297f3c;
extern u32 data_02297fa8[];
int Save_CheckBuffer(void);
u16 Save_FindNewestRecord(int);
static char message[192];
static unsigned imported_mission, imported_done_mask, imported_labs, imported_started;
const char *port_retail_save_message(void){return message;}
unsigned port_retail_campaign_mission(void){return imported_mission;}
unsigned port_retail_campaign_done_mask(void){return imported_done_mask;}
/* Native progress is independent of the original backup image and suspend.
 * Each profile stores completed missions and whether the prologue was seen. */
static char campaign_path[1024];
static unsigned active_profile;

static int save_format(const char *format)
{
 const char *value=getenv("AWDS_SAVE_FORMAT");
 return value && !strcmp(value,format);
}

int port_retail_save_enabled(void){return save_format("retail");}

typedef struct NativeCampaignProgress {
 unsigned flags, discovered_labs;
 u32 checkpoint;
 unsigned checkpoint_best;
 u32 experience[CO_COUNT];
 u8 co_scores[CO_COUNT];
 int has_co_scores;
} NativeCampaignProgress;

static NativeCampaignProgress native_campaign;
static int write_retail_profile(const NativeCampaignProgress *progress,const MapRecord *recap);
static int write_retail_image(const PortRetailSave *save);
static PortRetailSave *open_retail_image(void);
static PortRetailSave *open_global_progress(void);
static int write_native_seed(const PortRetailSave *save);
enum { CAMPAIGN_FORCE_RANK_FLAG = 39, CO_EXPERIENCE_CAP = 100000 };
void PlayRecords_UpdateCoRankTotal(void);
static const char skill_magic[] = "AWDS-FORCE-RANK-1";
static ForceRankSet native_skill_overrides[CO_COUNT];
enum { NO_SKILL_OVERRIDE = 0xff };

static int read_skill_overrides(const char *path)
{
 FILE *in = fopen(path, "rb");
 if (!in) return 0;
 char magic[sizeof(skill_magic)];
 ForceRankSet sets[CO_COUNT];
 int ok = fread(magic, 1, sizeof(magic), in) == sizeof(magic) &&
          !memcmp(magic, skill_magic, sizeof(magic)) &&
          fread(sets, 1, sizeof(sets), in) == sizeof(sets) &&
          fgetc(in) == EOF && !ferror(in);
 fclose(in);
 if (!ok) return 0;
 memcpy(native_skill_overrides, sets, sizeof(sets));
 return 1;
}

static void load_skill_overrides(void)
{
 char path[sizeof(campaign_path) + sizeof(".skills.bak")];
 snprintf(path, sizeof(path), "%s.skills", campaign_path);
 if (!read_skill_overrides(path)) {
  snprintf(path, sizeof(path), "%s.skills.bak", campaign_path);
  if (!read_skill_overrides(path)) return;
 }
 for (unsigned co = 1; co < CO_COUNT; ++co) {
  const u8 *skills = native_skill_overrides[co];
  if (skills[0] == NO_SKILL_OVERRIDE) continue;
  memcpy(data_02290118.forceRankSets[co], skills, sizeof(ForceRankSet));
 }
}
enum { CAMPAIGN_FLAG_PROLOGUE = 1u << 28, CAMPAIGN_FLAG_CREDITS_SEEN = 1u << 29 };
_Static_assert(CAMPAIGN_MISSION_COUNT == 28, "native campaign flag layout");

typedef struct CampaignLabBranch {
 unsigned predecessor, discovery_flag, reward_flag;
} CampaignLabBranch;

/* Source order from CampaignMap_PickNextMission and the lab result scripts. */
static const CampaignLabBranch campaign_labs[PORT_CAMPAIGN_LAB_COUNT] = {
 {9, 96, 101},  /* The Long March: Black Boat */
 {11, 97, 100}, /* Lash's Test: Black Bomb */
 {13, 98, 99},  /* Spiral Garden: Piperunner */
};

int port_campaign_lab_unlocked(unsigned mission)
{
 unsigned lab = mission - PORT_CAMPAIGN_LAB_FIRST_INDEX;
 if (lab >= PORT_CAMPAIGN_LAB_COUNT) return 0;
 unsigned discovered = native_campaign.discovered_labs | imported_labs;
 return (discovered & (1u << lab)) || (port_campaign_progress_done() & (1u << mission));
}

unsigned port_campaign_lab_after(unsigned story_mission)
{
 for (unsigned lab = 0; lab < PORT_CAMPAIGN_LAB_COUNT; ++lab) {
  unsigned mission = PORT_CAMPAIGN_LAB_FIRST_INDEX + lab;
  if (campaign_labs[lab].predecessor == story_mission &&
      port_campaign_lab_unlocked(mission)) return mission;
 }
 return story_mission;
}

unsigned port_campaign_story_after_lab(unsigned lab_mission)
{
 unsigned lab = lab_mission - PORT_CAMPAIGN_LAB_FIRST_INDEX;
 return lab < PORT_CAMPAIGN_LAB_COUNT ? campaign_labs[lab].predecessor + 1 : lab_mission;
}

unsigned port_campaign_pending_lab(unsigned story_mission)
{
 if (!story_mission) return story_mission;
 unsigned lab = port_campaign_lab_after(story_mission - 1);
 if (lab < PORT_CAMPAIGN_LAB_FIRST_INDEX ||
     (port_campaign_progress_done() & (1u << lab))) return story_mission;
 return lab;
}

static int read_campaign_progress(const char *path, NativeCampaignProgress *progress)
{
 FILE *in = fopen(path, "rb");
 if (!in) return 0;
 NativeCampaignProgress saved = {0};
 char line[2048], newline, *tail;
 int ok = 0;
 if (!fgets(line, sizeof(line), in)) goto done;
 if (sscanf(line,"AWDS-CAMPAIGN-1 %8x%c",&saved.flags,&newline) == 2 &&
     newline == '\n') {
  ok = 1;
 } else {
  unsigned checkpoint;
  int version4 = sscanf(line, "AWDS-CAMPAIGN-4 %8x %8x %5u %2x%c", &saved.flags,
                       &checkpoint, &saved.checkpoint_best, &saved.discovered_labs, &newline) == 5;
  if (!version4 && sscanf(line, "AWDS-CAMPAIGN-3 %8x %8x %5u %2x%c", &saved.flags,
             &checkpoint, &saved.checkpoint_best, &saved.discovered_labs, &newline) != 5 &&
      sscanf(line, "AWDS-CAMPAIGN-2 %8x %8x %5u%c", &saved.flags, &checkpoint,
             &saved.checkpoint_best, &newline) != 4) goto done;
  if (newline != '\n' || saved.checkpoint_best > UINT16_MAX ||
      (!checkpoint && saved.checkpoint_best) ||
      saved.discovered_labs >= (1u << PORT_CAMPAIGN_LAB_COUNT)) goto done;
  saved.checkpoint = checkpoint;
  if (!fgets(line,sizeof(line),in)) goto done;
  const char *cursor = line;
  for (unsigned co = 1; co < CO_COUNT; ++co) {
   if (*cursor < '0' || *cursor > '9') goto done;
   unsigned long value = strtoul(cursor,&tail,10);
   if (value > CO_EXPERIENCE_CAP || *tail != (co+1 == CO_COUNT ? '\n' : ' ')) goto done;
   saved.experience[co] = (u32)value;
   cursor = tail + 1;
  }
  if(version4){
   if(!fgets(line,sizeof(line),in))goto done;
   cursor=line;
   for(unsigned co=1;co<CO_COUNT;++co){
    if(*cursor<'0' || *cursor>'9')goto done;
    unsigned long value=strtoul(cursor,&tail,10);
    if(value>255 || *tail!=(co+1==CO_COUNT?'\n':' '))goto done;
    saved.co_scores[co]=value;
    cursor=tail+1;
   }
   saved.has_co_scores=1;
  }
  ok = 1;
 }
 ok = ok && !(saved.flags >> 30) && fgetc(in) == EOF && !ferror(in);
 if (ok) *progress = saved;
 done:
 fclose(in);
 return ok;
}

static void apply_campaign_experience(void)
{
 for (unsigned co = 1; co < CO_COUNT; ++co) {
  u32 experience = native_campaign.experience[co];
  if (experience > gPlayRecords.coRecords[co].experience)
   gPlayRecords.coRecords[co].experience = experience;
  if (gPlayRecords.coRecords[co].experience >= 1000)
   GameFlag_Set(CAMPAIGN_FORCE_RANK_FLAG, 1);
 }
 PlayRecords_UpdateCoRankTotal();
}

static const char *campaign_base(void)
{
 const char *base=getenv("AWDS_CAMPAIGN_SAVE");
 return base && *base?base:"awds-campaign.save";
}

unsigned port_campaign_active_profile(void){return active_profile;}

void port_campaign_progress_open(unsigned profile)
{
 campaign_path[0]=0;
 native_campaign = (NativeCampaignProgress){0};
 memset(native_skill_overrides, NO_SKILL_OVERRIDE, sizeof(native_skill_overrides));
 if(profile>=SAVE_PROFILE_COUNT)return;
 active_profile=profile;
 if(port_retail_save_enabled())return;
 int size=snprintf(campaign_path,sizeof(campaign_path),"%s.%u",campaign_base(),profile+1);
 if(size<0 || size>=(int)sizeof(campaign_path)){campaign_path[0]=0;return;}
 char backup[sizeof(campaign_path)+4];
 snprintf(backup,sizeof(backup),"%s.bak",campaign_path);
 if (read_campaign_progress(campaign_path,&native_campaign) ||
     read_campaign_progress(backup,&native_campaign)) {
  if(native_campaign.has_co_scores)memcpy(data_02290118.coScore,native_campaign.co_scores,CO_COUNT);
  apply_campaign_experience();
  if(native_campaign.flags & CAMPAIGN_FLAG_CREDITS_SEEN) GameFlag_Set(57,1);
  if(native_campaign.flags & (1u << (PORT_CAMPAIGN_STORY_COUNT-1)))
   GameFlag_Set(0x21,1);
  for (unsigned lab = 0; lab < PORT_CAMPAIGN_LAB_COUNT; ++lab) {
   if (native_campaign.discovered_labs & (1u << lab))
    GameFlag_Set(campaign_labs[lab].discovery_flag, 1);
   if (native_campaign.flags & (1u << (PORT_CAMPAIGN_LAB_FIRST_INDEX + lab)))
    GameFlag_Set(campaign_labs[lab].reward_flag, 1);
  }
 }
 load_skill_overrides();
}

unsigned port_campaign_progress_done(void)
{
 return imported_done_mask | (native_campaign.flags & (CAMPAIGN_FLAG_PROLOGUE-1));
}

static unsigned advance_past_cleared(unsigned mission,unsigned cleared)
{
 while(mission<PORT_CAMPAIGN_LAB_FIRST_INDEX && (cleared & (1u<<mission)))++mission;
 return mission;
}

unsigned port_campaign_progress_mission(void)
{
 return advance_past_cleared(imported_mission,port_campaign_progress_done());
}

int port_campaign_progress_exists(void)
{
 return imported_started || imported_mission || imported_done_mask || native_campaign.flags;
}

static int write_campaign_file(const char *path, const void *data, size_t length)
{
 char temporary[1100],backup[1100];
 if(snprintf(temporary,sizeof(temporary),"%s.tmp",path)>=(int)sizeof(temporary) ||
    snprintf(backup,sizeof(backup),"%s.bak",path)>=(int)sizeof(backup))return 0;
 FILE *out = fopen(temporary, "wb");
 if (!out) return 0;
 int ok = fwrite(data, 1, length, out) == length && fflush(out) == 0;
 if (fclose(out)) ok = 0;
 if (ok && !rename(temporary, path)) {
  remove(backup);
  return 1;
 }
 /* Keep the previous file available if Windows requires a two-step rename. */
 if (ok && !rename(path, backup)) {
  if (!rename(temporary, path)) {
   remove(backup);
   return 1;
  }
  rename(backup, path);
 }
 remove(temporary);
 return 0;
}

static int write_campaign_progress(const NativeCampaignProgress *progress)
{
 if (port_retail_save_enabled())return write_retail_profile(progress,NULL);
 if (!campaign_path[0]) return 1;
 char file[2048];
 int length = snprintf(file, sizeof(file), "AWDS-CAMPAIGN-4 %08x %08x %u %02x\n",
                       progress->flags, (unsigned)progress->checkpoint,
                       progress->checkpoint_best, progress->discovered_labs);
 if (length < 0 || (size_t)length >= sizeof(file)) return 0;
 for (unsigned co = 1; co < CO_COUNT; ++co) {
  int written = snprintf(file+length,sizeof(file)-(size_t)length,"%u%c",
                         (unsigned)progress->experience[co],co+1 == CO_COUNT ? '\n' : ' ');
  if (written < 0 || (size_t)written >= sizeof(file)-(size_t)length) return 0;
  length += written;
 }
 for(unsigned co=1;co<CO_COUNT;++co){
  int written=snprintf(file+length,sizeof(file)-(size_t)length,"%u%c",
                       data_02290118.coScore[co],co+1==CO_COUNT?'\n':' ');
  if(written<0 || (size_t)written>=sizeof(file)-(size_t)length)return 0;
  length+=written;
 }
 return write_campaign_file(campaign_path,file,(size_t)length);
}

unsigned port_campaign_progress_checkpoint_best(u32 checkpoint)
{
 return checkpoint && checkpoint == native_campaign.checkpoint ? native_campaign.checkpoint_best : 0;
}

int port_campaign_progress_finish(unsigned mission, unsigned won, u32 checkpoint,
                                  unsigned score, const u32 experience[CO_COUNT],
                                  unsigned rank_total, unsigned days, unsigned battle_score)
{
 if (mission >= CAMPAIGN_MISSION_COUNT) return 0;
 NativeCampaignProgress next = native_campaign;
 if (won) {
  next.flags |= 1u << mission;
  for (unsigned lab = 0; lab < PORT_CAMPAIGN_LAB_COUNT; ++lab) {
   if (campaign_labs[lab].predecessor == mission &&
       GameFlag_IsSet(campaign_labs[lab].discovery_flag)) next.discovered_labs |= 1u << lab;
  }
 }
 if (checkpoint) {
  unsigned best = port_campaign_progress_checkpoint_best(checkpoint);
  next.checkpoint = checkpoint;
  next.checkpoint_best = score > best ? score : best;
 }
 for (unsigned co = 1; co < CO_COUNT; ++co) next.experience[co] = experience[co];
 unsigned clear_flag=data_02290118.hardMode?34:33;
 int previous_clear=GameFlag_IsSet(clear_flag);
 /* Retail counts a new final-map clear once per completed campaign, not
  * each time the player reopens its Ending slot. */
 u32 *clear_count=data_02290118.hardMode?&gPlayRecords.unk_38c:&gPlayRecords.unk_388;
 u32 previous_count=*clear_count;
 if(won && mission==PORT_CAMPAIGN_STORY_COUNT-1 && !data_02290118.unk_08 &&
    !(port_campaign_progress_done() & (1u<<mission)) && *clear_count<999999)
  ++*clear_count;
 if(won && mission==PORT_CAMPAIGN_STORY_COUNT-1)GameFlag_Set(clear_flag,1);
 int saved;
 if(port_retail_save_enabled() && won && days){
  MapRecord recap={.mapIndex=mission,.days=days>4095?4095:days,
                   .score=battle_score>4095?4095:battle_score};
  saved=write_retail_profile(&next,&recap);
 }else saved=write_campaign_progress(&next);
 if(!saved){GameFlag_Set(clear_flag,previous_clear);*clear_count=previous_count;return 0;}

 native_campaign = next;
 if (rank_total) GameFlag_Set(CAMPAIGN_FORCE_RANK_FLAG, 1);
 for (unsigned co = 1; co < CO_COUNT; ++co) gPlayRecords.coRecords[co].experience = experience[co];
 gPlayRecords.coRankTotal = rank_total;
 return 1;
}

int port_campaign_progress_save_skills(unsigned co, const ForceRankSet skills)
{
 if (co == CO_NONE || co >= CO_COUNT) return 0;
 if (port_retail_save_enabled()) {
  ForceRankSet previous;
  memcpy(previous,data_02290118.forceRankSets[co],sizeof(previous));
  memcpy(data_02290118.forceRankSets[co],skills,sizeof(previous));
  if(write_retail_profile(&native_campaign,NULL))return 1;
  memcpy(data_02290118.forceRankSets[co],previous,sizeof(previous));
  return 0;
 }
 if (campaign_path[0]) {
  char path[sizeof(campaign_path) + sizeof(".skills")];
  u8 file[sizeof(skill_magic) + sizeof(native_skill_overrides)];
  memcpy(file, skill_magic, sizeof(skill_magic));
  memcpy(file + sizeof(skill_magic), native_skill_overrides, sizeof(native_skill_overrides));
  memcpy(file + sizeof(skill_magic) + co * sizeof(ForceRankSet), skills, sizeof(ForceRankSet));
  snprintf(path, sizeof(path), "%s.skills", campaign_path);
  if (!write_campaign_file(path, file, sizeof(file))) return 0;
  memcpy(native_skill_overrides[co], skills, sizeof(ForceRankSet));
 }
 memcpy(data_02290118.forceRankSets[co], skills, sizeof(ForceRankSet));
 return 1;
}

static void port_campaign_progress_record(unsigned flags)
{
 if(!campaign_path[0] && !port_retail_save_enabled())return;
 NativeCampaignProgress next = native_campaign;
 next.flags |= flags;
 if (next.flags == native_campaign.flags) return;
 if (write_campaign_progress(&next)) native_campaign = next;
 else fprintf(stderr,"Could not save campaign checkpoint to %s.\n",campaign_path);
}

void port_campaign_progress_started(void){port_campaign_progress_record(CAMPAIGN_FLAG_PROLOGUE);}
int port_campaign_progress_credits_seen(void)
{
 int was_seen=GameFlag_IsSet(57);
 NativeCampaignProgress next=native_campaign;
 next.flags |= CAMPAIGN_FLAG_CREDITS_SEEN;
 GameFlag_Set(57,1);
 if (!campaign_path[0] && !port_retail_save_enabled()) return 1;
 int ok;
 if (port_retail_save_enabled()) {
  PortRetailSave *save=open_retail_image();
  ok=0;
  if(save){
   save->progress.gameFlagsMid.value[(57-32)/8]|=1u<<((57-32)%8);
   ok=write_retail_image(save);
   free(save);
  }
 }else ok=write_campaign_progress(&next);
 if (ok) { native_campaign=next; return 1; }
 GameFlag_Set(57,was_seen);
 return 0;
}

/* Apply only the post-credits rewards. Do not rewrite active profiles,
 * unrelated progress or the record ordering in the cartridge image. */
int port_campaign_progress_awards(const u8 cos[3],unsigned wallpaper_flag)
{
 if(!cos || (wallpaper_flag && wallpaper_flag!=61 && wallpaper_flag!=62))return 0;
 for(unsigned i=0;i<3;++i)if(cos[i]>=CO_COUNT)return 0;
 if(!cos[0]&&!cos[1]&&!cos[2]&&!wallpaper_flag)return 1;
 PortRetailSave *save=open_global_progress();if(!save)return 0;
 if(!port_retail_save_enabled()){
  /* Native global progress uses the current session state, including on first save. */
  save->progress.playRecords=gPlayRecords;save->progress.gameFlagsMid=gGameFlagsMid;
 }
 int changed=!port_retail_save_enabled();
 for(unsigned i=0;i<3;++i)if(cos[i]&&!save->progress.playRecords.coRecords[cos[i]].available){
  save->progress.playRecords.coRecords[cos[i]].available=1;changed=1;
 }
 if(wallpaper_flag){
  unsigned bit=1u<<((wallpaper_flag-32)%8);
  u8 *value=&save->progress.gameFlagsMid.value[(wallpaper_flag-32)/8];
  if(!(*value&bit)){*value|=bit;changed=1;}
 }
 int ok=!changed || (port_retail_save_enabled()?write_retail_image(save):write_native_seed(save));free(save);
 if(ok){
  for(unsigned i=0;i<3;++i)if(cos[i])gPlayRecords.coRecords[cos[i]].available=1;
  if(wallpaper_flag)GameFlag_Set(wallpaper_flag,1);
 }
 return ok;
}

void port_campaign_progress_clear(unsigned mission)
{
 if(mission>=CAMPAIGN_MISSION_COUNT)return;
 /* CampaignTask_SetClearFlags makes Hard Campaign purchasable after the
  * last Normal story map. The purchased bit is a separate retail flag. */
 if(mission==PORT_CAMPAIGN_STORY_COUNT-1)
  GameFlag_Set(data_02290118.hardMode?0x22:0x21,1);
 port_campaign_progress_record(1u<<mission);
}

static int error(char *out,unsigned cap,const char *why){if(cap)snprintf(out,cap,"%s",why);return 0;}
static int assemble(const SaveBuffer *slots,int id,void *out,size_t length,int authoritative){
 unsigned char *seen=calloc(length,1);unsigned used=0,count=0;int ok=0;
 if(!seen)return 0;
 u16 best=Save_FindNewestRecord(id);if(best==0xffff)goto done;
 unsigned parts=(data_02297f3c.part[best]&15)+1;
 for(unsigned i=0;i<SAVE_SLOT_COUNT;++i){
  int chosen=!!(data_02297f3c.flags[i]&SAVE_SLOT_MARK);
  if(authoritative && data_02297f3c.id[i]==id && !chosen)goto done;
  if(!chosen)continue;
  const SaveBuffer *s=&slots[i];
  if(s->recordId!=id || (unsigned)(s->part&15)+1!=parts || s->destOffset>length || s->dataLength>length-s->destOffset || !s->dataLength || s->dataLength>sizeof(s->data))goto done;
  for(unsigned j=0;j<s->dataLength;++j){unsigned at=s->destOffset+j;if(seen[at])goto done;seen[at]=1;((u8*)out)[at]=s->data[j];++used;}
  ++count;
 }
 ok=used==length && count==parts;
 done:free(seen);return ok;
}
enum { RETAIL_CHIP_SIZE = 0x40000 };

static int read_retail_slots(FILE *file,SaveBuffer *slots)
{
 static const char footer_start[] =
  "|<--Snip above here to create a raw sav by excluding this DeSmuME savedata footer:";
 static const char footer_end[] = "|-DESMUME SAVE-|";
 enum { METADATA_SIZE = 24 };
 const long footer_size=sizeof(footer_start)-1+METADATA_SIZE+sizeof(footer_end)-1;
 if(fseek(file,0,SEEK_END))return 0;
 long size=ftell(file), missing=0;
 if(size>=footer_size && size<RETAIL_CHIP_SIZE+footer_size){
  const long payload=size-footer_size;
  char start[sizeof(footer_start)-1],end[sizeof(footer_end)-1];
  unsigned char capacity[4];
  if(!fseek(file,payload,SEEK_SET) &&
     fread(start,1,sizeof(start),file)==sizeof(start) &&
     !memcmp(start,footer_start,sizeof(start)) &&
     fread(capacity,1,sizeof(capacity),file)==sizeof(capacity) &&
     !memcmp(capacity,"\0\0\4\0",sizeof(capacity)) &&
     !fseek(file,-(long)sizeof(end),SEEK_END) &&
     fread(end,1,sizeof(end),file)==sizeof(end) &&
     !memcmp(end,footer_end,sizeof(end))){
   /* Recover complete slots only. Checksums and the slot table reject
    * records that need any of the missing bytes from the first slot. */
   missing=RETAIL_CHIP_SIZE-payload;
  }
 }
 if(missing>=(long)sizeof(*slots) || (!missing && size<RETAIL_CHIP_SIZE))return 0;
 if(fseek(file,0,SEEK_SET))return 0;
 if(missing){
  memset(&slots[0],0xff,sizeof(slots[0]));
  if(fseek(file,(long)sizeof(*slots)-missing,SEEK_SET))return 0;
  return fread(slots+1,sizeof(*slots),SAVE_SLOT_COUNT-1,file)==SAVE_SLOT_COUNT-1;
 }
 return fread(slots,sizeof(*slots),SAVE_SLOT_COUNT,file)==SAVE_SLOT_COUNT;
}

static DesignMapRecord imported_design_maps[LINK_DESIGN_MAPS_PER_PLAYER];
static unsigned imported_design_mask;

const DesignMapRecord *port_retail_design_map(unsigned slot)
{
 if(slot>=LINK_DESIGN_MAPS_PER_PLAYER || !(imported_design_mask&(1u<<slot)))
  return NULL;
 return &imported_design_maps[slot];
}

int port_retail_design_record_valid(const DesignMapRecord *map)
{
 unsigned cells=(unsigned)map->width*map->height;
 /* The retail editor uses a 30 by 20 map. Leave room for smaller records. */
 if(!cells || map->width>30 || map->height>20 || cells>sizeof(map->units) ||
    map->playerCount<2 || map->playerCount>4)
  return 0;
 unsigned army_colours=0, units[ARMY_SLOT_COUNT]={0};
 for(unsigned player=1;player<=map->playerCount;++player){
  unsigned colour=map->armyColours[player];
  if(!colour || colour>=ARMY_COLOUR_COUNT || (army_colours&(1u<<colour)))return 0;
  army_colours|=1u<<colour;
 }
 for(unsigned cell=0;cell<cells;++cell){
  if(map->tileCodes[cell]>=MAP_TILE_CODE_COUNT)return 0;
  unsigned unit=map->units[cell];
  if(!unit)continue;
  unsigned player=(unit>>6)+1, type=unit&63;
  if(player>map->playerCount || !type || type>=UNIT_TYPE_COUNT || ++units[player]>50)
   return 0;
 }
 return 1;
}

int port_retail_save_read(const char *path,PortRetailSave *out,char *why,unsigned cap){
 FILE *f=fopen(path,"rb");if(!f)return error(why,cap,"Could not open retail save.");
 SaveBuffer *slots=malloc(SAVE_SLOT_COUNT*sizeof(*slots));if(!slots){fclose(f);return error(why,cap,"Not enough memory for retail save.");}
 /* Raw backup chip is 0x40000, including unused bytes beyond the 21 slots. */
 int ok=0;SaveSlotTable table=data_02297f3c;u32 counters[42];SaveBuffer buffer=data_02298050;
 memcpy(counters,data_02297fa8,sizeof(counters));memset(out,0,sizeof(*out));
 if(!read_retail_slots(f,slots)){error(why,cap,"Retail save is truncated or has an unsupported backup format.");goto done;}
 memset(&data_02297f3c,0,sizeof(data_02297f3c));memset(data_02297f3c.id,0xff,SAVE_SLOT_COUNT);
 for(unsigned i=0;i<SAVE_SLOT_COUNT;++i){data_02298050=slots[i];if(!Save_CheckBuffer()){
  data_02297f3c.id[i]=slots[i].recordId;data_02297f3c.part[i]=slots[i].part;data_02297fa8[i]=slots[i].counter;
 }}
 u16 newest=Save_FindNewestRecord(0);if(newest==0xffff){error(why,cap,"No complete retail version-29 progress record found.");goto done;}
 unsigned first=SAVE_SLOT_COUNT;for(unsigned i=0;i<SAVE_SLOT_COUNT;++i)if((data_02297f3c.flags[i]&SAVE_SLOT_MARK) && !(slots[i].part&0xf0))first=i;
 if(first==SAVE_SLOT_COUNT || !assemble(slots,0,&out->progress,sizeof(out->progress),0)){error(why,cap,"Retail progress has invalid lengths, gaps or overlapping parts.");goto done;}
 for(unsigned i=0;i<SAVE_SLOT_COUNT;++i){unsigned id=slots[first].slotIds[i];
  if(id!=0xff && (data_02297f3c.id[i]!=id)){error(why,cap,"Retail slot table references a damaged or mismatched slot.");goto done;}
  data_02297f3c.id[i]=id;
 }
 /* Missing or incomplete optional battles do not invalidate good progress. */
 for(unsigned id=1;id<=6;++id)if(assemble(slots,id,&out->battles[id-1],sizeof(BattleSaveRecord),1))out->battle_mask|=1u<<id;
 /* DesignMap_LoadRecord uses one global record per slot, starting at ID 7. */
 for(unsigned slot=0;slot<LINK_DESIGN_MAPS_PER_PLAYER;++slot){
  DesignMapRecord *map=&out->design_maps[slot];
  if(assemble(slots,7+slot,map,sizeof(*map),1) && port_retail_design_record_valid(map))
   out->design_mask|=1u<<slot;
 }
 for(unsigned i=0;i<2;++i)
  if(assemble(slots,10+i,&out->suspend_maps[i],sizeof(out->suspend_maps[i]),1))
   out->suspend_map_mask|=1u<<i;
 ok=1;if(cap)*why=0;
 done:memcpy(data_02297fa8,counters,sizeof(counters));data_02297f3c=table;data_02298050=buffer;fclose(f);free(slots);return ok;
}
static const char *path(void){const char *p=getenv("AWDS_RETAIL_SAVE");return p && *p?p:"awds-retail.sav";}
static const char *native_seed_path(void)
{
 const char *value=getenv("AWDS_NATIVE_IMPORT");
 return value && *value?value:"awds-imported.save";
}

static const char native_seed_magic[]="AWDS-IMPORT-1";

static int read_native_seed(PortRetailSave *save)
{
 FILE *file=fopen(native_seed_path(),"rb");
 if(!file)return 0;
 char magic[sizeof(native_seed_magic)];
 int ok=fread(magic,1,sizeof(magic),file)==sizeof(magic) &&
  !memcmp(magic,native_seed_magic,sizeof(magic)) &&
  fread(save,1,sizeof(*save),file)==sizeof(*save) &&
  fgetc(file)==EOF && !ferror(file) && !(save->design_mask>>LINK_DESIGN_MAPS_PER_PLAYER);
 fclose(file);
 if(ok)for(unsigned slot=0;slot<LINK_DESIGN_MAPS_PER_PLAYER;++slot)
  if((save->design_mask&(1u<<slot)) && !port_retail_design_record_valid(&save->design_maps[slot]))return 0;
 return ok;
}

static int write_native_seed(const PortRetailSave *save)
{
 size_t length=sizeof(native_seed_magic)+sizeof(*save);
 u8 *data=malloc(length);
 if(!data)return 0;
 memcpy(data,native_seed_magic,sizeof(native_seed_magic));
 memcpy(data+sizeof(native_seed_magic),save,sizeof(*save));
 int ok=write_campaign_file(native_seed_path(),data,length);
 free(data);
 return ok;
}

static void make_slot(SaveBuffer *slot,unsigned id,const void *record,size_t size,
                      const u8 table[SAVE_SLOT_COUNT])
{
 memset(slot,0,sizeof(*slot));
 slot->magic=SAVE_MAGIC;
 slot->version=29;
 slot->unk_04=0x55;
 slot->endMark=0xaa;
 slot->counter=1;
 slot->recordId=id;
 slot->dataLength=size;
 memcpy(slot->data,record,size);
 memcpy(slot->slotIds,table,SAVE_SLOT_COUNT);
 slot->checksumInv=0xff;
 u8 sum=0;
 const u8 *bytes=(const u8 *)slot;
 for(size_t i=0;i<sizeof(*slot);++i)sum+=bytes[i];
 slot->checksum=sum;
 slot->checksumInv=(u8)~sum;
}

static int write_retail_image(const PortRetailSave *save)
{
 /* A modded layout must never be labelled as the retail version. */
 if(SAVE_VERSION!=29 || sizeof(save->progress)!=0x1684)return 0;
 u8 *chip=malloc(RETAIL_CHIP_SIZE);
 if(!chip)return 0;
 memset(chip,0xff,RETAIL_CHIP_SIZE);
 SaveBuffer *slots=(SaveBuffer *)chip;
 u8 table[SAVE_SLOT_COUNT];
 memset(table,0xff,sizeof(table));
 table[0]=0;
 for(unsigned id=1;id<=6;++id)if(save->battle_mask&(1u<<id))table[id]=id;
 for(unsigned i=0;i<LINK_DESIGN_MAPS_PER_PLAYER;++i)
  if(save->design_mask&(1u<<i))table[i+7]=i+7;
 for(unsigned i=0;i<2;++i)if(save->suspend_map_mask&(1u<<i))table[i+10]=i+10;
 make_slot(&slots[0],0,&save->progress,sizeof(save->progress),table);
 for(unsigned id=1;id<=6;++id)if(table[id]!=0xff)
  make_slot(&slots[id],id,&save->battles[id-1],sizeof(save->battles[0]),table);
 for(unsigned i=0;i<LINK_DESIGN_MAPS_PER_PLAYER;++i)if(table[i+7]!=0xff)
  make_slot(&slots[i+7],i+7,&save->design_maps[i],sizeof(save->design_maps[i]),table);
 for(unsigned i=0;i<2;++i)if(table[i+10]!=0xff)
  make_slot(&slots[i+10],i+10,&save->suspend_maps[i],sizeof(save->suspend_maps[i]),table);
 int ok=write_campaign_file(path(),chip,RETAIL_CHIP_SIZE);
 free(chip);
 return ok;
}

static PortRetailSave *open_retail_image(void)
{
 PortRetailSave *save=calloc(1,sizeof(*save));
 if(!save)return NULL;
 FILE *file=fopen(path(),"rb");
 if(file){
  fclose(file);
  if(port_retail_save_read(path(),save,message,sizeof(message)))return save;
  free(save);
  return NULL;
 }
 if(errno!=ENOENT){free(save);return NULL;}
 save->progress.gameFlagsMid=gGameFlagsMid;
 save->progress.playRecords=gPlayRecords;
 save->progress.playRecords.unk_15=2;
 save->progress.playRecords.campaignAiBehaviour=2;
 for(unsigned co=1;co<CO_COUNT;++co)
  save->progress.playRecords.coRecords[co].forceRankSetByPlayer=0xe4;
 save->progress.playRecords.warRoomAiBehaviour=2;
 for(unsigned i=0;i<SAVE_PROFILE_COUNT;++i){
  CampaignMapState initial={.playedMission=CAMPAIGN_MISSION_COUNT};
  memcpy(&save->progress.unk_1534[i],&initial,sizeof(initial));
 }
 return save;
}

/* Preserve all unrelated save blocks, including campaign suspends and custom maps.
 * Native profiles use the existing native import container for global records. */
static PortRetailSave *open_global_progress(void){
 PortRetailSave *save;
 if(port_retail_save_enabled())save=open_retail_image();
 else {
  save=calloc(1,sizeof(*save));
  if(save && !read_native_seed(save)){
   FILE *old=fopen(native_seed_path(),"rb");
   if(old){fclose(old);free(save);return 0;}
   if(errno!=ENOENT){free(save);return 0;}
   memset(save,0,sizeof(*save));
   for(unsigned i=0;i<SAVE_PROFILE_COUNT;++i){CampaignMapState state={.playedMission=CAMPAIGN_MISSION_COUNT};memcpy(&save->progress.unk_1534[i],&state,sizeof(state));}
  }
 }
 return save;
}
/* Atomic global progress update; other record IDs and blocks are retained. */
int port_combat_checkpoint_read(u8 raw[24]){
 PortRetailSave *save=open_global_progress();if(!save)return 0;
 PortCombatSetup setup;unsigned stage,difficulty;uint32_t dead;
 int ok=port_cm_checkpoint_decode(&setup,&stage,&difficulty,&dead,(const u8*)&save->progress.unk_15a4);
 if(ok)memcpy(raw,&save->progress.unk_15a4,24);free(save);return ok;
}
int port_combat_checkpoint_commit(const u8 raw[24],int cleared_difficulty){
 PortCombatSetup setup;unsigned stage,difficulty;uint32_t dead;
 if(raw ? (cleared_difficulty!=-1||!port_cm_checkpoint_decode(&setup,&stage,&difficulty,&dead,raw)) : (cleared_difficulty<0||cleared_difficulty>2))return 0;
 PortRetailSave *save=open_global_progress();if(!save)return 0;
 if(raw)memcpy(&save->progress.unk_15a4,raw,24);
 else {save->progress.unk_15a4.unk_16=0;
  PlayRecords old=gPlayRecords;SaveGameFlagsMid flags=gGameFlagsMid;
  if(gPlayRecords.combatClears[cleared_difficulty]<999999)++gPlayRecords.combatClears[cleared_difficulty];GameFlag_Set(42,1);
  save->progress.playRecords=gPlayRecords;save->progress.gameFlagsMid=gGameFlagsMid;
  int ok=port_retail_save_enabled()?write_retail_image(save):write_native_seed(save);free(save);
  if(!ok){gPlayRecords=old;gGameFlagsMid=flags;}return ok;
 }
 int ok=port_retail_save_enabled()?write_retail_image(save):write_native_seed(save);free(save);return ok;
}
static int write_war_progress(int finish){
 PortRetailSave *save=open_global_progress();
 if(!save)return 0;
 save->progress.playRecords=gPlayRecords;
 save->progress.gameFlagsMid=gGameFlagsMid;
 if(finish){save->battle_mask&=~(1u<<5);save->progress.playRecords.unk_0b=0;}
 int ok=port_retail_save_enabled()?write_retail_image(save):write_native_seed(save);
 if(ok && finish)gPlayRecords.unk_0b=0;
 free(save);return ok;
}
/* Record 1 and the course block must be committed together. The original
 * between-map checkpoint has mapIndex != 0, but no battle flag/record. */
extern Unk_022a7b80 data_022a7b80;
int port_survival_progress_read(Unk_022a7b80 *run,int *has_battle){
 PortRetailSave *save=open_global_progress();if(!save)return 0;
 int active=save->progress.playRecords.unk_0d!=0 || save->progress.unk_1590.mapIndex!=0;
 if(active){*run=save->progress.unk_1590;*has_battle=save->progress.playRecords.unk_0d && !!(save->battle_mask&(1u<<1));
  if(!*has_battle && !run->mapIndex)active=0;
 }
 free(save);return active;
}
int port_survival_progress_commit(const BattleSaveRecord *battle,int active){
 PortRetailSave *save=open_global_progress();if(!save)return 0;
 save->progress.playRecords=gPlayRecords;save->progress.gameFlagsMid=gGameFlagsMid;
 save->progress.playRecords.unk_0d=!!(active && battle);
 if(active)save->progress.unk_1590=data_022a7b80;
 else memset(&save->progress.unk_1590,0,sizeof(save->progress.unk_1590));
 if(active && battle){save->battles[0]=*battle;save->battle_mask|=1u<<1;}
 else save->battle_mask&=~(1u<<1);
 int ok=port_retail_save_enabled()?write_retail_image(save):write_native_seed(save);
 if(ok)gPlayRecords.unk_0d=!!(active && battle);
 free(save);return ok;
}
int port_war_progress_save(void){return write_war_progress(0);}
/* Only appearance fields belong to this transaction. Include previous
 * uncommitted session edits (retail No keeps them in RAM). */
int port_co_custom_progress_save(u32 changed){
 if(!changed)return 1;
 if(!port_retail_save_enabled())return port_war_progress_save();
 PortRetailSave *save=open_global_progress();if(!save)return 0;
 for(unsigned co=1;co<CO_COUNT;++co){
  save->progress.playRecords.coRecords[co].paletteVariant=gPlayRecords.coRecords[co].paletteVariant;
  save->progress.playRecords.coRecords[co].pictureVariant=gPlayRecords.coRecords[co].pictureVariant;
 }
 int ok=write_retail_image(save);free(save);return ok;
}
int port_war_progress_finish(void){return write_war_progress(1);}
int port_war_progress_save_skills(unsigned co,const ForceRankSet skills){
 if(!co || co>=CO_COUNT)return 0;
 ForceRankSet old;memcpy(old,gPlayRecords.coRecords[co].setMode1,sizeof(old));
 memcpy(gPlayRecords.coRecords[co].setMode1,skills,sizeof(old));
 if(port_war_progress_save())return 1;
 memcpy(gPlayRecords.coRecords[co].setMode1,old,sizeof(old));return 0;
}
int port_retail_save_prepare(void)
{
 if(!port_retail_save_enabled())return 1;
 if(SAVE_VERSION!=29 || sizeof(SaveProgressBlocks)!=0x1684)return 0;
 PortRetailSave *save=open_retail_image();
 if(!save)return 0;
 FILE *file=fopen(path(),"rb");
 int ok=file!=NULL;
 if(file)fclose(file);
 else ok=write_retail_image(save);
 free(save);
 return ok;
}

static int write_retail_profile(const NativeCampaignProgress *progress,const MapRecord *recap)
{
 extern u8 gGameFlagsHigh[8];
 PortRetailSave *save=open_retail_image();
 if(!save)return 0;
 save->progress.gameFlagsMid=gGameFlagsMid;
 save->progress.playRecords=gPlayRecords;
 /* Profile headers are stored separately in the global progress block. */
 Unk_02290118 *profile=&save->progress.profileBlocks[active_profile].progress;
 *profile=data_02290118;
 profile->unk_00=active_profile;
 if(!profile->unk_03)profile->unk_03=1;
 profile->unk_05=0;
 profile->unk_06=profile->unk_0c=profile->unk_0e=0;
 memcpy(profile->flagsHigh,gGameFlagsHigh,sizeof(profile->flagsHigh));
 save->progress.playRecords.unk_11=active_profile;
 CampaignMapState map;
 memcpy(&map,&save->progress.unk_1534[active_profile],sizeof(map));
 unsigned cleared=imported_done_mask | (progress->flags & (CAMPAIGN_FLAG_PROLOGUE-1));
 for(unsigned i=0;i<CAMPAIGN_MISSION_COUNT;++i)if(cleared&(1u<<i))map.flags[i]|=1;
 map.mission=advance_past_cleared(imported_mission,cleared);
 if(recap){
  map.playedMission=recap->mapIndex;
  unsigned id=active_profile+2;
  if((save->battle_mask&(1u<<id)) &&
     save->battles[id-1].maps[0].unk_6c.mapId==PORT_CAMPAIGN_FIRST+recap->mapIndex){
   save->battle_mask&=~(1u<<id);
   if(id==2)save->progress.playRecords.unk_08=0;
   if(id==3)save->progress.playRecords.unk_09=0;
   if(id==4)save->progress.playRecords.unk_0a=0;
  }
 }
 if(map.mission>=PORT_CAMPAIGN_LAB_FIRST_INDEX){
  map.mission=PORT_CAMPAIGN_LAB_FIRST_INDEX-1;
  profile->unk_04=0xff;
 }else{
  for(unsigned lab=0;lab<PORT_CAMPAIGN_LAB_COUNT;++lab)
   if((progress->discovered_labs&(1u<<lab)) &&
      map.mission==campaign_labs[lab].predecessor+1 &&
      !(cleared&(1u<<(PORT_CAMPAIGN_LAB_FIRST_INDEX+lab))))
    map.mission=PORT_CAMPAIGN_LAB_FIRST_INDEX+lab;
 }
 if(recap){
  for(unsigned i=0;i<CAMPAIGN_MISSION_COUNT;++i){
   MapRecord *entry=&profile->records[i];
   if(!entry->days || entry->mapIndex==recap->mapIndex){
    if(!entry->days && i+1<CAMPAIGN_MISSION_COUNT)profile->records[i+1].days=0;
    *entry=*recap;
    break;
   }
  }
 }
 /* The original Campaign_FinishMap updates only the current difficulty's
  * best average, using the stored completion-order record list including
  * the final mission just recorded. Never invent records for an old save. */
 if(recap && recap->mapIndex==PORT_CAMPAIGN_STORY_COUNT-1){
  unsigned total=0,count=0,hard=!!profile->hardMode;
  while(count<CAMPAIGN_MISSION_COUNT && profile->records[count].days){
   total+=profile->records[count].score;++count;
  }
  if(count && total/count>save->progress.playRecords.campaignBestAverage[hard])
   save->progress.playRecords.campaignBestAverage[hard]=total/count;
 }
 if(profile->unk_04!=0xff){
  unsigned next=0;
  while(next<CAMPAIGN_MISSION_COUNT && profile->records[next].days)++next;
  profile->unk_04=next+1;
 }
 unsigned selected_record=active_profile+2;
 if(save->battle_mask&(1u<<selected_record)){
  const BattleSaveMap *resume=&save->battles[selected_record-1].maps[0];
  const ProfileHeader *prior=&save->progress.playRecords.profiles[active_profile];
  profile->unk_05=1;
  profile->unk_06=resume->day;
  profile->unk_0c=resume->unk_6c.mapId;
  if(prior->unk_0c==profile->unk_0c)profile->unk_0e=prior->unk_0e;
  if(profile->unk_0c>=PORT_CAMPAIGN_FIRST &&
     profile->unk_0c<PORT_CAMPAIGN_FIRST+CAMPAIGN_MISSION_COUNT)
   map.playedMission=map.mission=profile->unk_0c-PORT_CAMPAIGN_FIRST;
 }
 memcpy(&save->progress.playRecords.unk_348[active_profile],profile,sizeof(ProfileHeader));
 memcpy(&save->progress.unk_1534[active_profile],&map,sizeof(map));
 for(unsigned co=1;co<CO_COUNT;++co){
  if(progress->experience[co]>save->progress.playRecords.coRecords[co].experience)
   save->progress.playRecords.coRecords[co].experience=progress->experience[co];
 }
 unsigned rank=0;
 for(unsigned co=1;co<CO_COUNT;++co)rank+=save->progress.playRecords.coRecords[co].experience/1000;
 save->progress.playRecords.coRankTotal=rank;
 if(rank)save->progress.gameFlagsMid.value[(CAMPAIGN_FORCE_RANK_FLAG-32)/8]|=
  1u<<((CAMPAIGN_FORCE_RANK_FLAG-32)%8);
 int ok=write_retail_image(save);
 if(ok){
  gPlayRecords.unk_08=save->progress.playRecords.unk_08;
  gPlayRecords.unk_09=save->progress.playRecords.unk_09;
  gPlayRecords.unk_0a=save->progress.playRecords.unk_0a;
  if(recap)memcpy(data_02290118.records,profile->records,sizeof(profile->records));
  memcpy(gPlayRecords.campaignBestAverage,save->progress.playRecords.campaignBestAverage,sizeof(gPlayRecords.campaignBestAverage));
 }
 free(save);
 return ok;
}

/* Campaign records use profile + 2. Normal Battle is record 6. */
enum { PLAY_COUNTER_BYTES = offsetof(PlayRecords,warRoomRecords)-offsetof(PlayRecords,playFrames) };

static const char *play_counters_path(void)
{
 const char *path=getenv("AWDS_PLAY_COUNTERS");
 return path && *path?path:"awds-play-counters.save";
}

int port_play_counters_save(void)
{
 if(!port_retail_save_enabled())
  return write_campaign_file(play_counters_path(),&gPlayRecords.playFrames,PLAY_COUNTER_BYTES);
 PortRetailSave *save=open_retail_image();
 if(!save)return 0;
 memcpy(&save->progress.playRecords.playFrames,&gPlayRecords.playFrames,PLAY_COUNTER_BYTES);
 int ok=write_retail_image(save);
 free(save);
 return ok;
}

void port_play_counters_load(void)
{
 if(port_retail_save_enabled())return;
 FILE *file=fopen(play_counters_path(),"rb");
 if(!file)return;
 u32 counters[PLAY_COUNTER_BYTES/sizeof(u32)];
 int ok=fread(counters,1,sizeof(counters),file)==sizeof(counters) && fgetc(file)==EOF;
 fclose(file);
 if(!ok)return;
 u8 *destination=(u8 *)&gPlayRecords+offsetof(PlayRecords,playFrames);
 for(unsigned i=0;i<ARRAY_COUNT(counters);++i){
  u32 current;
  memcpy(&current,destination+i*sizeof(current),sizeof(current));
  if(counters[i]>current)memcpy(destination+i*sizeof(current),&counters[i],sizeof(current));
 }
}

int port_retail_campaign_profile_ending(unsigned profile)
{
 if(profile>=SAVE_PROFILE_COUNT || !port_retail_save_enabled())return 0;
 PortRetailSave *save=open_retail_image();
 if(!save)return 0;
 const ProfileHeader *header=&save->progress.playRecords.profiles[profile];
 int ending=header->inUse && header->unk_04==0xff;
 free(save);
 return ending;
}

PortCampaignProfileState port_campaign_profile_state(unsigned profile)
{
 if(profile>=SAVE_PROFILE_COUNT)return PORT_CAMPAIGN_PROFILE_EMPTY;
 PortRetailSave *save=port_retail_save_enabled()?open_retail_image():malloc(sizeof(*save));
 if(save){
  if(port_retail_save_enabled() || (save_format("native") && read_native_seed(save))){
   const ProfileHeader *header=&save->progress.playRecords.profiles[profile];
   CampaignMapState state;
   memcpy(&state,&save->progress.unk_1534[profile],sizeof(state));
   int occupied=header->inUse!=0 || state.mission!=0 ||
                (save->battle_mask&(1u<<(profile+2)))!=0;
   for(unsigned i=0;i<CAMPAIGN_MISSION_COUNT && !occupied;++i)
    occupied=(state.flags[i]&1)!=0;
   if(occupied){
    PortCampaignProfileState result=header->hardMode
        ?PORT_CAMPAIGN_PROFILE_HARD:PORT_CAMPAIGN_PROFILE_NORMAL;
    free(save);
    return result;
   }
  }
  free(save);
 }
 if(profile==active_profile && port_campaign_progress_exists())return PORT_CAMPAIGN_PROFILE_NORMAL;
 if(!port_retail_save_enabled()){
  char filename[1100];
  int length=snprintf(filename,sizeof(filename),"%s.%u",campaign_base(),profile+1);
  if(length<0 || (size_t)length+sizeof(".bak")>sizeof(filename))return PORT_CAMPAIGN_PROFILE_EMPTY;
  NativeCampaignProgress progress;
  if(read_campaign_progress(filename,&progress) && progress.flags)return PORT_CAMPAIGN_PROFILE_NORMAL;
  memcpy(filename+length,".bak",sizeof(".bak"));
  if(read_campaign_progress(filename,&progress) && progress.flags)return PORT_CAMPAIGN_PROFILE_NORMAL;
 }
 return PORT_CAMPAIGN_PROFILE_EMPTY;
}

static const char *wallpaper_path(void)
{
 const char *value=getenv("AWDS_WALLPAPER_SAVE");
 return value && *value?value:"awds-wallpaper.save";
}

unsigned port_front_wallpaper_load(void)
{
 if(port_retail_save_enabled())return gPlayRecords.wallpaper;
 FILE *file=fopen(wallpaper_path(),"rb");
 if(!file)return gPlayRecords.wallpaper;
 int value=fgetc(file),end=fgetc(file);
 fclose(file);
 return value>=0 && end==EOF?(unsigned)value:gPlayRecords.wallpaper;
}

int port_front_wallpaper_store(unsigned wallpaper)
{
 if(!port_retail_save_enabled()){
  u8 value=(u8)wallpaper;
  if(!write_campaign_file(wallpaper_path(),&value,sizeof(value)))return 0;
 }else{
  PortRetailSave *save=open_retail_image();
  if(!save)return 0;
  save->progress.playRecords.wallpaper=wallpaper;
  int ok=write_retail_image(save);
  free(save);
  if(!ok)return 0;
 }
 gPlayRecords.wallpaper=wallpaper;
 return 1;
}

int port_retail_battle_read_with_maps(BattleSaveRecord *record,int campaign,unsigned profile,int *hard,DesignMapRecord maps[2],unsigned *mask)
{
 if(profile>=SAVE_PROFILE_COUNT)return 0;
 PortRetailSave *save;
 if(save_format("native") || (campaign==PORT_SUSPEND_SURVIVAL && !port_retail_save_enabled())){
  save=malloc(sizeof(*save));
  if(!save)return 0;
  if(!read_native_seed(save)){free(save);return 0;}
 }else save=open_retail_image();
 if(!save)return 0;
 unsigned id=campaign==PORT_SUSPEND_SURVIVAL?1:campaign==PORT_SUSPEND_WAR_ROOM?5:campaign?profile+2:6;
 int ok=(save->battle_mask&(1u<<id))!=0;
 if(ok){
  *record=save->battles[id-1];
  if(maps)memcpy(maps,save->suspend_maps,sizeof save->suspend_maps);
  if(mask)*mask=save->suspend_map_mask;
  if(hard)*hard=campaign==PORT_SUSPEND_CAMPAIGN && save->progress.playRecords.profiles[profile].hardMode;
 }
 free(save);
 return ok;
}

int port_retail_battle_read_profile(BattleSaveRecord *record,int campaign,unsigned profile,int *hard)
{
 return port_retail_battle_read_with_maps(record,campaign,profile,hard,NULL,NULL);
}

int port_retail_battle_read(BattleSaveRecord *record,int campaign)
{
 return port_retail_battle_read_profile(record,campaign,active_profile,NULL);
}

int port_retail_battle_write_with_maps(const BattleSaveRecord *record,int campaign,const DesignMapRecord maps[2],unsigned mask)
{
 if(campaign==PORT_SUSPEND_SURVIVAL)return port_survival_progress_commit(record,1);
 PortRetailSave *save=open_retail_image();
 if(!save)return 0;
 unsigned id=campaign==PORT_SUSPEND_WAR_ROOM?5:campaign?active_profile+2:6;
 save->battles[id-1]=*record;
 save->battle_mask|=1u<<id;
 if(campaign==PORT_SUSPEND_VERSUS){
  save->suspend_map_mask=mask;
  if(mask && maps)memcpy(save->suspend_maps,maps,sizeof save->suspend_maps);
 }
 save->progress.gameFlagsMid=gGameFlagsMid;
 save->progress.playRecords=gPlayRecords;
 if(campaign==PORT_SUSPEND_CAMPAIGN){
  extern u8 gGameFlagsHigh[8];
  Unk_02290118 *profile=&save->progress.profileBlocks[active_profile].progress;
  ProfileHeader *header=&save->progress.playRecords.profiles[active_profile];
  *profile=data_02290118;
  profile->unk_00=active_profile;
  if(!profile->unk_03)profile->unk_03=1;
  profile->unk_05=1;
  profile->unk_06=record->maps[0].day;
  profile->unk_0c=record->maps[0].unk_6c.mapId;
  if(data_02290118.unk_0c!=profile->unk_0c)profile->unk_0e=0;
  memcpy(profile->flagsHigh,gGameFlagsHigh,sizeof(profile->flagsHigh));
  memcpy(header,profile,sizeof(*header));
  CampaignMapState map;
  memcpy(&map,&save->progress.unk_1534[active_profile],sizeof(map));
  map.playedMission=map.mission=profile->unk_0c-PORT_CAMPAIGN_FIRST;
  memcpy(&save->progress.unk_1534[active_profile],&map,sizeof(map));
  save->progress.playRecords.unk_11=active_profile;
  /* BattleSave_SetRecordFlag maps profile records 2–4 to unk_08–0a. */
  if(id==2)save->progress.playRecords.unk_08=1;
  if(id==3)save->progress.playRecords.unk_09=1;
  if(id==4)save->progress.playRecords.unk_0a=1;
 }else if(campaign==PORT_SUSPEND_WAR_ROOM)save->progress.playRecords.unk_0b=1;
 else save->progress.playRecords.unk_0c=1;
 int ok=write_retail_image(save);
 if(ok)gPlayRecords=save->progress.playRecords;
 free(save);
 return ok;
}

int port_retail_battle_write(const BattleSaveRecord *record,int campaign)
{
 return port_retail_battle_write_with_maps(record,campaign,NULL,0);
}

int port_retail_design_save(unsigned slot,const DesignMapRecord *map)
{
 if(slot>=LINK_DESIGN_MAPS_PER_PLAYER || !port_retail_design_record_valid(map))return 0;
 PortRetailSave *save=open_retail_image();
 if(!save)return 0;
 save->design_maps[slot]=*map;
 save->design_mask|=1u<<slot;
 int ok=write_retail_image(save);
 if(ok){
  imported_design_maps[slot]=*map;
  imported_design_mask|=1u<<slot;
 }
 free(save);
 return ok;
}

static void apply(const PortRetailSave *save,unsigned profile){
 extern u8 gGameFlagsHigh[8];extern Unk_02290118 data_02290118;
 imported_design_mask=save->design_mask;
 memcpy(imported_design_maps,save->design_maps,sizeof(imported_design_maps));
 gPlayRecords=save->progress.playRecords;if(gPlayRecords.visualMode>VISUAL_D)gPlayRecords.visualMode=VISUAL_A;if(gPlayRecords.unk_0e>1)gPlayRecords.unk_0e=1;
 gGameFlagsMid=save->progress.gameFlagsMid;data_02290118=save->progress.profileBlocks[profile].progress;
 /* Save_LoadProfile overlays the saved 16-byte profile header. */
 memcpy(&data_02290118,&save->progress.playRecords.unk_348[profile],16);
 memcpy(gGameFlagsHigh,data_02290118.flagsHigh,8);
 CampaignMapState state;memcpy(&state,&save->progress.unk_1534[profile],sizeof(state));
 imported_done_mask=0;for(unsigned i=0;i<CAMPAIGN_MISSION_COUNT;++i)if(state.flags[i]&1)imported_done_mask|=1u<<i;
 imported_mission=state.mission<CAMPAIGN_MISSION_COUNT?state.mission:0;
 imported_mission=port_campaign_story_after_lab(imported_mission);
 for (unsigned i = 0; i < PORT_CAMPAIGN_LAB_FIRST_INDEX; ++i)
  if ((state.flags[i] & 1) && imported_mission < i+1) imported_mission = i+1;
 if(port_retail_save_enabled())imported_started=data_02290118.unk_03!=0;
 for (unsigned lab = 0; lab < PORT_CAMPAIGN_LAB_COUNT; ++lab)
  if (GameFlag_IsSet(campaign_labs[lab].discovery_flag)) imported_labs |= 1u << lab;

 /* A finished retail campaign can have an empty world-map checkpoint.
  * The profile recap still holds one record per completed mission. */
 const MapRecord *records=data_02290118.records;
 for(unsigned i=0;i<sizeof(data_02290118.records)/sizeof(*records) && records[i].days;++i){
  unsigned mission=records[i].mapIndex;
  if(mission<CAMPAIGN_MISSION_COUNT)imported_done_mask|=1u<<mission;
 }
 imported_mission=advance_past_cleared(imported_mission,imported_done_mask);
}
static const char versus_skill_magic[]="AWDS-VERSUS-SKILLS-1";
static ForceRankSet versus_skill_overrides[CO_COUNT][4];
static int versus_skills_loaded;

static const char *versus_skills_path(void)
{
 const char *value=getenv("AWDS_VERSUS_SKILLS");
 return value && *value?value:"awds-versus-skills.save";
}

static void load_versus_skills(void)
{
 memset(versus_skill_overrides,0xff,sizeof(versus_skill_overrides));
 versus_skills_loaded=1;
 if(port_retail_save_enabled())return;
 FILE *in=fopen(versus_skills_path(),"rb");
 if(!in)return;
 char magic[sizeof(versus_skill_magic)];
 ForceRankSet sets[CO_COUNT][4];
 int ok=fread(magic,1,sizeof(magic),in)==sizeof(magic) &&
  !memcmp(magic,versus_skill_magic,sizeof(magic)) &&
  fread(sets,1,sizeof(sets),in)==sizeof(sets) && fgetc(in)==EOF && !ferror(in);
 fclose(in);
 if(!ok)return;
 memcpy(versus_skill_overrides,sets,sizeof(sets));
 for(unsigned co=1;co<CO_COUNT;++co)
  for(unsigned set=0;set<4;++set)
   if(sets[co][set][0]!=0xff)
    memcpy(gPlayRecords.coRecords[co].setsMode2[set],sets[co][set],sizeof(ForceRankSet));
}

/* Persist set selectors without overwriting other progress or skill lists. */
int port_versus_progress_save_set_indices(void)
{
 PortRetailSave *save=open_global_progress();
 if(!save)return 0;
 int changed=0;
 /* A fresh native import container must carry the current progress baseline,
  * not a zeroed profile that would discard unlocks on the next reload. */
 if(!port_retail_save_enabled()){
  FILE *existing=fopen(native_seed_path(),"rb");
  if(existing)fclose(existing);
  else if(errno==ENOENT){
   save->progress.playRecords=gPlayRecords;
   save->progress.gameFlagsMid=gGameFlagsMid;
   changed=1;
  }else{free(save);return 0;}
 }
 for(unsigned co=1;co<CO_COUNT;++co){
  u8 selected=gPlayRecords.coRecords[co].forceRankSetByPlayer;
  if(save->progress.playRecords.coRecords[co].forceRankSetByPlayer!=selected){
   save->progress.playRecords.coRecords[co].forceRankSetByPlayer=selected;
   changed=1;
  }
 }
 int ok=!changed || (port_retail_save_enabled()?write_retail_image(save):write_native_seed(save));
 free(save);
 return ok;
}

int port_versus_progress_save_skills(unsigned co,unsigned set,const ForceRankSet skills)
{
 if(!co || co>=CO_COUNT || set>=4)return 0;
 if(port_retail_save_enabled()){
  PortRetailSave *save=open_retail_image();
  if(!save)return 0;
  memcpy(save->progress.playRecords.coRecords[co].setsMode2[set],skills,sizeof(ForceRankSet));
  int ok=write_retail_image(save);
  free(save);
  if(!ok)return 0;
 }else{
  if(!versus_skills_loaded)load_versus_skills();
  ForceRankSet previous;
  memcpy(previous,versus_skill_overrides[co][set],sizeof(previous));
  memcpy(versus_skill_overrides[co][set],skills,sizeof(previous));
  u8 bytes[sizeof(versus_skill_magic)+sizeof(versus_skill_overrides)];
  memcpy(bytes,versus_skill_magic,sizeof(versus_skill_magic));
  memcpy(bytes+sizeof(versus_skill_magic),versus_skill_overrides,sizeof(versus_skill_overrides));
  if(!write_campaign_file(versus_skills_path(),bytes,sizeof(bytes))){
   memcpy(versus_skill_overrides[co][set],previous,sizeof(previous));
   return 0;
  }
 }
 memcpy(gPlayRecords.coRecords[co].setsMode2[set],skills,sizeof(ForceRankSet));
 return 1;
}

int port_retail_progress_load(unsigned profile){
 imported_design_mask=0;
 imported_mission=imported_done_mask=imported_labs=imported_started=0;
 if(profile>=SAVE_PROFILE_COUNT){snprintf(message,sizeof(message),"Profile must be 1, 2 or 3.");return 0;}
 PortRetailSave *save=malloc(sizeof(*save));if(!save)return 0;
 int ok=save_format("native")?read_native_seed(save):
  port_retail_save_read(path(),save,message,sizeof(message));
 if(!ok && !port_retail_save_enabled() && !getenv("AWDS_RETAIL_SAVE"))ok=read_native_seed(save);
 if(ok)apply(save,profile);
 else for(unsigned co=1;co<CO_COUNT;++co)gPlayRecords.coRecords[co].forceRankSetByPlayer=0xe4;
 active_profile=profile;
 load_versus_skills();
 free(save);
 return ok;
}
int port_retail_save_install(const char *source,unsigned profile){
 if(profile>=SAVE_PROFILE_COUNT)return 0;
 PortRetailSave *save=malloc(sizeof(*save));if(!save)return 0;
 if(!port_retail_save_read(source,save,message,sizeof(message))){free(save);return 0;}
 if(port_retail_save_enabled() || save_format("native")){
  int ok=port_retail_save_enabled()?write_retail_image(save):write_native_seed(save);
  if(ok)apply(save,profile);
  snprintf(message,sizeof(message),"%s",ok?"Retail progress and maps imported.":"Could not write the imported save.");
  free(save);
  return ok;
 }
 char tmp[1100],bak[1100];if(snprintf(tmp,sizeof(tmp),"%s.tmp",path())>=(int)sizeof(tmp) || snprintf(bak,sizeof(bak),"%s.bak",path())>=(int)sizeof(bak)){free(save);return 0;}
 FILE *in=fopen(source,"rb"),*out=NULL;int ok=in!=NULL;if(ok)out=fopen(tmp,"wb");if(!out)ok=0;
 unsigned char bytes[4096];size_t n=0;while(ok && (n=fread(bytes,1,sizeof(bytes),in)))if(fwrite(bytes,1,n,out)!=n)ok=0;
 if(in){if(ferror(in))ok=0;fclose(in);}if(out){if(fflush(out))ok=0;if(fclose(out))ok=0;}
 if(ok){FILE *old=fopen(path(),"rb");int had=old!=NULL;if(old)fclose(old);if(had){remove(bak);if(rename(path(),bak))ok=0;}if(ok && rename(tmp,path())){ok=0;if(had)rename(bak,path());}if(ok && had)remove(bak);}
 if(ok){
  apply(save,profile);
  unsigned clears=0;
  for(unsigned flags=imported_done_mask;flags;flags>>=1)clears+=flags&1;
  snprintf(message,sizeof(message),
    "Retail progress imported. Profile %u has %u Normal Campaign mission clears. Original save was not modified.",
    profile+1,clears);
 }else{remove(tmp);snprintf(message,sizeof(message),"Could not save imported retail copy.");}
 free(save);return ok;
}

/* Hardware-independent ABI for the original map-object restore copy. */
void Mem_CopyUnits(const void *src,void *dst,u32 size,u32 unitBits){(void)unitBits;memcpy(dst,src,size);}

#ifndef AWDS_RETAIL_AI_INTEGRATION
/* Site metadata is also needed when restoring with the legacy CPU selected. */
#ifdef AWDS_NATIVE
extern s8 data_ov000_022f4578[32];
#else
s8 data_ov000_022f4578[]={
#include "data/ov000/data_ov000_022f4578.inc.c"
};
#endif
#endif

int port_campaign_buy_hard(void)
{
 int Shop_HardCampaign(u32);
 if(Shop_HardCampaign(0x20)!=SHOP_ITEM_FOR_SALE || gPlayRecords.points<1000)return 0;
 PortRetailSave *save=open_retail_image();
 if(!save)return 0;
 gPlayRecords.points-=1000;
 GameFlag_Set(0x20,1);
 save->progress.playRecords.points=gPlayRecords.points;
 save->progress.gameFlagsMid=gGameFlagsMid;
 int ok=write_retail_image(save);
 free(save);
 if(!ok){
  gPlayRecords.points+=1000;
  GameFlag_Set(0x20,0);
 }
 return ok;
}
