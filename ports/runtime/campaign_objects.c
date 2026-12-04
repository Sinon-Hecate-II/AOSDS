#include "campaign_objects.h"
#include "campaign_healing_view.h"
#include "task_runtime.h"
#include "game/map_header.h"
#include "game/battle_save.h"
#include "game/map_object.h"
#include "game/object_heal_task.h"
#include "game/player.h"
#include "game/play_records.h"
#include "game/terrain.h"
#include "game/tile_point.h"
#include "game/unit_stats.h"
#include "game/unit_target_entry.h"

#include <stdlib.h>
#include <string.h>

void Map_AddMinicannonObject(int x, int y, int state, int start_state, int owner);
void Map_InitTileHp(void);
void Map_AddBlackCannonObject(int x, int y, int width, int height,
                              int state, int start_state, int owner);
void Map_AddBlackCrystalObject(int x, int y);
void Map_AddBlackObeliskObject(int x, int y);
void Map_AddGrandBoltWeakPointObject(int x, int y, int owner);
void Map_AddVolcanoObject(int x, int y, int width, int height,
                          int state, int start_state, int variant);
MapObject *Map_FindObjectCovering(int x, int y);
void ObjectHealTask_RepairUnits(ObjectHealTask *task);
void MapObject_GetKindOffset(int kind, s16 *offset);
BOOL MapObject_GetTargetTile(MapObject *object, s16 *tile);

void port_campaign_objects_setup(void)
{
    const MapHeader *header = &Ov000_gMapHeaders[MAP_STATE->unk_1c4->mapId];
    unsigned first = header->unk_28[0] | (header->unk_28[1] << 8);
    unsigned reset = header->unk_28[2] | (header->unk_28[3] << 8);
    unsigned count = 0;
    /* The retail state aliases unit storage immediately after this object list. */
    memset(MAP_STATE->objects, 0, sizeof(MapObject) * BATTLE_SAVE_OBJECT_COUNT);
    Map_InitTileHp();

    /* Same header fields and constructor as retail's Map_DrawSpecialTerrain. */
    for (unsigned y = 0; y < MAP_STATE->unk_1c4->mapHeight; ++y) {
        for (unsigned x = 0; x < MAP_STATE->unk_1c4->mapWidth; ++x) {
            if (Map_FindObjectCovering(x, y)) continue;
            unsigned tile = MAP_TILE_AT(x, y);
            unsigned terrain = MAP_TILE_TERRAIN(tile);
            if (terrain != TERRAIN_MINICANNON && terrain != TERRAIN_BLACK_CRYSTAL &&
                terrain != TERRAIN_BLACK_CANNON && terrain != TERRAIN_BLACK_OBELISK &&
                terrain != TERRAIN_VOLCANO && terrain != TERRAIN_GRAND_BOLT_WEAK_POINT) continue;
            if (count == BATTLE_SAVE_OBJECT_COUNT - 1) {
                port_task_fault("too many campaign map objects");
                return;
            }
            switch (terrain) {
            case TERRAIN_MINICANNON:
                Map_AddMinicannonObject(x, y, first, reset, MAP_TILE_OWNER(tile));
                break;
            case TERRAIN_BLACK_CANNON:
                Map_AddBlackCannonObject(x, y, BLACK_CANNON_SIZE, BLACK_CANNON_SIZE,
                                         first, reset, MAP_TILE_OWNER(tile));
                break;
            case TERRAIN_BLACK_CRYSTAL:
                Map_AddBlackCrystalObject(x, y);
                break;
            case TERRAIN_VOLCANO: {
                unsigned variant = MAP_TILE_OWNER(tile);
                Map_AddVolcanoObject(x, y, VOLCANO_SIZE, VOLCANO_SIZE,
                                     variant ? 2 : 0, variant ? 1 : 2, variant);
                break;
            }
            case TERRAIN_GRAND_BOLT_WEAK_POINT:
                Map_AddGrandBoltWeakPointObject(x, y, MAP_TILE_OWNER(tile));
                break;
            case TERRAIN_BLACK_OBELISK:
                Map_AddBlackObeliskObject(x, y);
                break;
            }
            ++count;
        }
    }
}

