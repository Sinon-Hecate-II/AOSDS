#include "retail_ai_host.h"
#include "service.h"
#include "dive_view.h"
#include "capture_view.h"
#include "cargo_view.h"
#include "task_runtime.h"
#include "battle_actions.h"
#include "battle_menu.h"
#include "move_route.h"
#include "camera_state.h"
#include "cutscene.h"
#include "power_state.h"
#include "match_state.h"
#include "turn_state.h"
#include "two_front.h"
#include "campaign_battle.h"
static int busy(void){
 return MAP_STATE->menuDepth || MAP_STATE->unk_0a || port_cutscene_active() || port_power_present_active() ||
        port_battle_motion_active() || port_menu_active() ||
        port_camera_busy() || port_match_finished();
}
extern u32 gLinkPlay;
void func_020ddb38(void);
static int end_turn(void){
 if(!port_turn_can_end_ai())return 0;
 /* Original weather RNG, packet snapshot, cursor save, state and refresh. */
 func_020ddb38();
 return port_turn_end_ai();
}
/* These are incomplete source transports, not optional cosmetic settings.
 * Clear a bit only when its real native implementation and completion path
 * exist. A caller cannot declare support through an unchecked capability mask. */
unsigned PortRetailAi_MissingFeatures(void){
 unsigned missing=0;
 if(!PortRetailAi_CargoReady())missing|=PORT_AI_MISSING_UNLOAD;
 if(!PortRetailAi_CaptureViewReady())missing|=PORT_AI_MISSING_CAPTURE|PORT_AI_MISSING_OOZIUM|PORT_AI_MISSING_BLAST|PORT_AI_MISSING_OBJECT;
 if(!PortRetailAi_DiveViewReady())missing|=PORT_AI_MISSING_DIVE;
 if(!PortRetailAi_ServicePresentationReady())missing|=PORT_AI_MISSING_SERVICE;
 return missing;
}
const char *PortRetailAi_FirstMissingFeature(void){
 unsigned m=PortRetailAi_MissingFeatures();
 if(m&PORT_AI_MISSING_SERVICE)return "retail AI: service popup renderer is missing";
 if(m&PORT_AI_MISSING_CAPTURE)return "retail AI: capture presentation/completion is missing";
 if(m&PORT_AI_MISSING_UNLOAD)return "retail AI: cargo presentation/completion is missing";
 if(m&PORT_AI_MISSING_DIVE)return "retail AI: dive/emerge effects are missing";
 if(m&PORT_AI_MISSING_OBJECT)return "retail AI: object hit effects are missing";
 if(m&PORT_AI_MISSING_BLAST)return "retail AI: silo/Black Bomb effects are missing";
 if(m&PORT_AI_MISSING_OOZIUM)return "retail AI: Oozium destruction effects are missing";
 return 0;
}
int PortRetailAi_UseNativeServices(void){
 static const unsigned required[]={2,3,4,5,6,7,8,10,11,12,15,16,17,18,22,23,24,25};
 PortRetailAiServices services={busy,PortRetailAi_PlayAction,end_turn,port_task_fault};
 if(gLinkPlay || PortRetailAi_MissingFeatures())return 0;
 if (MAP_STATE->secondMapId || MAP_STATE->twoMaps) {
  if (!port_two_front_active() ||
      (MAP_STATE->gameMode != GAME_MODE_VERSUS && MAP_STATE->gameMode != GAME_MODE_WAR_ROOM && !port_campaign_linked()) ||
      !PortRetailAi_ActionSupported(26) || !PortRetailAi_ActionSupported(27)) {
   return 0;
  }
 }
 for(unsigned i=0;i<sizeof(required)/sizeof(*required);++i)
  if(!PortRetailAi_ActionSupported(required[i]))return 0;
 return PortRetailAi_Bind(&services);
}
