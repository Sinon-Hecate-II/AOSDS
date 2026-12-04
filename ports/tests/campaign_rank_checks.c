#include "../runtime/campaign_rank_timeline.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do{if(!(x)){fprintf(stderr,"Rank check failed at line %d: %s\n",__LINE__,#x);return 1;}}while(0)
int main(void){
 uint8_t order[]={4,1,2,3,5,6,0,7},scores[]={0,20,20,10,20,30,0,255},available[8]={0},out[3];
 campaign_rank_pick(out,order,sizeof(order),scores,available,8,0);
 CHECK(out[0]==5&&out[1]==4&&out[2]==1);
 available[5]=available[4]=1;
 campaign_rank_pick(out,order,sizeof(order),scores,available,8,0);
 CHECK(out[0]==1&&out[1]==2&&out[2]==3);
 available[1]=available[2]=1;
 campaign_rank_pick(out,order,sizeof(order),scores,available,8,0);
 CHECK(out[0]==3&&out[1]==0&&out[2]==0);
 campaign_rank_pick(out,order,sizeof(order),scores,available,8,1);
 CHECK(!out[0]&&!out[1]&&!out[2]);
 CHECK(campaign_rank_age(0,64,64)==0&&campaign_rank_age(64,64,64)==0);
 CHECK(campaign_rank_age(96,64,64)==32&&campaign_rank_age(128,64,64)==64);
 CHECK(campaign_rank_age(160,128,32)==32&&campaign_rank_age(999,128,32)==32);
 CHECK(RANK_FADE_END==64&&RANK_TITLE_END==128&&RANK_PANEL_END==160&&RANK_ZOOM_END==164&&RANK_SHAKE_END==172);
 puts("PASS: retail rank timeline, stable order, locks, zero scores, sentinel and repeat suppression");return 0;
}
