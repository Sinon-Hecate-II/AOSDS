#ifndef GAME_MAP_HIT_TASK_H
#define GAME_MAP_HIT_TASK_H
#include "game/task.h"
#include "game/map_object.h"
#include <stddef.h>
typedef struct MapHitTask {u8 prefix[offsetof(Task,pad_2c)];int x,y;MapObject *object;s16 kind,hp;} MapHitTask;
#define MAP_HIT_PIPE_SEAM 6
_Static_assert(sizeof(MapHitTask)<=sizeof(Task),"object hit task capacity");
#endif
