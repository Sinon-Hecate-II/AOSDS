/* Transport for the original ov002 sprite interpreter. Resource words remain
 * checked DS IDs; no cartridge address is dereferenced as a host pointer. */
#include "task_runtime.h"
#include "battle_actor.h"
void BattleSpriteTask_Update(PortBattleActor *);
static PortBattleActor *current;
u16 PortBattleActor_Word(PortBattleActor *a){
 if(!a->read16 || ++a->reads>256){port_task_fault("battle sprite command loop or missing reader");return 0xff00;}
 return a->read16(a->context,a->script);
}
u32 PortBattleActor_Frame(PortBattleActor *a,unsigned index){
 u32 frame;if(!a->read32){port_task_fault("battle sprite frame reader missing");return 0;}
 frame=a->read32(a->context,a->unk_2c+index*4);
 return a->resolve_frame?a->resolve_frame(a->context,frame):frame;
}
void PortBattleActor_Draw(u32 frame,int x,int y,int z,int ox,int oy,int oz,int sx,int sy,int tiles,int palette,int mode,int side){
 if(current){current->draw_frame=frame;if(current->draws<2){PortBattleDraw *d=&current->draw_calls[current->draws];*d=(PortBattleDraw){frame,{x,y,z,ox,oy,oz,sx,sy,tiles,palette,mode,side}};}++current->draws;}
}
void PortBattleActor_End(PortBattleActor *a){a->stopped=1;}
static void cue(unsigned side,unsigned kind){if(current && !current->suppress_cues){++current->cues;if(current->cue)current->cue(current->context,side,kind);}}
void PortBattleActor_Shake(int side){cue(side,2);}
void PortBattleActor_StartSound(int side){cue(side,0x20);}
void PortBattleActor_ReactSound(int side){cue(side,0x21);}
void PortBattleActor_FixedSound(void){cue(current?current->unk_5a:0,0x22);}
void PortBattleActor_DefaultSound(int side){cue(side,0x23);}
void PortBattleActor_DeathSound(int side){cue(side,0x24);}
void port_battle_actor_tick(PortBattleActor *a){
 a->draw_frame=a->reads=a->draws=0;
 if(!a->unk_2c || a->stopped)return;
 current=a;BattleSpriteTask_Update(a);current=NULL;
}
