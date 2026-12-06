#include "campaign_dialogue_skip.h"
#include <stdio.h>

#define CHECK(condition) do { if (!(condition)) { \
    fprintf(stderr, "dialogue skip check failed at line %d: %s\n", __LINE__, #condition); \
    return 1; } } while (0)

int main(void)
{
    /* Byte-for-byte token syntax from TextPrinter_ReadControlCode, not a
     * translated fixture or a proprietary retail dialogue string. */
    const u8 ordinary[] = {11, 18, 'H', 'i', 13, '!', 12, 0};
    const u8 speed_four[] = {11, 20, 'x', 0};
    const u8 protected[] = {'a', 'b', 20, 'c', 0};
    const u8 protected_after_page[] = {'a', 15, 11, 20, 'b', 20, 0};
    const u8 incomplete[] = {11, 0};
    CHECK(!port_dialogue_protected(ordinary));
    CHECK(!port_dialogue_protected(speed_four));
    CHECK(port_dialogue_protected(protected));
    CHECK(port_dialogue_protected(protected_after_page));
    CHECK(port_dialogue_protected(incomplete));
    CHECK(port_dialogue_protected(NULL));

    unsigned state = PORT_EVENT_SKIP_READY;
    CHECK(!port_dialogue_start_requested(state, PAD_BUTTON_A, 1));
    CHECK(!port_dialogue_start_requested(state, PAD_BUTTON_START, 0));
    CHECK(port_dialogue_start_requested(state, PAD_BUTTON_START, 1));
    state = PORT_EVENT_SKIPPING;
    CHECK(port_dialogue_next_state(state, 0) == PORT_EVENT_SKIPPING);
    CHECK(port_event_skip_command(state, EVENT_OP_CALL_UNLESS_SKIPPING));
    CHECK(port_event_skip_command(state, EVENT_OP_WAIT_UNLESS_SKIPPING));
    CHECK(port_event_skip_command(state, EVENT_OP_WAIT_WITH_KEYS));
    CHECK(port_event_skip_command(state, EVENT_OP_PLAY_SONG));
    CHECK(port_event_skip_command(state, EVENT_OP_PLAY_CO_THEME));
    CHECK(port_event_skip_command(state, EVENT_OP_START_HELPER_SCRIPT));
    /* Required gameplay, timing and branches must execute. */
    CHECK(!port_event_skip_command(state, EVENT_OP_CALL));
    CHECK(!port_event_skip_command(state, EVENT_OP_WAIT));
    CHECK(!port_event_skip_command(state, EVENT_OP_JUMP));
    CHECK(!port_event_skip_command(state, EVENT_OP_JUMP_IF_TRUE));
    CHECK(!port_event_skip_command(state, EVENT_OP_SET_FLAG));
    CHECK(!port_event_skip_command(state, EVENT_OP_SET_MAP_FLAGS));
    CHECK(!port_event_skip_command(state, EVENT_OP_CREATE_UNIT));
    CHECK(!port_event_skip_command(state, EVENT_OP_DEFEAT_TEAM_ON_SECOND_MAP));
    CHECK(!port_event_skip_command(state, EVENT_OP_PRINT_WINDOW_TEXT));
    CHECK(!port_event_skip_command(state, EVENT_OP_RELEASE_INPUT));
    CHECK(!port_event_skip_command(state, EVENT_OP_END));

    state = port_dialogue_next_state(state, port_dialogue_protected(protected));
    CHECK(state == PORT_EVENT_SKIP_PROTECTED);
    CHECK(!port_dialogue_start_requested(state, PAD_BUTTON_START, 1));
    CHECK(!port_event_skip_command(state, EVENT_OP_WAIT_WITH_KEYS));
    CHECK(port_dialogue_next_state(state, 0) == PORT_EVENT_SKIP_READY);
    CHECK(!port_event_skip_command(PORT_EVENT_SKIP_READY, EVENT_OP_WAIT_UNLESS_SKIPPING));
    puts("Campaign dialogue skip policy: passed");
    return 0;
}
