#include "game/map_script.h"
#ifdef AWDS_RETAIL_AI_INTEGRATION
#include "retail_ai/blast_effects.h"
#include "retail_ai/capture_view.h"
#include "camera_state.h"
#endif

static unsigned campaign_turns[2];
static unsigned campaign_debriefs;
static void record_campaign_turn(void) {
    ++campaign_turns[port_two_front_current()];
}

static void record_campaign_debrief(void) {
    ++campaign_debriefs;
}

static void record_campaign_result(unsigned won, void *context) {
    *(unsigned *)context = won ? 1 : 2;
}

static int linked_campaign_checks(void) {
    static const EventScriptCommand turn_commands[] = {
        {.opcode = EVENT_OP_CALL, .u.ptr = record_campaign_turn},
        {.opcode = EVENT_OP_END}
    };
    static const EventScriptCommand debrief_commands[] = {
        {.opcode = EVENT_OP_CALL, .u.ptr = record_campaign_debrief},
        {.opcode = EVENT_OP_END}
    };
    static const EventTrigger primary_turn[] = {
        {.kind = EVENT_TRIGGER_RUN, .param = EVENT_TRIGGER_NO_FLAG, .u.script = turn_commands},
        {.kind = EVENT_TRIGGER_END}
    };
    static const EventTrigger secondary_turn[] = {
        {.kind = EVENT_TRIGGER_RUN_SECOND_MAP, .param = EVENT_TRIGGER_NO_FLAG, .u.script = turn_commands},
        {.kind = EVENT_TRIGGER_END}
    };
    static const EventTrigger debrief[] = {
        {.kind = EVENT_TRIGGER_RUN, .param = EVENT_TRIGGER_NO_FLAG, .u.script = debrief_commands},
        {.kind = EVENT_TRIGGER_END}
    };
    static const MapScript primary = {.list00 = primary_turn, .list14 = debrief};
    static const MapScript secondary = {.list00 = secondary_turn};
    unsigned result = 0;
    const PortLinkedCampaign mission = {&primary, &secondary, record_campaign_result, &result};

    CHECK(!cross_fixture());
    for (unsigned front = 0; front < 2; ++front) {
        data_027c0284 = front;
        MAP_STATE->gameMode = GAME_MODE_CAMPAIGN;
    }
    data_027c0284 = 0;
    CHECK(port_campaign_begin_linked(&mission));
    CHECK(port_campaign_linked());
    CHECK(port_campaign_busy() && !port_turn_end() && !port_turn_can_end_ai());
    port_campaign_tick(0);
    CHECK(!port_campaign_busy() && campaign_turns[0] == 1 && port_turn_can_end_ai());
    CHECK(port_turn_end());
    port_campaign_tick(0);
    CHECK(campaign_turns[0] == 2 && !campaign_turns[1]);
    CHECK(port_turn_end_ai() && port_two_front_current() == 1);
    port_campaign_tick(0);
    CHECK(campaign_turns[1] == 1);

#ifdef AWDS_RETAIL_AI_INTEGRATION
    CHECK(PortBlast_ScriptedMissileStart(3, 3, 30, NULL));
    CHECK(PortBlast_ScriptedMissilePending() && port_campaign_busy());
    CHECK(port_two_front_busy() && !port_turn_end());
    for (unsigned frame = 0; frame < 600 && PortRetailAi_CaptureViewPending(); ++frame) {
        port_camera_follow(0);
        CHECK(!PortRetailAi_CaptureViewDraw(pixels));
        CHECK(port_two_front_current() == 1);
    }
    CHECK(!PortRetailAi_CaptureViewPending() && !port_campaign_busy());
#endif

    CHECK(port_match_yield() && !port_campaign_return() && result == 0);
    CHECK(port_two_front_resolve() && port_two_front_current() == 0);
    port_campaign_tick(0);
    CHECK(campaign_turns[0] == 3 && !campaign_debriefs);
    CHECK(port_match_yield());
    port_campaign_tick(0);
    CHECK(campaign_debriefs == 1 && port_campaign_return() && result == 2);
    CHECK(!port_campaign_active() && !port_campaign_return());
    CHECK(!runtime.failed);
    puts("PASS: linked campaign event ownership, secondary merge and one main result");
    return 0;
}
