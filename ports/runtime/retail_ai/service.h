#ifndef PORT_RETAIL_AI_SERVICE_H
#define PORT_RETAIL_AI_SERVICE_H
#include "game/script_slot.h"
/* Required presentation, never a guessed delay or silent no-op. begin draws
 * the original zoom/cost popup; update receives the current source counter.
 * countingSound starts original sub-SE 0x10005 or stops that sub-SE channel
 * with zero fade, independently of movement. */
typedef struct PortRetailAiServicePresentation {
 int (*begin)(const ServiceCostPopupSlot*);
 int (*update)(const ServiceCostPopupSlot*);
 void (*end)(void);
 void (*countingSound)(int enabled);
} PortRetailAiServicePresentation;
int PortRetailAi_BindServicePresentation(const PortRetailAiServicePresentation*);
int PortRetailAi_ServicePresentationReady(void);
int PortRetailAi_ServiceViewBind(void (*counting_sound)(int));
int PortRetailAi_ServiceViewDraw(u32*);
int PortRetailAi_ServiceViewInit(void);
int PortRetailAi_HeldStart(int,int);
int PortRetailAi_HeldReady(void);
int PortRetailAi_HeldPending(void);
int PortRetailAi_HeldDraw(u32*);
void PortRetailAi_HeldReset(void);
int PortRetailAi_ServiceStart(unsigned action,unsigned direction);
int PortRetailAi_ServiceTick(void);
void PortRetailAi_ServiceReset(void);
/* Boundaries called by the generated original callbacks. */
int PortRetailAi_ServicePopupPending(void);
void PortRetailAi_ServicePopupStart(s16*,int,int,u32,int,int);
void PortRetailAi_ServiceMarkDone(void);
void PortRetailAi_ServicePopupStopped(void);
void PortRetailAi_ServiceCountingSound(int);
void PortRetailAi_FinishUnitAction(void);
void PortRetailAi_DailyEnable(int);
void PortRetailAi_DailyQueue(int,int,int,int);
int PortRetailAi_DailyPending(void);
int PortRetailAi_DailyTick(void);
#endif
