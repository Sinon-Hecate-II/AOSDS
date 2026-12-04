#ifndef PORT_COMBAT_STATE_H
#define PORT_COMBAT_STATE_H
typedef struct PortCombatForecast {
 unsigned attacker,defender,x,y;
 int damage,defender_hp;
} PortCombatForecast;
int port_combat_forecast_from(unsigned,unsigned,unsigned,unsigned,PortCombatForecast *);
int port_combat_can_attack_from(unsigned attacker,unsigned defender,unsigned x,unsigned y);
int port_combat_attack_from(unsigned attacker,unsigned defender,unsigned x,unsigned y);
int port_combat_attack_recorded(unsigned attacker,unsigned defender,unsigned x,unsigned y);
void port_combat_finish_visibility(void);
int port_combat_attack(unsigned attacker,unsigned defender);
#endif
