#include "driver_stream.h"
#include "channels.h"
#include "driver_probe.h"
#include <string.h>
#define STAFF_RATE 22767u
#define STAFF_SAMPLES 1016u
#define STAFF_BLOCK_SIZE 512u
#define STAFF_BLOCKS 2376u
#define STAFF_LAST_SIZE 194u
#define STAFF_LAST_SAMPLES 380u
#define STAFF_OFFSET 104u
#define STAFF_TOTAL ((STAFF_BLOCKS-1)*STAFF_SAMPLES+STAFF_LAST_SAMPLES)
static const uint8_t *stream;
static uint32_t block,position,phase;
static unsigned stream_volume,stream_gain=127;
static int16_t samples[2][STAFF_SAMPLES];
static uint32_t read32(const uint8_t *p){return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
int awds_stream_validate(const uint8_t *p,uint32_t size){
 return p&&size==STAFF_OFFSET+(STAFF_BLOCKS-1)*2*STAFF_BLOCK_SIZE+2*STAFF_LAST_SIZE&&
 !memcmp(p,"STRM",4)&&p[24]==2&&p[25]==1&&p[26]==2&&((unsigned)p[28]|(unsigned)p[29]<<8)==STAFF_RATE&&
 read32(p+32)==0&&read32(p+36)==STAFF_TOTAL&&read32(p+40)==STAFF_OFFSET&&
 read32(p+44)==STAFF_BLOCKS&&read32(p+48)==STAFF_BLOCK_SIZE&&read32(p+52)==STAFF_SAMPLES&&
 read32(p+56)==STAFF_LAST_SIZE&&read32(p+60)==STAFF_LAST_SAMPLES;
}
static void decode_block(uint32_t n){
 uint32_t bytes=n==STAFF_BLOCKS-1?STAFF_LAST_SIZE:STAFF_BLOCK_SIZE;
 const uint8_t *p=stream+STAFF_OFFSET+n*2*STAFF_BLOCK_SIZE;
 for(unsigned ch=0;ch<2;++ch){
  uint8_t buffer[STAFF_BLOCK_SIZE]={0};
  memcpy(buffer,p+ch*bytes,bytes);
  /* The last block is not word-aligned. Round the input up and only play
   * the declared valid sample count. */
  khdays_sound_decode(buffer,(bytes+3)/4,2,samples[ch]);
 }
 block=n;
}
int awds_stream_start(const uint8_t *data,uint32_t size,unsigned volume){
 if(!awds_stream_validate(data,size))return 0;
 stream=data;position=phase=0;stream_volume=volume;stream_gain=127;decode_block(0);return 1;
}
void awds_stream_stop(void){stream=0;}
void awds_stream_gain(unsigned gain){if(gain<=127)stream_gain=gain;}
int awds_stream_active(void){return stream!=0;}
void awds_stream_sample(int16_t out[2]){
 if(!stream){out[0]=out[1]=0;return;}
 for(unsigned ch=0;ch<2;++ch)out[ch]=(int16_t)((int32_t)samples[ch][position]*stream_volume*stream_gain/(127*127));
 phase+=STAFF_RATE;
 if(phase>=AWDS_DRIVER_RATE){phase-=AWDS_DRIVER_RATE;if(++position==(block==STAFF_BLOCKS-1?STAFF_LAST_SAMPLES:STAFF_SAMPLES)){position=0;decode_block((block+1)%STAFF_BLOCKS);}}
}
