#ifndef PORT_RETAIL_AI_CARGO_VIEW_H
#define PORT_RETAIL_AI_CARGO_VIEW_H
#include "retail_ai_host.h"
int PortRetailAi_CargoReady(void);
int PortRetailAi_CargoStart(const UnitAction*);
int PortRetailAi_CargoPending(void);
void PortRetailAi_CargoTick(void);
void PortRetailAi_CargoReset(void);
int PortRetailAi_CargoPose(unsigned,unsigned*,unsigned*,int*,int*,unsigned*,unsigned*);
/* Source UnitShowTask bindings, scoped to its two standalone cargo actors. */
void PortCargo_SetAnimation(void*,int);
void PortCargo_Destroy(UnitShowTask*);
void PortCargo_Held(int,int);
int PortCargo_HeldPending(void);
int PortCargo_Stop(UnitShowTask*);
void PortCargo_EndEntry(UnitShowTask*);
void PortCargo_FinishEntry(UnitShowTask*);
void PortCargo_Place(UnitShowTask*);
s16 PortCargo_ScrollPending(const void*);
void PortCargo_Scroll(int,int);
void PortCargo_Busy(void);
BOOL PortCargo_UnitVisible(MapUnit*,int,int);
void PortCargo_StopSound(int);
extern UnitShowStateHandler PortCargo_States[];
#endif
