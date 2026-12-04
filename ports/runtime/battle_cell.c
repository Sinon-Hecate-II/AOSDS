#include "battle_cell.h"
#include "task_runtime.h"
void BattleCellTask_Update(PortBattleCell *);
void BattleCellTask_Move(PortBattleCell *);
void BattleCellTask_Bob(PortBattleCell *);
void BattleCellTask_UpdateShadow(PortBattleCell *);
void BattleCellTask_RemakeSpritesWithEffect(PortBattleCell *);
void BattleFighter_StepFootHop(PortBattleCell *);
void BattleFighter_StepSlideMode0(PortBattleCell *);
void BattleFighter_StepSlideAirSeaMode1(PortBattleCell *);
static unsigned frame,epoch;
void port_battle_cell_epoch(unsigned f){epoch=f;}
void port_battle_cell_frame(unsigned f){frame=f;}
int PortBattleCell_FrameCount(void){return (frame+epoch)&0x7fffffff;}
static void event(PortBattleCell *c,unsigned code){if(c->event)c->event(c->context,c,code);}
int port_battle_cell_push(PortBattleCell *c,unsigned step){
 unsigned next=(c->stepIndex+1)&7;
 if(next==c->unk_5a_lo){port_task_fault("battle cell step ring overflow");return -1;}
 c->steps[c->stepIndex]=step;c->stepIndex=next;return 0;
}
void port_battle_cell_tick(PortBattleCell *c){BattleCellTask_Update(c);}
#define EVENT(name,code) void PortBattleCell_##name(PortBattleCell *c){event(c,code);}
EVENT(MakeSprites,0)
EVENT(StartMove,1)
EVENT(RemakeSprites,2)
EVENT(MakeMatchupSprites,3)
void PortBattleCell_StartFlash(PortBattleCell *c){BattleCellTask_StartFlash(&c->flash);event(c,4);}
void PortBattleCell_DeathSprites(PortBattleCell *c){event(c,5);}
void PortBattleCell_RemakeSpritesWithEffect(PortBattleCell *c){BattleCellTask_RemakeSpritesWithEffect(c);}
void PortBattleCell_Bob(PortBattleCell *c){if(c->sprites[0])BattleCellTask_Bob(c);event(c,6);}
void PortBattleCell_Move(PortBattleCell *c){BattleCellTask_Move(c);event(c,7);}
void PortBattleCell_UpdateShadow(PortBattleCell *c){BattleCellTask_UpdateShadow(c);event(c,8);}
void PortBattleCell_Flash(PortBattleCell *c){BattleCellTask_Flash(&c->flash);event(c,9);}
void PortBattleCell_StepFootHop(PortBattleCell *c){if(c->sprites[0])BattleFighter_StepFootHop(c);event(c,10);}
void PortBattleCell_StepSlideMode0(PortBattleCell *c){if(c->sprites[0])BattleFighter_StepSlideMode0(c);event(c,11);}
void PortBattleCell_StepSlideAirSeaMode1(PortBattleCell *c){if(c->sprites[0])BattleFighter_StepSlideAirSeaMode1(c);event(c,12);}
EVENT(RestartSprite,13)
