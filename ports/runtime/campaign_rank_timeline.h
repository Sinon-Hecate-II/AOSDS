#ifndef AWDS_CAMPAIGN_RANK_TIMELINE_H
#define AWDS_CAMPAIGN_RANK_TIMELINE_H
#include <stdint.h>
#include <stddef.h>
/* Retail data_0215fd64 and data_0215fd2c: darken-in, title, panel, stamp. */
enum { RANK_FADE_END=64, RANK_TITLE_END=128, RANK_PANEL_END=160,
       RANK_ZOOM_END=164, RANK_SHAKE_END=172 };
static inline unsigned campaign_rank_age(unsigned frame, unsigned start, unsigned duration)
{
 return frame<=start?0:frame-start>=duration?duration:frame-start;
}
/* Campaign_UnlockTopCos walks a zero-terminated retail CO order, sorting
 * strictly greater scores so ties retain the ROM's order. */
static inline void campaign_rank_pick(uint8_t out[3], const uint8_t *order,
 size_t order_size, const uint8_t *scores, const uint8_t *available,
 size_t co_count, int suppress)
{
 out[0]=out[1]=out[2]=0;
 if(suppress)return;
 for(size_t i=0;i<order_size && order[i];++i){
  unsigned co=order[i];
  if(co>=co_count || available[co] || !scores[co])continue;
  for(unsigned j=0;j<3;++j){
   if(out[j] && scores[co]<=scores[out[j]])continue;
   for(unsigned k=2;k>j;--k)out[k]=out[k-1];
   out[j]=co;break;
  }
 }
}
#endif
