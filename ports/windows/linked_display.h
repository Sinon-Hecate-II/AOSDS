#ifndef PORT_LINKED_DISPLAY_H
#define PORT_LINKED_DISPLAY_H

#include <stdint.h>

/* Host presentation state only: never changes the DS active map or turn. */
typedef struct PortLinkedDisplay {
    int front;                 /* -1 outside single-screen linked play/setup */
    int wait_for_release;
} PortLinkedDisplay;

/* Return nonzero when the host should select the playable lower screen. */
static inline int port_linked_display_follow(PortLinkedDisplay *view,
                                             int enabled, int front)
{
    if (!enabled) {
        int changed = view->front >= 0;
        view->front = -1;
        view->wait_for_release = 0;
        return changed;
    }
    if (view->front == front) return 0;
    view->front = front;
    view->wait_for_release = 1;
    return 1;
}

/* Upper-screen preview must not issue commands to the hidden battlefield. */
static inline uint16_t port_linked_display_input(PortLinkedDisplay *view,
                                                  int enabled, int upper,
                                                  uint16_t held)
{
    if (!enabled) return held;
    if (upper) {
        view->wait_for_release = 1;
        return 0;
    }
    if (view->wait_for_release) {
        if (!held) view->wait_for_release = 0;
        return 0;
    }
    return held;
}
#endif
