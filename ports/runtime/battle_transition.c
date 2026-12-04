/* Hardware blend/task transport for the original battle/map fades. */
#include "battle_transition.h"
PortBattleBlend port_battle_blend;
static PortBattleFadeTask fade;
static int kind;
void ScreenBlendDarken_Update(PortBattleFadeTask *);
void ScreenBlendLighten_Update(PortBattleFadeTask *);
void Battle_StartFadeIn(void);
void Battle_StartFadeOut(void);
void Battle_FadeInStep(PortBattleFadeTask *);
void Battle_FadeOutStep(PortBattleFadeTask *);
void PortBattleTransition_Done(PortBattleFadeTask *task){task->done=1;}
/* 0: map entry darken (opcode 33, speed 256); 1: battle reveal;
 * 2: battle fade out; 3: map return lighten (opcode 34, speed 128). */
void port_battle_transition_fade(int mode){
 kind=mode;fade=(PortBattleFadeTask){0};port_battle_blend=(PortBattleBlend){.layer0Bg=0,.layer1Bg=1,.layer2Bg=2,.layer3Bg=3};
 if(mode==0){fade.unk_64=256;fade.unk_68=-1;}
 else if(mode==1)Battle_StartFadeIn();
 else if(mode==2)Battle_StartFadeOut();
 else {fade.unk_64=128;fade.unk_66=4096;port_battle_blend.blendEvy=16;}
}
void port_battle_transition_apply(u32 *pixels){unsigned weight=16-port_battle_blend.blendEvy;for(unsigned i=0;i<256*192;++i){u32 c=pixels[i];pixels[i]=0xff000000|(((c>>16&255)*weight/16)<<16)|(((c>>8&255)*weight/16)<<8)|((c&255)*weight/16);}}
int port_battle_transition_step(void){
 if(fade.done)return 1;
 if(kind==0)ScreenBlendDarken_Update(&fade);else if(kind==1)Battle_FadeInStep(&fade);else if(kind==2)Battle_FadeOutStep(&fade);else ScreenBlendLighten_Update(&fade);
 return fade.done;
}
