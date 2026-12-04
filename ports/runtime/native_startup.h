#ifndef AWDS_NATIVE_STARTUP_H
#define AWDS_NATIVE_STARTUP_H

#include "game/task.h"

#define BOOT_SCRIPT(name, address, count) extern TaskScriptCmd name[count];
#define BOOT_BIND(address, target)
#include "startup_layout.inc"
#undef BOOT_SCRIPT
#undef BOOT_BIND

int port_native_startup_load(void);
#endif
