#ifndef PORT_COMBAT_ARENA_H
#define PORT_COMBAT_ARENA_H
#include "combat_mode_setup.h"
#define CM_ARENA_UNITS 16
#define CM_ARENA_SHOTS 80
#define CM_ARENA_ITEMS 4
#define CM_ARENA_STRIKES 32
#define CM_ARENA_SPAWNS 31
#define CM_ARENA_PACK_SIZE (8+6*23+6*20+32+6*(5+31*6))
enum CmArenaPhase { CM_ARENA_PLACE, CM_ARENA_PLAY, CM_ARENA_WIN, CM_ARENA_LOSE };
enum CmArenaInput { CM_ARENA_LEFT=1, CM_ARENA_RIGHT=2, CM_ARENA_UP=4, CM_ARENA_DOWN=8, CM_ARENA_FIRE=16, CM_ARENA_FIRE_PRESS=32, CM_ARENA_POWER=64 };
typedef struct CmArenaSpawn { uint8_t kind,x,y,flags,wake,group; } CmArenaSpawn;
typedef struct CmArenaRules { uint8_t speed[6][23], stats[6][20], minutes, initial, enemy_co, count, aim_mode; uint16_t power_limit[8], power_duration[8]; CmArenaSpawn spawns[CM_ARENA_SPAWNS]; } CmArenaRules;
typedef struct CmArenaUnit { int x,y; uint8_t kind,hp,team,facing,walk,cooldown,heal,awake,wake,group,ai_timer,shot_wait,shot_count,claim_lock,spawn_index; uint16_t claim,last_tile,safe; } CmArenaUnit;
typedef struct CmArenaShot { int x,y,vx,vy; uint8_t life,kind,team; } CmArenaShot;
typedef struct CmArenaPower { uint16_t charge,timer,slow; uint8_t co,scatter_count,scatter_step; } CmArenaPower;
typedef struct CmArenaItem { int x,y; uint16_t timer; uint8_t kind; } CmArenaItem;
typedef struct CmArenaStrike { int x,y; uint8_t timer,team; } CmArenaStrike;
typedef struct CmArena { CmArenaPower power[2]; CmArenaItem items[CM_ARENA_ITEMS]; CmArenaStrike strikes[CM_ARENA_STRIKES]; unsigned drop_count,pickup_count; PortCombatMap map; CmArenaRules rules; uint8_t terrain[1024]; CmArenaUnit units[CM_ARENA_UNITS]; CmArenaShot shots[CM_ARENA_SHOTS]; uint8_t roster[PORT_CM_UNIT_COUNT], roster_count, selected, used[PORT_CM_UNIT_COUNT], enemy_status[CM_ARENA_SPAWNS], hqx,hqy,spawn_next, phase, difficulty, wake_groups; unsigned frames, rng, enemy_dead; } CmArena;
int cm_arena_rules_decode(CmArenaRules *,const uint8_t *,size_t,unsigned);
int cm_arena_init(CmArena *,const PortCombatMap *,const uint8_t *,const CmArenaRules *,const PortCombatSetup *);
int cm_arena_place(CmArena *);
int cm_arena_select(CmArena *,enum PortCombatDirection);
unsigned cm_arena_gauge_cells(unsigned limit);
unsigned cm_arena_gauge_fill(unsigned limit,unsigned charge,unsigned cell);
unsigned cm_arena_gauge_bob(unsigned frame,unsigned cell);
void cm_arena_step(CmArena *,unsigned);
int cm_arena_path_direction(const CmArena *,const CmArenaUnit *,const CmArenaUnit *);
int cm_arena_power_ready(const CmArena *,unsigned);
int cm_arena_activate_power(CmArena *,unsigned);
void cm_arena_add_charge(CmArena *,unsigned,unsigned);
int cm_arena_spawn_item(CmArena *,int,int);
void cm_arena_aim(CmArena *,int,int);
#endif
