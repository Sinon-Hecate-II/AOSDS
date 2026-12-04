/* Original sprite playback and crossing callbacks with native OAM transport.
 * This private cosmetic clock never advances during top-screen rendering. */
#include "game/campaign_map.h"
#include "game/sprite_anim.h"
#include "native_audio.h"
#include "campaign_effects.h"
typedef struct {int bgScrollX[4],bgScrollY[4],layer3Bg;} CampaignFxGfx;
static CampaignFxGfx campaign_fx_gfx_work,*campaign_fx_gfx=&campaign_fx_gfx_work;
static struct {unsigned playedMission,mission;} campaign_fx_state;
static CampaignMapTask campaign_fx_cross_task;
static SpriteAnim campaign_fx_sprites[8],*campaign_fx_cross[2];
static u32 campaign_fx_rng;
static unsigned campaign_fx_bursts,campaign_fx_arrivals,campaign_done_mask;
static unsigned campaign_return_stage,campaign_return_age;
typedef struct {const u16 *cells;unsigned base;int x,y;unsigned layer;} CampaignFxDraw;
static CampaignFxDraw campaign_fx_draws[8];static unsigned campaign_fx_draw_count;
static void CampaignFx_Free(SpriteAnim *s){if(s)s->data=NULL;}
static SpriteAnim *CampaignFx_Create(const void*,int,int);
static int CampaignFx_Draw(SpriteAnim*,int,int);
static s32 CampaignFx_Range(s32 min,s32 max){u32 f=campaign_fx_rng*4+2;campaign_fx_rng=f*(f+1)>>2;campaign_fx_rng+=(campaign_fx_rng&2)>>1;return min+(s32)campaign_fx_rng%(max-min+1);}
static struct SpriteAnimTask *CampaignFx_Start(const void*,int,int,u32,int,int);
#include "native-battle/campaign_effects.inc"
static SpriteAnim *CampaignFx_Create(const void *file,int layer,int flags){
 for(unsigned i=0;i<8;++i)if(!campaign_fx_sprites[i].data){CampaignFx_Init(&campaign_fx_sprites[i],file,(u16)layer,(u8)flags);return &campaign_fx_sprites[i];}
 port_task_fault("campaign sprite slots exhausted");return NULL;
}
static int CampaignFx_Draw(SpriteAnim *s,int x,int y){
 if(!s || !s->data)return 0;
 if(campaign_fx_draw_count>=8){port_task_fault("campaign sprite queue exhausted");return 0;}
 campaign_fx_draws[campaign_fx_draw_count++]=(CampaignFxDraw){s->cells,s->tileBase,x,y,s->layer};
 return CampaignFx_Advance(s);
}
static struct SpriteAnimTask *CampaignFx_Start(const void *file,int x,int y,u32 base,int animation,int layer){
 SpriteAnim *s=CampaignFx_Create(file,layer,SPRITE_ANIM_HALFWORD_FILE);if(!s)return NULL;
 CampaignFx_SetAnimation(s,animation);s->tileBase=base;s->unk_28=((unsigned)y&255)<<9|((unsigned)x&511);
 if(file==campaign_fx_clear_file)++campaign_fx_bursts;else ++campaign_fx_arrivals;
 /* Native task positions live in the original unused host-private word. */
 return NULL;
}
static unsigned campaign_fx_pending(void){unsigned n=0;for(unsigned i=2;i<8;++i)n+=campaign_fx_sprites[i].data!=NULL;return n;}
static void campaign_fx_scroll(void){campaign_fx_gfx->bgScrollX[0]=campaign_x;campaign_fx_gfx->bgScrollY[0]=campaign_y;}
static void campaign_fx_reset(void){
 memset(campaign_fx_sprites,0,sizeof(campaign_fx_sprites));memset(&campaign_fx_cross_task,0,sizeof(campaign_fx_cross_task));
 campaign_fx_draw_count=campaign_fx_bursts=campaign_fx_arrivals=0;campaign_return_stage=campaign_return_age=0;
 campaign_fx_rng=0x1a2b3c;campaign_fx_scroll();CampaignFx_InitCrossing(&campaign_fx_cross_task);
}
static void campaign_fx_tick(void){
 campaign_fx_draw_count=0;campaign_fx_scroll();CampaignFx_UpdateCrossing(&campaign_fx_cross_task);
 for(unsigned i=2;i<8;++i){SpriteAnim *s=&campaign_fx_sprites[i];if(s->data)CampaignFx_Draw(s,s->unk_28&511,(s->unk_28>>9)&255);}
}
/* Apply the OAM coordinate addition before wrapping each cell. In particular,
 * a sprite anchored at y=192 may have a negative cell offset visible at y=184. */
