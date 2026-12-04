#ifndef PORT_TASK_RUNTIME_H
#define PORT_TASK_RUNTIME_H
#include "game/Unk_02080440.h"
#include "game/task.h"

typedef struct PortTaskRuntime {
  Unk_02080440 screen;
  Task pool[TASK_COUNT];
  Task *free_stack[TASK_COUNT + 1];
  Task *lists[TASK_LEVELS];
  unsigned frames;
  int failed;
  s16 failed_opcode;
  const char *failed_callback;
} PortTaskRuntime;

void port_task_bind(unsigned opcode, TaskCommandFunc command);
void port_task_init(PortTaskRuntime *runtime);
int port_task_start(PortTaskRuntime *runtime, void (*entry)(void));
int port_task_frame(PortTaskRuntime *runtime);
int port_diagnostic_open(const char *path);
void port_diagnostic(const char *format, ...);
void port_task_fault(const char *callback);
void port_task_destroy_all(PortTaskRuntime *runtime);
size_t port_task_active(const PortTaskRuntime *runtime);
void Task_InitSystem(void);
void Task_RunList(Task *task);
void Task_Destroy(Task *task);
void Task_RunScript(Task *task);
#endif
