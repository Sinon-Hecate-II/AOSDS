/* Headless playback/benchmark of a retail sequence. WAV output is optional
 * diagnostic only, not a requirement for playing the game. */
#include "driver_probe.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
static void le(FILE *f,uint32_t v,unsigned n){while(n--){fputc((int)(v&255),f);v>>=8;}}
static void wav_header(FILE *f,uint32_t frames){
    fwrite("RIFF",1,4,f);le(f,36+frames*4,4);fwrite("WAVEfmt ",1,8,f);le(f,16,4);le(f,1,2);le(f,2,2);le(f,AWDS_DRIVER_RATE,4);le(f,AWDS_DRIVER_RATE*4,4);le(f,4,2);le(f,16,2);fwrite("data",1,4,f);le(f,frames*4,4);
}
int main(int argc,char **argv){
    if(argc<4||argc>6){fprintf(stderr,"Usage: %s PACK ID SECONDS [diagnostic.wav|-] [EFFECT_ID]\n",argv[0]);return 2;}
    char *end;unsigned long id=strtoul(argv[2],&end,0);if(*end||id>UINT32_MAX)return 2;
    unsigned long seconds=strtoul(argv[3],&end,10);if(*end||!seconds||seconds>600)return 2;
    uint32_t effect=UINT32_MAX;if(argc==6){unsigned long n=strtoul(argv[5],&end,0);if(*end||n>UINT32_MAX)return 2;effect=(uint32_t)n;}
    if(!awds_driver_open(argv[1])){fprintf(stderr,"Could not open prepared driver pack\n");return 1;}
    if(!awds_driver_start(0,(uint32_t)id)){fprintf(stderr,"Unknown or unplayable sequence\n");awds_driver_close();return 1;}
    const uint32_t frames=(uint32_t)seconds*AWDS_DRIVER_RATE;FILE *wav=NULL;
    if(argc>=5&&strcmp(argv[4],"-")){wav=fopen(argv[4],"wb");if(!wav){awds_driver_close();return 1;}wav_header(wav,frames);}
    uint64_t nonzero=0,stereo=0,hash=UINT64_C(14695981039346656037);int peak=0;int16_t pcm[512*2];clock_t start=clock();
    for(uint32_t i=0;i<frames;){
        if(effect!=UINT32_MAX&&i==AWDS_DRIVER_RATE){if(!awds_driver_start(1,effect)){fprintf(stderr,"Unknown effect\n");if(wav)fclose(wav);awds_driver_close();return 1;}}
        uint32_t n=frames-i>512?512:frames-i;if(effect!=UINT32_MAX&&i<AWDS_DRIVER_RATE&&i+n>AWDS_DRIVER_RATE)n=AWDS_DRIVER_RATE-i;
        awds_driver_mix(pcm,n);
        for(uint32_t j=0;j<n;++j){int l=pcm[j*2],r=pcm[j*2+1];if(l||r)++nonzero;if(l!=r)++stereo;for(unsigned c=0;c<2;++c){int s=pcm[j*2+c],a=s<0?-s:s;if(a>peak)peak=a;uint16_t u=(uint16_t)s;hash=(hash^(u&255))*UINT64_C(1099511628211);hash=(hash^(u>>8))*UINT64_C(1099511628211);if(wav)le(wav,u,2);}}i+=n;
    }
    double elapsed=(double)(clock()-start)/CLOCKS_PER_SEC;
    if(wav&&fclose(wav)){awds_driver_close();return 1;}
    printf("id=%08lx frames=%u nonzero=%llu stereo=%llu peak=%d hash=%016llx cpu=%.4fs owned_bytes=%zu active=%d\n",id,frames,(unsigned long long)nonzero,(unsigned long long)stereo,peak,(unsigned long long)hash,elapsed,awds_driver_memory(),awds_driver_active(0));
    awds_driver_close();return nonzero?0:3;
}
