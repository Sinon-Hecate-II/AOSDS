/* Live CPU entry points. Front ownership is handled by the planner driver. */
#include "retail_ai_host.h"
#include "task_runtime.h"
#include "camera_state.h"
#include "cpu_policy.h"
#include "two_front.h"
#include "service.h"
#include "dive_view.h"
#include "capture_view.h"

static int services_ready;
static int startup_failed;

void PortRetailAi_LiveMapReset(void) {
    PortRetailAi_Reset();
    services_ready = 0;
    startup_failed = 0;
}

void port_cpu_reset_profile(void) {
    /* The next action phase rebuilds its profile and queues in AiTurn_Start. */
    gAiTurnState->state = AI_STATE_START;
    gAiTurnState->actionStep = 0;
    gUnitAction.pending = 0;
    port_camera_ai_control(0);
}

static const char *initialize_services(void) {
    if (!PortRetailAi_CaptureViewInit()) {
        return "retail AI capture graphics initialization failed";
    }
    if (!PortRetailAi_DiveViewInit()) {
        return "retail AI dive graphics initialization failed";
    }
    if (!PortRetailAi_ServiceViewInit()) {
        return "retail AI service graphics initialization failed";
    }
    if (!PortRetailAi_UseNativeServices()) {
        const char *reason = PortRetailAi_FirstMissingFeature();
        return reason ? reason : "retail AI native services unavailable in this match";
    }
    return NULL;
}

void port_cpu_step(void) {
    const unsigned player = MAP_STATE->currentPlayer;
    if (player < 1 || player >= ARMY_SLOT_COUNT ||
        MAP_STATE->players[player].controller != PLAYER_CONTROLLER_AI) {
        port_camera_ai_control(0);
        return;
    }
    if (port_two_front_active() && !port_two_front_can_act()) {
        port_camera_ai_control(0);
        return;
    }
    if (startup_failed) {
        return;
    }
    if (!services_ready) {
        const char *error = initialize_services();
        if (error) {
            startup_failed = 1;
            port_task_fault(error);
            return;
        }
        services_ready = 1;
    }
    if (PortRetailAi_EnterFront()) {
        PortRetailAi_Tick();
    }
}
