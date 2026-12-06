/* Native presentation callbacks used by the final campaign maps' scripts. */
#include "campaign_finale.h"
#include "campaign_dialogue_skip.h"
#include "task_runtime.h"
#include "native_audio.h"
#include "unit_audio.h"
#include "game/keypad.h"
#include "game/map_object.h"
#include "game/unit_stats.h"
#ifdef AWDS_RETAIL_AI_INTEGRATION
#include "retail_ai/tile_effects.h"
#endif

void MapObject_ClearVariant(MapObject *object);
MapUnit *Unit_Create(int x, int y, int type);
void PortNative_UnitDestroyed(MapUnit *unit);
void Map_RebuildUnitTiles(void);

static int choice_enabled;
static u16 choice_answer;

void port_campaign_finale_reset(void)
{
    choice_enabled = choice_answer = 0;
#ifdef AWDS_RETAIL_AI_INTEGRATION
    PortVolcano_Reset();
#endif
}

void port_campaign_choice_enable(void)
{
    choice_enabled = 1;
    /* The retail task data_02158344 blocks func_02014b28. Stop any
     * active native skip before reaching the protected choice text. */
    gEventSkipState = PORT_EVENT_SKIP_PROTECTED;
}
void port_campaign_choice_disable(void) { choice_enabled = 0; }
int port_campaign_choice_first(void) { return choice_answer == 0; }

int port_campaign_finale_choice(unsigned pressed)
{
    if (!choice_enabled) return -1;
    if (pressed & PAD_KEY_LEFT) choice_answer = 0;
    if (pressed & PAD_KEY_RIGHT) choice_answer = 1;
    return choice_answer;
}

static void stop_volcanoes(Unk_02080440_48 *map)
{
    for (MapObject *object = map->objects; object->kind; ++object) {
        if (object->kind == MAP_OBJECT_VOLCANO) MapObject_ClearVariant(object);
    }
}

void MapObjects_ClearKind2Variants(void) { stop_volcanoes(MAP_STATE); }
void OtherMapObjects_ClearKind2Variants(void)
{
    stop_volcanoes(data_027c027c->unk_48[data_027c0284 ^ 1]);
}

/* The campaign interpreter owns input while event windows are displayed. */
void port_campaign_event_push(void) {}
void port_campaign_event_pop(void) {}

void port_campaign_rain_sound(void) { port_audio_sub(96); }
void port_campaign_rain_sound_stop(void) { port_audio_sub_stop(10); }
void port_campaign_bolt_discharge(void)
{
    port_audio_sub_stop(20);
    port_unit_audio_effect(165);
}
void port_campaign_bolt_break(void) { port_unit_audio_effect(166); }
void port_campaign_bolt_flash_sound(void) { port_unit_audio_effect(167); }

static void bolt_flash(int in, int out)
{
#ifdef AWDS_RETAIL_AI_INTEGRATION
    if (PortRetailAi_CaptureViewInit()) PortTile_Flash(in, 4, out, NULL);
#else
    (void)in;
    (void)out;
#endif
}

void port_campaign_bolt_long_flash(void) { bolt_flash(90, 90); }
void port_campaign_bolt_final_flash(void) { bolt_flash(4, 120); }
void port_campaign_bolt_short_flash(void) { bolt_flash(4, 4); }

void port_campaign_bolt_stop_shake(void)
{
#ifdef AWDS_RETAIL_AI_INTEGRATION
    PortTile_StopShake();
#endif
}

static void bolt_shake(int table, int frames)
{
#ifdef AWDS_RETAIL_AI_INTEGRATION
    if (PortRetailAi_CaptureViewInit()) PortTile_Shake(table, frames, NULL);
#else
    (void)table;
    (void)frames;
#endif
}

void port_campaign_bolt_charge(void)
{
    port_audio_sub(164);
    bolt_shake(3, 0);
}

void port_campaign_bolt_impact(void)
{
    port_campaign_bolt_stop_shake();
    bolt_shake(2, 0);
}

#ifdef AWDS_RETAIL_AI_INTEGRATION
extern TilePointU16 *data_02167e98[];
#endif

void port_campaign_volcano_preview(void)
{
#ifdef AWDS_RETAIL_AI_INTEGRATION
    PortVolcano_Start((unsigned)data_027c0284,8,8,data_02167e98[0]);
#endif
}

void port_campaign_volcano_preview_other(void)
{
#ifdef AWDS_RETAIL_AI_INTEGRATION
    PortVolcano_Start((unsigned)data_027c0284^1,7,3,data_02167e98[0]);
#endif
}

int port_campaign_finale_effect_busy(void)
{
#ifdef AWDS_RETAIL_AI_INTEGRATION
    return PortTile_FlashOrTimedShakePending() || PortVolcano_Pending();
#else
    return 0;
#endif
}

static void remove_oozium_spawn_occupant(unsigned x, unsigned y)
{
    unsigned slot = MAP_STATE->mapTiles->unitAt[MAP_TILE_INDEX(x, y)];
    if (slot) PortNative_UnitDestroyed(&MAP_STATE->units[slot]);
}

void Ov001_StartUnitTaskAt3_10(void) { remove_oozium_spawn_occupant(3, 10); }
void Ov001_StartUnitTaskAt9_12(void) { remove_oozium_spawn_occupant(9, 12); }
void Ov001_StartUnitTaskAt15_10(void) { remove_oozium_spawn_occupant(15, 10); }

static void spawn_oozium(unsigned x, unsigned y)
{
    if (Unit_Create(x, y, UNIT_OOZIUM)) Map_RebuildUnitTiles();
}

void Ov001_SpawnOoziumAt3_10(void) { spawn_oozium(3, 10); }
void Ov001_SpawnOoziumAt9_12(void) { spawn_oozium(9, 12); }
void Ov001_SpawnOoziumAt15_10(void) { spawn_oozium(15, 10); }
