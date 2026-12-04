#ifndef PORT_INTRO_ORIGINAL_BRIDGE_H
#define PORT_INTRO_ORIGINAL_BRIDGE_H
#include "namespace.h"
#include "types.h"
#include <stdint.h>
#include <stddef.h>
#include "game/math.h"
#include "sdk/fx.h"
extern unsigned RES_WALL_RACHEL_MAP, RES_WALL_RACHEL_PALETTE;
extern unsigned RES_WALL_JOHN_MAP, RES_WALL_JOHN_PALETTE;
extern unsigned RES_WALL_SASHA_MAP, RES_WALL_SASHA_PALETTE;
extern unsigned RES_WALL_BITTMANN_MAP, RES_WALL_BITTMANN_PALETTE;
extern unsigned RES_WALL_KOUZOU_MAP, RES_WALL_KOUZOU_PALETTE;
extern unsigned RES_WALL_ZIPO_MAP, RES_WALL_ZIPO_PALETTE;
extern unsigned RES_WALL_CHAKKA_MAP, RES_WALL_CHAKKA_PALETTE;
extern unsigned RES_WALL_CANDLE_MAP, RES_WALL_CANDLE_PALETTE;
#define Task Ov004Task
#include "state.h"
#include "game/Unk_02088d04.h"
#define data_027c0040 B_data_027c0040
#define data_027c0028 B_data_027c0028
#define data_027c01c0 B_data_027c01c0
#include "game/oam_cells.h"
typedef struct Unk_02080440 {int unused;} Unk_02080440;
#define TaskScriptCmd B_TaskScriptCmd
typedef struct TaskScriptCmd {u16 type;s16 arg;uintptr_t value;} TaskScriptCmd;
#define BG_TILE_HFLIP 0x400
#include "data_decls.h"
#undef TASK_LIST
#define TASK_LIST(n) ((void *)(uintptr_t)(n))
extern Unk_027c0280 *data_027c0280;
extern Unk_027c0288 data_027c0288;
extern Unk_02080440 *data_027c027c;
extern int data_027c0284;
extern Unk_ov004_022bf158 *data_ov004_022bf158;
extern void *data_ov004_022bf150,*data_ov004_022bf154;
extern u16 B_data_02177b08[4096],B_data_02178b08[4096],B_data_02179b08[4096],B_data_0217ab08[4096];
Task *Task_Create(const TaskScriptCmd *,void *);
void Task_Destroy();
void Task_ResumeScript();
void Screen_SetCurrent(void *);void Screen_SetCurrentGfx(void *);
void Screen_InitLayers(const GfxLayer *);void Screen_SetBgMode(int);
BOOL Screen_IsTextBg(int);BOOL Screen_IsAffineBg(int);
void Gfx_ClearLayerMap(int);void Gfx_RequestLayerCopy(int);void Palette_Flush(void);
void Mem_Copy32(const void *,void *,u32);void Mem_Zero32(u32,void *,u32);
void TileMap_AddToEntries(u16 *,u16,int);void Bg_FillRect(u16 *,int,int,int,int,int);
void Data_Unpack(const void *,void *);
void Sprite_Queue(int,int,int,void *,int,int);void func_0200270c(int,int,int,int,int);
Task *func_020fccd8(void *,int);Task *BrightnessFade_StartOutBlackScreen0(void *,int);
Task *PaletteFade_StartFromBlack();
void G3X_Reset(void);void G3X_SetClearColor();void G3i_LookAt_();void G3i_PerspectiveW_();void G3i_OrthoW_();void G3_RotY(int,int);
u64 OS_GetTick(void);
void *Ov004_GetResourceData();void Ov004_CopyResource();void Ov004_UnpackResource();
void Ov004_StartClock(Unk_ov004_022bf158 *);void Ov004_ResetClock(Unk_ov004_022bf158 *);void Ov004_UpdateElapsedFrames(Unk_ov004_022bf158 *);void Ov004_ApplyBgCharBase(void);
extern u32 B_REG_DISP3DCNT,B_REG_SWAP_BUFFERS,B_REG_VIEWPORT,B_REG_MTX_STORE;
enum {B_GXFIFO_MTX_MODE,B_GXFIFO_MTX_PUSH,B_GXFIFO_MTX_POP,B_GXFIFO_MTX_IDENTITY,B_GXFIFO_MTX_TRANS,B_GXFIFO_COLOR,B_GXFIFO_TEXCOORD,B_GXFIFO_VTX_16,B_GXFIFO_TEXIMAGE_PARAM,B_GXFIFO_PLTT_BASE,B_GXFIFO_BEGIN_VTXS,B_GXFIFO_END_VTXS,B_GXFIFO_NORMAL,B_GXFIFO_POLYGON_ATTR,B_GXFIFO_DIF_AMB,B_GXFIFO_SPE_EMI,B_GXFIFO_LIGHT_VECTOR,B_GXFIFO_LIGHT_COLOR,B_REG_MTX_PUSH=B_GXFIFO_MTX_PUSH,B_REG_MTX_POP=B_GXFIFO_MTX_POP,B_REG_MTX_SCALE=100};
int func_ov004_022ada10(void);
void B_GxWrite(int,u32);
#endif
