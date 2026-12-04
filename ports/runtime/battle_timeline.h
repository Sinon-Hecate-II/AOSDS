#ifndef PORT_BATTLE_TIMELINE_H
#define PORT_BATTLE_TIMELINE_H
#include "types.h"
#include "game/battle_hit_list.h"
/* Host-owned views for original ov002 HP list builders. No ARM task pointers. */
typedef struct PortBattleHpCell {u8 fillBefore,fillAfter,fillShown;} PortBattleHpCell;
typedef struct PortBattleTimelineSide {u8 unk_48;const void *effects[9];} PortBattleTimelineSide;
typedef struct PortBattleTimeline {
 struct {
  const void *drainProfile[2];
  u16 unk_294[2],unk_298[2],unk_29c[2],unk_2a0[2];
  PortBattleHpCell unk_310[2][5];
  PortBattleTimelineSide *unk_27c[2];
  BattleHitList hitLists[2],stepLists[2],unk_2ec[2];
  u8 unk_1000[2];
  unsigned hpStart[2],hpFrames[2],unk_1008[2];
  s32 hpShown[2],hpStep[2];
 } battle;
 PortBattleTimelineSide sides[2];
 int (*defer_step)(unsigned,unsigned);
 unsigned attack[2],hit[2],destroy[2],puff[2],latest;
 unsigned launch[2][5],arrival[2][5],target[2][5],moveStart,moveStop;
} PortBattleTimeline;
extern PortBattleTimeline port_battle_timeline;
void port_battle_timeline_begin(const u8 profiles[2][20],const u8 combined[2],const u8 effects[2][9]);
void port_battle_timeline_tick(unsigned frame);
void PortBattleTimeline_UpdateHp(void);
void BattleCell_ApplyStep(int side,int step);
void Battle_ShuffleCellOrders(void);
void Battle_InitHpCells(int,int,int);
void Battle_BuildHitLists(void);
void func_ov002_023552d0(void);
void func_ov002_023549c8(void);
#ifdef PORT_BATTLE_TIMELINE_SOURCE
typedef PortBattleTimeline MenuState;
#define gMenuState port_battle_timeline
#define PORT_BATTLE_FIELD(field) ((u8*)&gMenuState+offsetof(MenuState,battle.field))
#endif
#endif
