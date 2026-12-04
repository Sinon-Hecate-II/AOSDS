#include "types.h"
#include "game/task.h"

#if defined(AWDS_NATIVE)
void func_02004284(u16 a0, Task* task);
#else
void func_02004284(int a0, Task* task);
#endif

BOOL func_02022fd4(Task* task) {
  func_02004284(task->pc->arg, task);
  task->pc++;
  return FALSE;
}
