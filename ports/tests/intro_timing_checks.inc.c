#include "../windows/frame_pacing.h"
#include "title_entry.h"
static int intro_timing_checks(void){
 PortFramePacer p;uint64_t now=0;unsigned i;
 port_frame_pacer_start(&p,0,60000);
 for(i=0;i<600;++i){unsigned cost=(i%4)*5;now+=cost*60;now+=(uint64_t)port_frame_pacer_wait(&p,now)*60;}
 CHECK(now<=600000 && 600000-now<60);
 /* Over-budget work has no extra sleep. A long pause resynchronises. */
 now+=2000;CHECK(port_frame_pacer_wait(&p,now)==0);now+=60000;CHECK(!port_frame_pacer_wait(&p,now) && p.deadline==now);
 PortIntroClock intro={0};
 CHECK(port_intro_clock_steps(&intro,1000,60000,1)==1);
 CHECK(port_intro_clock_steps(&intro,1500,60000,1)==0);
 CHECK(port_intro_clock_steps(&intro,2000,60000,1)==1);
 CHECK(port_intro_clock_steps(&intro,7000,60000,1)==5);
 CHECK(port_intro_clock_steps(&intro,27000,60000,1)==8);
 CHECK(port_intro_clock_steps(&intro,27000,60000,1)==8);
 CHECK(port_intro_clock_steps(&intro,27000,60000,1)==4);
 CHECK(!port_intro_clock_steps(&intro,27000,60000,1));
 CHECK(port_intro_clock_steps(&intro,28000,60000,0)==1);
 CHECK(port_intro_clock_steps(&intro,30000,60000,1)==1);
 CHECK(port_title_entry_white(0,0)==16 && port_title_entry_white(64,0)==0);
 CHECK(port_title_entry_white(124,0)==16 && port_title_entry_white(125,0)==16 && port_title_entry_white(149,0)==0);
 CHECK(port_title_entry_active(149,0) && !port_title_entry_active(150,0));
 CHECK(port_title_entry_white(0,1)==16 && !port_title_entry_white(24,1));
 CHECK(port_title_entry_active(24,1) && !port_title_entry_active(25,1));
 CHECK(port_title_idle_black(687)==0 && port_title_idle_black(688)==0 && port_title_idle_black(720)==8 && port_title_idle_black(752)==16);return 0;
}
