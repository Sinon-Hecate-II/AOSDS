#include "campaign_healing_view.h"
#include "game/object_heal_task.h"
#include "game/map_object.h"
#include "game/visual_mode.h"

#ifdef AWDS_RETAIL_AI_INTEGRATION
#include "retail_ai/capture_host.h"
#include "retail_ai/sprite_transport.h"
#include "camera_state.h"

#ifdef AWDS_NATIVE
extern u8 port_direct_data_0213e078[552];
#define crystal_animation port_direct_data_0213e078
#else
_Alignas(2) static const u8 crystal_animation[] = {
#include "data/main/data_0213e078.inc.c"
};
#endif
#ifdef AWDS_NATIVE
extern u8 port_direct_data_0213e2a0[3652];
#define obelisk_animation port_direct_data_0213e2a0
#else
_Alignas(2) static const u8 obelisk_animation[] = {
#include "data/main/data_0213e2a0.inc.c"
};
#endif

typedef struct HealSequence {
    u8 task_header[offsetof(Task, pad_2c)];
    unsigned next_object, frames;
    int x, y, obelisk;
    SpriteAnim *sprite;
} HealSequence;

_Static_assert(sizeof(HealSequence) <= sizeof(Task), "heal task capacity");
void ObjectHealTask_RepairUnits(ObjectHealTask *);
void MapObject_GetKindOffset(int kind, s16 *offset);
void Task_ResumeScript(Task *);
Task *Task_FindByScript(void *);

static void heal_cleanup(Task *task)
{
    HealSequence *heal = (HealSequence *)task;
    PortCapture_FreeSprite(heal->sprite);
    heal->sprite = NULL;
}

static void heal_update(Task *task)
{
    HealSequence *heal = (HealSequence *)task;
    if (!heal->sprite) {
        MapObject *object;
        do {
            object = &MAP_STATE->objects[heal->next_object++];
            if (!object->kind) {
                Task_ResumeScript(task);
                return;
            }
        } while (!object->hp || (object->kind != MAP_OBJECT_BLACK_CRYSTAL &&
                                 object->kind != MAP_OBJECT_BLACK_OBELISK));

        s16 offset[2];
        MapObject_GetKindOffset(object->kind, offset);
        heal->x = object->x + offset[0];
        heal->y = object->y + offset[1];
        heal->obelisk = object->kind == MAP_OBJECT_BLACK_OBELISK;
        heal->frames = 0;

        /* ObjectHealTask_LoadGraphics uses the source sub-engine OBJ assets. */
        PortCapture_ChangeDir("/bmap");
        PortCapture_Unpack(PortCapture_Obj() + 0x3280, heal->obelisk ? "070" : "06d");
        PortCapture_LoadPalette(heal->obelisk ? "071" : "06e", 0, 608, 32);
        heal->sprite = PortCapture_CreateSprite(heal->obelisk ? obelisk_animation : crystal_animation, 0, 2);
        if (!heal->sprite) {
            Task_ResumeScript(task);
            return;
        }
        heal->sprite->tileBase = 0x3194;
        PortCapture_SetAnimation(heal->sprite, 0);
        port_camera_scroll_tile(heal->x, heal->y, 0);
        return;
    }
    if (port_camera_busy()) return;
    if (!heal->frames) port_unit_audio_effect(heal->obelisk ? 176 : 175);
    PortCameraVertex point;
    port_camera_project(heal->x * 16 + 8, heal->y * 16 + 16, 0, &point);
    int playing = 0;
    if (heal->sprite->data) {
        if (point.w > 0 && point.x >= -64 && point.x < 320 && point.y >= -64 && point.y < 256)
            playing = PortCapture_DrawSprite(heal->sprite, (int)point.x & 511, (int)point.y & 255);
        else
            playing = PortRetailAiSprite_Advance(heal->sprite);
    }

    /* data_02167ff0 waits 40 frames before the original repair step. */
    if (++heal->frames == 40) {
        ObjectHealTask effect = {
            .tileX = heal->x, .tileY = heal->y,
            .offsetList = heal->obelisk ? 4 : 2, .healSteps = 2,
        };
        ObjectHealTask_RepairUnits(&effect);
    }
    if (heal->frames >= 40 && !playing) heal_cleanup(task);
}

static const TaskScriptCmd healing_script[] = {
    {4, 0, (uintptr_t)heal_cleanup},
    {3, 0, (uintptr_t)heal_update},
    {0, 0, 0},
};

int port_campaign_heal_view_start(void)
{
    if (MAP_STATE->visualMode == VISUAL_NONE || !PortRetailAi_CaptureViewInit()) return 0;
    return Task_CreateChild(healing_script, PortCapture_Root()) != NULL;
}

int port_campaign_heal_view_pending(void)
{
    return Task_FindByScript((void *)healing_script) != NULL;
}
#else
int port_campaign_heal_view_start(void) { return 0; }
int port_campaign_heal_view_pending(void) { return 0; }
#endif
