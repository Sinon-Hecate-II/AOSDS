#include "driver_probe.h"
#include "driver_stream.h"
#include "channels.h"
#include "mix_ds.h"
#include "snd7_internal.h"
#include "snd7_native.h"
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#define BASE 0x02000000u
#define MAX_BYTES (64u*1024*1024)
#define MAX_RECORDS 4096u
#define RECORD_BYTES 24u
static uint8_t *segment,*records,*data;
static uint8_t volume_table[724];
static uint32_t segment_bytes,record_count,data_bytes;
static uint64_t cycle;
static KhdaysSoundHw hw;
static int opened;
static unsigned sequence_volume[16];
static int16_t player_volume_db[128];

static uint32_t u32(const uint8_t *p) {
    return (uint32_t)p[0] | (uint32_t)p[1]<<8 | (uint32_t)p[2]<<16 | (uint32_t)p[3]<<24;
}
static const uint8_t *sample_memory(uint32_t address,int channel) {
    (void)channel;
    return address>=BASE && address-BASE<data_bytes ? data+address-BASE : NULL;
}
static void run(void *context,uint64_t target) {
    (void)context;
    while(target>cycle) {
        uint32_t n=target-cycle>65536u?65536u:(uint32_t)(target-cycle);
        khdays_sound_hw_step(&hw,n);cycle+=n;
    }
}
static void reply(void *context,uint32_t tag,uint32_t value,uint32_t error) {
    (void)context;(void)tag;(void)value;(void)error;
}
static const KhdaysSnd7Host host={NULL,run,reply};
static int read_all(FILE *f,void *p,size_t n) {return fread(p,1,n,f)==n;}
/* Reject damaged or modified packs before the sequencer can dereference any
 * ROM-derived offsets. FNV is an accidental-corruption check, not security
 * for adversarial inputs. Mod packs need a separate validated format. */
