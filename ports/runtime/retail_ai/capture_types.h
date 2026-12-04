#ifndef GAME_CAPTURE_PICTURE_TASK_H
#define GAME_CAPTURE_PICTURE_TASK_H
/* Native task views. The scheduler's private work begins at pad_2c; using
 * the DS byte offset 0x2c would overlap host-width task links. */
#include "game/task.h"
#include "game/sprite_anim.h"
#include <stddef.h>
typedef struct CapturePictureTask {
 u8 header[offsetof(Task,pad_2c)];
 SpriteAnim *textSprite;
 u8 gap[4];
 SpriteAnim *armySprite,*propertySprite;
 s16 x,y,unk_40,unk_42;
 u8 owner,oldOwner;u16 points;u8 oldPoints,newPoints,tile;
} CapturePictureTask;
typedef struct CaptureDoneTask {
 u8 header[offsetof(Task,pad_2c)+4];SpriteAnim *sprite;
 u8 gap[8];s16 x,y;u8 gap2[12];s16 frame;
} CaptureDoneTask;
typedef struct CaptureCountTask {
 u8 header[offsetof(Task,pad_2c)+32];s16 count,limit;
} CaptureCountTask;
_Static_assert(sizeof(CapturePictureTask)<=sizeof(Task),"capture picture exceeds native task slot");
_Static_assert(sizeof(CaptureDoneTask)<=sizeof(Task),"capture result exceeds native task slot");
_Static_assert(sizeof(CaptureCountTask)<=sizeof(Task),"capture counter exceeds native task slot");
#endif
