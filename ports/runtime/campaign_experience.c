/* Connect the original score and CO award routines to native battle results. */
#include "campaign_experience.h"
#include "battle_save.h"
#include "battle_menu.h"
#include "campaign_battle.h"
#include "retail_save.h"
#include "task_runtime.h"
#include "game/Unk_02290118.h"
#include "game/Unk_022a7a9c.h"
#include "game/map_header.h"
#include "game/play_records.h"

#include <stdio.h>
#include <string.h>

const void *Text_Get(u32 id);
void BattleScore_Compute(void);
void BattleResults_AwardExperience(void);
int ExperienceToRank(int experience);
BOOL Player_IsInGame(u8 player);
BOOL Player1Team_HasPlayerInGame(void);

typedef struct CampaignExperience {
    u32 before[CO_COUNT];
    u32 after[CO_COUNT];
    unsigned rank_total;
    unsigned score;
    int ready;
    int save_failed;
    int committed;
} CampaignExperience;

static CampaignExperience experience;

void port_campaign_experience_reset(void)
{
    experience = (CampaignExperience){0};
}

/* The original scorer reads a DS linker alias into the header table.
 * Index the typed native header and retain its scoring rules. */
int BattleScore_Speed(int player)
{
    if (!Player1Team_HasPlayerInGame() || !Player_IsInGame(player)) {
        return 0;
    }
    const MapHeader *header = &Ov000_gMapHeaders[MAP_STATE->unk_1c4->mapId];
    unsigned offset = data_02290118.hardMode ? 6 : 4;
    int par = header->unk_28[offset] | (header->unk_28[offset + 1] << 8);
    int day = MAP_STATE->day;
    if (day <= par) return 100;
    if (day >= par * 4) return 0;
    return 100 - ((day - par) * 100) / (par * 3);
}

/* Retail subtracts at most the score that was already credited from the
 * same suspended battle. Fresh deployments start with a clean result. */
int ProfileHeaders_UpdateBest(int profile, int score)
{
    (void)profile;
    unsigned previous = port_campaign_progress_checkpoint_best(port_battle_campaign_checkpoint());
    if (port_battle_campaign_retail_checkpoint() && data_02290118.unk_05 &&
        data_02290118.unk_0c == MAP_STATE->unk_1c4->mapId &&
        previous < data_02290118.unk_0e) {
        previous = data_02290118.unk_0e;
    }
    return previous < (unsigned)score ? (int)previous : score;
}

void port_campaign_experience_prepare(void)
{
    if (experience.ready || MAP_STATE->gameMode != GAME_MODE_CAMPAIGN ||
        !port_campaign_map(MAP_STATE->unk_1c4->mapId)) {
        return;
    }

    unsigned old_rank_total = gPlayRecords.coRankTotal;
    for (unsigned co = 0; co < CO_COUNT; ++co) {
        experience.before[co] = gPlayRecords.coRecords[co].experience;
    }
    BattleScore_Compute();
    BattleResults_AwardExperience();
    experience.score = data_022a7a9c.totalPoints;
    experience.rank_total = gPlayRecords.coRankTotal;
    for (unsigned co = 0; co < CO_COUNT; ++co) {
        experience.after[co] = gPlayRecords.coRecords[co].experience;
        gPlayRecords.coRecords[co].experience = experience.before[co];
    }
    gPlayRecords.coRankTotal = old_rank_total;
    experience.ready = 1;
}

int port_campaign_experience_commit(unsigned won)
{
    port_campaign_experience_prepare();
    if (!experience.ready || experience.committed) return 1;
    unsigned mission = MAP_STATE->unk_1c4->mapId - PORT_CAMPAIGN_FIRST;
    u8 previous_scores[CO_COUNT];
    memcpy(previous_scores,data_02290118.coScore,sizeof(previous_scores));
    if (won) {
        for (unsigned player = 1; player < ARMY_SLOT_COUNT; ++player) {
            if (MAP_STATE->players[player].controller != PLAYER_CONTROLLER_HUMAN) continue;
            unsigned cos[] = {MAP_STATE->players[player].front.id, MAP_STATE->players[player].back.id};
            for (unsigned slot = 0; slot < PLAYER_CO_COUNT; ++slot) {
                unsigned co = cos[slot] & CO_ID_MASK;
                if (co && co < CO_COUNT && data_02290118.coScore[co] < 255)
                    ++data_02290118.coScore[co];
            }
        }
    }
    u32 *rank_counter = NULL;
    switch (data_022a7a9c.rank) {
        case 5: rank_counter = &gPlayRecords.rank5Battles; break;
        case 4: rank_counter = &gPlayRecords.rank4Battles; break;
        case 3: rank_counter = &gPlayRecords.rank3Battles; break;
        case 2: rank_counter = &gPlayRecords.rank2Battles; break;
    }
    unsigned previous_rank_count = rank_counter ? *rank_counter : 0;
    if (rank_counter && *rank_counter < 999999) ++*rank_counter;
    void PlayRecords_AddCoins(u32 amount);
    unsigned balance=gPlayRecords.points,total=gPlayRecords.unk_04,lifetime=gPlayRecords.unk_384;
    if(won && data_022a7a9c.totalPoints>data_022a7a9c.previousBest)
        PlayRecords_AddCoins(data_022a7a9c.totalPoints-data_022a7a9c.previousBest);
    experience.save_failed = !port_campaign_progress_finish(
        mission, won, port_battle_campaign_checkpoint(), experience.score,
        experience.after, experience.rank_total, MAP_STATE->day, data_022a7a9c.score);
    if (experience.save_failed) {
        gPlayRecords.points=balance;
        gPlayRecords.unk_04=total;
        gPlayRecords.unk_384=lifetime;
        memcpy(data_02290118.coScore,previous_scores,sizeof(previous_scores));
        if (rank_counter) *rank_counter=previous_rank_count;
    }
    experience.committed=!experience.save_failed;
    return experience.committed;
}

void port_campaign_experience_draw(u32 *pixels, int upper)
{
    if (!experience.ready) return;
    if (experience.save_failed) {
        port_ui_text(pixels,16,154,"Could not save results. Z retries.",0xffffc39c);
        return;
    }

    unsigned count = 0;
    for (unsigned co = 1; co < CO_COUNT; ++co) {
        if (experience.after[co] == experience.before[co]) continue;
        char line[72];
        int difference = (int)experience.after[co] - (int)experience.before[co];
        int old_rank = ExperienceToRank(experience.before[co]);
        int rank = ExperienceToRank(experience.after[co]);
        snprintf(line,sizeof(line),"%s  %+d EXP%s",(const char *)Text_Get(gCoTable[co].name.id),
                 difference,rank > old_rank ? "  Rank up!" : "");
        port_ui_text(pixels,16,upper ? 122+(int)count*14 : 154,line,0xfffaf4df);
        if (++count == (upper ? 4u : 1u)) break;
    }
}
