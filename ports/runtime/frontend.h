#ifndef PORT_FRONTEND_H
#define PORT_FRONTEND_H
#include "pointer_input.h"
int port_front_pointer(const PortPointerEvent *event);
#include <stdint.h>
#include "campaign_effects.h"
/* Each render target is 256x192; the host stacks them in dual-screen mode. */
unsigned port_front_shop_count(void);
unsigned port_front_shop_price(void);
unsigned port_front_shop_page(void);
unsigned port_front_shop_prompt(void);
enum PortFrontScreen { PORT_FRONT_TITLE,PORT_FRONT_MODES,PORT_FRONT_NOTICE,PORT_FRONT_START_VERSUS,PORT_FRONT_MAPS,PORT_FRONT_CO_SETUP,PORT_FRONT_RULES,PORT_FRONT_CAMPAIGN,PORT_FRONT_DESIGN,PORT_FRONT_DISPLAY,PORT_FRONT_CAMPAIGN_SLOTS,PORT_FRONT_CAMPAIGN_DIFFICULTY,PORT_FRONT_HISTORY,PORT_FRONT_WAR_ROOM,PORT_FRONT_SHOP,PORT_FRONT_SOUND_ROOM,PORT_FRONT_DESIGN_CO,PORT_FRONT_SURVIVAL,PORT_FRONT_COMBAT,PORT_FRONT_GALLERY };
void port_front_dual(int enabled);
int port_front_screen_swap_allowed(void);
void port_front_intro_enable(int);
int port_front_intro_active(void);
int port_front_intro_frame(void);
void port_front_intro_steps(unsigned count);
int port_front_title_entry_active(void);
uint32_t port_front_music(void);
unsigned port_front_sound_selection(void);
unsigned port_front_sound_co(void);
void port_front_sound_channels(uint16_t mask,const uint8_t levels[16]);
unsigned port_front_gallery_page(void);
unsigned port_front_gallery_scroll(void);
int port_front_gallery_info(void);
int port_front_gallery_locked(void);
unsigned port_front_survival_mode(void);
unsigned port_front_survival_map(void);
unsigned port_front_survival_records(void);
void port_front_survival_return(void);
void port_front_survival_exit(void);
void port_front_survival_next(void);
void port_front_survival_summary(void);
int port_front_survival_intro_wall(uint32_t *pixels,unsigned age);
unsigned port_front_design_co_id(void);
unsigned port_front_design_co_variant(void);
int port_front_design_co_palette(void);
int port_front_design_co_save_prompt(void);
int port_front_init(void);
void port_front_close(void);
void port_front_resume(void);
enum PortFrontLaunch {
    PORT_FRONT_STAY,
    PORT_FRONT_LAUNCH_VERSUS,
    PORT_FRONT_LAUNCH_CONTINUE,
    PORT_FRONT_LAUNCH_CAMPAIGN,
    PORT_FRONT_LAUNCH_TWO_FRONTS,
    PORT_FRONT_LAUNCH_DESIGN,
    PORT_FRONT_LAUNCH_WAR_ROOM,
    PORT_FRONT_LAUNCH_SURVIVAL
};
int port_front_prepare_design_battle(void);
void port_front_design_launch_failed(void);
void port_front_return_to_design(void);
enum DesignPanel { DESIGN_PANEL_NONE, DESIGN_PANEL_MENU, DESIGN_PANEL_UNITS, DESIGN_PANEL_TERRAIN, DESIGN_PANEL_FILE, DESIGN_PANEL_LOAD, DESIGN_PANEL_SAVE, DESIGN_PANEL_FILL, DESIGN_PANEL_CONFIRM, DESIGN_PANEL_HELP, DESIGN_PANEL_NAME };
int port_front_design_intro_active(void);
int port_front_design_transition_active(void);
unsigned port_front_design_panel(void);
unsigned port_front_design_selection(void);
struct DesignMapRecord;
const struct DesignMapRecord *port_front_design_draft(void);
int port_front_hard_picker_open(void);
int port_front_hard_picker_active(void);
int port_front_hard_picker_input(uint16_t held);
int port_front_hard_picker_click(int x,int y);
int port_front_hard_picker_draw(uint32_t *pixels,int top);
int port_front_campaign_hard(void);
int port_front_input(uint16_t held);
int port_front_click(int x,int y);
int port_front_draw(uint32_t *pixels);
int port_front_draw_top(uint32_t *pixels);
int port_front_screen(void);
unsigned port_front_war_map(void);
unsigned port_front_war_list(void);
unsigned port_front_war_table(void);
unsigned port_front_war_count(void);
int port_front_war_records_visible(void);
unsigned port_front_war_position(void);
void port_front_war_return(void);
void port_front_war_save_choice(uint32_t *pixels,int no);
int port_front_war_picker_open(void);
int port_front_war_picker_active(void);
int port_front_war_picker_input(uint16_t held);
int port_front_war_picker_click(int x,int y);
int port_front_war_picker_draw(uint32_t *pixels,int top);
unsigned port_front_history_tab(void);
unsigned port_front_history_page(void);
unsigned port_front_history_cell(void);
unsigned port_front_campaign_phase(void);
unsigned port_front_campaign_entry_age(void);
unsigned port_front_campaign_text_visible(void);
void port_front_event_context(unsigned position,unsigned army);
void port_front_event_layout(int*,int*,int*,int*,unsigned*);
unsigned port_front_campaign_wipe(void);
unsigned port_front_campaign_transition(void);
void port_front_campaign_view(int *x,int *y);
void port_front_campaign_unlock_all(int enabled);
int port_front_campaign_preview(unsigned mission);
unsigned port_front_campaign_mission(void);
void port_front_campaign_return(unsigned won);
void port_front_campaign_loaded(unsigned map);
unsigned port_front_campaign_slot_co(unsigned player, unsigned row);
unsigned port_front_campaign_co(void);
unsigned port_front_campaign_partner(void);
void port_front_campaign_restore_slot(unsigned player, unsigned row, unsigned co);
void port_front_campaign_restore_co(unsigned co);
void port_front_campaign_restore_partner(unsigned co);
unsigned port_front_campaign_text_id(void);
int port_front_opening(void);
unsigned port_front_page(void);
unsigned port_front_selection(void);
unsigned port_front_map_id(void);
int port_front_two_maps(void);
unsigned port_front_first_map(void);
unsigned port_front_second_map(void);
unsigned port_front_map_count(void);
int port_front_prepare_two_maps(void);
unsigned port_front_map_players(void);
unsigned port_front_setup_option(unsigned row);
void port_front_setup_enable(int);
unsigned port_front_setup_cpu(unsigned);
unsigned port_front_setup_co(unsigned player,unsigned slot);
unsigned port_front_setup_skill_set(unsigned player,unsigned slot);
unsigned port_front_setup_weather(void);
void port_front_apply_setup(void);
unsigned port_front_setup_ai(void);
void port_front_event_text(unsigned,unsigned);
int port_front_event_input(unsigned);
int port_front_event_draw(uint32_t *);
void port_front_event_close(void);
void port_front_result_reset(void);
uint32_t port_front_result_music(void);
int port_front_result_start(unsigned winning_player);
int port_front_result_input(unsigned held);
int port_front_result_draw(uint32_t *pixels,int upper);
int port_front_result_scorecard(void);
int port_front_result_score_ready(void);
void port_front_result_draw_score(uint32_t *pixels);
#endif
