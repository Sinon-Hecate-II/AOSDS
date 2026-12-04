#include "driver_runtime.h"
#include "driver_probe.h"
#include <string.h>
/* Retail SDAT player groups allow 1 BGM, 2 SE and 2 SE_HI players.
 * Keep explicit native handles for stopping engine/sub/glyph, but charge
 * these against their actual archive group rather than granting extra voices.
 * Priority and equal-priority FIFO eviction follow SoundSeqPlayer_Acquire. */
enum { MUSIC=0, ENGINE=1, SUB=2, GLYPH=3, NORMAL=4, HIGH=6 };
static uint32_t engine_id;
static unsigned gain,sub_gain,serial,requests,missing;
static unsigned stamp[8],priority[8],group_for_slot[8];
static uint32_t fade_total,fade_left,sub_total,sub_left;
static unsigned fade_from,fade_to;
static int running;
int awds_driver_runtime_open(const char *pack){
 awds_driver_runtime_close();
 if(!awds_driver_open(pack))return 0;
 running=1;gain=sub_gain=127;engine_id=UINT32_MAX;
 return 1;
}
void awds_driver_runtime_close(void){
 awds_driver_close();running=0;engine_id=UINT32_MAX;requests=missing=serial=0;
 memset(stamp,0,sizeof stamp);memset(priority,0,sizeof priority);memset(group_for_slot,0,sizeof group_for_slot);
 fade_total=fade_left=sub_total=sub_left=0;gain=sub_gain=127;
}
static int older_or_lower(unsigned a,unsigned b){
 return priority[a]<priority[b]||(priority[a]==priority[b]&&stamp[a]<stamp[b]);
}
static void evict(unsigned slot){
 awds_driver_stop(slot);
 if(slot==ENGINE)engine_id=UINT32_MAX; /* do not automatically resurrect a stolen voice */
 if(slot==SUB)sub_left=sub_total=0;
}
/* A refused lower-priority sound is a valid retail scheduling outcome, not
 * an unresolved ID. Replacing an existing explicit handle is intentional. */
static int start(unsigned slot,uint32_t id,unsigned volume){
 unsigned group,p;
 if(!awds_driver_slot_info(id,&group,&p)){++missing;return 0;}
 unsigned count=0,victim=8,limit=group==0?1:2;
 for(unsigned i=0;i<8;++i){
  if(i==slot||!awds_driver_active(i)||group_for_slot[i]!=group)continue;
  ++count;
  if(victim==8||older_or_lower(i,victim))victim=i;
 }
 if(count>=limit){
  if(p<priority[victim])return 0;
  evict(victim);
 }
 if(!awds_driver_start(slot,id)){++missing;return 0;}
 group_for_slot[slot]=group;priority[slot]=p;stamp[slot]=++serial;
 awds_driver_gain(slot,volume);return 1;
}
static uint32_t frames_for(unsigned frames){return (uint32_t)((uint64_t)frames*AWDS_DRIVER_RATE/60);}
void awds_driver_runtime_request(uint32_t id,int kind){
 if(!running)return;
 ++requests;
 if(kind==4){unsigned from=id>>24,to=(id>>16)&255;if(from<=127)gain=from;fade_from=gain;fade_to=to>127?127:to;fade_left=fade_total=frames_for(id&65535);if(!fade_total)gain=fade_to;awds_driver_gain(MUSIC,gain);return;}
 if(kind==3){sub_total=sub_left=frames_for(id);if(!sub_total){awds_driver_stop(SUB);sub_gain=127;}return;}
 if(id==UINT32_MAX){if(kind==1)awds_driver_stop(MUSIC);else if(kind==2){awds_driver_stop(SUB);sub_left=sub_total=0;}else{engine_id=UINT32_MAX;awds_driver_stop(ENGINE);}return;}
 if(kind==1){awds_driver_stop(MUSIC);start(MUSIC,id,gain);return;}
 if(kind==2){sub_left=sub_total=0;sub_gain=127;start(SUB,id,sub_gain);return;}
 if(id&0x80000000u){engine_id=id&0x7fffffffu;if(!start(ENGINE,engine_id,127))engine_id=UINT32_MAX;return;}
 if(id==0x10003){start(GLYPH,id,32);return;}
 unsigned group,p;
 if(!awds_driver_slot_info(id,&group,&p)){++missing;return;}
 unsigned first=group==2?HIGH:NORMAL,slot=first;
 for(unsigned i=first;i<first+2;++i){if(!awds_driver_active(i)){slot=i;goto play;}if(older_or_lower(i,slot))slot=i;}
 if(p<priority[slot])return;
play:
 start(slot,id,127);
}
void awds_driver_runtime_mix(int16_t *pcm,size_t frames){
 if(!running){memset(pcm,0,frames*2*sizeof(*pcm));return;}
 while(frames){size_t n=frames>128?128:frames;
  if(engine_id!=UINT32_MAX&&!awds_driver_active(ENGINE)){if(!start(ENGINE,engine_id,127))engine_id=UINT32_MAX;}
  if(fade_left){fade_left=fade_left>n?fade_left-(uint32_t)n:0;gain=(unsigned)((int64_t)fade_to+((int64_t)fade_from-(int64_t)fade_to)*fade_left/fade_total);awds_driver_gain(MUSIC,gain);}
  if(sub_left){sub_left=sub_left>n?sub_left-(uint32_t)n:0;sub_gain=127u*sub_left/sub_total;awds_driver_gain(SUB,sub_gain);if(!sub_left)awds_driver_stop(SUB);}
  awds_driver_mix(pcm,n);pcm+=2*n;frames-=n;
 }
}
unsigned awds_driver_runtime_requests(void){return requests;}
unsigned awds_driver_runtime_missing(void){return missing;}

int awds_driver_runtime_effect_active(void){
 for(unsigned i=ENGINE;i<8;++i)if(awds_driver_active(i))return 1;
 return 0;
}

unsigned awds_driver_runtime_group_active(unsigned group){
 unsigned count=0;
 for(unsigned i=0;i<8;++i)if(awds_driver_active(i)&&group_for_slot[i]==group)++count;
 return count;
}
