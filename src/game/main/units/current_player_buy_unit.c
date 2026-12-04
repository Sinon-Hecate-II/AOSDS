#include "types.h"
#include "game/player.h"
#include "game/Unk_02080440.h"

int Unit_GetValuePerHp(int playerIndex, int unitType);
void Player_SpendFunds(int playerIndex, int amount);
MapUnit* Unit_SpawnWaited(
    s16 x, s16 y, s16 unitType); /* Unit_Create, then marks the unit waited */

extern u32 data_02290a94
    []; /* in gPlayRecords (+0x37c); [50 + unit type]: units bought by human players */

#define MAP_STATE (data_027c027c->unk_48[data_027c0284])

#define BOUGHT_STAT_MAX 999999
#if defined(AWDS_NATIVE)
#include "game/play_records.h"
#define BOUGHT_COUNT(type) gPlayRecords.unitsBought[type]
#else
#define BOUGHT_COUNT(type) data_02290a94[type + 50]
#endif

/* The current player buys a unit of unitType at (x, y): NULL when the
 * player cannot pay or the unit cannot be made. Humans' purchases count in
 * the play records, up to 999999 per unit type. */
MapUnit* CurrentPlayer_BuyUnit(int x, int y, int unitType) {
  u32 cost;
  MapUnit* unit;

  cost = Unit_GetValuePerHp(MAP_STATE->currentPlayer, unitType) * 10;
  if ((u32)MAP_STATE->players[MAP_STATE->currentPlayer].funds < cost) {
    return NULL;
  }
  unit = Unit_SpawnWaited(x, y, unitType);
  if (unit == NULL) {
    return NULL;
  }
  Player_SpendFunds(MAP_STATE->currentPlayer, cost);
  if (MAP_STATE->players[MAP_STATE->currentPlayer].controller ==
      PLAYER_CONTROLLER_HUMAN) {
    if (BOUGHT_COUNT(unitType) < BOUGHT_STAT_MAX) {
      BOUGHT_COUNT(unitType)++;
    }
  }
  return unit;
}
