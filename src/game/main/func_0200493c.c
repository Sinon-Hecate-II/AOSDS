#include "types.h"
#include "game/task.h"

#if defined(AWDS_NATIVE)
extern TaskScriptCmd data_021572c4[];
#else
extern const TaskScriptCmd data_021572c4[];
#endif
#if defined(AWDS_NATIVE)
extern TaskScriptCmd data_021573c0[];
#else
extern const TaskScriptCmd data_021573c0[];
#endif
int func_02004a14(void);

void func_0200493c(u16 value) {
  Task* task;

  if (func_02004a14() == 0) {
    task = Task_Create(data_021573c0, TASK_LIST(3));
  } else {
    task = Task_Create(data_021572c4, TASK_LIST(3));
  }
  if (task != NULL) {
    task->unk_64 = value;
  }
}
