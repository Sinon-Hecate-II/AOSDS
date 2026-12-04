#include "combat_mode_setup.h"
#include <string.h>

const unsigned port_cm_prices[4] = {1000, 3000, 5000, 6000};
const uint8_t port_cm_unit_tiles[4] = {1, 3, 4, 5};
void port_cm_reset(PortCombatSetup *s) {
    memset(s, 0, sizeof(*s));
    s->funds = PORT_CM_INITIAL_FUNDS;
}
int port_cm_co_available(unsigned mask, unsigned slot) {
    return slot < PORT_CM_CO_COUNT && (slot < 3 || (mask & (1u << (slot-3))));
}
int port_cm_select(PortCombatSetup *s, unsigned mask, unsigned slot) {
    if (!port_cm_co_available(mask, slot)) return 0;
    s->co_slot = s->remembered_slot = (uint8_t)slot;
    return 1;
}
/* Mirrors CombatModeMenu_Slot{Left,Right,Above,Below}. Horizontal moves
 * preserve the remembered row and have opposite vertical search orders. */
void port_cm_move(PortCombatSetup *s, unsigned mask, enum PortCombatDirection dir) {
    if (!port_cm_co_available(mask,s->co_slot)) port_cm_select(s, mask, 0);
    int col = s->co_slot % 3, row = s->co_slot / 3;
    if (dir == PORT_CM_UP || dir == PORT_CM_DOWN) {
        do { row = (row + (dir == PORT_CM_UP ? 2 : 1)) % 3; }
        while (!port_cm_co_available(mask, (unsigned)(row*3+col)));
        port_cm_select(s, mask, (unsigned)(row*3+col));
    } else if (dir == PORT_CM_LEFT || dir == PORT_CM_RIGHT) {
        col = (col + (dir == PORT_CM_LEFT ? 2 : 1)) % 3;
        row = s->remembered_slot / 3;
        if (row > 2) row = 0;
        int step = dir == PORT_CM_LEFT ? -1 : 1;
        for (int pass=0; pass<2; ++pass, step=-step) {
            for (int r=row; r>=0 && r<3; r+=step) {
                unsigned slot=(unsigned)(r*3+col);
                if (port_cm_co_available(mask,slot)) { s->co_slot=(uint8_t)slot; return; }
            }
        }
    }
}
int port_cm_can_buy(const PortCombatSetup *s, unsigned kind) {
    return kind < 4 && s->count < PORT_CM_UNIT_COUNT && s->funds >= port_cm_prices[kind];
}
int port_cm_buy(PortCombatSetup *s, unsigned kind) {
    if (!port_cm_can_buy(s,kind)) return 0;
    s->cells[s->count++] = port_cm_unit_tiles[kind];
    s->funds -= port_cm_prices[kind];
    return 1;
}
int port_cm_refund(PortCombatSetup *s) {
    if (!s->count || s->count > PORT_CM_UNIT_COUNT) return 0;
    unsigned tile=s->cells[s->count-1];
    for (unsigned kind=0;kind<4;++kind) if (tile==port_cm_unit_tiles[kind]) {
        s->cells[--s->count]=0;
        s->funds+=port_cm_prices[kind];
        return 1;
    }
    return 0;
}
int port_cm_ready(const PortCombatSetup *s) {
    if (!s->count || s->count > PORT_CM_UNIT_COUNT || s->co_slot>=PORT_CM_CO_COUNT) return 0;
    unsigned spent=0;
    for (unsigned i=0;i<s->count;++i) {
        unsigned kind=0;
        while (kind<4 && port_cm_unit_tiles[kind]!=s->cells[i] && !(kind==0 && s->cells[i]==2)) ++kind;
        if (kind==4) return 0;
        spent+=port_cm_prices[kind];
    }
    return spent<=PORT_CM_INITIAL_FUNDS && s->funds==PORT_CM_INITIAL_FUNDS-spent;
}
int port_cm_map_decode(PortCombatMap *out,const uint8_t *data,size_t size) {
    if (!out || !data || size<2) return 0;
    unsigned w=data[0],h=data[1],count=w*h;
    if (!w || !h || count>PORT_CM_MAP_CAPACITY || size<2u+2u*count) return 0;
    PortCombatMap tmp={0};
    tmp.width=(uint8_t)w; tmp.height=(uint8_t)h;
    for (unsigned i=0;i<count;++i) tmp.cells[i]=(uint16_t)(data[2+i*2] | ((unsigned)data[3+i*2]<<8));
    *out=tmp;
    return 1;
}

int port_cm_checkpoint_encode(uint8_t raw[24],const PortCombatSetup *s,unsigned stage,unsigned difficulty,uint32_t dead){
 if(!raw||!s||stage==0||stage>=PORT_CM_STAGE_COUNT||difficulty>2||!port_cm_ready(s))return 0;
 uint32_t mask=(1u<<s->count)-1;if((dead&~mask)||dead==mask)return 0;
 memset(raw,0x40,20);for(unsigned i=0;i<s->count;++i)raw[i]=s->cells[i]|((dead&(1u<<i))?0xc0:0x40);
 raw[20]=s->count;raw[21]=s->co_slot+1;raw[22]=stage;raw[23]=difficulty;return 1;
}
int port_cm_checkpoint_decode(PortCombatSetup *s,unsigned *stage,unsigned *difficulty,uint32_t *dead,const uint8_t raw[24]){
 if(!s||!stage||!difficulty||!dead||!raw||!raw[20]||raw[20]>20||!raw[21]||raw[21]>7||!raw[22]||raw[22]>=PORT_CM_STAGE_COUNT||raw[23]>2)return 0;
 PortCombatSetup t;port_cm_reset(&t);t.co_slot=t.remembered_slot=raw[21]-1;t.count=raw[20];uint32_t lost=0;
 for(unsigned i=0;i<t.count;++i){unsigned tile=raw[i]&63,state=raw[i]>>6,k=0;while(k<4&&port_cm_unit_tiles[k]!=tile&&!(k==0&&tile==2))++k;
  if(k==4||(state!=1&&state!=3)||t.funds<port_cm_prices[k])return 0;t.cells[i]=tile;t.funds-=port_cm_prices[k];if(state==3)lost|=1u<<i;
 }
 if(lost==(1u<<t.count)-1||!port_cm_ready(&t))return 0;*s=t;*stage=raw[22];*difficulty=raw[23];*dead=lost;return 1;
}
