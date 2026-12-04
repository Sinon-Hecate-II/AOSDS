#ifndef GAME_TEXT_REF_H
#define GAME_TEXT_REF_H
#include "types.h"

/* Native counterpart of include/game/text_ref.h. Original Text_Get consumes
 * symbol-based generated tables, so pointers must use the host pointer width.
 * The DS byte layout remains separate and is never cast to this structure. */
typedef union TextRef {
  struct { u16 index; u16 group; };
  u32 id;
} TextRef;

typedef struct TextBank {
  u32 firstId;
  const void **strings;
} TextBank;

typedef struct PortDsTextBank {
  u32 firstId;
  u32 stringsAddress;
} PortDsTextBank;

_Static_assert(sizeof(TextRef) == 4, "Text reference remains a 32-bit ID");
_Static_assert(sizeof(PortDsTextBank) == 8, "Serialized DS bank remains 8 bytes");
#endif
