/* Original AiShowAction_ShowCargoUnit order, transactions and UnitShowTask
 * callbacks. The two native actors are rendered by the shared map renderer. */
#include "cargo_view.h"
#include "camera_state.h"
#include "service.h"
#include "task_runtime.h"
#include "unit_audio.h"
#include "native_audio.h"
#include "game/unit_stats.h"
#include <string.h>
typedef struct CargoSprite {unsigned clock,skip;} CargoSprite;
typedef struct Cargo {UnitShowTask task;CargoSprite sprite;unsigned slot,visible;} Cargo;
static Cargo cargo[2];
static int active;
#ifdef AWDS_NATIVE
extern u16 port_direct_data_021658c8[4];
#define directions port_direct_data_021658c8
#else
static const u16 directions[]={
#include "data/main/data_021658c8.inc.c"
};
#endif
extern int data_022a6dd4;
extern s16 data_021684e8[];
void ActingUnit_UnloadCargo(int);
void UnitType_PlayUnloadSound(int);
void PortCargo_UnitShowTask_Update(UnitShowTask*);
BOOL PortCargo_UnitShowTask_CheckVisible(UnitShowTask*);
void PortCargo_UnitShowTask_SetPath(UnitShowTask*,const u8*);
void PortCargo_UnitShowTask_PlayStepSound(UnitShowTask*);
void PortCargo_ShowEntry_PlaySound(UnitShowTask*);
BOOL Unit_IsVisibleToActivePlayers(MapUnit*,s16,s16);
void PortCargo_SetAnimation(void *s,int frame){(void)frame;if(s)((CargoSprite*)s)->clock=0;}
void PortCargo_Destroy(UnitShowTask *t){t->taskScript=NULL;MAP_STATE->unk_0a=0;}
void PortCargo_Held(int x,int y){if(!PortRetailAi_HeldStart(x,y))port_task_fault("cargo blocked popup unavailable");}
int PortCargo_HeldPending(void){return PortRetailAi_HeldPending();}
int PortCargo_Stop(UnitShowTask *t){PortCargo_ShowEntry_PlaySound(t);t->state=UNIT_SHOW_STATE_IDLE;MAP_STATE->unk_0a=0;return 0;}
void PortCargo_FinishEntry(UnitShowTask *t){PortCargo_UnitShowTask_PlayStepSound(t);}
void PortCargo_Place(UnitShowTask *t){
 for(unsigned i=0;i<2;++i)if(t==&cargo[i].task){
  /* Spawn sets SKIP_DRAW for the main 3D sprite. Queue3d clears it but
   * still advances. Hidden sprites do not advance until placed. */
  cargo[i].visible=!cargo[i].sprite.skip;cargo[i].sprite.skip=0;++cargo[i].sprite.clock;
 }
}
s16 PortCargo_ScrollPending(const void *p){(void)p;return port_camera_busy()?0:-1;}
void PortCargo_Scroll(int x,int y){(void)port_camera_scroll_tile(x,y,0);}
void PortCargo_Busy(void){MAP_STATE->unk_0a=1;}
BOOL PortCargo_UnitVisible(MapUnit *u,int x,int y){return !u || Unit_IsVisibleToActivePlayers(u,(s16)x,(s16)y);}
/* The reserved sub-SE channel keeps cargo step sounds separate from music. */
void PortCargo_StopSound(int fade){port_audio_sub_stop((unsigned)fade);}
void PortRetailAi_CargoReset(void){
 PortRetailAi_HeldReset();memset(cargo,0,sizeof(cargo));if(active)MAP_STATE->unk_0a=0;active=0;
}
int PortRetailAi_CargoReady(void){return PortRetailAi_HeldReady();}
int PortRetailAi_CargoStart(const UnitAction *a){
 MapUnit *transport=MAP_STATE->actingUnit;
 if(active || !transport)return 0;
 /* Validate both before compaction: source displays slot 1, then slot 0. */
 for(unsigned i=0;i<2;++i){unsigned dir=i?a->unk_07:a->target,slot=transport->cargo[i];
  if(dir>5 || (dir && (!slot || slot>=MAP_UNIT_COUNT || (!MAP_STATE->units[slot].type || MAP_STATE->units[slot].type>=UNIT_TYPE_COUNT))))return 0;
  if(dir && dir<5){int x=MAP_STATE->actingUnitDestX+data_021684e8[(dir-1)*2],y=MAP_STATE->actingUnitDestY+data_021684e8[(dir-1)*2+1];if(x<0 || y<0 || x>=MAP_STATE->unk_1c4->mapWidth || y>=MAP_STATE->unk_1c4->mapHeight)return 0;}
 }
 memset(cargo,0,sizeof(cargo));active=1;
 for(unsigned n=2;n>0;--n){unsigned i=n-1,dir=i?a->unk_07:a->target,slot=transport->cargo[i];Cargo *c=&cargo[i];UnitShowTask *t=&c->task;u8 path[16];
  if(!dir)continue;
  c->slot=slot;t->taskScript=c;t->sprite=(ShowSprite*)&c->sprite;t->owner=(a->unitIndex>>6);t->entry=MAP_STATE->units[slot].type;t->x=MAP_STATE->actingUnitDestX*16;t->y=MAP_STATE->actingUnitDestY*16;t->frame=t->owner==0 || t->owner==2?1:0;t->state=UNIT_SHOW_STATE_IDLE;t->stepSize=(s16)port_unit_show_step(t->entry,MAP_STATE->visualMode);
  c->sprite.skip=1;if(PortCargo_UnitShowTask_CheckVisible(t))PortCargo_Place(t);
  memset(path,4,sizeof(path));path[0]=dir==5?10:directions[dir-1]&255;
  PortCargo_UnitShowTask_SetPath(t,path);
  if(dir!=5){data_022a6dd4=dir-1;ActingUnit_UnloadCargo(i);UnitType_PlayUnloadSound(t->entry);}
 }
 return 1;
}
int PortRetailAi_CargoPending(void){
 if(!active)return 0;
 if(PortRetailAi_HeldPending())return 1;
 for(unsigned i=0;i<2;++i)if(cargo[i].task.taskScript && cargo[i].task.state!=UNIT_SHOW_STATE_IDLE)return 1;
 return 0;
}
void PortRetailAi_CargoTick(void){
 if(!active)return;
 /* Creation order is slot 1 then 0; original Task_RunTree runs older first. */
 for(unsigned n=2;n>0;--n){Cargo *c=&cargo[n-1];c->visible=0;if(c->task.taskScript){PortCargo_UnitShowTask_Update(&c->task);}}
}
int PortRetailAi_CargoPose(unsigned i,unsigned *type,unsigned *owner,int *x,int *y,unsigned *direction,unsigned *clock){
 if(i>=2 || !active || !cargo[i].visible || !cargo[i].task.taskScript)return 0;
 UnitShowTask *t=&cargo[i].task;*type=t->entry;*owner=t->owner+1;*x=t->x;*y=t->y;*direction=t->frame;*clock=cargo[i].sprite.clock?cargo[i].sprite.clock-1:0;return 1;
}
