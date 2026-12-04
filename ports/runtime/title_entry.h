#ifndef PORT_TITLE_ENTRY_H
#define PORT_TITLE_ENTRY_H
#include <stdint.h>
/* OV004 data_022befd4 waits 688 ticks from blended-scene setup,
 * then RunPressStartScreen case 1000 fades both displays over 64 ticks. */
#define PORT_TITLE_IDLE_LIMIT 688u
#define PORT_TITLE_IDLE_FADE 64u
#define PORT_TITLE_REPLAY_AGE (PORT_TITLE_IDLE_LIMIT+PORT_TITLE_IDLE_FADE)
static inline unsigned port_title_idle_black(unsigned age){
 if(age<=PORT_TITLE_IDLE_LIMIT)return 0;
 if(age>=PORT_TITLE_REPLAY_AGE)return 16;
 return (age-PORT_TITLE_IDLE_LIMIT)*16/PORT_TITLE_IDLE_FADE;
}
/* OV004 press-start cases 0/10/11/20: 64 white-in, 60 flight, 24 flash-in. */
static inline unsigned port_title_entry_white(unsigned age,int skipped){
 if(skipped)return age<24?16-age*16/24:0;
 if(age<64)return 16-age*16/64;
 if(age==124)return 16;
 if(age>=125 && age<149)return 16-(age-125)*16/24;
 return 0;
}
static inline int port_title_entry_active(unsigned age,int skipped){return age<(skipped?25u:150u);}
#endif
