#ifndef GAME_OBJECT_ATTACK_TASK_H
#define GAME_OBJECT_ATTACK_TASK_H
#include "game/task.h"
#include "game/map_object.h"
#include "game/map_unit.h"
#include <stddef.h>
typedef struct ObjectAttackTask {u8 prefix[offsetof(Task,pad_2c)];int tileX,tileY;MapObject *object;MapUnit *attacker;u16 flag;} ObjectAttackTask;
_Static_assert(sizeof(ObjectAttackTask)<=sizeof(Task),"object attack task capacity");
#endif
