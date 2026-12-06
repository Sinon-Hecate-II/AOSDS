#ifndef PORT_CAMPAIGN_DIALOGUE_SKIP_H
#define PORT_CAMPAIGN_DIALOGUE_SKIP_H

#include "game/event_script.h"
#include "game/keypad.h"

/* Retail gEventSkipState values (TextPrinter_Update, EventCmd_PrintText,
 * func_020154c4). Native presentation owns the window, not the DS printer. */
enum PortEventSkipState {
    PORT_EVENT_SKIP_READY = 0,
    PORT_EVENT_SKIPPING = 1,
    PORT_EVENT_SKIP_PROTECTED = 2
};
extern u8 gEventSkipState;

/* AWU1 contains the original byte strings. Walk actual printer tokens, as in
 * TextPrinter_ReadControlCode: 9/10 have operands, 11 selects speed, and 20
 * is the protected wait marker checked by func_02015dbc. Do not mistake a
 * speed operand (11,20) for a protected wait. Missing text fails closed. */
static inline int port_dialogue_protected(const u8 *text)
{
    if (!text) return 1;
    while (*text) {
        unsigned token = *text++;
        if (token == 20) return 1;
        if (token == 9 || token == 10 || token == 11) {
            if (!*text) return 1;
            ++text;
        }
    }
    return 0;
}

static inline unsigned port_dialogue_next_state(unsigned state, int protected)
{
    if (protected) return PORT_EVENT_SKIP_PROTECTED;
    return state == PORT_EVENT_SKIPPING ? state : PORT_EVENT_SKIP_READY;
}

static inline int port_dialogue_start_requested(unsigned state, unsigned pressed,
                                                 int allowed)
{
    return allowed && state == PORT_EVENT_SKIP_READY && (pressed & PAD_BUTTON_START);
}

/* Only opcodes explicitly conditional on gEventSkipState in the decomp.
 * Picture/palette commands are handled separately so native presentation
 * retains the context if a later protected line interrupts the skip. */
static inline int port_event_skip_command(unsigned state, unsigned opcode)
{
    if (state != PORT_EVENT_SKIPPING) return 0;
    switch (opcode) {
    case EVENT_OP_CALL_UNLESS_SKIPPING: /* func_0201d378 */
    case EVENT_OP_WAIT_UNLESS_SKIPPING: /* func_0201d320 */
    case EVENT_OP_WAIT_WITH_KEYS:      /* EventCmd_WaitWithKeys */
    case EVENT_OP_PLAY_SONG:           /* EventScript_PlaySong */
    case EVENT_OP_PLAY_CO_THEME:       /* EventScript_PlayCurrentCoTheme */
    case EVENT_OP_START_HELPER_SCRIPT: /* EventCmd_StartHelperScript */
        return 1;
    default:
        return 0;
    }
}
#endif