static uint64_t pack_hash(uint64_t h,const uint8_t *p,size_t n){
    while(n--)h=(h^*p++)*UINT64_C(1099511628211);
    return h;
}
static int mapped(uint32_t address,uint32_t size) {
    return address>=BASE && address-BASE<=data_bytes && size<=data_bytes-(address-BASE);
}
uint8_t *awds_probe_ds_address(uint32_t address,uint32_t size) {
    if(!mapped(address,size))snd7_stop("AWDS driver memory read outside prepared input: %08x + %u",address,size);
    return data+address-BASE;
}
void awds_driver_close(void) {
    opened=0;
    memset(sequence_volume,0,sizeof sequence_volume);
    awds_stream_stop();
    free(segment);free(records);free(data);
    segment=records=data=NULL;segment_bytes=record_count=data_bytes=0;
    khdays_snd7_native_set_ds_base(0);khdays_snd7_native_set_segment(NULL);
    snd7_set_volume_table(NULL);
}
int awds_driver_open(const char *path) {
    uint8_t head[16];FILE *f;
    awds_driver_close();
    f=fopen(path,"rb");if(!f)return 0;
    if(!read_all(f,head,sizeof head)||memcmp(head,"AWD4",4))goto failed;
    segment_bytes=u32(head+4);record_count=u32(head+8);data_bytes=u32(head+12);
    if(segment_bytes!=0xf888u||!record_count||record_count>MAX_RECORDS||data_bytes<0x400||data_bytes>MAX_BYTES)goto failed;
    segment=malloc(segment_bytes);records=malloc((size_t)record_count*RECORD_BYTES);data=malloc(data_bytes);
    if(!segment||!records||!data||!read_all(f,segment,segment_bytes)||!read_all(f,volume_table,sizeof volume_table)||!read_all(f,records,(size_t)record_count*RECORD_BYTES)||!read_all(f,data,data_bytes)||fgetc(f)!=EOF)goto failed;
    uint64_t hash=pack_hash(UINT64_C(14695981039346656037),segment,segment_bytes);
    hash=pack_hash(hash,volume_table,sizeof volume_table);
    hash=pack_hash(hash,records,(size_t)record_count*RECORD_BYTES);
    hash=pack_hash(hash,data,data_bytes);
    if(record_count!=363||hash!=UINT64_C(0x9c681460e56f6d73))goto failed;
    for(unsigned i=0;i<record_count;++i) {
        const uint8_t *r=records+i*RECORD_BYTES;
        uint32_t seq=u32(r+4),off=u32(r+8),bank=u32(r+12);
        if(r[20]>127||r[21]>127||r[23]>2||(i&&u32(r)<=u32(r-RECORD_BYTES)))goto failed;
        if(u32(r)==0x70000000u){if(bank||!mapped(seq,off)||!awds_stream_validate(data+seq-BASE,off))goto failed;}
        else if(!mapped(seq,1)||off>data_bytes||seq>UINT32_MAX-off||!mapped(seq+off,16)||!mapped(bank,0x3c)||memcmp(data+bank-BASE,"SBNK",4))goto failed;
    }
    fclose(f);
    /* DS addresses are integer offsets into the owned buffer; the driver
     * retains no actual ARM7/ARM9 process pointers. */
    khdays_snd7_native_set_ds_base((uintptr_t)data-BASE);
    khdays_snd7_native_set_segment(segment);
    snd7_set_volume_table(volume_table);
    /* AWDS ARM9 data_02151534, verified against all 128 ROM entries.
     * This is 20 log10(amplitude), not the ARM7 squared-volume table. */
    player_volume_db[0]=-723;
    for(unsigned i=1;i<128;++i)player_volume_db[i]=(int16_t)lround(200.0*log10(i/127.0));
    khdays_sound_hw_reset(&hw,sample_memory);
    cycle=0;
    if(!khdays_snd7_native.start(&hw,&host,0)){awds_driver_close();return 0;}
    snd7_shared_work=BASE;
    memset(data,0,0x400);
    memset(data+0x260,0xff,0x20); /* retail global variables default to -1 */
    khdays_sound_hw_write(&hw,0x104,2,0x200); /* BIOS SoundBias */
    khdays_snd7_native.advance(khdays_snd7_native.next_event());
    opened=1;return 1;
failed:
    fclose(f);awds_driver_close();return 0;
}
int awds_driver_start(unsigned slot,uint32_t id) {
    if(!opened||slot>=16)return 0;
    unsigned lo=0,hi=record_count;
    while(lo<hi){unsigned mid=lo+(hi-lo)/2;if(u32(records+mid*RECORD_BYTES)<id)lo=mid+1;else hi=mid;}
    if(lo==record_count)return 0;
    const uint8_t *r=records+lo*RECORD_BYTES;
    if(u32(r)!=id)return 0;
    if(id==0x70000000u){
        if(slot!=0)return 0;
        snd7_seq_stop(0);
        return awds_stream_start(data+u32(r+4)-BASE,u32(r+8),r[20]);
    }
    if(slot==0)awds_stream_stop();
    /* Direct calls deliberately bypass the incompatible KH Days FIFO IDs. */
    snd7_seq_prepare((int)slot,u32(r+4),u32(r+8),u32(r+12));
    /* Archive INFO volume belongs to the ARM9 external fader. SSEQ C2
     * changes the independent ARM7 sequence master volume. */
    sequence_volume[slot]=r[20];
    awds_driver_gain(slot,127);
    snd7_seq_player_param((int)slot,4,r[21],1); /* channel priority */
    if(u32(r+16))snd7_seq_allocatable_channels((int)slot,0xffff,u32(r+16));
    snd7_seq_start_prepared((int)slot);
    return awds_driver_active(slot);
}
void awds_driver_stop(unsigned slot){if(opened&&slot<16){if(!slot)awds_stream_stop();snd7_seq_stop((int)slot);}}
void awds_driver_gain(unsigned slot,unsigned gain){
    if(slot==0&&awds_stream_active())awds_stream_gain(gain);
    if(opened&&slot<16&&gain<=127){
        int db=player_volume_db[sequence_volume[slot]]+player_volume_db[gain];
        if(db < -723)db=-723;
        snd7_seq_player_param((int)slot,6,(uint16_t)db,2);
    }
}
int awds_driver_slot_info(uint32_t id,unsigned *group,unsigned *priority){
    if(!opened)return 0;
    for(unsigned i=0;i<record_count;++i){const uint8_t *r=records+i*RECORD_BYTES;if(u32(r)==id){if(group)*group=r[23];if(priority)*priority=r[22];return 1;}}
    return 0;
}
int awds_driver_active(unsigned slot){return opened&&slot<16&&((!slot&&awds_stream_active())||(khdays_snd7_native_player_record((int)slot)[0]&1));}
void awds_driver_mix(int16_t *stereo,size_t frames){
    for(size_t i=0;i<frames;++i){
        if(opened){khdays_snd7_native.advance(cycle+KHDAYS_SOUND_CYCLES_PER_SAMPLE);khdays_sound_mix_ds(&hw,NULL,1.0f,stereo+2*i);
            if(awds_stream_active()){int16_t add[2];awds_stream_sample(add);for(unsigned ch=0;ch<2;++ch){int v=stereo[2*i+ch]+add[ch];stereo[2*i+ch]=(int16_t)(v>32767?32767:v<-32768?-32768:v);}}}
        else stereo[2*i]=stereo[2*i+1]=0;
    }
}
size_t awds_driver_memory(void){return segment_bytes+(size_t)record_count*RECORD_BYTES+data_bytes+sizeof(hw)+sizeof volume_table;}
unsigned awds_driver_count(void){return record_count;}
uint32_t awds_driver_id(unsigned i){return i<record_count?u32(records+i*RECORD_BYTES):UINT32_MAX;}

/* Snapshot the sixteen emulated DS channels under the host audio lock.
 * The register volume and divider supply real, rather than synthetic, levels. */
uint16_t awds_driver_channels(uint8_t levels[16]){
    uint16_t mask=0;memset(levels,0,16);if(!opened)return 0;
    static const unsigned shift[]={0,1,2,4};
    for(unsigned i=0;i<16;++i)if(snd7_hw_is_active(i)){
        uint32_t c=snd7_hw_control(i);mask|=(uint16_t)(1u<<i);levels[i]=(uint8_t)((c&127)>>shift[(c>>8)&3]);
    }
    return mask;
}
