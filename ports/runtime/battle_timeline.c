/* Original HP/list builders with host-owned state. Rendering hooks consume the
 * same due keys; projectile arrival and battle-camera tasks remain adapters. */
#include "battle_timeline.h"
#include "game/battle_scene.h"
#include "game/unit_stats.h"
#include "task_runtime.h"
#include <limits.h>
#include <string.h>
PortBattleTimeline port_battle_timeline;
static u16 profile_words[2][10];
void PortBattleTimeline_InitHpDrain(void);
void PortBattleTimeline_UpdateHp(void);
void func_ov002_0235d514(int side){port_battle_timeline.battle.unk_1000[side]=1;}
static unsigned shown(unsigned hp){return (hp+9)/10;}
void port_battle_timeline_begin(const u8 profiles[2][20],const u8 combined[2],const u8 effects[2][9]){
 PortBattleTimeline *t=&port_battle_timeline;unsigned first=Ov002_gBattleScene->attackerSide;
 memset(t,0,sizeof(*t));
 for(unsigned role=0;role<2;++role){unsigned s=first^role;
  for(unsigned i=0;i<10;++i)profile_words[role][i]=profiles[s][i*2]|profiles[s][i*2+1]<<8;
  t->battle.drainProfile[role]=profile_words[role];
 }
 t->moveStart=profile_words[0][0];t->moveStop=profile_words[0][1];
 for(unsigned s=0;s<2;++s){
  t->sides[s].unk_48=combined[s];t->battle.unk_27c[s]=&t->sides[s];
  for(unsigned i=0;i<9;++i)t->sides[s].effects[i]=effects[s][i]?&t->sides[s]:NULL;
  for(unsigned i=0;i<5;++i)t->launch[s][i]=t->arrival[s][i]=UINT_MAX;
 }
 PortBattleTimeline_InitHpDrain();
 Battle_ShuffleCellOrders();
 for(unsigned s=0;s<2;++s)Battle_InitHpCells(s,shown(Ov002_gBattleScene->sides[s].hpBefore),shown(Ov002_gBattleScene->sides[s].hpAfter));
 Battle_BuildHitLists();func_ov002_023552d0();func_ov002_023549c8();
 for(unsigned s=0;s<2;++s){
  BattleHitList *hits=&t->battle.hitLists[s],*steps=&t->battle.stepLists[s];
  for(unsigned i=0;i<hits->count;++i){unsigned cell=combined[s]?0:hits->flags[i].cell;
   if(t->launch[s][cell]>hits->key[i])t->launch[s][cell]=hits->key[i];
  }
  for(unsigned i=0;i<steps->count;++i){unsigned from=steps->flags[i].unk_3,other=s^1;
   if(from<5 && !steps->flags[i].unk_7){if(combined[other])from=0;if(t->arrival[other][from]>steps->key[i]){t->arrival[other][from]=steps->key[i];t->target[other][from]=combined[s]?0:steps->flags[i].cell;}}
  }
  const BattleHitList *lists[]={hits,steps,&t->battle.unk_2ec[s]};
  for(unsigned l=0;l<3;++l)for(unsigned i=0;i<lists[l]->count;++i)if(t->latest<lists[l]->key[i])t->latest=lists[l]->key[i];
 }
}
void port_battle_timeline_tick(unsigned frame){
 PortBattleTimeline *t=&port_battle_timeline;
 for(unsigned s=0;s<2;++s){
  BattleHitList *list=&t->battle.hitLists[s];t->attack[s]=t->hit[s]=t->destroy[s]=t->puff[s]=0;
  while(list->cursor<list->count && frame==list->key[list->cursor]){unsigned cell=t->sides[s].unk_48?0:list->flags[list->cursor].cell;t->attack[s]|=1u<<cell;++list->cursor;}
  list=&t->battle.stepLists[s];
  while(list->cursor<list->count && frame==list->key[list->cursor]){
   unsigned cell=t->sides[s].unk_48?0:list->flags[list->cursor].cell;
   if(!t->defer_step || !t->defer_step(s,list->cursor)){if(!list->flags[list->cursor].unk_7 && BATTLE_SIDE_UNIT_TYPE(s^1)!=UNIT_ARTILLERY && BATTLE_SIDE_UNIT_TYPE(s^1)!=UNIT_BATTLESHIP)t->hit[s]|=1u<<cell;BattleCell_ApplyStep(s,list->cursor);}
   ++list->cursor;
  }
  list=&t->battle.unk_2ec[s];
  while(list->cursor<list->count && frame==list->key[list->cursor]){
   unsigned cell=t->sides[s].unk_48?0:list->flags[list->cursor].cell;
   if(list->flags[list->cursor].unk_6)t->destroy[s]|=1u<<cell;else t->puff[s]|=1u<<cell;
   ++list->cursor;
  }
 }
 if(!t->defer_step)PortBattleTimeline_UpdateHp();
}
