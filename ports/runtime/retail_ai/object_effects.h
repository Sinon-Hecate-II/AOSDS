#ifndef PORT_OBJECT_EFFECTS_H
#define PORT_OBJECT_EFFECTS_H
#include "tile_effects.h"
#include "game/object_attack_task.h"
#include "game/map_hit_task.h"
Task *PortObject_Allocate(void);
void PortObject_Finish(ObjectAttackTask*);
void PortObject_Busy(void);void PortObject_Idle(void);
void PortObject_Refresh(void);
void PortObject_AfterAction(void);
void PortObject_MapObjectHitTask_Start(MapObject*,Task*);
void PortObject_PipeSeamHitTask_Start(int,int,Task*);
void PortRetailAi_CountObjectHit(ObjectAttackTask*);
#endif
