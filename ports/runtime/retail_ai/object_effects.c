#include "object_effects.h"
#include "battle_actions.h"
#include "campaign_objects.h"
#include "retail_ai_host.h"
extern TaskScriptCmd PortObject_data_02168380[];
extern s16 data_02297774;
void Map_RebuildUnitTiles(void);
int MapScript_RunList0c(MapUnit*);
void PortRetailAi_FinishUnitAction(void);
Task *PortObject_Allocate(void){
 if(!PortRetailAi_CaptureViewInit()){port_task_fault("object effect renderer unavailable");return NULL;}
 return Task_CreateChild(PortObject_data_02168380,PortCapture_Root());
}
void PortObject_Busy(void){data_02297774=1;}
void PortObject_Idle(void){data_02297774=0;}
void PortObject_Finish(ObjectAttackTask *task)
{
 if (task->flag != PORT_OBJECT_HUMAN_ATTACK) {
  PortRetailAi_FinishUnitAction();
  return;
 }
 task->attacker->flags |= MAP_UNIT_WAITED;
 task->attacker->flags &= ~MAP_UNIT_LOCKED;
 Map_RebuildUnitTiles();
}
void PortObject_Refresh(void){Map_RebuildUnitTiles();MAP_STATE->unk_0c=1;}
void PortObject_AfterAction(void){MapScript_RunList0c(MAP_STATE->actingUnit);}
