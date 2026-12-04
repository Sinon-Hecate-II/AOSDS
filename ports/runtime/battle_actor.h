#ifndef PORT_BATTLE_ACTOR_H
#define PORT_BATTLE_ACTOR_H
#include "types.h"
typedef struct PortBattleDraw {u32 frame;int args[12];} PortBattleDraw;
typedef struct PortBattleActor {
 u32 unk_2c,unk_30,frame,script,draw_frame;
 s16 unk_3c,unk_3e,unk_40,unk_42,unk_44,unk_46;
 u16 unk_48,unk_4a,unk_4c,unk_4e,unk_50,entryFrames,unk_54;
 u8 unk_56,unk_57,unk_58,unk_59,unk_5a,unk_5b,unk_5c,unk_5d;
 unsigned stopped,reads,draws,cues,suppress_cues;
 PortBattleDraw draw_calls[2];
 void *context;
 u16 (*read16)(void *,u32);
 u32 (*read32)(void *,u32);
 u32 (*resolve_frame)(void *,u32);
 void (*cue)(void *,unsigned,unsigned);
} PortBattleActor;
void port_battle_actor_tick(PortBattleActor *);
u16 PortBattleActor_Word(PortBattleActor *);
u32 PortBattleActor_Frame(PortBattleActor *,unsigned);
void PortBattleActor_Draw(u32,int,int,int,int,int,int,int,int,int,int,int,int);
void PortBattleActor_End(PortBattleActor *);
void PortBattleActor_Shake(int);
void PortBattleActor_StartSound(int);
void PortBattleActor_ReactSound(int);
void PortBattleActor_FixedSound(void);
void PortBattleActor_DefaultSound(int);
void PortBattleActor_DeathSound(int);
#endif
