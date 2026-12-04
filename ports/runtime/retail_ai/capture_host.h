#ifndef PORT_RETAIL_AI_CAPTURE_HOST_H
#define PORT_RETAIL_AI_CAPTURE_HOST_H
#include "capture_types.h"
#include "capture_view.h"
#include "task_runtime.h"
#include "unit_audio.h"
u8 *PortCapture_Obj(void);
Task *PortCapture_Root(void);
CapturePictureTask *PortCapture_Find(const TaskScriptCmd*);
int PortCapture_Jump(Task*,int);
SpriteAnim *PortCapture_CreateSprite(const void*,int,int);
void PortCapture_SetAnimation(void*,int);
void PortCapture_FreeSprite(void*);
int PortCapture_DrawSprite(SpriteAnim*,int,int);
void PortCapture_LoadEffectTexture(const char *image,const char *palette);
int PortCapture_DrawEffect(SpriteAnim *sprite,int x,int y);
int PortCapture_DrawMapSprite(SpriteAnim *sprite, int x, int y);
int PortCapture_RasterSceneSprite(u32 *, const SpriteAnim *, int, int, const u8 *, const u8 *);
void PortCapture_ChangeDir(const char*);
void PortCapture_Unpack(void*,const char*);
void PortCapture_ReadAt(void*,const char*,u32,u32);
void PortCapture_LoadPalette(const char*,int,int,int);
void PortCapture_Affine(int,int,int,int,int);
void PortCapture_Number(u16,u16,int);
void PortCapture_MenuPush(Task*);
void PortCapture_MenuPop(Task*);
void PortCapture_ResetCount(CaptureCountTask*);
void PortCapture_StartDown(CaptureCountTask*);
void PortCapture_CountSound(Task*);
void PortCapture_FreeDone(CaptureDoneTask*);
#endif
