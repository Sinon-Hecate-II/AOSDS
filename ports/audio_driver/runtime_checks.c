/* Deterministic offline checks for the game-facing audio transport. */
#include "driver_probe.h"
#include "driver_runtime.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do{if(!(x)){fprintf(stderr,"audio runtime check failed: %s (line %d)\n",#x,__LINE__);return 1;}}while(0)
static int16_t pcm[AWDS_DRIVER_RATE*2];
static uint64_t mix(unsigned frames){
 uint64_t energy=0;
 while(frames){unsigned n=frames>AWDS_DRIVER_RATE?AWDS_DRIVER_RATE:frames;
  awds_driver_runtime_mix(pcm,n);
  for(unsigned i=0;i<2*n;++i)energy+=(uint64_t)((int64_t)pcm[i]*pcm[i]);
  frames-=n;
 }
 return energy;
}
static uint64_t glyph(const char *path,unsigned requests){
 if(!awds_driver_runtime_open(path))return 0;
 for(unsigned i=0;i<requests;++i)awds_driver_runtime_request(0x10003,0);
 mix(AWDS_DRIVER_RATE);
 uint64_t h=UINT64_C(14695981039346656037);
 for(unsigned i=0;i<AWDS_DRIVER_RATE*2;++i)h=(h^(uint16_t)pcm[i])*UINT64_C(1099511628211);
 awds_driver_runtime_close();return h;
}
int main(int argc,char **argv){
 if(argc!=2){fprintf(stderr,"Usage: %s PACK\n",argv[0]);return 2;}
 const char *path=argv[1];
 CHECK(awds_driver_runtime_open(path));
 uint8_t levels[16];CHECK(!awds_driver_channels(levels));
 awds_driver_runtime_request(5,1);unsigned observed=0;for(unsigned i=0;i<16;++i){mix(AWDS_DRIVER_RATE/16);uint16_t active=awds_driver_channels(levels);for(unsigned ch=0;ch<16;++ch){CHECK(levels[ch]<=127);if(!(active&(1u<<ch)))CHECK(!levels[ch]);else if(levels[ch])observed++;}}CHECK(observed>0);
 awds_driver_runtime_request(UINT32_MAX,1);mix(AWDS_DRIVER_RATE/4);CHECK(!awds_driver_channels(levels));
 static const uint32_t songs[]={5,24,15,12,0,2,1,18,14,10,37,16,17,30,40,3,4,13,34,19,11,8,9,36,39,27,38,61,62,63,64,65,41,66,7,51,6,43,25,22,26,23,53,33,52,58,59,60,44,45,20,21,42,49,29,28,31,32,46,47,54,48,50,35,56,57,0x70000000};
 for(unsigned i=0;i<sizeof(songs)/sizeof(*songs);++i){awds_driver_runtime_request(songs[i],1);CHECK(awds_driver_active(0));CHECK(mix(AWDS_DRIVER_RATE*2)>0);awds_driver_runtime_request(UINT32_MAX,1);}
 CHECK(!awds_driver_runtime_missing());puts("PASS: all 67 Sound Room tracks produced nonzero PCM; live DS channel meter and stop");
 size_t bytes=awds_driver_memory();
 awds_driver_runtime_request(0,1);CHECK(mix(AWDS_DRIVER_RATE)>0);
 awds_driver_runtime_request((127u<<24)|60,4); /* fade to zero over 60 frames */
 mix(2*AWDS_DRIVER_RATE);CHECK(mix(AWDS_DRIVER_RATE)==0);
 awds_driver_runtime_request((255u<<24)|(127u<<16)|60,4); /* retain current gain */
 mix(AWDS_DRIVER_RATE);CHECK(mix(AWDS_DRIVER_RATE)>0);
 awds_driver_runtime_request(UINT32_MAX,1);mix(AWDS_DRIVER_RATE);CHECK(!awds_driver_active(0));
 awds_driver_runtime_request(0x80000000u|101u,0);CHECK(awds_driver_active(1));
 awds_driver_runtime_request(0x10005,2);CHECK(awds_driver_active(2));
 CHECK(mix(1024)>0);CHECK(awds_driver_runtime_effect_active());
 awds_driver_runtime_request(UINT32_MAX,0);CHECK(!awds_driver_active(1)&&awds_driver_active(2));
 awds_driver_runtime_request(10,3);mix(AWDS_DRIVER_RATE);CHECK(!awds_driver_active(2));
 /* Normal SE group: engine and sub effect occupy the two retail slots.
  * A low-priority glyph is refused, then equal-priority SE evicts oldest. */
 awds_driver_runtime_request(0x80000000u|101u,0);
 awds_driver_runtime_request(0x10005,2);
 CHECK(awds_driver_runtime_group_active(1)==2);
 awds_driver_runtime_request(0x10003,0);
 CHECK(!awds_driver_active(3)&&awds_driver_runtime_group_active(1)==2);
 awds_driver_runtime_request(89,0);
 CHECK(!awds_driver_active(1)&&awds_driver_active(2)&&awds_driver_runtime_group_active(1)==2);
 /* High SE runs in an independent group. A third high SE cannot exceed 2. */
 awds_driver_runtime_request(0xb8,0);awds_driver_runtime_request(0xb9,0);
 CHECK(awds_driver_runtime_group_active(2)==2);
 awds_driver_runtime_request(0xf5,0);CHECK(awds_driver_runtime_group_active(2)==2);
 awds_driver_runtime_request(0xed,0);CHECK(awds_driver_runtime_group_active(2)==2);
 mix(512);CHECK(!awds_driver_active(1)); /* evicted engine stays stopped */
 CHECK(awds_driver_runtime_missing()==0&&awds_driver_memory()==bytes);
 awds_driver_runtime_close();CHECK(awds_driver_memory()<4096);
 uint64_t one=glyph(path,1),many=glyph(path,512);CHECK(one&&one==many);
 puts("PASS: music fade down/up, stop, independent engine/sub-effect, sub fade, bounded pack memory, single glyph voice, retail group/priority limits and repeat initialisation");
 return 0;
}
