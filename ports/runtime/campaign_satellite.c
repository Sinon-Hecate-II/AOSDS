#include "campaign_satellite.h"
#include "campaign_satellite_view.h"
#ifdef AWDS_RETAIL_AI_INTEGRATION
#include "retail_ai/tile_effects.h"
#include "retail_ai/blast_effects.h"
#endif
#include "game/Unk_02080440.h"
#include "game/play_records.h"
#include "game/strike_target.h"
#include "game/terrain.h"
#include "unit_audio.h"

void Units_DamageAroundTile(int x, int y, int damage, int offsets);
void Map_RebuildUnitTiles(void);

static unsigned missiles_left;
static unsigned charge_frames;
static unsigned impact_frames;

static int satellite_mission(void)
{
    return MAP_STATE->gameMode == GAME_MODE_CAMPAIGN &&
           MAP_STATE->unk_1c4->mapId == PORT_CRYSTAL_CALAMITY;
}

void port_campaign_satellite_reset(void)
{
    port_campaign_satellite_restore(PORT_SATELLITE_MISSILES, 0);
}

void port_campaign_satellite_restore(unsigned remaining, unsigned charge)
{
    missiles_left = remaining;
    charge_frames = charge;
    impact_frames = 0;
    port_satellite_view_reset();
}

unsigned port_campaign_satellite_missiles_left(void)
{
    return missiles_left;
}

unsigned port_campaign_satellite_charge_frames(void)
{
    return charge_frames;
}

int port_campaign_satellite_destroyed(void)
{
    return missiles_left == 0;
}

int port_campaign_satellite_nearly_charged(void)
{
    return charge_frames >= PORT_SATELLITE_CHARGE_FRAMES * 9 / 10;
}

int port_campaign_satellite_charged(void)
{
    return charge_frames == PORT_SATELLITE_CHARGE_FRAMES;
}

int port_campaign_satellite_busy(void)
{
    return satellite_mission() && impact_frames != 0;
}

void port_campaign_satellite_tick(void)
{
    if (!satellite_mission()) return;
    if (impact_frames) {
        if (--impact_frames == 0) {
            s16 target[2];
            if (Strike_FindBestSite(target, 4, 0, STRIKE_MODE_RANDOM_8HP)) {
                Units_DamageAroundTile(target[0], target[1], 80, 2);
                Map_RebuildUnitTiles();
#ifdef AWDS_RETAIL_AI_INTEGRATION
                if (PortRetailAi_CaptureViewInit()) {
                    PortTile_Flash(4,0,20,NULL);
                    PortTile_Shake(2,90,NULL);
                }
#endif
            }
        }
        return;
    }
    if (missiles_left && MAP_STATE->timeLimitFrames &&
        charge_frames < PORT_SATELLITE_CHARGE_FRAMES) ++charge_frames;
}

void port_campaign_satellite_fire(void)
{
    /* data_021698a0 waits 72 and 30 frames before func_020f1f38. */
    charge_frames = 0;
    impact_frames = 102;
    port_satellite_view_laser();
    port_unit_audio_effect(181);
}

void port_campaign_satellite_charge(void)
{
    port_satellite_view_charge();
}

int port_campaign_satellite_can_launch(unsigned x, unsigned y)
{
    return satellite_mission() && missiles_left &&
           MAP_TILE_TERRAIN(MAP_TILE_AT(x, y)) == TERRAIN_SILO;
}

void port_campaign_satellite_launch(unsigned x, unsigned y)
{
    /* The mission's launch task consumes the silo and subtracts one satellite
     * hit. Damage interrupts a pending charge, so the next starts at zero. */
    unsigned tile = MAP_TILE_INDEX(x, y);
    MAP_STATE->mapTiles->tiles[tile] = TERRAIN_SILO_USED;
    MAP_STATE->mapTiles->mapCells[tile] = 0x1a0;
    --missiles_left;
    charge_frames = 0;
    if (gPlayRecords.silosLaunched < 999999) ++gPlayRecords.silosLaunched;
    port_satellite_view_shot(missiles_left == 0);
#ifdef AWDS_RETAIL_AI_INTEGRATION
    if (PortBlast_SatelliteSiloLaunch(x,y)) return;
#endif
    port_unit_audio_effect(155);
}
