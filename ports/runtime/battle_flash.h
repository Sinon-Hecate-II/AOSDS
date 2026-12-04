#ifndef PORT_BATTLE_FLASH_H
#define PORT_BATTLE_FLASH_H
#include "types.h"
/* Host state for the original per-cell flash callbacks; no ARM task pointers. */
typedef struct PortBattleFlash {u8 flashing,flashCount,flashTimer,side,cell,palette;} PortBattleFlash;
void BattleCellTask_StartFlash(PortBattleFlash *);
void BattleCellTask_Flash(PortBattleFlash *);
unsigned PortBattle_FlashKind(unsigned side);
/* Battle_LoadSideGraphics: each five-bit component halfway toward white. */
static inline u16 port_battle_flash_colour(u16 c){return (((((c>>10)&31)+31)>>1)<<10)|(((((c>>5)&31)+31)>>1)<<5)|(((c&31)+31)>>1);}
#endif