#ifdef AWDS_RETAIL_AI_INTEGRATION
#include "retail_ai/capture_view.h"

void MapObjects_TickCountdowns(void);
void Cannon_AddBestTarget(int x, int y, int damage, int kind, int variant);
void Unit_DamageAtTile(int x, int y, int damage);
int Unit_GetCoMaxRange(MapUnit *unit);
int Unit_BestDamageToTargetKind(MapUnit *unit, int kind);
void PortRetailAi_ActingUnit_AttackObject(int x, int y, int flag);
extern UnitTargetEntry *data_022a6dcc;
extern int data_022a6dd4;
extern TilePointU16 *data_02167e98[];

static void erupt(const MapObject *object)
{
    if (!object->variant || object->state || !MAP_STATE->day) return;
    PortVolcano_Start((unsigned)data_027c0284,object->x,object->y,
                      data_02167e98[object->variant]);
    for (const TilePointU16 *tile = data_02167e98[object->variant];
         tile->x != TILE_POINT_END; ++tile) {
        if (tile->x < MAP_STATE->unk_1c4->mapWidth &&
            tile->y < MAP_STATE->unk_1c4->mapHeight) {
            Unit_DamageAtTile(tile->x, tile->y, object->unk_07);
        }
    }
}

void port_campaign_objects_turn(void)
{
    if (!MAP_STATE->objects[0].kind) return;
    MapObjects_TickCountdowns();
    if (MAP_STATE->currentPlayer == 1) {
        for (const MapObject *object = MAP_STATE->objects; object->kind; ++object) {
            if (object->kind == MAP_OBJECT_VOLCANO) erupt(object);
        }
    }
    if (MAP_STATE->players[MAP_STATE->currentPlayer].armyColour != ARMY_BLACK_HOLE)
        return;

    UnitTargetEntry target;
    UnitTargetEntry *saved_list = data_022a6dcc;
    int saved_count = data_022a6dd4;
    data_022a6dcc = &target;
    int healing_animated = 0;
    for (MapObject *object = MAP_STATE->objects; object->kind; ++object) {
        if (object->hp && (object->kind == MAP_OBJECT_BLACK_CRYSTAL ||
                           object->kind == MAP_OBJECT_BLACK_OBELISK)) {
            healing_animated = port_campaign_heal_view_start();
            break;
        }
    }

    for (MapObject *object = MAP_STATE->objects; object->kind; ++object) {
        if (!object->hp) continue;
        if (object->kind == MAP_OBJECT_BLACK_CRYSTAL ||
            object->kind == MAP_OBJECT_BLACK_OBELISK) {
            if (healing_animated) continue;
            /* Same target origin, tile-offset list and heal steps as
             * ObjectHealScan_StartNext. The retail repair uses free supplies. */
            s16 offset[2];
            MapObject_GetKindOffset(object->kind, offset);
            int obelisk = object->kind == MAP_OBJECT_BLACK_OBELISK;
            ObjectHealTask heal = {
                .tileX = object->x + offset[0], .tileY = object->y + offset[1],
                .offsetList = obelisk ? 4 : 2, .healSteps = 2,
            };
            ObjectHealTask_RepairUnits(&heal);
            continue;
        }
        if ((object->kind != MAP_OBJECT_MINICANNON &&
             object->kind != MAP_OBJECT_BLACK_CANNON) || object->state) continue;

        data_022a6dd4 = 0;
        Cannon_AddBestTarget(object->x, object->y, object->unk_07,
                             object->kind, object->variant);
        if (!data_022a6dd4) continue;

        unsigned player = (target.unitSlot >> 6) + 1;
        if (MAP_STATE->players[player].controller == PLAYER_CONTROLLER_HUMAN &&
            gPlayRecords.cannonHitsTaken < 999999) {
            ++gPlayRecords.cannonHitsTaken;
        }
        Unit_DamageAtTile(target.x, target.y, target.value);
    }
    data_022a6dcc = saved_list;
    data_022a6dd4 = saved_count;
}

