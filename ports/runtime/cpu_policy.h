#ifndef PORT_CPU_POLICY_H
#define PORT_CPU_POLICY_H
#include "game/ai_profile.h"
int port_cpu_finish_power(void);
int port_cpu_choose_power(unsigned end);
int port_cpu_plan_attack(int out[5]);
void port_cpu_reset_profile(void);
void port_cpu_prepare_profile(void);
void port_cpu_build_threats(void);
int port_cpu_tile_safe(unsigned,unsigned);
#endif
