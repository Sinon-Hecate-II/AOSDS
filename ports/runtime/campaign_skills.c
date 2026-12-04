#include "campaign_skills.h"

#include "game/Unk_02290118.h"
#include "game/Unk_02080440.h"
#include "game/battle_save.h"
#include "game/play_records.h"
#include "game/skills.h"
#include "game/unlocks.h"
#include "retail_save.h"

#include <string.h>

enum { GAME_FLAG_FORCE_RANK = 39 };

#ifdef AWDS_NATIVE
extern ForceRankInfo Ov000_gForceRankTable[128];
#else
ForceRankInfo Ov000_gForceRankTable[SKILL_ID_COUNT] = {
#include "data/ov000/Ov000_gForceRankTable.inc.c"
};
#endif

ForceRankScreen *gForceRankScreen;
int Co_GetRank(u32 co);
void ForceRankScreen_FillColumns(void);
extern BattleSaveSkillSet data_022a72c8[ARMY_SLOT_COUNT][PLAYER_CO_COUNT];

unsigned port_campaign_skill_rank(unsigned co)
{
    if (co == CO_NONE || co >= CO_COUNT || !GameFlag_IsSet(GAME_FLAG_FORCE_RANK)) {
        return 0;
    }
    return Co_GetRank(co);
}

unsigned port_campaign_skill_slots(unsigned rank)
{
    return rank < FORCE_RANK_SLOT_COUNT ? rank : FORCE_RANK_SLOT_COUNT;
}

void port_campaign_skill_columns(ForceRankScreen *picker)
{
    gForceRankScreen = picker;
    ForceRankScreen_FillColumns();
    gForceRankScreen = NULL;
}

void port_skill_read_for(unsigned co,unsigned set,u8 skills[FORCE_RANK_SLOT_COUNT])
{
    unsigned rank = port_campaign_skill_rank(co);
    memset(skills, 0, FORCE_RANK_SLOT_COUNT);
    if (!rank || set>PORT_WAR_SKILL_SET) {
        return;
    }

    ForceRankScreen picker = {.rank = rank};
    port_campaign_skill_columns(&picker);
    const u8 *saved = set==PORT_CAMPAIGN_SKILL_SET?data_02290118.forceRankSets[co]:
        set==PORT_WAR_SKILL_SET?gPlayRecords.coRecords[co].setMode1:gPlayRecords.coRecords[co].setsMode2[set];
    unsigned count = 0;
    for (unsigned i = 0; i < FORCE_RANK_SLOT_COUNT && saved[i]; ++i) {
        unsigned skill = saved[i];
        if (skill < SKILL_RANK_BRUISER || skill >= SKILL_ID_COUNT || memchr(skills, skill, count)) {
            continue;
        }
        unsigned col=Ov000_gForceRankTable[skill].column;
        if(!col || col>=FORCE_RANK_COLUMN_COUNT)continue;
        const ForceRankColumn *column = &picker.columns[col];
        if (memchr(column->skills, skill, column->count)) {
            skills[count++] = skill;
            if (count == port_campaign_skill_slots(rank)) {
                break;
            }
        }
    }
}

int port_skill_write_for(unsigned co,unsigned set,const u8 skills[FORCE_RANK_SLOT_COUNT])
{
    ForceRankSet compact = {0};
    unsigned count = 0;
    for (unsigned i = 0; i < FORCE_RANK_SLOT_COUNT; ++i) {
        if (skills[i]) {
            compact[count++] = skills[i];
        }
    }
    /* Retail converts the edited list to a bitset, then enumerates IDs in
     * ascending order when reopening. */
    for(unsigned i=1;i<count;++i)for(unsigned j=i;j && compact[j]<compact[j-1];--j){u8 v=compact[j];compact[j]=compact[j-1];compact[j-1]=v;}
    return set==PORT_CAMPAIGN_SKILL_SET?port_campaign_progress_save_skills(co,compact):
        set==PORT_WAR_SKILL_SET?port_war_progress_save_skills(co,compact):port_versus_progress_save_skills(co,set,compact);
}

static void apply_skills(unsigned player,unsigned row,unsigned saved_set,int allow_cpu)
{
    const Player *slot = &MAP_STATE->players[player];
    if (slot->controller != PLAYER_CONTROLLER_HUMAN &&
        !(allow_cpu && slot->controller == PLAYER_CONTROLLER_AI)) {
        return;
    }
    unsigned co = (row == 0 ? slot->front.id : slot->back.id)&CO_ID_MASK;
    /* A second battlefield's active CO occupies the shared back skill set. */
    unsigned set = MAP_STATE->secondMapId ? (unsigned)data_027c0284 : row;
    ForceRankSet skills;
    port_skill_read_for(co,saved_set,skills);
    for (unsigned i = 0; i < FORCE_RANK_SLOT_COUNT && skills[i]; ++i) {
        unsigned bit = skills[i] - 1;
        data_022a72c8[player][set].words[bit / 32] |= 1u << (bit % 32);
    }
}


void port_campaign_skill_read(unsigned co,u8 skills[FORCE_RANK_SLOT_COUNT])
{
    port_skill_read_for(co,PORT_CAMPAIGN_SKILL_SET,skills);
}

int port_campaign_skill_write(unsigned co,const u8 skills[FORCE_RANK_SLOT_COUNT])
{
    return port_skill_write_for(co,PORT_CAMPAIGN_SKILL_SET,skills);
}

void port_campaign_skill_apply(unsigned player,unsigned row)
{
    apply_skills(player,row,PORT_CAMPAIGN_SKILL_SET,0);
}

unsigned port_versus_skill_set(unsigned co,unsigned player)
{
    co&=CO_ID_MASK;
    if(!co || co>=CO_COUNT || player<1 || player>4)return 0;
    return (gPlayRecords.coRecords[co].forceRankSetByPlayer >> ((player-1)*2)) & 3;
}

void port_versus_skill_apply(unsigned player,unsigned row)
{
    const Player *slot=&MAP_STATE->players[player];
    unsigned co=row?slot->back.id:slot->front.id;
    apply_skills(player,row,port_versus_skill_set(co,player),1);
}

void port_war_skill_apply(unsigned player,unsigned row){apply_skills(player,row,PORT_WAR_SKILL_SET,0);}
