/* Original weather rules, with immediate application in place of DS tasks. */
#include "task_runtime.h"
#include "weather_state.h"
#include "game/Unk_02080440.h"
#include "game/weather.h"
void Weather_ResetChances(void);
void SetMapWeather(int);
int Weather_PickNext(void);
void Weather_SetDays(int);
void Weather_SetDaysIfChanged(int);
int Weather_ResolvePowerSnow(int);
void port_weather_reset(void){Weather_ResetChances();}
void port_weather_configure(unsigned setting){
 if(setting>4){port_task_fault("invalid native weather setting");return;}
 SetMapWeather(setting==4?WEATHER_CLEAR:(int)setting);
 MAP_STATE->unk_1c4->randomWeather=setting==4;
 port_weather_reset();
}
/* The retail end-turn handler picks while the outgoing player is current.
 * This matters: Weather_TickDays charges that player's completed action phase. */
void port_weather_prepare_next(void){MAP_STATE->unk_1c4->nextWeather=Weather_PickNext();}
/* Fixed Clear has no Sand transition. Random weather may roll it, and
 * the CO powers can temporarily introduce Snow or Rain in fixed matches. */
void port_weather_restore_versus(void)
{
 Unk_02080440_1c4 *rules=MAP_STATE->unk_1c4;
 if (MAP_STATE->gameMode!=GAME_MODE_VERSUS || rules->randomWeather ||
     rules->defaultWeather!=WEATHER_CLEAR) return;
 if (rules->weather!=WEATHER_SAND && rules->nextWeather!=WEATHER_SAND) return;

 port_diagnostic("Versus weather: discarded Sand under fixed Clear (current %u, queued %u)",
                 (unsigned)rules->weather,(unsigned)rules->nextWeather);
 if (rules->weather==WEATHER_SAND) rules->weather=WEATHER_CLEAR;
 if (rules->nextWeather==WEATHER_SAND) rules->nextWeather=rules->weather;
}

void port_weather_apply_next(void)
{
 port_weather_restore_versus();
 Unk_02080440_1c4 *rules=MAP_STATE->unk_1c4;
 int next=rules->nextWeather;
 Weather_SetDaysIfChanged(next);
 rules->weather=next;
}
void port_weather_power(int weather){
 Weather_SetDays(weather);
 MAP_STATE->unk_1c4->weather=Weather_ResolvePowerSnow(weather);
 MAP_STATE->unk_1c4->nextWeather=MAP_STATE->unk_1c4->weather;
}

/* Retail Weather_Change starts a DS task to apply its weather. The native
 * renderer reads the map rules each frame, so apply the same state here. */
void Weather_Change(int weather)
{
 SetMapWeather(weather);
 Weather_SetDays(weather);
 MAP_STATE->unk_1c4->weather = Weather_ResolvePowerSnow(weather);
}
