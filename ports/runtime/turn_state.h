#ifndef PORT_TURN_STATE_H
#define PORT_TURN_STATE_H
void port_turn_start_battle(void);
void port_turn_resume_front(void);
int port_turn_end(void);
/* Internal retail boundary: end_ai requires func_020ddb38 already applied. */
int port_turn_can_end_ai(void);
int port_turn_end_ai(void);
void port_turn_burn_fuel(void);
extern unsigned port_player_ui_dirty;
void port_turn_repair(void);
void port_turn_supply(void);
#endif
