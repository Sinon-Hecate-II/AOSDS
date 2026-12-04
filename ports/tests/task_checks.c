#include "task_runtime.h"
#include <stdio.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"Task failure line %d\n",__LINE__);return 1;} } while(0)
static PortTaskRuntime runtime;
static int calls, destroyed, parent_finished;
static void count(Task *task) { (void)task; ++calls; }
static void on_destroy(Task *task) { (void)task; ++destroyed; }
static void finish(Task *task) { (void)task; ++parent_finished; }
static const TaskScriptCmd child[] = {
 {TASK_CMD_SET_DESTROY_CALLBACK,0,(uintptr_t)on_destroy},
 {TASK_CMD_WAIT_FRAMES,2,0}, {TASK_CMD_CALL,0,(uintptr_t)count}, {TASK_CMD_END,0,0}
};
static const TaskScriptCmd parent[] = {
 {TASK_CMD_START_CHILD_AND_WAIT,0,(uintptr_t)child},
 {TASK_CMD_CALL,0,(uintptr_t)finish}, {TASK_CMD_END,0,0}
};
static void fatal_entry(void) {
 port_task_fault("test missing service");
 ++calls; /* Must not resume original initialization after a fatal service. */
}
int main(void) {
 Task *task;
 port_task_init(&runtime);
 task=Task_Create(parent,TASK_LIST(3));
 CHECK(task && task->childCount==1 && port_task_active(&runtime)==2);
 CHECK(!port_task_frame(&runtime) && !calls && !parent_finished);
 CHECK(!port_task_frame(&runtime) && !calls && !parent_finished);
 CHECK(!port_task_frame(&runtime) && calls==1 && destroyed==1 && !parent_finished);
 CHECK(!port_task_frame(&runtime) && parent_finished==1 && port_task_active(&runtime)==0);
 CHECK(runtime.screen.taskFreeTop==runtime.free_stack);
 port_task_init(&runtime);
 { const TaskScriptCmd invalid[]={{63,0,0}};
   Task_Create(invalid,TASK_LIST(3));
   CHECK(runtime.failed && runtime.failed_opcode==63);
   port_task_destroy_all(&runtime);
 }
 port_task_init(&runtime);
 { unsigned i; const TaskScriptCmd held[]={{TASK_CMD_WAIT_FRAMES,1,0},{TASK_CMD_END,0,0}};
   for(i=0;i<TASK_COUNT;++i) CHECK(Task_Create(held,TASK_LIST(3))!=NULL);
   CHECK(Task_Create(held,TASK_LIST(3))==NULL && runtime.failed);
   port_task_destroy_all(&runtime);
   CHECK(runtime.screen.taskFreeTop==runtime.free_stack);
 }
 port_task_init(&runtime);
 { int before=calls;
   CHECK(port_task_start(&runtime,fatal_entry)==-1);
   CHECK(runtime.failed && calls==before);
 }
 puts("PASS: original task allocation, interpretation, child waits, frame waits, destruction and native pointers");
 return 0;
}
