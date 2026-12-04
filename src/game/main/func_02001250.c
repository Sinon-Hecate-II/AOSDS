#include "types.h"
#include "game/task.h"

extern TaskScriptCmd data_0216d724[];
#if defined(AWDS_NATIVE)
void func_020fd934(Task *task);
#else
void func_020fd934(void);
#endif

#if !defined(AWDS_NATIVE)
TaskScriptCmd data_02151c80[] = {
#include "data/main/data_02151c80.inc.c"
};
#endif

#if defined(AWDS_NATIVE)
#include "native_startup.h"
#include "task_runtime.h"
#endif

void func_02001250(void) {
#if defined(AWDS_NATIVE)
  if (!port_native_startup_load()) { port_task_fault("Missing runtime startup data"); return; }
#endif
  Task_Create(data_02151c80, TASK_LIST(3));
}
