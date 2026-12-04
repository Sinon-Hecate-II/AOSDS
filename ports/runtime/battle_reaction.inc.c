/* Host transport for retail CO mood/quote/result callbacks. */
#include "battle_reaction.h"
#include "game/BattleZoomTask.h"
#include "game/battle_cue_task.h"
#include "game/play_records.h"

Unk_0229fb30 port_battle_reaction_work;
PortBattleReactionPalette port_battle_reaction_palette;
u16 port_battle_reaction_pair[4]={1,0x4000,0xc000,0};

extern char port_co_mood_names[CO_COUNT][2][3][4];
extern u8 port_co_mood_palettes[CO_COUNT][8][32];
int Battle_GetStartMood(int);int Battle_GetSideMood(int);
u32 Battle_PickHappyQuote(int);u32 Battle_PickAngryQuote(int);
void Battle_PickFrame(void);void BattleCueTask_Setup(BattleCueTask *);
void BattleZoomTask_Update(BattleZoomTask *);
int Co_GetSavedPictureVariant(int);int Co_GetSavedPaletteVariant(int);
static u8 reaction_obj[16384],reaction_palette[512];
static unsigned reaction_mood[2],reaction_start_mood[2],reaction_quote[2];
static unsigned reaction_started,reaction_epoch,reaction_completed;
static BattleZoomTask reaction_zoom;
static u32 *reaction_pixels;
static s16 reaction_matrix[4];
static int reaction_unpack(const u8 *data,size_t size,unsigned offset,unsigned tile){
 size_t count=0,used=0;if(offset>=size || tile*32>=sizeof(reaction_obj))return -1;
 return port_lz77(data+offset,size-offset,reaction_obj+tile*32,sizeof(reaction_obj)-tile*32,&count,&used);
}
static void reaction_reset(void){
 memset(&port_battle_reaction_work,0,sizeof(port_battle_reaction_work));
 memset(&port_battle_reaction_palette,0,sizeof(port_battle_reaction_palette));
 memset(reaction_matrix,0,sizeof(reaction_matrix));
 memset(&reaction_zoom,0,sizeof(reaction_zoom));memset(reaction_obj,0,sizeof(reaction_obj));memset(reaction_palette,0,sizeof(reaction_palette));
 memset(reaction_mood,0,sizeof(reaction_mood));memset(reaction_start_mood,0,sizeof(reaction_start_mood));memset(reaction_quote,0,sizeof(reaction_quote));
 reaction_started=reaction_completed=0;reaction_epoch=UINT_MAX;reaction_pixels=NULL;
}
static int reaction_load_portrait(unsigned side,unsigned mood,unsigned tile){
 unsigned co=Ov002_gBattleScene->sides[side].coId,id=co&CO_ID_MASK;
 if(id>=CO_COUNT || mood>2)return -1;
 unsigned variant=co&CO_CLONE?0:(unsigned)Co_GetSavedPictureVariant(id);
 unsigned palette=co&CO_CLONE?CO_CLONE_PALETTE:(unsigned)Co_GetSavedPaletteVariant(id);
 if(variant>1 || palette>7)return -1;
 size_t size;if(load_folder("syogun",port_co_mood_names[id][variant][mood],hud_tiles+tile*32,960,&size,1) || size!=960)return -1;
 memcpy(hud_palette+(10+side)*32,port_co_mood_palettes[id][palette],32);return 0;
}
static int reaction_load(void){
 u8 lang[8192];size_t size;
 reaction_reset();if(load("res_battle_lang_E",lang,sizeof(lang),&size,0))return -1;
 Battle_PickFrame();unsigned kind=port_battle_reaction_work.unk_03;
 if(kind){unsigned offset=kind==1?0:kind==2?0x35c:0x6cc;
  if(reaction_unpack(lang,size,offset,0))return -1;
  memcpy(port_battle_reaction_palette.battle.unk_fd0,hud_resource+0xbf0+(kind-1)*32,32);
 }
 memcpy(reaction_palette,hud_resource+0xbd0,32);
 for(unsigned side=0;side<2;++side){
  reaction_start_mood[side]=Battle_GetStartMood(side);reaction_mood[side]=Battle_GetSideMood(side);
  port_battle_reaction_work.unk_06[side]=reaction_mood[side]!=0;
  if(reaction_mood[side]){reaction_quote[side]=reaction_mood[side]==1?Battle_PickHappyQuote(side):Battle_PickAngryQuote(side);
   if(reaction_unpack(lang,size,reaction_quote[side],side?0x120:0x100))return -1;
  }
  unsigned bubble=Battle_IsSideAir(side)?(side?0xd40:0xc58):(side?0xb6c:0xa80);
  if(reaction_unpack(lang,size,bubble,side?0xe0:0xc0) || reaction_load_portrait(side,reaction_start_mood[side],304+side*30) || reaction_load_portrait(side,reaction_mood[side],364+side*30))return -1;
 }
 return 0;
}
void PortBattleReaction_Palette(const void *data,u32 offset,u32 size){
 if(offset<0x200 || offset-0x200+size>sizeof(reaction_palette)){failed=1;port_task_fault("battle reaction palette range");return;}
 memcpy(reaction_palette+offset-0x200,data,size);
}
void PortBattleReaction_Affine(int group,s16 a,s16 b,s16 c,s16 d){
 if(group!=1){failed=1;port_task_fault("battle reaction affine group");return;}
 reaction_matrix[0]=a;reaction_matrix[1]=b;reaction_matrix[2]=c;reaction_matrix[3]=d;
}
/* Draw OBJ cells using retail 1D tile mapping and inverse OAM affine matrices. */
static void reaction_draw_oam(int x,int y,const u16 *oam,unsigned tile,int affine){
 static const u8 widths[3][4]={{8,16,32,64},{16,32,32,64},{8,8,16,32}},heights[3][4]={{8,16,32,64},{8,8,16,32},{16,32,32,64}};
 unsigned count=oam[0];if(count>32){failed=1;port_task_fault("battle reaction OAM count");return;}
 for(unsigned n=0;n<count;++n){unsigned a=oam[1+n*3],b=oam[2+n*3],c=oam[3+n*3],shape=a>>14,size=b>>14;if(shape>2)continue;
  int ox=b&511,oy=a&255;if(ox>=256)ox-=512;if(oy>=128)oy-=256;
  int w=widths[shape][size],h=heights[shape][size];
  for(int dy=0;dy<h;++dy)for(int dx=0;dx<w;++dx){int sx=dx,sy=dy;
   if(affine){int px=dx-w/2,py=dy-h/2;sx=((px*reaction_matrix[0]+py*reaction_matrix[1])>>8)+w/2;sy=((px*reaction_matrix[2]+py*reaction_matrix[3])>>8)+h/2;}
   else {if(b&0x1000)sx=w-1-sx;if(b&0x2000)sy=h-1-sy;}
   int px=x+ox+dx,py=y+oy+dy;if(sx<0||sy<0||sx>=w||sy>=h||px<0||px>=256||py<0||py>=192)continue;
   unsigned at=(tile+(c&1023)+(sy/8)*(w/8)+sx/8)*32+(sy&7)*4+(sx&7)/2;
   if(at>=sizeof(reaction_obj)){failed=1;port_task_fault("battle reaction OBJ range");return;}
   unsigned ink=reaction_obj[at]>>((sx&1)*4)&15;if(ink)reaction_pixels[py*256+px]=colour(reaction_palette,((c>>12)*16)+ink);
  }
 }
}
typedef struct ReactionDraw {int list,x,y;const u16 *oam;unsigned tile,affine;} ReactionDraw;
static ReactionDraw reaction_draws[8];static unsigned reaction_draw_count;
void PortBattleReaction_Queue(int list,int x,int y,void *data,int tile,int extra){
 (void)extra;if(reaction_draw_count>=8){failed=1;port_task_fault("battle reaction queue full");return;}
 int px=x&511,py=y&255;if(px>=256)px-=512;if(py>=192)py-=256;
 reaction_draws[reaction_draw_count++]=(ReactionDraw){list,px,py,data,(unsigned)tile,(unsigned)(y&0x100)!=0};
}
void PortBattleReaction_QueueAt(int list,int x,int y,void *data,int tile,int extra){PortBattleReaction_Queue(list,x&511,y&255,data,tile,extra);}
/* A host readiness bridge supplies the original UpdateHud completion event.
 * Incoming steps and HP drain must finish; no video-fitted time delay is used. */
