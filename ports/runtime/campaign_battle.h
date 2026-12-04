#ifndef PORT_CAMPAIGN_BATTLE_H
#define PORT_CAMPAIGN_BATTLE_H
#include <stdint.h>
enum {
    PORT_CAMPAIGN_FIRST = 0x0e0,
    PORT_CAMPAIGN_LAST = 0x0f8,
    PORT_CAMPAIGN_STORY_COUNT = PORT_CAMPAIGN_LAST - PORT_CAMPAIGN_FIRST + 1,
    PORT_CAMPAIGN_LAB_FIRST = 0x0f9,
    PORT_CAMPAIGN_LAB_COUNT = 3,
    PORT_CAMPAIGN_LAB_LAST = PORT_CAMPAIGN_LAB_FIRST + PORT_CAMPAIGN_LAB_COUNT - 1,
    PORT_CAMPAIGN_LAB_FIRST_INDEX = PORT_CAMPAIGN_LAB_FIRST - PORT_CAMPAIGN_FIRST,
};
struct MapUnit;
struct MapScript;

/* The caller prepares both maps and controllers before starting the mission.
 * Scripts must remain available until the mission ends. */
typedef struct PortLinkedCampaign {
    const struct MapScript *primary_script;
    const struct MapScript *secondary_script;
    void (*completed)(unsigned won, void *context);
    void *context;
} PortLinkedCampaign;
int port_campaign_begin_linked(const PortLinkedCampaign *mission);
int port_campaign_map(unsigned map);
void port_campaign_enable_linked(int enabled);
int port_campaign_playable(unsigned map);
int port_campaign_prepare(unsigned map);
int port_campaign_begin(void);
int port_survival_events_begin(int intro);
int port_survival_intro_active(void);
int port_campaign_resume(void);
int port_campaign_setup_active(void);
int port_campaign_apply_setup(void);
int port_campaign_deploy(void);
void port_campaign_reset(void);
int port_campaign_active(void);
int port_campaign_linked(void);
int port_campaign_busy(void);
int port_campaign_tick(unsigned held);
int port_campaign_draw(uint32_t *pixels);
int port_campaign_draw_field_scene(uint32_t *pixels);
int port_campaign_draw_upper(uint32_t *pixels);
unsigned port_campaign_music(unsigned fallback);
int port_campaign_menu(unsigned id,struct MapUnit *unit);
void port_campaign_selected(struct MapUnit *unit);
void port_campaign_turn(void);
/* 1 returns to Campaign, 0 has no completed result, -1 retries a failed save. */
int port_campaign_return(void);
void port_campaign_leave(void);
void port_campaign_terms(void);
void port_campaign_hint(void);
int port_campaign_has_intel_script(int hint);
unsigned port_campaign_text_id(void);
int port_campaign_check_pointer(void);
#endif
