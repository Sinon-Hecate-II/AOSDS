#ifndef PORT_RETAIL_AI_SPRITE_TRANSPORT_H
#define PORT_RETAIL_AI_SPRITE_TRANSPORT_H
#include "game/sprite_anim.h"
void PortRetailAiSprite_Init(SpriteAnim*,const void*,u16,u8);
void PortRetailAiSprite_SetAnimation(SpriteAnim*,int);
int PortRetailAiSprite_Advance(SpriteAnim*);
#endif
