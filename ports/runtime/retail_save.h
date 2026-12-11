#ifndef PORT_RETAIL_SAVE_H
#define PORT_RETAIL_SAVE_H
#include "game/save_progress.h"
#include "game/design_map.h"
typedef struct PortRetailSave {
 SaveProgressBlocks progress;
 BattleSaveRecord battles[6];
 unsigned battle_mask;
 DesignMapRecord design_maps[LINK_DESIGN_MAPS_PER_PLAYER];
 unsigned design_mask;
 DesignMapRecord suspend_maps[2];
 unsigned suspend_map_mask;
} PortRetailSave;
/* Read-only retail US/AU version-29 cartridge import; footer bytes ignored. */
int port_retail_save_read(const char *,PortRetailSave *,char *,unsigned);
int port_retail_save_enabled(void);
int port_retail_save_prepare(void);
int port_retail_battle_read(BattleSaveRecord *,int campaign);
int port_retail_battle_read_profile(BattleSaveRecord *,int campaign,unsigned profile,int *hard);
int port_retail_battle_write(const BattleSaveRecord *,int campaign);
int port_retail_battle_read_with_maps(BattleSaveRecord *,int mode,unsigned profile,int *hard,DesignMapRecord maps[2],unsigned *mask);
int port_retail_battle_write_with_maps(const BattleSaveRecord *,int mode,const DesignMapRecord maps[2],unsigned mask);
int port_retail_design_save(unsigned,const DesignMapRecord *);
int port_retail_save_install(const char *,unsigned);
int port_retail_progress_load(unsigned);
const DesignMapRecord *port_retail_design_map(unsigned slot);
int port_retail_design_record_valid(const DesignMapRecord *map);
unsigned port_retail_campaign_mission(void);
unsigned port_retail_campaign_done_mask(void);
void port_campaign_progress_open(unsigned profile);
unsigned port_campaign_active_profile(void);
typedef enum PortCampaignProfileState {
 PORT_CAMPAIGN_PROFILE_EMPTY,
 PORT_CAMPAIGN_PROFILE_NORMAL,
 PORT_CAMPAIGN_PROFILE_HARD
} PortCampaignProfileState;
PortCampaignProfileState port_campaign_profile_state(unsigned profile);
int port_retail_campaign_profile_ending(unsigned profile);
int port_front_wallpaper_store(unsigned wallpaper);
unsigned port_front_wallpaper_load(void);
int port_versus_progress_save_set_indices(void);
int port_versus_progress_save_skills(unsigned co,unsigned set,const ForceRankSet skills);
int port_campaign_progress_save_skills(unsigned co, const ForceRankSet skills);
unsigned port_campaign_progress_done(void);
unsigned port_campaign_progress_mission(void);
int port_campaign_progress_exists(void);
unsigned port_campaign_progress_checkpoint_best(u32 checkpoint);
int port_campaign_progress_finish(unsigned mission, unsigned won, u32 checkpoint,
                                  unsigned score, const u32 experience[CO_COUNT],
                                  unsigned rank_total, unsigned days, unsigned battle_score);
void port_campaign_progress_started(void);
int port_campaign_progress_credits_seen(void);
int port_campaign_progress_awards(const u8 cos[3],unsigned wallpaper_flag);
void port_campaign_progress_clear(unsigned mission);
int port_campaign_lab_unlocked(unsigned mission);
unsigned port_campaign_lab_after(unsigned story_mission);
unsigned port_campaign_story_after_lab(unsigned lab_mission);
unsigned port_campaign_pending_lab(unsigned story_mission);
const char *port_retail_save_message(void);
int port_combat_checkpoint_read(u8 raw[24]);
int port_combat_checkpoint_commit(const u8 raw[24],int cleared_difficulty);
int port_survival_progress_read(Unk_022a7b80 *run,int *has_battle);
int port_survival_progress_commit(const BattleSaveRecord *battle,int active);
int port_war_progress_save(void);
int port_co_custom_progress_save(u32 changed);
int port_war_progress_finish(void);
int port_war_progress_save_skills(unsigned co,const ForceRankSet skills);
int port_play_counters_save(void);
void port_play_counters_load(void);
int port_campaign_buy_hard(void);
#endif
