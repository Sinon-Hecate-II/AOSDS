#ifndef PORT_BATTLE_SAVE_H
#define PORT_BATTLE_SAVE_H
#include <stdint.h>
/* Mode selector, distinct from the original gameMode byte. */
enum { PORT_SUSPEND_VERSUS=0, PORT_SUSPEND_CAMPAIGN=1, PORT_SUSPEND_WAR_ROOM=2, PORT_SUSPEND_SURVIVAL=3 };
int port_battle_save_write(void);
int port_battle_save_clear_war(void);
void port_battle_campaign_checkpoint_reset(void);
uint32_t port_battle_campaign_checkpoint(void);
int port_battle_campaign_retail_checkpoint(void);
unsigned port_battle_save_map(void); /* validates the complete record, 0 absent/invalid */
unsigned port_battle_save_map_for(int campaign);
unsigned port_battle_save_map_for_profile(int campaign,unsigned profile);
void port_battle_save_select(int campaign);
int port_battle_save_load(void); /* call inside initialized task runtime */
const char *port_battle_save_message(void);
struct BattleSaveRecord;
int port_battle_save_import_retail(const struct BattleSaveRecord *);
#endif
