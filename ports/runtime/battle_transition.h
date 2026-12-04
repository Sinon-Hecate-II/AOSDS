#ifndef PORT_BATTLE_TRANSITION_H
#define PORT_BATTLE_TRANSITION_H
#include "types.h"
typedef struct PortBattleFadeTask {int unk_64,unk_66,unk_68,done;} PortBattleFadeTask;
typedef struct PortBattleBlend {int blendMode,blendEva,blendEvb,blendEvy;unsigned layer0Bg,layer1Bg,layer2Bg,layer3Bg;int blendTopBg[4],blendTopObj;} PortBattleBlend;
extern PortBattleBlend port_battle_blend;
void PortBattleTransition_Done(PortBattleFadeTask *);
void port_battle_transition_fade(int kind);
void port_battle_transition_apply(u32 *);
int port_battle_transition_step(void);
#ifdef PORT_BATTLE_TRANSITION_SOURCE
#define Task PortBattleFadeTask
#define data_027c0280 (&port_battle_blend)
#define Task_Destroy PortBattleTransition_Done
#define Task_ResumeScript PortBattleTransition_Done
#define BLEND_MODE_DARKEN 3
#endif
#endif