static void campaign_fx_draw(u32 *p,int foreground){
 static const u8 widths[3][4]={{8,16,32,64},{16,32,32,64},{8,8,16,32}},heights[3][4]={{8,16,32,64},{8,8,16,32},{16,32,32,64}};
 for(int layer=3;layer>=0;--layer)for(unsigned i=0;i<campaign_fx_draw_count;++i){const CampaignFxDraw *q=&campaign_fx_draws[i];
  if(q->layer!=(unsigned)layer)continue;
  if((((q->base>>10)&3)==0)!=foreground)continue;
  const u16 *cells=q->cells;unsigned count=*cells++;
  for(unsigned j=0;j<count;++j,cells+=3){
   unsigned a=cells[0],b=cells[1],c=cells[2]+q->base,shape=a>>14,size=b>>14;
   if(shape>=3 || (a&0x100)){port_task_fault("campaign effect cell unsupported");return;}
   if(a&0x200)continue;
   int x=(b+q->x)&511,y=(a+q->y)&255;if(x>=256)x-=512;if(y>=192)y-=256;
   unsigned w=widths[shape][size],h=heights[shape][size],palette=c>>12;
   if(palette>=3){port_task_fault("campaign effect palette invalid");return;}
   for(unsigned yy=0;yy<h;++yy)for(unsigned xx=0;xx<w;++xx){int px=x+(int)xx,py=y+(int)yy;if(px<0 || py<0 || px>=256 || py>=192)continue;
    unsigned sx=b&0x1000?w-1-xx:xx,sy=b&0x2000?h-1-yy:yy,at=((c&1023)+(sy/8)*(w/8)+sx/8)*32+(sy&7)*4+(sx&7)/2;
    if(at>=sizeof(campaign_fx_obj)){port_task_fault("campaign effect tile invalid");return;}
    unsigned ink=campaign_fx_obj[at]>>((sx&1)*4)&15;if(ink)p[py*256+px]=colour(campaign_fx_palette+palette*32,ink);
   }
  }
 }
}
static void campaign_return_tick(void){
 ++campaign_return_age;
 switch(campaign_return_stage){
 case 1: /* Original return script: fade 30, wait 8, then 20 before callout. */
  if(campaign_return_age==38)port_audio_music_fade(127,80,40);
  if(campaign_return_age>=58){campaign_return_stage=2;campaign_return_age=0;}break;
 case 2: /* data_0215b470: one wait, grow 0..16, hold 0..120, shrink 16..0. */
  if(campaign_return_age==18)port_unit_audio_effect(70);
  if(campaign_return_age==25)port_unit_audio_effect(241);
  if(campaign_return_age>=157){campaign_return_stage=3;campaign_return_age=0;}break;
 case 3:
  if(campaign_return_age>=16){campaign_return_stage=4;campaign_return_age=0;port_unit_audio_effect(85);CampaignFx_BurstRight();}break;
 case 4: /* data_0215b4d0: right, 24-frame wait, left, 24-frame wait, upper. */
  if(campaign_return_age==24)CampaignFx_BurstLeft();
  if(campaign_return_age==48)CampaignFx_BurstUp();
  if(campaign_return_age>=48 && !campaign_fx_pending()){campaign_return_stage=5;campaign_return_age=0;port_audio_music_fade(-1,127,40);}break;
 case 5:
  /* The campaign debrief already executed its event script before returning.
   * Retain the source's surrounding 20 + 12 + 20 waits at this boundary. */
  if(campaign_return_age==32)port_audio_music_fade(127,80,40);
  if(campaign_return_age>=52){campaign_return_stage=6;campaign_return_age=0;campaign_scroll_to_mission();}break;
 case 6:
  if(campaign_scroll_frame>=60){campaign_return_stage=7;campaign_return_age=0;CampaignFx_Start(campaign_fx_arrival_file,(campaign_missions[campaign_mission].x-campaign_x+8)&511,(campaign_missions[campaign_mission].y-campaign_y+16)&255,0x904,0,3);port_unit_audio_effect(87);}break;
 case 7:
  if(!campaign_fx_pending()){campaign_return_stage=8;campaign_return_age=0;}break;
 case 8:
  if(campaign_return_age>=17){campaign_return_stage=0;campaign_return_age=0;campaign_map_age=0;port_audio_music_fade(-1,127,40);}break;
 default:break;
 }
}
static void campaign_return_callout(u32 *p){
 if(campaign_return_stage!=2 || campaign_return_age<2)return;
 unsigned age=campaign_return_age,step=age<=18?age-2:age<140?16:156-age;
 if(step>16)step=16;
 unsigned scale=(unsigned)Math_Ease(0,2,256,step,16);int mx=(int)campaign_missions[campaign_fx_state.playedMission].x-campaign_x,my=(int)campaign_missions[campaign_fx_state.playedMission].y-campaign_y;
 int cy=my<32?my+16-((256-(int)scale)/16):my-32+((256-(int)scale)/16);
 campaign_cells(p,campaign_marker_tiles,sizeof(campaign_marker_tiles),campaign_marker_palette+32,campaign_tag_cells,my<32?72:32,mx-32,cy,scale,0);
}
void port_front_campaign_effects(PortCampaignEffectsInfo *p){
 memset(p,0,sizeof(*p));p->x[0]=campaign_fx_cross_task.fromX;p->y[0]=campaign_fx_cross_task.fromY;p->x[1]=campaign_fx_cross_task.toX;p->y[1]=campaign_fx_cross_task.toY;
 p->state[0]=campaign_fx_cross_task.unk_64;p->state[1]=campaign_fx_cross_task.unk_66;p->wait[0]=campaign_fx_cross_task.sprite0Wait;p->wait[1]=campaign_fx_cross_task.sprite1Wait;p->step=campaign_fx_cross_task.step;
 for(unsigned i=0;i<2;++i)if(campaign_fx_cross[i] && campaign_fx_cross[i]->data)p->animation_frame[i]=((const SpriteAnimStep*)campaign_fx_cross[i]->step)->value;
 p->pending=campaign_fx_pending();p->queued=campaign_fx_draw_count;p->burst_count=campaign_fx_bursts;p->arrival_count=campaign_fx_arrivals;p->return_stage=campaign_return_stage;p->return_age=campaign_return_age;p->done_mask=campaign_done_mask;
}
