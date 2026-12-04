#include "task_runtime.h"
#include "event_state.h"
#include <stdio.h>
#include <string.h>

BOOL func_02022fd4(Task *task);
BOOL func_02023090(Task *task);
void func_02001250(void);
void func_0210372c(void);
static PortTaskRuntime runtime;

int main(int argc, char **argv) {
  unsigned frame;
  int menu = argc == 2 && strcmp(argv[1], "--skip-intro") == 0;
  if (argc > 2 || (argc == 2 && !menu)) {
    fprintf(stderr, "Usage: awds_native_boot [--skip-intro]\n"); return 1;
  }
  port_task_init(&runtime);
  port_task_bind(31,func_02022fd4);
  port_task_bind(27,func_02023090);
  port_event_prepare();
  port_task_start(&runtime, menu ? func_0210372c : func_02001250);
  for (frame = 0; frame < 600 && !runtime.failed && port_task_active(&runtime); ++frame) {
    if (port_task_frame(&runtime)) break;
  }
  printf("Original %s task entry: frames=%u active_tasks=%zu\n",
         menu ? "main-menu" : "startup", runtime.frames, port_task_active(&runtime));
  if (runtime.failed) {
    fprintf(stderr, "Native startup blocked at %s (opcode %d). Game is not running.\n",
            runtime.failed_callback, runtime.failed_opcode);
  }
  port_task_destroy_all(&runtime);
  return runtime.failed ? 2 : 0;
}
