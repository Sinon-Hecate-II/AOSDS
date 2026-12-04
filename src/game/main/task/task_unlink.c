#include "types.h"
#include "game/Unk_02080440.h"
#include "game/task.h"

/* Removes task from its parent's child list or from its top-level list. */
void Task_Unlink(Task* task) {
  Task* parent;
  Task** list;

  if (task->prev != NULL) {
    task->prev->next = task->next;
  }
  if (task->next != NULL) {
    task->next->prev = task->prev;
  }

  parent = task->parent;
#if defined(AWDS_NATIVE)
  if ((uintptr_t)parent > TASK_LEVELS) {
#else
  if ((int)parent > TASK_LEVELS) {
#endif
    if (parent->firstChild == task) {
      parent->firstChild = task->next;
    }
  } else {
    /* a top-level task keeps its list level in parent */
#if defined(AWDS_NATIVE)
    list = &data_027c027c->taskLists[(uintptr_t)parent];
#else
    list = &data_027c027c->taskLists[(int)parent];
#endif
    if (*list == task) {
      *list = task->next;
    }
  }
  task->prev = NULL;
  task->next = NULL;
}
