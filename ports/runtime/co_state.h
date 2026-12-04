#ifndef PORT_CO_STATE_H
#define PORT_CO_STATE_H
int port_co_select(unsigned player,unsigned co);
int port_co_set_pair(unsigned player,unsigned front,unsigned partner);
int port_co_can_swap(void);
int port_co_swap(void);
int port_co_swap_ai(void);
unsigned port_battle_music(void);
void port_co_refresh(void);
void port_co_unavailable(void);
#endif
