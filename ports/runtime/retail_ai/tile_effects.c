#include "tile_effects.h"
#include "camera_state.h"
#include "cutscene.h"
#include "game/player.h"
#include "game/terrain.h"
#include <string.h>
int PortTile_Brightness;s16 PortTile_ShakeX,PortTile_ShakeY;
extern TaskScriptCmd PortTile_gTileEffectTaskScript[],PortTile_gScreenShakeScript[],PortTile_data_02157480[],PortTile_data_02168f48[];
void PortTile_SetShake(Unk_02003f44*,int);
void Unit_Remove(int,int);void Unit_CountDestroyed(MapUnit*);void Map_RebuildUnitTiles(void);
void Task_ForEachByScript(void*,void(*)(Task*));
static int starting;
typedef struct DestructionEffect { int x, y, kind; } DestructionEffect;
static DestructionEffect destruction[MAP_UNIT_COUNT];
static unsigned destruction_start, destruction_count;
static void destroy_other(Task *t){if(((TileEffectTask*)t)->effect!=starting)Task_Destroy(t);}
void PortTile_Start(int x,int y,int effect,Task *parent){
 starting=effect;Task_ForEachByScript((void*)PortTile_gTileEffectTaskScript,destroy_other);
 TileEffectTask *t=(TileEffectTask*)Task_CreateChild(PortTile_gTileEffectTaskScript,parent?parent:PortCapture_Root());
 if(t){t->x=x;t->y=y;t->sprite=NULL;t->effect=effect;}
}
void Task_DestroyByScript(void *);
Task *Task_FindByScript(void *);
void PortTile_StopShake(void)
{
 Task_DestroyByScript((void *)PortTile_gScreenShakeScript);
 PortTile_ShakeX = PortTile_ShakeY = 0;
}
int PortTile_FlashOrTimedShakePending(void)
{
 Unk_02003f44 *shake = (Unk_02003f44 *)Task_FindByScript((void *)PortTile_gScreenShakeScript);
 return Task_FindByScript((void *)PortTile_data_02157480) != NULL || (shake && shake->unk_44 > 0);
}
void PortTile_Shake(int table,int frames,Task *parent){
 if(table<0 || table>3){port_task_fault("invalid tile shake");return;}
 Unk_02003f44 *t=(Unk_02003f44*)Task_Create(PortTile_gScreenShakeScript,parent?parent:PortCapture_Root());
 if(t){PortTile_SetShake(t,table);t->unk_44=frames;}
}
Task *PortTile_Flash(int in,int hold,int out,Task *parent){
 ScreenFlashTask *t=(ScreenFlashTask*)Task_Create(PortTile_data_02157480,parent?parent:PortCapture_Root());
 if(t){t->fadeInFrames=in;t->holdFrames=hold;t->fadeOutFrames=out;}return (Task*)t;
}
u16 PortTile_Event(SpriteAnim *s){u16 event=s->lastCommand;s->lastCommand=0;return event;}
void PortTile_Scroll(int x,int y){port_camera_scroll_tile(x,y,0);}
void PortTile_ScrollTask(TileEffectTask *t){PortTile_Scroll(t->x,t->y);}
void PortTile_WaitCamera(Task *t){if(!port_camera_busy())Task_ResumeScript(t);}
void PortTile_Remove(int slot){Unit_Remove(slot,1);}
void PortTile_Refresh(void){Map_RebuildUnitTiles();}
static int start_unit_destruction(unsigned slot,int credit){
 if(!slot || slot>=MAP_UNIT_COUNT || !MAP_STATE->units[slot].type || PortRetailAi_CaptureViewPending())return 0;
 if(!PortRetailAi_CaptureViewInit())return 0;
 MapUnit *unit=&MAP_STATE->units[slot];
 Task *t=Task_Create(PortTile_data_02168f48,PortCapture_Root());if(!t)return 0;t->unk_4c=unit;
 if(credit && MAP_STATE->players[MAP_STATE->currentPlayer].controller==PLAYER_CONTROLLER_HUMAN)Unit_CountDestroyed(unit);
 return 1;
}
/* Deletion uses the same retail destruction script without attacker credit. */
int PortTile_OoziumStart(unsigned slot){return start_unit_destruction(slot,1);}
int PortTile_DeleteStart(unsigned slot){return start_unit_destruction(slot,0);}
void PortTile_Reset(void)
{
 PortTile_Brightness = PortTile_ShakeX = PortTile_ShakeY = 0;
 destruction_start = destruction_count = 0;
}

int PortTile_DestructionPending(void)
{
 return destruction_count != 0;
}

void PortTile_StartNextDestruction(void)
{
 if (!destruction_count || port_cutscene_active()) return;
 DestructionEffect effect = destruction[destruction_start];
 destruction_start = (destruction_start + 1) % MAP_UNIT_COUNT;
 --destruction_count;
 PortTile_Start(effect.x,effect.y,effect.kind,NULL);
}
void PortTile_Compose(u32 *pixels){
 static u32 copy[256*192];
 if(PortTile_ShakeX || PortTile_ShakeY){memcpy(copy,pixels,sizeof(copy));for(int y=0;y<192;++y)for(int x=0;x<256;++x){int sx=x-PortTile_ShakeX,sy=y-PortTile_ShakeY;pixels[y*256+x]=sx>=0&&sx<256&&sy>=0&&sy<192?copy[sy*256+sx]:0xff000000;}}
 unsigned n=PortTile_Brightness>16?16:PortTile_Brightness>0?(unsigned)PortTile_Brightness:0;
 if(n)for(unsigned i=0;i<256*192;++i){u32 c=pixels[i];unsigned r=c>>16&255,g=c>>8&255,b=c&255;pixels[i]=0xff000000|((r+(255-r)*n/16)<<16)|((g+(255-g)*n/16)<<8)|(b+(255-b)*n/16);}
}

void PortTile_UnitDestroyedEffect(const MapUnit *unit)
{
 if (unit->flags & MAP_UNIT_CARRIED) return;
 unsigned slot = (unsigned)(unit - MAP_STATE->units);
 unsigned tile = MAP_TILE_INDEX(unit->x, unit->y);
 if ((MAP_STATE->unk_1c4->fog || MAP_STATE->unk_1c4->weather == WEATHER_RAIN) &&
     MAP_STATE->mapTiles->unitAt[tile] != slot) return;
 int effect = Ov000_gUnitStats[unit->type].unk_1d;
 if (effect == 24) {
  unsigned army = MAP_STATE->players[(slot >> 6) + 1].armyColour;
  effect = 30 + (army ? army : 1);
 }
 if (!PortRetailAi_CaptureViewInit()) return;
 /* Write-back removes the unit during the cutscene. Keep its tile and
  * effect now, and let the field renderer play them after the return. */
 if (!port_cutscene_active() && !PortRetailAi_CaptureViewPending()) {
  PortTile_Start(unit->x,unit->y,effect,NULL);
 } else if (destruction_count < MAP_UNIT_COUNT) {
  unsigned next = (destruction_start + destruction_count) % MAP_UNIT_COUNT;
  destruction[next] = (DestructionEffect){unit->x,unit->y,effect};
  ++destruction_count;
 }
}
