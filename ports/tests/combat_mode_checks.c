#include "combat_mode_setup.h"
#include "video.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do {if(!(x)){fprintf(stderr,"FAIL %d: %s\n",__LINE__,#x);return 1;}}while(0)
static int extracted_maps(const char *root){
 const unsigned widths[]={16,16,27,19,30,17,16,16,21,22},heights[]={12,12,12,20,20,36,12,16,21,22};
 uint8_t compressed[4096],raw[2+PORT_CM_MAP_CAPACITY*2],terrain[1024];size_t size,n,used;char path[1024];PortCombatMap map;
 CHECK(snprintf(path,sizeof(path),"%s/combat/res_combat_pnl",root)<(int)sizeof(path));FILE *f=fopen(path,"rb");CHECK(f);size=fread(compressed,1,sizeof(compressed),f);fclose(f);CHECK(!port_lz77(compressed,size,terrain,sizeof(terrain),&n,&used)&&n==sizeof(terrain));
 for(unsigned i=0;i<PORT_CM_MAP_COUNT;++i){CHECK(snprintf(path,sizeof(path),"%s/combat/%03x",root,i)<(int)sizeof(path));f=fopen(path,"rb");CHECK(f);size=fread(compressed,1,sizeof(compressed),f);fclose(f);CHECK(!port_lz77(compressed,size,raw,sizeof(raw),&n,&used));CHECK(port_cm_map_decode(&map,raw,n));CHECK(map.width==widths[i]&&map.height==heights[i]);CHECK(n==2u+2u*map.width*map.height);for(unsigned j=0;j<(unsigned)map.width*map.height;++j)CHECK(map.cells[j]<sizeof(terrain));printf("PASS: Combat map %03x (%ux%u)\n",i,map.width,map.height);}return 0;
}
int main(int argc,char **argv){
 PortCombatSetup s;port_cm_reset(&s);CHECK(s.funds==20000&&!s.count&&!port_cm_ready(&s));
 for(unsigned mask=0;mask<16;++mask)for(unsigned slot=0;slot<9;++slot){int ok=slot<3||(slot<7&&(mask&(1u<<(slot-3))));CHECK(!!port_cm_co_available(mask,slot)==!!ok);if(!ok)continue;for(unsigned dir=0;dir<4;++dir){port_cm_select(&s,mask,slot);port_cm_move(&s,mask,(enum PortCombatDirection)dir);CHECK(port_cm_co_available(mask,s.co_slot));}}
 CHECK(port_cm_select(&s,15,6));port_cm_move(&s,15,PORT_CM_RIGHT);CHECK(s.co_slot==4&&s.remembered_slot==6);port_cm_move(&s,15,PORT_CM_RIGHT);CHECK(s.co_slot==5&&s.remembered_slot==6);port_cm_move(&s,15,PORT_CM_RIGHT);CHECK(s.co_slot==6&&s.remembered_slot==6);port_cm_move(&s,15,PORT_CM_UP);CHECK(s.co_slot==3&&s.remembered_slot==3);
 port_cm_reset(&s);CHECK(!port_cm_select(&s,0,3));CHECK(!port_cm_buy(&s,4));CHECK(!port_cm_refund(&s));for(unsigned i=0;i<4;++i)CHECK(port_cm_buy(&s,i)&&s.cells[i]==port_cm_unit_tiles[i]);CHECK(s.funds==5000&&s.count==4&&port_cm_ready(&s));CHECK(!port_cm_buy(&s,3));CHECK(port_cm_refund(&s)&&s.funds==11000&&s.count==3&&s.cells[3]==0);CHECK(port_cm_refund(&s)&&port_cm_refund(&s)&&port_cm_refund(&s)&&s.funds==20000&&!s.count);
 for(unsigned i=0;i<20;++i)CHECK(port_cm_buy(&s,0));CHECK(!s.funds&&s.count==20&&port_cm_ready(&s));CHECK(!port_cm_buy(&s,0));s.cells[0]=255;CHECK(!port_cm_ready(&s));s.cells[0]=1;CHECK(port_cm_refund(&s)&&port_cm_buy(&s,0)&&port_cm_ready(&s));
 uint8_t raw[24];uint32_t dead;unsigned stage,difficulty;PortCombatSetup t;port_cm_reset(&s);CHECK(port_cm_select(&s,15,6));CHECK(port_cm_buy(&s,0)&&port_cm_buy(&s,3));
 for(unsigned st=1;st<6;++st)for(unsigned d=0;d<3;++d){CHECK(port_cm_checkpoint_encode(raw,&s,st,d,1));CHECK(raw[0]==0xc1&&raw[1]==0x45&&raw[21]==7);CHECK(port_cm_checkpoint_decode(&t,&stage,&difficulty,&dead,raw)&&stage==st&&difficulty==d&&dead==1&&!memcmp(&s,&t,sizeof(s)));}
 CHECK(!port_cm_checkpoint_encode(raw,&s,0,0,0)&&!port_cm_checkpoint_encode(raw,&s,6,0,0)&&!port_cm_checkpoint_encode(raw,&s,1,0,3));raw[0]=0x81;CHECK(!port_cm_checkpoint_decode(&t,&stage,&difficulty,&dead,raw));raw[0]=0xc1;raw[20]=21;CHECK(!port_cm_checkpoint_decode(&t,&stage,&difficulty,&dead,raw));
 puts("PASS: Combat checkpoint byte encoding, all stages/difficulties, dead roster, malformed data rejection");
 PortCombatMap m={0};const uint8_t map[]={2,2,1,0,255,1,0,0,7,0};CHECK(port_cm_map_decode(&m,map,sizeof(map)));CHECK(m.width==2&&m.height==2&&m.cells[1]==511&&m.cells[3]==7);const uint8_t oversized[]={255,255},empty[]={0,1};CHECK(!port_cm_map_decode(&m,oversized,sizeof(oversized)));CHECK(!port_cm_map_decode(&m,empty,sizeof(empty)));CHECK(!port_cm_map_decode(&m,map,sizeof(map)-1));CHECK(!port_cm_map_decode(NULL,map,sizeof(map)));CHECK(m.cells[1]==511);puts("PASS: retail CO unlock/navigation, purchase/refund, readiness and bounded map decoding");return argc>1?extracted_maps(argv[1]):0;
}
