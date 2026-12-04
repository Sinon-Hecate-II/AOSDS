#include "types.h"
#include "game/task.h"
#include "game/sound.h"

#if defined(AWDS_NATIVE)
extern TaskScriptCmd data_02159b44[];
#else
extern const TaskScriptCmd data_02159b44[];
#endif

void func_0202d6a8(Task* parent) { Task_CreateChild(data_02159b44, parent); }
