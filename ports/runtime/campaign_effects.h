#ifndef PORT_CAMPAIGN_EFFECTS_H
#define PORT_CAMPAIGN_EFFECTS_H
/* Presentation diagnostics: no gameplay state or random stream is mutated. */
typedef struct PortCampaignEffectsInfo {
 int x[2],y[2],state[2],wait[2],step;
 unsigned animation_frame[2];
 unsigned pending,queued,burst_count,arrival_count,return_stage,return_age,done_mask;
} PortCampaignEffectsInfo;
void port_front_campaign_effects(PortCampaignEffectsInfo *);
#endif
