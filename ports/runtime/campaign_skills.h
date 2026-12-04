#ifndef PORT_CAMPAIGN_SKILLS_H
#define PORT_CAMPAIGN_SKILLS_H

#include "game/force_rank_screen.h"

enum { PORT_CAMPAIGN_SKILL_SET = 4, PORT_WAR_SKILL_SET = 5 };
void port_skill_read_for(unsigned co,unsigned set,u8 skills[FORCE_RANK_SLOT_COUNT]);
int port_skill_write_for(unsigned co,unsigned set,const u8 skills[FORCE_RANK_SLOT_COUNT]);
unsigned port_versus_skill_set(unsigned co,unsigned player);
void port_versus_skill_apply(unsigned player,unsigned row);
unsigned port_campaign_skill_rank(unsigned co);
unsigned port_campaign_skill_slots(unsigned rank);
void port_campaign_skill_columns(ForceRankScreen *picker);
void port_campaign_skill_read(unsigned co, u8 skills[FORCE_RANK_SLOT_COUNT]);
int port_campaign_skill_write(unsigned co, const u8 skills[FORCE_RANK_SLOT_COUNT]);
void port_campaign_skill_apply(unsigned player, unsigned row);
void port_war_skill_apply(unsigned player,unsigned row);

#endif
