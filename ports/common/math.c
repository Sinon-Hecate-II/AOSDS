#include "types.h"
#include "game/math.h"
#include "game/rng.h"
#include <limits.h>

u32 gRngState;

/* DS divide-by-zero and signed overflow results, without C undefined behavior. */
s32 HwDiv32(s32 numerator, s32 denominator) {
  if (!denominator) return numerator < 0 ? 1 : -1;
  if (numerator == INT_MIN && denominator == -1) return INT_MIN;
  return numerator / denominator;
}
s32 HwMod32(s32 numerator, s32 denominator) {
  if (!denominator) return numerator;
  if (numerator == INT_MIN && denominator == -1) return 0;
  return numerator % denominator;
}
