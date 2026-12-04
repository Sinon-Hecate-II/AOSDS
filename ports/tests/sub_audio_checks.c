#include "native_audio.h"
#include <stdio.h>
static unsigned count,ids[7];static int channels[7];
static void sink(uint32_t id,int channel){if(count<7){ids[count]=id;channels[count]=channel;}++count;}
int main(void){
 port_audio_set_sink(sink);port_audio_loop(101);port_audio_sub(0x10005);port_audio_sub(0xffffffffu);port_audio_loop(0xffffffffu);port_audio_sub_stop(20);
 if(count!=5 || ids[0]!=(101u|0x80000000u) || ids[1]!=0x10005 || ids[2]!=0xffffffffu || ids[3]!=0xffffffffu || channels[0]!=0 || channels[1]!=2 || channels[2]!=2 || channels[3]!=0 || ids[4]!=20 || channels[4]!=3)return 1;
 port_audio_music_fade(127,80,40);port_audio_music_fade(-1,127,40);
 if(count!=7 || channels[5]!=4 || ids[5]!=0x7f500028u || channels[6]!=4 || ids[6]!=0xff7f0028u)return 1;
 puts("PASS: music duck and restore retain source levels and 40-frame durations");
 puts("PASS: sub-SE start/stop uses a channel independent of movement audio");return 0;
}
