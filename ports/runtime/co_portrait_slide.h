#ifndef PORT_CO_PORTRAIT_SLIDE_H
#define PORT_CO_PORTRAIT_SLIDE_H
#include "game/player_info_task.h"
#include "game/math.h"
/* State/timing from PlayerInfo_SpriteTaskInit and PlayerInfo_SlideCoPortrait.
 * Native input ticks replace the original sprite task callback; drawing is pure. */
static void port_co_slide_init(PlayerInfoSpriteTask *t,unsigned button){
 t->slideStartX=0;t->slideX=0;t->coButton=button;t->prevCoButton=button;
 t->slideFrame=8;t->waitFrames=0;t->slidingIn=1;
}
static void port_co_slide_tick(PlayerInfoSpriteTask *t,unsigned button){
 if(t->coButton!=button){
  t->coButton=button;
  if(t->waitFrames==0){
   if(t->coButton==t->prevCoButton){if(!t->slidingIn){t->slideStartX=t->slideX;t->slideFrame=0;t->slidingIn=1;}}
   else if(t->slidingIn){t->slideStartX=t->slideX;t->slideFrame=0;t->slidingIn=0;}
  }
  t->waitFrames=0;
 }
 if(!t->slidingIn){t->slideX=t->slideStartX+Math_Ease(1,0,144,t->slideFrame,8);if(t->slideX>144)t->slideX=144;}
 else t->slideX=Math_Ease(4,t->slideStartX,0,t->slideFrame,8);
 if(t->slideFrame==8){
  if(!t->slidingIn){if(t->waitFrames<4)++t->waitFrames;else{t->prevCoButton=t->coButton;t->slideStartX=t->slideX;t->slidingIn=1;t->slideFrame=0;t->waitFrames=0;}}
 }else ++t->slideFrame;
}
#endif