int port_campaign_object_target(unsigned from_x, unsigned from_y, unsigned x, unsigned y)
{
    if (MAP_STATE->gameMode != GAME_MODE_CAMPAIGN || PortRetailAi_CaptureViewPending() ||
        x >= MAP_STATE->unk_1c4->mapWidth || y >= MAP_STATE->unk_1c4->mapHeight)
        return 0;

    MapUnit *unit = MAP_STATE->actingUnit;
    if (!unit || !unit->type || (unit->flags & (MAP_UNIT_WAITED | MAP_UNIT_CARRIED))) return 0;
    MapObject *object = Map_GetObjectAt(x, y);
    int target_kind = MAP_OBJECT_TILE;
    if (object) {
        s16 tile[2];
        if (!object->hp || !MapObject_GetTargetTile(object, tile) ||
            x != (unsigned)tile[0] || y != (unsigned)tile[1]) return 0;
        target_kind = object->kind;
    } else if (MAP_TILE_TERRAIN(MAP_TILE_AT(x, y)) != TERRAIN_PIPE_SEAM ||
               !(MAP_STATE->tileHp[MAP_TILE_INDEX(x, y)] & 0x7f)) {
        return 0;
    }
    int minimum = Ov000_gUnitStats[unit->type].minRange;
    int distance = abs((int)x - (int)from_x) + abs((int)y - (int)from_y);
    if (minimum > 1 && (from_x != unit->x || from_y != unit->y)) return 0;
    return distance >= minimum && distance <= Unit_GetCoMaxRange(unit) &&
           Unit_BestDamageToTargetKind(unit, target_kind) > 0;
}

int port_campaign_find_pipe_target(unsigned from_x, unsigned from_y,
                                   unsigned *target_x, unsigned *target_y)
{
    int range = Unit_GetCoMaxRange(MAP_STATE->actingUnit);
    if (range <= 0) return 0;

    /* Pipes are destructible tiles, so they are absent from the object list. */
    int min_y = (int)from_y - range;
    int min_x = (int)from_x - range;
    unsigned end_y = from_y + range + 1;
    unsigned end_x = from_x + range + 1;
    if (end_y > MAP_STATE->unk_1c4->mapHeight) end_y = MAP_STATE->unk_1c4->mapHeight;
    if (end_x > MAP_STATE->unk_1c4->mapWidth) end_x = MAP_STATE->unk_1c4->mapWidth;
    for (unsigned y = min_y < 0 ? 0 : (unsigned)min_y; y < end_y; ++y) {
        for (unsigned x = min_x < 0 ? 0 : (unsigned)min_x; x < end_x; ++x) {
            unsigned at = MAP_TILE_INDEX(x, y);
            if (MAP_TILE_TERRAIN(MAP_TILE_AT(x, y)) != TERRAIN_PIPE_SEAM ||
                MAP_STATE->mapTiles->unitAt[at] ||
                !port_campaign_object_target(from_x, from_y, x, y)) continue;
            *target_x = x;
            *target_y = y;
            return 1;
        }
    }
    return 0;
}

int port_campaign_object_attack(unsigned x, unsigned y)
{
    PortRetailAi_ActingUnit_AttackObject(x, y, PORT_OBJECT_HUMAN_ATTACK);
    return !PortTask_IsHalted();
}
#else
void port_campaign_objects_turn(void) {}
int port_campaign_object_target(unsigned from_x, unsigned from_y, unsigned x, unsigned y)
{
    (void)from_x;
    (void)from_y;
    (void)x;
    (void)y;
    return 0;
}
int port_campaign_find_pipe_target(unsigned from_x, unsigned from_y,
                                   unsigned *target_x, unsigned *target_y)
{
    (void)from_x;
    (void)from_y;
    (void)target_x;
    (void)target_y;
    return 0;
}
int port_campaign_object_attack(unsigned x, unsigned y)
{
    (void)x;
    (void)y;
    return 0;
}
#endif
