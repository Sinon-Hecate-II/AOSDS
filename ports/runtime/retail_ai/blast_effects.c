#include "blast_effects.h"
#include "native_audio.h"
#include "game/player.h"
#include "game/play_records.h"
extern TaskScriptCmd PortBlast_data_02169344[],PortBlast_data_02168f90[],PortBlast_data_02158838[],PortBlast_data_0216928c[];
void PortBlast_SiloMissile_Launch(int,int,Task*);
void PortBlast_SiloMissileFall_Start(int,int,int,int,Task*);
Task *Task_FindByScript(void*);
void PortBlast_ScrollSilo(PortSiloLaunchTask *t){PortTile_Scroll(t->siloX,t->siloY);}
void PortBlast_Launch(PortSiloLaunchTask *t){PortBlast_SiloMissile_Launch(t->siloX,t->siloY,(Task*)t);}
void PortBlast_ScrollTarget(PortSiloLaunchTask *t){PortTile_Scroll(t->x,t->y);}
void PortBlast_Fall(PortSiloLaunchTask *t){PortBlast_SiloMissileFall_Start(t->x,t->y,t->damage,0,(Task*)t);}
void PortBlast_ScrollBlast(BlackBombBlastTask *t){PortTile_Scroll(t->tileX,t->tileY);}
void PortBlast_SpriteFree(PortBlastSpriteTask *t){PortCapture_FreeSprite(t->sprite);}
int PortBlast_SpritesPending(void){return Task_FindByScript((void*)PortBlast_data_02158838)!=NULL;}
void PortBlast_Dim(void){port_audio_music_fade(127,80,40);}
void PortBlast_Restore(void){port_audio_music_fade(-1,127,40);}
int PortBlast_SatelliteSiloLaunch(int x, int y)
{
 if (PortRetailAi_CaptureViewPending() || !PortRetailAi_CaptureViewInit()) return 0;
 PortBlast_SiloMissile_Launch(x,y,PortCapture_Root());
 return 1;
}

int PortBlast_SiloStart(int x,int y,int tx,int ty){
 if(PortRetailAi_CaptureViewPending() || !PortRetailAi_CaptureViewInit())return 0;
 if(MAP_STATE->players[MAP_STATE->currentPlayer].controller==PLAYER_CONTROLLER_HUMAN && gPlayRecords.silosLaunched<999999)++gPlayRecords.silosLaunched;
 PortSiloLaunchTask *t=(PortSiloLaunchTask*)Task_CreateChild(PortBlast_data_02169344,PortCapture_Root());
 if(!t)return 0;t->x=tx;t->y=ty;t->siloX=x;t->siloY=y;t->damage=30;return 1;
}
int PortBlast_BombStart(int x,int y){
 if(PortRetailAi_CaptureViewPending() || !PortRetailAi_CaptureViewInit())return 0;
 BlackBombExplosionTask *t=(BlackBombExplosionTask*)Task_CreateChild(PortBlast_data_02168f90,PortCapture_Root());
 if(!t)return 0;t->tileX=t->bombX=x;t->tileY=t->bombY=y;t->damage=50;return 1;
}

void PortBlast_ScriptedFall(PortSiloLaunchTask *task)
{
 /* func_020eee1c sets effect bit 0, protecting Black Hole units. */
 PortBlast_SiloMissileFall_Start(task->x,task->y,task->damage,1,(Task*)task);
}

int PortBlast_ScriptedMissileStart(int x,int y,int damage,Task *parent)
{
 if(!PortRetailAi_CaptureViewInit())return 0;
 PortSiloLaunchTask *task = (PortSiloLaunchTask*)Task_CreateChild(
     PortBlast_data_0216928c,parent ? parent : PortCapture_Root());
 if(!task)return 0;
 task->x=x;
 task->y=y;
 task->damage=damage;
 return 1;
}

int PortBlast_ScriptedMissilePending(void)
{
 return Task_FindByScript((void*)PortBlast_data_0216928c)!=NULL;
}


int PortBlast_PowerMissileStart(int x,int y)
{
 if (!PortRetailAi_CaptureViewInit()) return 0;
 PortBlast_SiloMissileFall_Start(x,y,0,0,PortCapture_Root());
 return 1;
}
