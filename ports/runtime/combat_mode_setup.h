#ifndef PORT_COMBAT_MODE_SETUP_H
#define PORT_COMBAT_MODE_SETUP_H
/* Standalone real-time Combat, not the turn-based combat_state module. */
#include <stdint.h>
#include <stddef.h>
#define PORT_CM_CO_COUNT 7
#define PORT_CM_UNIT_COUNT 20
#define PORT_CM_MAP_CAPACITY 0x508
#define PORT_CM_MAP_COUNT 10
#define PORT_CM_INITIAL_FUNDS 20000u
#define PORT_CM_CHECKPOINT_SIZE 24
#define PORT_CM_STAGE_COUNT 6

typedef struct PortCombatSetup {
    unsigned funds;
    uint8_t co_slot, remembered_slot, count, cells[PORT_CM_UNIT_COUNT];
} PortCombatSetup;
typedef struct PortCombatMap {
    uint8_t width, height;
    uint16_t cells[PORT_CM_MAP_CAPACITY];
} PortCombatMap;
enum PortCombatDirection { PORT_CM_LEFT, PORT_CM_RIGHT, PORT_CM_UP, PORT_CM_DOWN };
extern const unsigned port_cm_prices[4];
extern const uint8_t port_cm_unit_tiles[4];
void port_cm_reset(PortCombatSetup *s);
int port_cm_co_available(unsigned mask, unsigned slot);
int port_cm_select(PortCombatSetup *s, unsigned mask, unsigned slot);
void port_cm_move(PortCombatSetup *s, unsigned mask, enum PortCombatDirection dir);
int port_cm_can_buy(const PortCombatSetup *s, unsigned kind);
int port_cm_buy(PortCombatSetup *s, unsigned kind);
int port_cm_refund(PortCombatSetup *s);
int port_cm_ready(const PortCombatSetup *s);
/* Retail record 0, offset 0x15a4. State 1 = reserve, 3 = defeated.
 * Stage zero is not a resumable checkpoint. */
int port_cm_checkpoint_decode(PortCombatSetup *,unsigned *stage,unsigned *difficulty,uint32_t *dead,const uint8_t raw[24]);
int port_cm_checkpoint_encode(uint8_t raw[24],const PortCombatSetup *,unsigned stage,unsigned difficulty,uint32_t dead);
/* Decode the unpacked overlay 3 map prefix: width, height, LE16 tiles. */
int port_cm_map_decode(PortCombatMap *out, const uint8_t *data, size_t size);
#endif
