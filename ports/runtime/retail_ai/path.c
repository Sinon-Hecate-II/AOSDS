/* Decode the path the original AI recorded. Never flood/replan or roll RNG. */
#include "retail_ai_host.h"
#include "game/Unk_02080440.h"
#include "game/move_path.h"
#include <stddef.h>
#include <string.h>
void UnpackNibblePairs(const u8*,u8*);
int PortRetailAi_DecodePath(const UnitAction *action,PortRetailAiPath *path){
 int x,y;unsigned i;
 if(!action || !path || !MAP_STATE || !MAP_STATE->unk_1c4)return 0;
 x=action->fromX;y=action->fromY;
 if(x>=MAP_STATE->unk_1c4->mapWidth || y>=MAP_STATE->unk_1c4->mapHeight)return 0;
 /* Retail Step1 unpacks only 12 bytes, then UnitShowTask_SetPath copies
  * UNIT_SHOW_PATH_LENGTH (16). The remaining commands are the original
  * shared work-buffer tail, including an END just beyond a 12-step path.
  * Access through the entire state object's byte representation, not a
  * read beyond the declared 12-element subarray. Never synthesize a tail. */
 _Static_assert(offsetof(Unk_02080440_48,pad_17c)==offsetof(Unk_02080440_48,pathSteps)+12,"retail path tail is not contiguous");
 _Static_assert(offsetof(Unk_02080440_48,pathSteps)+UNIT_SHOW_PATH_LENGTH<=sizeof(Unk_02080440_48),"retail path work area exceeds state");
 UnpackNibblePairs(action->packed,MAP_STATE->pathSteps);
 memcpy(path->steps,(const u8*)MAP_STATE+offsetof(Unk_02080440_48,pathSteps),UNIT_SHOW_PATH_LENGTH);
 path->count=1;path->x[0]=(u8)x;path->y[0]=(u8)y;
 for(i=0;i<UNIT_SHOW_PATH_LENGTH;++i){
  unsigned step=path->steps[i];
  if(step==PATH_STEP_END || step==255)return x==action->x && y==action->y;
  switch(step){
   case PATH_STEP_LEFT:--x;break;case PATH_STEP_RIGHT:++x;break;
   case PATH_STEP_DOWN:++y;break;case PATH_STEP_UP:--y;break;
   default:return 0;
  }
  if(x<0 || y<0 || x>=MAP_STATE->unk_1c4->mapWidth || y>=MAP_STATE->unk_1c4->mapHeight)return 0;
  path->x[path->count]=(u8)x;path->y[path->count]=(u8)y;++path->count;
 }
 return 0; /* no terminator in the original unit-show command window */
}
