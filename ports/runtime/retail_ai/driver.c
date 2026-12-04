/* Original state machine with an explicit asynchronous native playback boundary.
 * Selected by default for native Normal Battle; legacy is a separate build option. */
#include "retail_ai_host.h"
#include "game/Unk_02080440.h"
#include "game/ai/ai_turn_state.h"
#include "game/ai/ai_show_action.h"
#include "game/ai/ai_turn_run.h"
#include <string.h>
#include "camera_state.h"
#include "game/unit_target_entry.h"
extern int data_022a6dd4;
static PortRetailAiServices services;
static Unk_02080440_48 *planner_owner;
static int bound;
static int failed;

static void fail(const char *message) {
  failed = 1;
  port_camera_ai_control(0);
  if (services.fault) {
    services.fault(message);
  }
}

int PortRetailAi_Bind(const PortRetailAiServices *input) {
  if (!input || !input->busy || !input->playAction || !input->endTurn || !input->fault) {
    return 0;
  }
  services = *input;
  bound = 1;
  failed = 0;
  return 1;
}

/* These work areas belong to one action phase at a time. No queue cursor,
 * target pointer or action packet may survive a change of battlefield. */
static void reset_planner(void) {
  memset(&data_0229e178, 0, sizeof(data_0229e178));
  memset(&data_0229e184, 0, sizeof(data_0229e184));
  memset(&data_0229e2e4, 0, sizeof(data_0229e2e4));
  memset(&gUnitAction, 0, sizeof(gUnitAction));
  memset(gAiQueue, 0, sizeof(gAiQueue));
  memset(gAiQueueSortKeys, 0, AI_QUEUE_SIZE);
  memset(gAiTransportsSentToUnit, 0, 0x40);
  memset(gAiBuildScores, 0, 27 * sizeof(u32));
  memset(gAiSiteGroups, 0, MAP_SITE_COUNT * sizeof(AiSiteGroup));
  memset(data_0229e5bc, 0, MAP_SITE_COUNT * sizeof(AiSite));
  memset(gAiEnemyHpByType, 0, 27 * sizeof(u16));
  memset(gAiOwnHpByType, 0, 27 * sizeof(u16));
  gAiQueueCursor = gAiQueue;
  gAiQueueRoutine = 0;
  gAiActiveUnitProfile = 0;
  memset(data_022a6dd8, 0, sizeof(data_022a6dd8));
  data_022a6dd4 = 0;
}

void PortRetailAi_Reset(void) {
  port_camera_ai_control(0);
  PortRetailAi_ResetPlayback();
  reset_planner();
  failed = 0;
  planner_owner = NULL;
}

int PortRetailAi_EnterFront(void) {
  if (!bound || failed) {
    return 0;
  }
  if (planner_owner == MAP_STATE) {
    return planner_owner != NULL;
  }
  if (gUnitAction.pending) {
    fail("retail AI front changed during action playback");
    return 0;
  }

  reset_planner();
  planner_owner = NULL;
  /* A handoff can follow daily repair on the incoming map. Preserve its
   * presentation state while preparing the site's map-local buffers. */
  if (!PortRetailAi_PrepareMap()) {
    fail("retail AI map preparation failed");
    return 0;
  }
  planner_owner = MAP_STATE;
  return 1;
}

int PortRetailAi_BeginMap(void) {
  if (!bound) {
    return 0;
  }
  PortRetailAi_Reset();
  return PortRetailAi_EnterFront();
}

void AiTurn_ShowAction(void) {
  unsigned next = AI_STATE_RUN_QUEUE;
  int result = services.playAction(&gUnitAction, &next);
  if (result == PORT_RETAIL_AI_WAIT) {
    return;
  }
  if (result != PORT_RETAIL_AI_DONE) {
    fail("retail AI action playback failed");
    return;
  }
  if (next > 6) {
    fail("retail AI playback returned invalid state");
    return;
  }
  gUnitAction.pending = 0;
  gAiTurnState->actionStep = 0;
  gAiTurnState->state = next;
}

void AiTurn_Restart(void) {
  /* The native end-turn service owns weather, RNG and the front handoff. */
  PortRetailAi_Trace(PORT_AI_TRACE_TURN_END, NULL);
  if (!services.endTurn()) {
    fail("retail AI end-turn service failed");
    return;
  }
  port_camera_ai_control(MAP_STATE->players[MAP_STATE->currentPlayer].controller ==
                         PLAYER_CONTROLLER_AI);
  gAiTurnState->state = AI_STATE_START;
}

void PortRetailAi_Tick(void) {
  if (!bound || !planner_owner || failed) {
    port_camera_ai_control(0);
    return;
  }
  if (planner_owner != MAP_STATE) {
    fail("retail AI tick ran on the wrong front");
    return;
  }

  /* CPU scroll commands own the view until their movement or purchase ends. */
  int cpu = MAP_STATE->players[MAP_STATE->currentPlayer].controller == PLAYER_CONTROLLER_AI;
  port_camera_ai_control(cpu);
  if (!cpu || services.busy()) {
    return;
  }

  /* Non-unit actions can return through this frame's jump context too. */
  PortRetailAi_Trace(PORT_AI_TRACE_BEFORE_TICK, NULL);
  if (setjmp(data_0229ea0c) == 0) {
    AiTurn_Update();
  } else if (gUnitAction.pending) {
    gAiTurnState->actionStep = 0;
    gAiTurnState->state = AI_STATE_SHOW_ACTION;
  }
  PortRetailAi_Trace(PORT_AI_TRACE_AFTER_TICK, NULL);
}
