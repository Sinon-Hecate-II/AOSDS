#include "native_cpu_data.h"
#include "native_battle_art.h"
#include <string.h>
#include <stdio.h>
#define CPU_DATA(type,name,dimensions,address,size) type name dimensions; _Static_assert(sizeof(name)==size,"CPU data layout");
#include "cpu_data_layout.inc"
#undef CPU_DATA
#define CPU_DATA(type,name,dimensions,address,size) +size
enum { CPU_BYTES=0
#include "cpu_data_layout.inc"
};
#undef CPU_DATA
int port_native_cpu_load(void){
 static int loaded; static u8 raw[CPU_BYTES];
 if(loaded)return 1;
 if(!port_battle_art_read("cpu.bin","AWI1",raw,sizeof(raw)))return 0;
 size_t offset=0;
#define CPU_DATA(type,name,dimensions,address,size) memcpy(&name,raw+offset,size);offset+=size;
#include "cpu_data_layout.inc"
#undef CPU_DATA
 for(unsigned i=0;i<sizeof(data_02161b8c)/sizeof(*data_02161b8c);i++){
  if(data_02161b8c[i].modsId>=sizeof(gAiProfileMods)/sizeof(*gAiProfileMods)){fprintf(stderr,"Native data: CPU profile %u has invalid modifier %u.\n",i,data_02161b8c[i].modsId);return 0;}
  for(unsigned j=0;j<CO_COUNT;j++)if(data_02161b8c[i].templateIds[j]>=sizeof(gAiProfileTemplates)/sizeof(*gAiProfileTemplates)){fprintf(stderr,"Native data: CPU profile %u CO %u has invalid template %u.\n",i,j,data_02161b8c[i].templateIds[j]);return 0;}
 }
 for(unsigned i=0;i<sizeof(gAiProfileTemplates)/sizeof(*gAiProfileTemplates);i++){
  switch(gAiProfileTemplates[i].unk_00){
   case 0: case 0x02098e7cu: case 0x02098ef0u: case 0x020990c4u: case 0x020991b0u: case 0x020991f4u: case 0x020992c8u: case 0x02099338u: case 0x0209937cu: case 0x020994b8u: case 0x02099520u: case 0x020995a4u: break;
   default:fprintf(stderr,"Native data: CPU template %u has unrecognized callback 0x%08x.\n",i,(unsigned)gAiProfileTemplates[i].unk_00);return 0;
  }
 }
 loaded=1;return 1;
}
