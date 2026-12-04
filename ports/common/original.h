#ifndef PORT_ORIGINAL_H
#define PORT_ORIGINAL_H
#include "game/keypad.h"
#include "game/rng.h"
/* These functions currently have no declarations in their topic headers. */
void Keypad_UpdateState(Keypad *keypad, u16 keys);
void Rng_SetState(u32 state);
u32 Rng_Next(void);
u32 Rng_NextMixed(void);
s32 Rng_Range(s32 min, s32 max);
int Rng_RollTier(u32 limit1, u32 limit2, u32 limit3);
void PackNibblePairs(const u8 *values, u8 *out);
void UnpackNibblePairs(const u8 *packed, u8 *values);
int Score_ToRank(int value);
int Score_ToRank_020e5428(int value);
int ExperienceToRank(int exp);
#endif
