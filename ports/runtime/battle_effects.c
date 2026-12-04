/* Host pointer transport for original outgoing and incoming projectile callbacks. */
#include "battle_effects.h"
#include "battle_timeline.h"
#include "game/battle_scene.h"
#include "game/unit_stats.h"
#include <stdint.h>
#include <string.h>
PortBattleEffects port_battle_effects;
void Battle_StartCellEffect(int,int);
void Battle_StartCellEffectAtPoint(int,int);
void Battle_StartCellSprite(int,int,int);
void Battle_StartCellSpriteOnSlot(int,int,int,int,int);
void Battle_UpdateFx(void);
void BattleCellSprites_Move(void);
void port_battle_effects_reset(void){memset(&port_battle_effects,0,sizeof(port_battle_effects));}
void PortBattleEffect_Destroy(void *task){PortBattleActor *a=task;if(a){a->stopped=1;a->unk_5d=0;a->draw_frame=0;}}
static PortBattleActor *make(const u32 *table,int index,int x,int y,int z,int ox,int oy,int oz,int sx,int sy,int palette,int mirror,int mode,int side,int pos2,int x2,int y2,int z2,int mirror2,int impact){
 PortBattleEffects *e=&port_battle_effects;PortBattleActor *a;
 if(!table || side<0 || side>1)return NULL;
 unsigned slot=e->created_slot;
 if(impact){slot=0;for(unsigned i=0;i<5;++i){PortBattleCell *c=e->battle.unk_310[side][i].unk_00;if(c && c->posX==x && c->posY==y && c->posZ==z){slot=i;break;}}
  a=e->impact?e->impact(e->context,side,slot,(u32)(uintptr_t)table):NULL;
 }else if(e->created_role>=3){a=e->spawn_actor?e->spawn_actor(e->context,side,slot,(u32)(uintptr_t)table,index):NULL;
 }else{
  a=e->created_role?&e->incoming[side][slot]:&e->outgoing[side][slot];
  if(e->init_actor)e->init_actor(e->context,a,(u32)(uintptr_t)table,index);
 }
 if(!a)return NULL;
 a->unk_3c=x;a->unk_3e=y;a->unk_40=z;a->unk_48=ox;a->unk_4a=oy;a->unk_4c=oz;a->unk_4e=sx;a->unk_50=sy;a->unk_54=palette;a->unk_56=mirror;a->unk_59=mode;a->unk_5a=side;
 a->unk_57=pos2;a->unk_42=x2;a->unk_44=y2;a->unk_46=z2;a->unk_58=mirror2;
 return a;
}
PortBattleActor *PortBattleEffect_Create(const u32 *table,int index,int x,int y,int z,int ox,int oy,int oz,int sx,int sy,int palette,int mirror,int mode,int side,int pos2,int x2,int y2,int z2,int mirror2){return make(table,index,x,y,z,ox,oy,oz,sx,sy,palette,mirror,mode,side,pos2,x2,y2,z2,mirror2,0);}
PortBattleActor *PortBattleEffect_Default(const u32 *table,int index,int x,int y,int z,int ox,int oy,int oz,int sx,int sy,int palette,int mirror,int mode,int side){return make(table,index,x,y,z,ox,oy,oz,sx,sy,palette,mirror,mode,side,0,0,0,0,mirror,0);}
PortBattleActor *PortBattleEffect_IfSet(const u32 *table,int index,int x,int y,int z,int ox,int oy,int oz,int sx,int sy,int palette,int mirror,int mode,int side,int pos2,int x2,int y2,int z2,int mirror2){return make(table,index,x,y,z,ox,oy,oz,sx,sy,palette,mirror,mode,side,pos2,x2,y2,z2,mirror2,1);}
void port_battle_effects_start(unsigned side,unsigned cell){
 PortBattleEffects *e=&port_battle_effects;if(!e->battle.unk_48[side])return;
 e->created_role=0;e->created_side=side;e->created_slot=cell;
 if(e->sides[side].unk_48)Battle_StartCellEffectAtPoint(side,cell);else Battle_StartCellEffect(side,cell);
 ++e->launches[side];
}
int port_battle_effects_defer(unsigned side,unsigned step){
 PortBattleEffects *e=&port_battle_effects;unsigned other=side^1;BattleHitFlags f=port_battle_timeline.battle.stepLists[side].flags[step];
 if(f.unk_7 || BATTLE_SIDE_UNIT_TYPE(other)==UNIT_ARTILLERY || BATTLE_SIDE_UNIT_TYPE(other)==UNIT_BATTLESHIP || !e->battle.unk_48[other])return 0;
 unsigned slot=f.unk_3;if(slot>=5)return 0;
 e->created_role=1;e->created_side=side;e->created_slot=slot;
 if(e->sides[side].unk_48)Battle_StartCellSprite(side,slot,step);else Battle_StartCellSpriteOnSlot(side,f.cell,slot,f.unk_6,step);
 return 1;
}
void port_battle_effects_tick(void){
 PortBattleEffects *e=&port_battle_effects;unsigned active[2]={0,0};
 for(unsigned s=0;s<2;++s){e->arrived[s]=0;for(unsigned i=0;i<5;++i)if(e->battle.cellSprites[s][i].task)active[s]|=1u<<i;}
 Battle_UpdateFx();BattleCellSprites_Move();
 for(unsigned s=0;s<2;++s)for(unsigned i=0;i<5;++i)if((active[s]&(1u<<i)) && !e->battle.cellSprites[s][i].task){e->arrived[s]|=1u<<e->battle.cellSprites[s][i].cell;++e->arrivals[s];}
}

void PortBattleEffect_Auto(const void *table,int index,int x,int y,int z,int ox,int oy,int oz,int sx,int sy,int palette,int mirror,int mode,int side){unsigned saved=port_battle_effects.created_role;port_battle_effects.created_role=4;make(table,index,x,y,z,ox,oy,oz,sx,sy,palette,mirror,mode,side,0,0,0,0,mirror,0);port_battle_effects.created_role=saved;}
