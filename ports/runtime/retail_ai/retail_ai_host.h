#ifndef PORT_RETAIL_AI_HOST_H
#define PORT_RETAIL_AI_HOST_H
#include "types.h"
#include "game/ai_unit_action.h"
#include "game/ai_build_state.h"
#include "game/ai_profile.h"
#include "game/ai_site.h"
#include "game/ai_site_group.h"
#include "game/unit_action.h"
#include "game/unit_show_task.h"
#include "game/map_header.h"

/* ROM aliases must share storage with their parent object on native hosts.
 * Separate arrays would silently desynchronise build-site state. */
#define data_0229e5bd ((u8 (*)[sizeof(AiSite)])((u8*)data_0229e5bc + 1))
#define data_0229e5be ((u8 (*)[sizeof(AiSite)])((u8*)data_0229e5bc + 2))
#define data_0229e5bf ((u8 (*)[sizeof(AiSite)])((u8*)data_0229e5bc + 3))
#define data_0229e5c0 ((s8 (*)[sizeof(AiSite)])((u8*)data_0229e5bc + 4))
#define data_0229e19e (&gUnitAction.target)
#define data_0229e1a4 (gUnitAction.packed)
extern u8 gAiTransportsSentToUnit[64];
extern u16 gAiEnemyHpByType[27],gAiOwnHpByType[27];
extern u32 gAiBuildScores[27];
BOOL (*PortRetailAi_PowerHook(u32 descriptor))(int);

typedef struct PortRetailAiPath {
 u8 x[UNIT_SHOW_PATH_LENGTH+1],y[UNIT_SHOW_PATH_LENGTH+1],steps[UNIT_SHOW_PATH_LENGTH];
 unsigned count;
} PortRetailAiPath;
int PortRetailAi_DecodePath(const UnitAction*,PortRetailAiPath*);

enum PortRetailAiTraceEvent {
 PORT_AI_TRACE_BEFORE_TICK=1,PORT_AI_TRACE_AFTER_TICK,
 PORT_AI_TRACE_ACTION_BEGIN,PORT_AI_TRACE_MOVE_DONE,PORT_AI_TRACE_ACTION_DONE,
 PORT_AI_TRACE_TURN_END
};
typedef struct PortRetailAiTrace {
 u32 version,event,frame,rng,player,day,state,actionStep,phase,roll,stepFlags,flags;
 u32 buildStep,buyStep,unit,x,y,type,hp,fuel,ammo;
 s32 funds;
 UnitAction action;
} PortRetailAiTrace;
typedef void (*PortRetailAiTraceSink)(const PortRetailAiTrace*,void*);
void PortRetailAi_SetTrace(PortRetailAiTraceSink,void*);
void PortRetailAi_Trace(unsigned event,const UnitAction *action);

/* Playback must consume the original packed path/RNG/fuel, rather than
 * searching for another path. WAIT means the action still owns its state. */
enum PortRetailAiPlayback { PORT_RETAIL_AI_WAIT=0, PORT_RETAIL_AI_DONE=1,
                           PORT_RETAIL_AI_FAILED=-1 };
typedef struct PortRetailAiServices {
 int (*busy)(void);
 int (*playAction)(const UnitAction *action, unsigned *resumeState);
 int (*endTurn)(void);
 void (*fault)(const char *message);
} PortRetailAiServices;
void PortRetailAi_ScrollToSite(int x,int y);
int PortRetailAi_ScrollPending(void);
void PortRetailAi_ResetPlayback(void);
int PortRetailAi_PlayAction(const UnitAction*,unsigned*);
int PortRetailAi_ActionSupported(unsigned action);
enum PortRetailAiMissing {
 PORT_AI_MISSING_SERVICE=1,PORT_AI_MISSING_CAPTURE=2,
 PORT_AI_MISSING_UNLOAD=4,PORT_AI_MISSING_DIVE=8,
 PORT_AI_MISSING_OBJECT=16,PORT_AI_MISSING_BLAST=32,
 PORT_AI_MISSING_OOZIUM=64
};
unsigned PortRetailAi_MissingFeatures(void);
const char *PortRetailAi_FirstMissingFeature(void);
int PortRetailAi_UseNativeServices(void);
int PortRetailAi_PrepareMap(void);
int PortRetailAi_BeginMap(void);
/* Binds shared planner storage to the active map at an idle boundary. */
int PortRetailAi_EnterFront(void);
int PortRetailAi_Bind(const PortRetailAiServices *services);
void PortRetailAi_Reset(void);
void PortRetailAi_Tick(void);
void PortRetailAi_LiveMapReset(void);
int PortRetailAi_CursorPosition(int *pixel_x,int *pixel_y,int *targeting);
#endif
