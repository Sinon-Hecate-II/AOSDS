#ifndef PORT_POINTER_INPUT_H
#define PORT_POINTER_INPUT_H

typedef enum PortPointerPhase {
 PORT_POINTER_PRESS,
 PORT_POINTER_DRAG,
 PORT_POINTER_RELEASE,
 PORT_POINTER_CANCEL
} PortPointerPhase;

typedef struct PortPointerEvent {
 PortPointerPhase phase;
 int x, y;
} PortPointerEvent;

#endif
