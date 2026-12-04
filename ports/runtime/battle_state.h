#ifndef PORT_BATTLE_STATE_H
#define PORT_BATTLE_STATE_H
int port_battle_prepare(unsigned map_id);
unsigned port_war_second_map(unsigned map_id);
int port_war_requires_partner(void);
unsigned port_war_setup_partner(void);
int port_war_prepare(unsigned map_id,unsigned rules);
int port_war_setup_active(void);
int port_war_deploy(void);
int port_war_co_available(unsigned co);
int port_war_choose_cos(unsigned co,unsigned partner);
int port_war_record_result(unsigned winner);
/* Survival uses its original course block and independent battle record. */
typedef struct PortSurvivalSummary {
 unsigned mode, maps, budget, left, points, bonus, gain, grade, completed;
 unsigned co[2], experience_before[2], experience_after[2];
} PortSurvivalSummary;
const PortSurvivalSummary *port_survival_summary(void);
int port_survival_resume(void); /* 1: course checkpoint, 2: battle suspend */
int port_survival_can_resume(void);
void port_survival_saved(void);
struct BattleSaveRecord;
int port_survival_save_battle(const struct BattleSaveRecord *battle);
int port_survival_start(unsigned mode);
int port_survival_prepare(void);
int port_survival_finish(unsigned winner);
void port_survival_abandon(void);
int port_survival_active(void);
unsigned port_survival_current_map(void);
unsigned port_survival_remaining(void);
unsigned port_survival_course_mode(void);
unsigned port_survival_map_index(void);
void port_survival_tick(void);
int port_survival_budget_spent(void);
int port_battle_prepare_hard_campaign(unsigned map_id);
int port_battle_is_design(void);
int port_battle_apply_design_cells(const unsigned short *codes,const unsigned char *tiles,
                                  unsigned width,unsigned height);
int port_battle_apply_design_terrain(const unsigned char *tiles,const unsigned *terrain,
                                     unsigned terrain_count,unsigned width,unsigned height);
/* Setup only: does not enable the unfinished two-front turn/AI lifecycle. */
unsigned port_battle_campaign_second_map(unsigned main_map);
int port_battle_versus_ds_map(unsigned map_id);
int port_battle_prepare_two_maps(unsigned main_map,unsigned second_map);
void PortNative_ValidateMapData(void);
unsigned port_battle_map_players(unsigned map_id);
int port_battle_map_supported(unsigned map_id);
int port_battle_map_size(unsigned map_id,unsigned width,unsigned height);
int port_battle_hard_map_size(unsigned map_id,unsigned width,unsigned height);
#endif
