#ifndef PORT_RETAIL_AI_CAPTURE_VIEW_H
#define PORT_RETAIL_AI_CAPTURE_VIEW_H
#include "types.h"
int PortRetailAi_CaptureViewInit(void);
int PortRetailAi_CaptureViewReady(void);
int PortRetailAi_CaptureViewPending(void);
int PortRetailAi_CaptureViewPoints(void);
int PortRetailAi_CaptureViewDraw(u32*);
void PortRetailAi_CaptureViewReset(void);
void PortCapture_StartDisplay(int,int,int,int,int);
int PortCapture_CompleteSound(int,int);
#ifdef AWDS_RETAIL_AI_INTEGRATION
#include "game/tile_point.h"
void PortVolcano_Reset(void);
int PortVolcano_Pending(void);
void PortVolcano_Start(unsigned front,int x,int y,const TilePointU16 *targets);
int PortVolcano_DrawOther(u32 *pixels,int scroll_x,int scroll_y);
#endif
#endif
