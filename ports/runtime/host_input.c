#include "host_input.h"
Keypad data_0216e4e4[KEYPAD_COUNT];
Keypad *gKeypad;
void Keypad_Init(void);
void Keypad_UpdateState(Keypad *keypad, u16 keys);
void port_input_init(void) { Keypad_Init(); }
void port_input_update(u16 held_buttons) {
  Keypad_UpdateState(gKeypad, held_buttons & 0x0fff);
}
