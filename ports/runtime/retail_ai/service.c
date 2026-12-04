/* Task transport for the source supply/repair callbacks. The gameplay and
 * popup counters live in generated original code, with typed host work areas. */
#include "retail_ai_host.h"
#include "service.h"
#include "task_runtime.h"
#include "camera_state.h"
#include "unit_audio.h"
#include "game/repair_task.h"
#include <string.h>
static PortRetailAiServicePresentation presentation;
static SupplySlot supply;
static RepairTask repair;
static ServiceCostPopupSlot popup;
static unsigned ready,action,done,popup_stage,popup_stopped;
static int failed;
static struct {s16 x,y;int cost,visible;} daily[128];
static unsigned daily_enabled,daily_head,daily_count;
void PortRetailAi_SupplyFlag(SupplySlot*);
void PortRetailAi_SupplyStep(SupplySlot*);
void PortRetailAi_RepairService(RepairTask*);
void PortRetailAi_PopupBegin(ServiceCostPopupSlot*);
void PortRetailAi_PopupCountDown(ServiceCostPopupSlot*);
extern s16 data_021684d8[];
int PortRetailAi_BindServicePresentation(const PortRetailAiServicePresentation* p){
 if(action || popup_stage || !p || !p->begin || !p->update || !p->end || !p->countingSound)return 0;
 presentation=*p;ready=1;return 1;
}
int PortRetailAi_ServicePresentationReady(void){return ready!=0;}
void PortRetailAi_ServiceCountingSound(int enabled){presentation.countingSound(enabled);}
void PortRetailAi_ServiceReset(void){
 if(popup_stage && ready){presentation.end();presentation.countingSound(0);}
 memset(&supply,0,sizeof(supply));memset(&repair,0,sizeof(repair));memset(&popup,0,sizeof(popup));
 action=done=popup_stage=popup_stopped=0;failed=0;daily_head=daily_count=0;
}
int PortRetailAi_ServicePopupPending(void){return popup_stage!=0;}
void PortRetailAi_ServiceMarkDone(void){done=1;}
void PortRetailAi_ServicePopupStopped(void){popup_stopped=1;}
void PortRetailAi_ServicePopupStart(s16* pos,int player,int cost,u32 charge,int variant,int visible){
 (void)player;
 if(!ready || popup_stage){failed=1;port_task_fault("retail AI service popup unavailable or overlapping");return;}
 memset(&popup,0,sizeof(popup));popup.tileX=pos[0];popup.tileY=pos[1];popup.cost=cost;
 popup.fundsAfter=MAP_STATE->players[MAP_STATE->currentPlayer].funds-cost;
 popup.chargeFunds=charge;popup.zoomVariant=(u8)variant;popup.visible=visible;
 popup_stage=1;popup_stopped=0;
}
int PortRetailAi_ServiceStart(unsigned code,unsigned direction){
 int x,y;unsigned slot;
 if(!ready || action || popup_stage || (code!=AI_ACTION_SUPPLY && code!=AI_ACTION_REPAIR))return 0;
 if(code==AI_ACTION_REPAIR){
  if(direction>=4)return 0;
  x=MAP_STATE->actingUnitDestX+data_021684d8[direction*2];
  y=MAP_STATE->actingUnitDestY+data_021684d8[direction*2+1];
  if(x<0 || y<0 || x>=MAP_STATE->unk_1c4->mapWidth || y>=MAP_STATE->unk_1c4->mapHeight)return 0;
  slot=MAP_STATE->mapTiles->unk_508[MAP_TILE_INDEX(x,y)];
  if(!slot || !MAP_STATE->units[slot].type)return 0;
  memset(&repair,0,sizeof(repair));repair.tileX=x;repair.tileY=y;repair.unit=&MAP_STATE->units[slot];
 }else{
  memset(&supply,0,sizeof(supply));supply.unk_20=1;
  PortRetailAi_SupplyFlag(&supply);
 }
 action=code;done=0;failed=0;return 1;
}
static int popup_tick(void){
 if(popup_stage==1){PortRetailAi_PopupBegin(&popup);popup_stage=2;}
 if(popup_stage==2){
  if(port_camera_busy())return 1;
  if(!presentation.begin(&popup))return -1;
  popup_stage=3;return 1;
 }
 if(popup_stage==3){
  if(!presentation.update(&popup))return -1;
  /* func_020cdcb0's callback clears only on the frame after zero. The
   * following SET_CALLBACK defers the first countdown until another frame. */
  if(popup.unk_35)--popup.unk_35;
  else popup_stage=4;
  return 1;
 }
 if(popup_stage==4){
  PortRetailAi_PopupCountDown(&popup);
  if(popup_stopped){popup_stage=0;return 0;}
  if(!presentation.update(&popup))return -1;
  return 1;
 }
 return 0;
}
int PortRetailAi_ServiceTick(void){
 int status;
 if(failed || !action)return PORT_RETAIL_AI_FAILED;
 if(popup_stage){
  status=popup_tick();
  if(status<0){failed=1;port_task_fault("retail AI service presentation failed");return PORT_RETAIL_AI_FAILED;}
  /* Script callback ordering: the next supply side is evaluated on the
   * next service tick, never reentrantly from popup completion. */
  return PORT_RETAIL_AI_WAIT;
 }
 if(action==AI_ACTION_SUPPLY){PortRetailAi_SupplyStep(&supply);}
 else if(!done){PortRetailAi_RepairService(&repair);done=1;}
 if(failed)return PORT_RETAIL_AI_FAILED;
 if(done && !popup_stage){action=0;return PORT_RETAIL_AI_DONE;}
 return PORT_RETAIL_AI_WAIT;
}
/* Generated countdown callback owns these two original boundaries. */
void PortRetailAi_ServicePopupClose(void){if(popup.visible)presentation.end();}

void PortRetailAi_DailyEnable(int value){daily_enabled=value!=0;daily_head=daily_count=0;}
void PortRetailAi_DailyQueue(int x,int y,int cost,int visible){
 if(!daily_enabled || !ready || cost<=0 || !visible)return;
 if(daily_count>=128){port_task_fault("daily service queue exhausted");return;}
 daily[daily_count].x=x;daily[daily_count].y=y;daily[daily_count].cost=cost;daily[daily_count++].visible=visible;
}
int PortRetailAi_DailyPending(void){return daily_enabled && daily_head<daily_count;}
int PortRetailAi_DailyTick(void){
 if(!PortRetailAi_DailyPending())return 0;
 if(action){port_task_fault("daily service overlaps unit action");return -1;}
 if(popup_stage){int result=popup_tick();if(result<0)return -1;if(!popup_stage && ++daily_head==daily_count)daily_head=daily_count=0;return 1;}
 s16 pos[2]={daily[daily_head].x,daily[daily_head].y};
 /* Gameplay/funds were applied by the native turn; present the original
  * countdown and zoom without charging a second time. */
 PortRetailAi_ServicePopupStart(pos,MAP_STATE->currentPlayer,daily[daily_head].cost,0,0,daily[daily_head].visible);return failed?-1:1;
}
