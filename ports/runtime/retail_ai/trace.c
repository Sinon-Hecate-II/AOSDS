/* Optional deterministic observation. Does not draw, seed or consume RNG. */
#include "retail_ai_host.h"
#include "game/Unk_02080440.h"
#include "game/rng.h"
#include <string.h>
static PortRetailAiTraceSink sink;
static void *sink_context;
u32 MainLoop_GetFrameCount(void);
void PortRetailAi_SetTrace(PortRetailAiTraceSink callback,void *context){sink=callback;sink_context=context;}
void PortRetailAi_Trace(unsigned event,const UnitAction *action){
 PortRetailAiTrace sample;unsigned unit;
 if(!sink)return;
 memset(&sample,0,sizeof(sample));sample.version=2;sample.event=event;
 sample.frame=MainLoop_GetFrameCount();sample.rng=gRngState;
 sample.player=MAP_STATE->currentPlayer;sample.day=MAP_STATE->day;
 sample.state=gAiTurnState->state;sample.actionStep=gAiTurnState->actionStep;sample.phase=gAiTurnState->phase;sample.roll=gAiTurnState->roll;
 sample.stepFlags=gAiTurnState->stepFlags;sample.flags=gAiTurnState->flags;
 sample.buildStep=data_021619c0->step;sample.buyStep=data_021619c0->buildStep;
 sample.action=action?*action:gUnitAction;
 unit=MAP_STATE->actingUnitIndex;sample.unit=unit;
 if(unit<MAP_UNIT_COUNT){
  const MapUnit *u=&MAP_STATE->units[unit];
  sample.x=u->x;sample.y=u->y;sample.type=u->type;sample.hp=u->hp;sample.fuel=u->fuel;sample.ammo=u->ammo;
 }
 if(sample.player<ARMY_SLOT_COUNT)sample.funds=MAP_STATE->players[sample.player].funds;
 sink(&sample,sink_context);
}
