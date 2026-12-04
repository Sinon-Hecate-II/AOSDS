/* Normal Battle is explicitly non-link. Never pass native pointers into the
 * ARM wireless transport, or silently discard an unexpected packet. */
#include "task_runtime.h"
void Link_SendPacket(void *payload){
 (void)payload;port_task_fault("retail AI attempted unsupported wireless packet transport");
}
