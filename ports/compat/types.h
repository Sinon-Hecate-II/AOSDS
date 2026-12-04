#ifndef TYPES_H
#define TYPES_H
#include <stddef.h>
#include <stdint.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int8_t s8;
typedef int16_t s16;
typedef int32_t s32;
typedef int64_t s64;
typedef int BOOL;
typedef s32 fx32;
#define FX32_ONE 0x1000
#define TRUE 1
#define FALSE 0
#define BITS_PER_BYTE 8
#define ARRAY_COUNT(a) (sizeof(a) / sizeof((a)[0]))

/* Host stddef supplies NULL and size_t-width offsetof. DS serialized pointers
 * use explicit u32 fields, while native structures use actual C pointers. */
_Static_assert(sizeof(u32) == 4 && sizeof(u16) == 2, "DS scalar widths");
#endif
