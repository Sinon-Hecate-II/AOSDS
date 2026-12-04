#ifndef PORT_RETAIL_AI_DIVE_VIEW_H
#define PORT_RETAIL_AI_DIVE_VIEW_H
#include "types.h"
int PortRetailAi_DiveViewInit(void);
int PortRetailAi_DiveViewReady(void);
int PortRetailAi_DiveViewStart(int unitType,int emerge);
int PortRetailAi_DiveViewPending(void);
int PortRetailAi_DiveViewDraw(u32*);
void PortRetailAi_DiveViewReset(void);
#endif
