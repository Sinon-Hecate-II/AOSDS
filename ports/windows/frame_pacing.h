#ifndef PORT_FRAME_PACING_H
#define PORT_FRAME_PACING_H
#include <stdint.h>
typedef struct PortFramePacer {uint64_t deadline,remainder,frequency;} PortFramePacer;
static inline void port_frame_pacer_start(PortFramePacer *p,uint64_t now,uint64_t frequency){p->deadline=now;p->remainder=0;p->frequency=frequency;}
/* An absolute 60 Hz deadline includes rendering time. Late frames do not
 * acquire another whole sleep; only a long suspension resets the clock. */
static inline uint32_t port_frame_pacer_wait(PortFramePacer *p,uint64_t now){
 uint64_t left;
 p->deadline+=p->frequency/60;p->remainder+=p->frequency%60;
 if(p->remainder>=60){++p->deadline;p->remainder-=60;}
 if(now>=p->deadline){if(now-p->deadline>p->frequency/4){p->deadline=now;p->remainder=0;}return 0;}
 left=p->deadline-now;return (uint32_t)(left*1000/p->frequency);
}
/* Retail OV004 uses a hardware clock for music-backed cues. Keep an absolute
 * 60 Hz epoch, rather than restarting after a late render. Limit work per
 * presentation, but retain debt so subsequent frames can catch up. */
typedef struct PortIntroClock {uint64_t start,issued;int active;} PortIntroClock;
static inline unsigned port_intro_clock_steps(PortIntroClock *c,uint64_t now,uint64_t frequency,int active){
 if(!active || !frequency){c->active=0;c->issued=0;return 1;}
 if(!c->active){c->start=now;c->issued=0;c->active=1;}
 uint64_t elapsed=now>=c->start?now-c->start:0;
 uint64_t target=elapsed/frequency*60+(elapsed%frequency)*60/frequency+1;
 uint64_t debt=target>c->issued?target-c->issued:0;
 unsigned steps=debt>8?8:(unsigned)debt;
 c->issued+=steps;return steps;
}
#endif