static int reaction_ready(void){
 for(unsigned s=0;s<2;++s){BattleHitList *lists[]={&port_battle_timeline.battle.hitLists[s],&port_battle_timeline.battle.stepLists[s],&port_battle_timeline.battle.unk_2ec[s]};
  for(unsigned n=0;n<3;++n)if(lists[n]->cursor!=lists[n]->count)return 0;
  for(unsigned n=0;n<5;++n)if(port_battle_effects.battle.cellSprites[s][n].task)return 0;
  if(port_battle_timeline.battle.hpFrames[s] && port_battle_timeline.battle.hpStart[s]!=Ov002_gBattleScene->sides[s].hpAfter)return 0;
 }
 return 1;
}
static void reaction_finish_if_ready(void){
 if(!reaction_started && clock_frame>=12 && reaction_ready()){reaction_started=1;reaction_epoch=clock_frame;end_frame=clock_frame+75;}
}
static void reaction_step(u32 *pixels){
 if(!reaction_started || clock_frame-reaction_epoch<16)return;
 if(!reaction_completed){BattleCueTask setup={0};setup.kind=port_battle_reaction_work.unk_03;BattleCueTask_Setup(&setup);memcpy(&reaction_zoom,&setup,sizeof(reaction_zoom));reaction_completed=1;}
 reaction_pixels=pixels;reaction_draw_count=0;BattleZoomTask_Update(&reaction_zoom);
 for(int list=2;list>=0;--list)for(unsigned n=reaction_draw_count;n-- >0;)if(reaction_draws[n].list==list){ReactionDraw *d=&reaction_draws[n];reaction_draw_oam(d->x,d->y,d->oam,d->tile,d->affine);}
 reaction_pixels=NULL;
}
unsigned port_cutscene_reaction_started(void){return reaction_started;}
unsigned port_cutscene_reaction_mood(unsigned side){return side<2?reaction_mood[side]:0;}
unsigned port_cutscene_reaction_kind(void){return port_battle_reaction_work.unk_03;}
unsigned port_cutscene_reaction_quote(unsigned side){return side<2?reaction_quote[side]:0;}

unsigned port_cutscene_reaction_visible(void){return reaction_completed;}
unsigned port_cutscene_reaction_start_mood(unsigned side){return side<2?reaction_start_mood[side]:0;}
