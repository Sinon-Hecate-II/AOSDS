#ifndef NATIVE_CPU_DATA_H
#define NATIVE_CPU_DATA_H
#include "game/ai_profile.h"
#include "game/ai_unit_action.h"
#define CPU_DATA(type,name,dimensions,address,size) extern type name dimensions;
#include "cpu_data_layout.inc"
#undef CPU_DATA
int port_native_cpu_load(void);
#endif
