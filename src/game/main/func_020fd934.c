#include "types.h"
#include "game/task.h"
#include "game/sound.h"

#if defined(AWDS_NATIVE)
extern TaskScriptCmd data_0216a848[];
#else
extern const TaskScriptCmd data_0216a848[];
#endif

void func_020fd934(Task* parent) { Task_CreateChild(data_0216a848, parent); }
