/* Original ov002 sound tables, shared by native map/cutscene event adapters. */
#include "task_runtime.h"
#include "unit_audio.h"
#include "native_audio.h"
#include "game/unit_stats.h"
#include "game/co_data.h"
#include "game/visual_mode.h"
#include "native_battle_art.h"

/* UnitShowEntry_GetStepSize: original table, doubled outside Visual A. */
unsigned port_unit_show_step(unsigned type,unsigned visual){
 if(type>=UNIT_TYPE_COUNT || port_unit_map_steps[type]<=0)return 0;
 return (unsigned)port_unit_map_steps[type]*(visual==VISUAL_A?1u:2u);
}
void port_unit_audio_effect(u32 id){void Sound_PlaySe(u32);if(id!=0xffff)Sound_PlaySe(id);}
u32 port_unit_audio_sound(unsigned type,unsigned event){return type<UNIT_TYPE_COUNT && event<6?port_unit_sounds[type][event]:0xffff;}
static u32 step_sound=0xffff;static unsigned cue_frame,cue_index;
void port_unit_audio_tick(void){if(step_sound==0xffff)return;if(++cue_frame==port_unit_cue_lengths[cue_index]){port_unit_audio_effect(step_sound);cue_frame=0;if(!port_unit_cue_lengths[++cue_index])cue_index=0;}}
void port_unit_audio_stop(void){step_sound=0xffff;port_audio_loop(0xffffffff);}
void port_unit_audio_battle_move(MapUnit *unit){
 unsigned id,group;
 port_unit_audio_stop();
 if(!unit || !unit->type || unit->type>=UNIT_TYPE_COUNT)return;
 id=port_unit_audio_sound(unit->type,0);group=Ov000_gUnitStats[unit->type].moveGroup;
 /* Footstep terrain variants are the same indices used by BattleFootstepTask. */
 if(group==MOVE_GROUP_FOOT){unsigned t=MAP_TILE_TERRAIN(MAP_STATE->mapTiles->tiles[MAP_STATE->mapTiles->rowStart[unit->y]+unit->x]),n=0;
  if(t==TERRAIN_MOUNTAIN)n=5;else if(t==TERRAIN_WOOD)n=2;else if(t==TERRAIN_RIVER||t==TERRAIN_SEA||t==TERRAIN_SHOAL)n=6;else if(t==TERRAIN_ROAD||t==TERRAIN_CITY||t==TERRAIN_HQ||t==TERRAIN_AIRPORT||t==TERRAIN_PORT||t==TERRAIN_BRIDGE||t==TERRAIN_BASE||t==TERRAIN_SILO||t==TERRAIN_SILO_USED||t==TERRAIN_LAB||t==TERRAIN_COM_TOWER)n=1;
  id=((unit->type==UNIT_INFANTRY?3:4)<<16)|n;
 }
 if(group==MOVE_GROUP_FOOT){step_sound=id;cue_frame=cue_index=0;}else if(id!=0xffff)port_audio_loop(id);
}

u32 port_unit_audio_map_sound(unsigned type,unsigned flags,unsigned terrain,unsigned tileset){
 if(type>=UNIT_TYPE_COUNT)return 0;
 if(type==UNIT_SUB && (flags&MAP_UNIT_DIVED))return 118;
 if(type!=UNIT_INFANTRY && type!=UNIT_MECH)return port_unit_map_sounds[type];
 switch(terrain){
 case TERRAIN_MOUNTAIN:return 91;case TERRAIN_WOOD:return 88;case TERRAIN_SHOAL:return 95;case TERRAIN_ROAD:return 93;
 case TERRAIN_PLAIN:return tileset==1?90:tileset==2?95:tileset==3?94:89;
 case TERRAIN_CITY:case TERRAIN_HQ:case TERRAIN_AIRPORT:case TERRAIN_PORT:case TERRAIN_BRIDGE:case TERRAIN_BASE:return 89;
 case TERRAIN_RIVER:case TERRAIN_SEA:case TERRAIN_REEF:return 92;
 default:return 0;
 }
}
void port_unit_audio_map_step(MapUnit *unit,unsigned x,unsigned y){
 unsigned id;if(!unit || (unit->type!=UNIT_INFANTRY && unit->type!=UNIT_MECH))return;
 id=port_unit_audio_map_sound(unit->type,unit->flags,MAP_TILE_TERRAIN(MAP_STATE->mapTiles->tiles[MAP_STATE->mapTiles->rowStart[y]+x]),MAP_STATE->unk_1c4->tileset&127);if(id)port_unit_audio_effect(id);
}
void port_unit_audio_move(MapUnit *unit){
 unsigned id;port_unit_audio_stop();if(!unit || !unit->type || unit->type>=UNIT_TYPE_COUNT)return;
 if(unit->type==UNIT_INFANTRY || unit->type==UNIT_MECH){port_unit_audio_map_step(unit,unit->x,unit->y);return;}
 id=port_unit_audio_map_sound(unit->type,unit->flags,0,0);if(id)port_audio_loop(id);
}
