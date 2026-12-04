#ifndef PORT_BATTLE_CELL_H
#define PORT_BATTLE_CELL_H
#include "battle_flash.h"
#include "battle_actor.h"
typedef struct PortBattleCell {
 u8 steps[8],unk_5a_lo,stepIndex;
 s16 unk_50;
 union {s16 posX; s16 unk_38;};union {s16 posY;s16 unk_3a;};union {s16 posZ;s16 unk_3c;};
 s16 pos2X,pos2Y,pos2Z;union {s16 angle;s16 unk_46;};s16 velX,velY,accelX,accelY;
 u16 scale;u8 phase,moving,flag3,unk_57,side,cell,hasPos2,pos2Index,hasShadow;
 PortBattleActor *sprites[4],*shadow;
 PortBattleFlash flash;
 void *context;
 void (*event)(void *,struct PortBattleCell *,unsigned);
} PortBattleCell;
/* Events 0..5 are original steps; 6..13 are the original per-frame order. */
void port_battle_cell_frame(unsigned);
void port_battle_cell_epoch(unsigned);
int PortBattleCell_FrameCount(void);
void port_battle_cell_tick(PortBattleCell *);
int port_battle_cell_push(PortBattleCell *,unsigned);
void PortBattleCell_MakeSprites(PortBattleCell *);
void PortBattleCell_StartMove(PortBattleCell *);
void PortBattleCell_RemakeSprites(PortBattleCell *);
void PortBattleCell_MakeMatchupSprites(PortBattleCell *);
void PortBattleCell_StartFlash(PortBattleCell *);
void PortBattleCell_RemakeSpritesWithEffect(PortBattleCell *);
void PortBattleCell_DeathSprites(PortBattleCell *);
void PortBattleCell_Bob(PortBattleCell *);
void PortBattleCell_Move(PortBattleCell *);
void PortBattleCell_UpdateShadow(PortBattleCell *);
void PortBattleCell_Flash(PortBattleCell *);
void PortBattleCell_StepFootHop(PortBattleCell *);
void PortBattleCell_StepSlideMode0(PortBattleCell *);
void PortBattleCell_StepSlideAirSeaMode1(PortBattleCell *);
void PortBattleCell_RestartSprite(PortBattleCell *);
#ifdef PORT_BATTLE_CELL_SOURCE
typedef PortBattleCell BattleCellTask;
#define BattleCellTask_MakeSprites PortBattleCell_MakeSprites
#define BattleCellTask_StartMove PortBattleCell_StartMove
#define BattleCellTask_RemakeSprites PortBattleCell_RemakeSprites
#define BattleCellTask_MakeMatchupSprites PortBattleCell_MakeMatchupSprites
#define BattleCellTask_StartFlash PortBattleCell_StartFlash
#define BattleCellTask_RemakeSpritesWithEffect PortBattleCell_RemakeSpritesWithEffect
#define BattleCellTask_Bob PortBattleCell_Bob
#define BattleCellTask_Move PortBattleCell_Move
#define BattleCellTask_UpdateShadow PortBattleCell_UpdateShadow
#define BattleCellTask_Flash PortBattleCell_Flash
#define BattleFighter_StepFootHop PortBattleCell_StepFootHop
#define BattleFighter_StepSlideMode0 PortBattleCell_StepSlideMode0
#define BattleFighter_StepSlideAirSeaMode1 PortBattleCell_StepSlideAirSeaMode1
#define BattleCellTask_RestartSprite PortBattleCell_RestartSprite
#endif
#endif
