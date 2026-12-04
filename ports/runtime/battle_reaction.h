#ifndef PORT_BATTLE_REACTION_H
#define PORT_BATTLE_REACTION_H
#include "types.h"
#include "game/Unk_0229fb30.h"
extern Unk_0229fb30 port_battle_reaction_work;
typedef struct PortBattleReactionPalette {struct {u16 unk_fd0[16];} battle;} PortBattleReactionPalette;
extern PortBattleReactionPalette port_battle_reaction_palette;
extern u16 port_battle_reaction_pair[4];
extern u32 data_ov002_023696ac[];
void PortBattleReaction_Queue(int,int,int,void *,int,int);
void PortBattleReaction_QueueAt(int,int,int,void *,int,int);
void PortBattleReaction_Palette(const void *,u32,u32);
void PortBattleReaction_Affine(int,s16,s16,s16,s16);
#endif
