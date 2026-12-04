#include "retail_ai/dive_view.h"
/* Run the normal CPU entry point on both sides of a linked turn handoff. */
static void observe_front_action(const PortRetailAiTrace *sample, void *context) {
    unsigned *completed_actions = context;
    if (sample->event == PORT_AI_TRACE_ACTION_DONE) {
        ++completed_actions[data_027c0284];
    }
}

static int front_ai_checks(void) {
    CHECK(!cross_fixture());
    port_input_init();
    port_cutscene_enable(0);
    void CurrentPlayer_SyncState(void);

    for (unsigned front = 0; front < 2; ++front) {
        data_027c0284 = front;
        for (unsigned player = 1; player <= 2; ++player) {
            MAP_STATE->currentPlayer = player;
            CurrentPlayer_SyncState();
            MAP_STATE->players[player].controller =
                front == 0 && player == 1 ? PLAYER_CONTROLLER_HUMAN : PLAYER_CONTROLLER_AI;
            CHECK(Unit_Create(player == 1 ? 2 : 11, front ? 3 : 7, UNIT_INFANTRY));
        }
        Map_RebuildUnitTiles();
    }

    data_027c0284 = 0;
    CHECK(port_two_front_begin());
    CHECK(port_turn_end());

    unsigned actions[2] = {0};
    PortRetailAi_SetTrace(observe_front_action, actions);
    const unsigned expected_front[] = {1, 1, 0, 1};
    const unsigned expected_player[] = {1, 2, 1, 1};
    for (unsigned phase = 0; phase < 4; ++phase) {
        if (phase == 3) {
            CHECK(MAP_STATE->day == 2 && port_turn_end());
        }
        unsigned front = port_two_front_current();
        unsigned player = MAP_STATE->currentPlayer;
        port_camera_reset();
        for (unsigned frame = 0; frame < 5000; ++frame) {
            port_battle_input_ai(0);
            port_camera_follow(0);
            port_cpu_step();
            CHECK(!runtime.failed);
            CHECK(!port_map_camera_draw_current(pixels));
            CHECK(PortRetailAi_CaptureViewDraw(pixels) >= 0);
            CHECK(PortRetailAi_ServiceViewDraw(pixels) >= 0);
            CHECK(PortRetailAi_HeldDraw(pixels) >= 0);
            CHECK(PortRetailAi_DiveViewDraw(pixels) >= 0);
            if (front != port_two_front_current() || player != MAP_STATE->currentPlayer) {
                break;
            }
        }
        CHECK(port_two_front_current() == expected_front[phase]);
        CHECK(MAP_STATE->currentPlayer == expected_player[phase]);
        CHECK(!gUnitAction.pending);
    }

    PortRetailAi_SetTrace(NULL, NULL);
    CHECK(actions[0] > 0 && actions[1] > 0 && MAP_STATE->day == 2);
    puts("PASS: real CPU actions on both fronts and planner rebind after returning to the main front");
    return 0;
}
