#ifndef PORT_BLAST_EFFECTS_H
#define PORT_BLAST_EFFECTS_H
#include "tile_effects.h"
typedef struct {u8 prefix[offsetof(Task,pad_2c)];int x,y;s16 damage;u16 spriteAttr;SpriteAnim *sprite;int pixelX,pixelY,effect;s16 fallY;} SiloMissileTask;
typedef struct {u8 prefix[offsetof(Task,pad_2c)];int tileX,tileY;s16 damage;u16 sprite;int pixelX,pixelY;s16 scrollY;} BlackBombBlastTask;
typedef struct {u8 prefix[offsetof(Task,pad_2c)];int tileX,tileY;u16 damage;s16 bombX,bombY;} BlackBombExplosionTask;
typedef struct {u8 prefix[offsetof(Task,pad_2c)];SpriteAnim *sprite;int x,y;} PortBlastSpriteTask;
typedef struct {u8 prefix[offsetof(Task,pad_2c)];int x,y;u16 damage,siloX,siloY;} PortSiloLaunchTask;
_Static_assert(sizeof(SiloMissileTask)<=sizeof(Task),"silo task capacity");
_Static_assert(sizeof(BlackBombBlastTask)<=sizeof(Task),"blast task capacity");
_Static_assert(sizeof(BlackBombExplosionTask)<=sizeof(Task),"explosion task capacity");
_Static_assert(sizeof(PortBlastSpriteTask)<=sizeof(Task),"sprite task capacity");
_Static_assert(sizeof(PortSiloLaunchTask)<=sizeof(Task),"launch task capacity");
int PortBlast_SatelliteSiloLaunch(int x, int y);
int PortBlast_SiloStart(int,int,int,int);
int PortBlast_PowerMissileStart(int x,int y);
int PortBlast_ScriptedMissileStart(int x,int y,int damage,Task *parent);
int PortBlast_ScriptedMissilePending(void);
void PortBlast_ScriptedFall(PortSiloLaunchTask *task);
int PortBlast_BombStart(int,int);
void PortBlast_ScrollSilo(PortSiloLaunchTask*);
void PortBlast_Launch(PortSiloLaunchTask*);
void PortBlast_ScrollTarget(PortSiloLaunchTask*);
void PortBlast_Fall(PortSiloLaunchTask*);
void PortBlast_ScrollBlast(BlackBombBlastTask*);
void PortBlast_SpriteFree(PortBlastSpriteTask*);
int PortBlast_SpritesPending(void);
void PortBlast_Dim(void);void PortBlast_Restore(void);
#endif
