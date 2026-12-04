#ifndef PORT_TILE_EFFECTS_H
#define PORT_TILE_EFFECTS_H
#include "capture_host.h"
#include "game/math.h"
#include "game/unit_stats.h"
#include <stddef.h>
typedef struct PortTileTask {u8 prefix[offsetof(Task,pad_2c)];int x,y;SpriteAnim *sprite;union {int kind;int effect;};} TileEffectTask;
typedef TileEffectTask MapSpriteTask;
typedef struct PortTileFlash {u8 prefix[offsetof(Task,pad_2c)];int fadeInFrame,holdFrame,fadeOutFrame;s16 fadeInFrames,holdFrames,fadeOutFrames;} ScreenFlashTask;
typedef struct PortTileShake {u8 prefix[offsetof(Task,pad_2c)];s16 unk_44;const s16 *unk_4c;u32 unk_54,unk_58;} Unk_02003f44;
_Static_assert(sizeof(TileEffectTask)<=sizeof(Task),"tile work capacity");
_Static_assert(sizeof(ScreenFlashTask)<=sizeof(Task),"flash work capacity");
_Static_assert(sizeof(Unk_02003f44)<=sizeof(Task),"shake work capacity");
extern int PortTile_Brightness;extern s16 PortTile_ShakeX,PortTile_ShakeY;
void Task_ResumeScript(Task*);
void PortTile_SpriteAnim_LoadAffineParams(SpriteAnim*);
void PortTile_Start(int,int,int,Task*);
void PortTile_StopShake(void);
int PortTile_FlashOrTimedShakePending(void);
void PortTile_Shake(int,int,Task*);
Task *PortTile_Flash(int,int,int,Task*);
u16 PortTile_Event(SpriteAnim*);
void PortTile_Scroll(int,int);void PortTile_ScrollTask(TileEffectTask*);void PortTile_WaitCamera(Task*);
void PortTile_Remove(int);void PortTile_Refresh(void);
void PortTile_Compose(u32*);void PortTile_Reset(void);
int PortTile_OoziumStart(unsigned);
int PortTile_DeleteStart(unsigned);
int PortTile_DestructionPending(void);
void PortTile_StartNextDestruction(void);
void PortTile_UnitDestroyedEffect(const MapUnit *unit);
#endif
