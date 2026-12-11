#ifndef PORT_WAR_RECORD_OVERLAY_H
#define PORT_WAR_RECORD_OVERLAY_H
#include <stdint.h>
/* Opaque ARGB8888 result; 25% map/background, 75% window. The red and
 * blue lanes are separated so multiplication cannot carry between them. */
static inline uint32_t war_record_blend(uint32_t base,uint32_t window)
{
 unsigned rb=(((base&0x00ff00ff)+3*(window&0x00ff00ff))>>2)&0x00ff00ff;
 unsigned g=(((base&0x0000ff00)+3*(window&0x0000ff00))>>2)&0x0000ff00;
 return 0xff000000|rb|g;
}
#endif
