#ifndef PORT_BATTLE_ACTIONS_H
#define PORT_BATTLE_ACTIONS_H
#include "pointer_input.h"
void port_battle_pointer(const PortPointerEvent *event);
void port_battle_no_co_init(void);
int port_battle_select(unsigned x,unsigned y);
int port_battle_move(unsigned x,unsigned y);
void port_battle_cancel(void);
void port_battle_choose_action(int fire);
int port_battle_confirm_wait(void);
int port_battle_confirm_attack(void);
void port_battle_input_ai(unsigned held);
void port_battle_input(unsigned held);
int port_battle_selection_active(void);
unsigned port_battle_selected_unit_slot(void);
int port_battle_move_selection_active(void);
int port_battle_drop_only(void);
int port_battle_support_available(int action);
int port_battle_support_action(int action);
/* Retail AI playback consumes its recorded path and never searches again.
 * Completion owns the action commit, including a forced wait on collision. */
typedef void (*PortRecordedMoveDone)(int blocked,unsigned x,unsigned y,void *context);
int port_battle_play_recorded(unsigned slot,const unsigned *xs,const unsigned *ys,
                              unsigned count,PortRecordedMoveDone done,void *context);
void port_cpu_step(void);
int port_cpu_production_choice(void);
int port_battle_forced_wait(void);
int port_battle_path_clear(unsigned,unsigned);
int port_battle_selected_pose(unsigned,unsigned *,unsigned *);
enum { PORT_DROP_UP=1, PORT_DROP_DOWN=2, PORT_DROP_LEFT=4, PORT_DROP_RIGHT=8 };
int port_battle_unload_range(int *x,int *y,unsigned *directions);
int port_battle_range_preview_active(void);
int port_battle_targeting_active(void);
#endif
