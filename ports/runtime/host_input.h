#ifndef PORT_HOST_INPUT_H
#define PORT_HOST_INPUT_H
#include "game/keypad.h"
/* Windows/Vita backends supply held DS button bits once per game frame. */
void port_input_init(void);
void port_input_update(u16 held_buttons);
#endif
