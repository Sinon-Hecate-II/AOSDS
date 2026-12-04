#include "task_runtime.h"
#include <string.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

Unk_02080440 *data_027c027c;
int data_027c0284;
u32 gTaskSystemReady;
TaskCommandFunc gTaskCommands[62];
static PortTaskRuntime *current;
static jmp_buf fault_target;
static int fault_guard;

BOOL Task_SkipCommand(Task *task);
BOOL TaskCmd_CallAndContinue(Task *task);
BOOL TaskCmd_SetUpdate(Task *task);
BOOL func_020234b0(Task *task);
BOOL TaskCmd_StartTaskUnderThis(Task *task);
BOOL TaskCmd_StartChildAndWait(Task *task);
BOOL TaskCmd_StartTaskInList(Task *task);
BOOL TaskCmd_WaitForScriptEnd(Task *task);
BOOL func_020233c0(Task *task);
BOOL func_02023394(Task *task);
BOOL func_02023380(Task *task);
BOOL TaskCmd_WaitFrames(Task *task);
BOOL TaskCmd_SetGroup(Task *task);
BOOL TaskCmd_ExitIfScriptRunning(Task *task);
BOOL TaskCmd_CallWhileBusy(Task *task);
BOOL TaskCmd_CallWithTask(Task *task);
BOOL TaskCmd_DestroyOtherWithScript(Task *task);
BOOL TaskCmd_CallWithArg(Task *task);
BOOL TaskCmd_JumpToLabelIfCheck(Task *task);
BOOL TaskCmd_JumpToLabelUnlessCheck(Task *task);
void Task_JumpToLabel(Task *task, int label);
void Task_SetScript(Task *task, void *script);

/* Flush each checkpoint so the last completed step survives a crash. */
static FILE *diagnostic_log;

static void close_diagnostic(void) {
  if (diagnostic_log) fclose(diagnostic_log);
  diagnostic_log = NULL;
}

int port_diagnostic_open(const char *path) {
  if (diagnostic_log) return 0;
  diagnostic_log = fopen(path, "w");
  if (!diagnostic_log) return -1;
  if (atexit(close_diagnostic)) {
    close_diagnostic();
    return -1;
  }
  return 0;
}

void port_diagnostic(const char *format, ...) {
  if (!diagnostic_log) return;
  va_list args;
  va_start(args, format);
  vfprintf(diagnostic_log, format, args);
  va_end(args);
  fputc('\n', diagnostic_log);
  fflush(diagnostic_log);
}

void port_task_fault(const char *callback) {
  if (current && !current->failed) {
    current->failed = 1;
    current->failed_callback = callback;
    port_diagnostic("Runtime fault: %s (opcode %d)", callback, current->failed_opcode);
  }
  if (fault_guard) longjmp(fault_target,1);
}
BOOL PortTask_IsHalted(void) { return current && current->failed; }
BOOL PortTask_CanRun(Task *task) {
  if (!current || current->failed) return FALSE;
  if (task->pc) current->failed_opcode = task->pc->op;
  if (!task->pc || task->pc->op < 0 || task->pc->op >= 62) {
    current->failed_opcode = task->pc ? task->pc->op : -1;
    port_task_fault("invalid task program counter or opcode");
    return FALSE;
  }
  return TRUE;
}
static BOOL unsupported(Task *task) {
  if (current) current->failed_opcode = task->pc->op;
  port_task_fault("unsupported task opcode");
  return FALSE;
}
static BOOL end_task(Task *task) { Task_Destroy(task); return FALSE; }
/* These three original handlers use fixed-offset private task views or an
 * implicit ARM r0 parameter. Native wrappers use the actual shared types. */
static BOOL jump_label(Task *task) { Task_JumpToLabel(task, task->pc->arg); return TRUE; }
static BOOL set_script(Task *task) { Task_SetScript(task, (void *)task->pc->value); return TRUE; }

void port_task_init(PortTaskRuntime *runtime) {
  unsigned i;
  memset(runtime, 0, sizeof(*runtime));
  runtime->screen.taskPool = runtime->pool;
  runtime->screen.taskFreeStack = runtime->free_stack;
  runtime->screen.taskLists = runtime->lists;
  current = runtime; data_027c027c = &runtime->screen;
  for (i = 0; i < 62; ++i) gTaskCommands[i] = unsupported;
  gTaskCommands[0] = end_task;
  gTaskCommands[1] = Task_SkipCommand;
  gTaskCommands[2] = TaskCmd_CallAndContinue;
  gTaskCommands[3] = TaskCmd_SetUpdate;
  gTaskCommands[4] = func_020234b0;
  gTaskCommands[5] = TaskCmd_StartTaskUnderThis;
  gTaskCommands[6] = TaskCmd_StartChildAndWait;
  gTaskCommands[7] = TaskCmd_StartTaskInList;
  gTaskCommands[8] = TaskCmd_WaitForScriptEnd;
  gTaskCommands[9] = func_020233c0;
  gTaskCommands[10] = func_02023394;
  gTaskCommands[11] = func_02023380;
  gTaskCommands[12] = jump_label;
  gTaskCommands[13] = set_script;
  gTaskCommands[14] = TaskCmd_WaitFrames;
  gTaskCommands[15] = TaskCmd_SetGroup;
  gTaskCommands[17] = TaskCmd_ExitIfScriptRunning;
  gTaskCommands[20] = TaskCmd_CallWhileBusy;
  gTaskCommands[22] = TaskCmd_CallWithTask;
  gTaskCommands[23] = TaskCmd_DestroyOtherWithScript;
  gTaskCommands[24] = TaskCmd_CallWithArg;
  gTaskCommands[57] = TaskCmd_JumpToLabelIfCheck;
  gTaskCommands[58] = TaskCmd_JumpToLabelUnlessCheck;
  gTaskCommands[60] = func_02023380;
  gTaskCommands[61] = end_task;
  Task_InitSystem();
}
int port_task_start(PortTaskRuntime *runtime, void (*entry)(void)) {
  current=runtime; data_027c027c=&runtime->screen;
  if (setjmp(fault_target)) { fault_guard=0; return -1; }
  fault_guard=1;
  entry();
  fault_guard=0;
  return runtime->failed ? -1 : 0;
}
int port_task_frame(PortTaskRuntime *runtime) {
  static const unsigned order[] = {1, 2, 3, 5, 4, 0};
  unsigned i;
  current = runtime; data_027c027c = &runtime->screen;
  if (runtime->failed) return -1;
  if (setjmp(fault_target)) { fault_guard=0; return -1; }
  fault_guard=1;
  for (i = 0; i < sizeof(order) / sizeof(order[0]); ++i) {
    Task_RunList(runtime->lists[order[i]]);
    if (runtime->failed) { fault_guard=0; return -1; }
  }
  fault_guard=0;
  ++runtime->frames;
  return 0;
}
void port_task_destroy_all(PortTaskRuntime *runtime) {
  unsigned level;
  current = runtime; data_027c027c = &runtime->screen;
  for (level = 0; level < TASK_LEVELS; ++level) {
    while (runtime->lists[level]) Task_Destroy(runtime->lists[level]);
  }
}
void port_task_bind(unsigned opcode, TaskCommandFunc command) {
  if (opcode >= 62 || !command) { port_task_fault("invalid native task binding"); return; }
  gTaskCommands[opcode] = command;
}
size_t port_task_active(const PortTaskRuntime *runtime) {
  size_t i, count = 0;
  for (i = 0; i < TASK_COUNT; ++i) if (runtime->pool[i].script) ++count;
  return count;
}
