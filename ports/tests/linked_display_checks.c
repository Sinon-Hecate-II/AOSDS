#include "../windows/linked_display.h"
#include <stdio.h>

#define CHECK(expr) do { if (!(expr)) { fprintf(stderr, "line %d: %s\n", __LINE__, #expr); return 1; } } while (0)

int main(void)
{
    PortLinkedDisplay view = {.front = -1};
    const uint16_t confirm = 1, direction = 0x10;
    /* Frontend and dual-screen input remain unaffected. */
    CHECK(!port_linked_display_follow(&view, 0, -1));
    CHECK(port_linked_display_input(&view, 0, 1, confirm) == confirm);
    /* Enter linked deployment/play and wait for the launch key to release. */
    CHECK(port_linked_display_follow(&view, 1, 0));
    CHECK(view.front == 0);
    CHECK(!port_linked_display_input(&view, 1, 0, confirm));
    CHECK(!port_linked_display_input(&view, 1, 0, 0));
    CHECK(port_linked_display_input(&view, 1, 0, direction) == direction);
    /* Preview remains visible on the same front and is read-only. */
    CHECK(!port_linked_display_follow(&view, 1, 0));
    CHECK(!port_linked_display_input(&view, 1, 1, confirm | direction));
    CHECK(!port_linked_display_input(&view, 1, 0, confirm));
    CHECK(!port_linked_display_input(&view, 1, 0, 0));
    CHECK(port_linked_display_input(&view, 1, 0, confirm) == confirm);
    /* A real scheduler handoff forces the lower view, even during preview. */
    CHECK(!port_linked_display_input(&view, 1, 1, direction));
    CHECK(port_linked_display_follow(&view, 1, 1));
    CHECK(view.front == 1);
    CHECK(!port_linked_display_input(&view, 1, 0, direction));
    CHECK(!port_linked_display_input(&view, 1, 0, 0));
    CHECK(port_linked_display_input(&view, 1, 0, direction) == direction);
    CHECK(port_linked_display_follow(&view, 1, 0));
    CHECK(port_linked_display_follow(&view, 0, -1));
    CHECK(view.front == -1 && !view.wait_for_release);
    CHECK(port_linked_display_input(&view, 0, 0, confirm) == confirm);
    CHECK(!port_linked_display_follow(&view, 0, -1));
    puts("PASS: linked entry, read-only preview, held-key isolation, both handoffs, exit and unaffected dual-screen input");
    return 0;
}
