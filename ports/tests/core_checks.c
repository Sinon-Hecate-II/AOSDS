#include "original.h"
#include "game/math.h"
#include "video.h"
#include <stdio.h>
#include <limits.h>
#include <string.h>
#define CHECK(test) do { if (!(test)) { fprintf(stderr, "FAIL line %d: %s\n", __LINE__, #test); return 1; } } while (0)

int main(void) {
  Keypad pad = {0};
  u8 source[12], packed[6], restored[12];
  u32 expected = 0x0a6b99cd;
  uint8_t tiles[64] = {0}, map[8192] = {0}, palette[512] = {0};
  uint32_t pixels[PORT_SCREEN_WIDTH * PORT_SCREEN_HEIGHT];
  const uint8_t stream[] = {0x10, 6, 0, 0, 0x10, 'A', 'B', 'C', 0, 2};
  uint8_t output[6];
  size_t written, consumed;
  unsigned i;
  CHECK(Score_ToRank(199) == 2 && Score_ToRank(200) == 3);
  CHECK(Score_ToRank(249) == 3 && Score_ToRank(250) == 4);
  CHECK(Score_ToRank(279) == 4 && Score_ToRank(280) == 5);
  for (i = 0; i <= 300; ++i) CHECK(Score_ToRank((int)i) == Score_ToRank_020e5428((int)i));
  CHECK(ExperienceToRank(-1) == 0 && ExperienceToRank(999) == 0);
  CHECK(ExperienceToRank(1000) == 1 && ExperienceToRank(100000) == 100);
  CHECK(ExperienceToRank(INT_MAX) == 100);
  pad.repeatDelay = 3;
  pad.repeatInterval = 2;
  Keypad_UpdateState(&pad, PAD_BUTTON_A | PAD_KEY_LEFT | PAD_KEY_RIGHT);
  CHECK(pad.held == PAD_BUTTON_A && pad.pressed == PAD_BUTTON_A);
  for (i = 0; i < 2; ++i) {
    Keypad_UpdateState(&pad, PAD_BUTTON_A);
    CHECK(!pad.repeat && !pad.pressed);
  }
  Keypad_UpdateState(&pad, PAD_BUTTON_A);
  CHECK(pad.repeat == PAD_BUTTON_A && !pad.pressed);
  Keypad_UpdateState(&pad, 0);
  CHECK(!pad.held && pad.prevHeld == PAD_BUTTON_A);
  Rng_SetState(expected);
  for (i = 0; i < 10000; ++i) {
    u64 factor = (u64)expected * 4 + 2;
    expected = (u32)(factor * (factor + 1)) >> 2;
    CHECK(Rng_Next() == expected);
  }
  for (i = 0; i < 1000; ++i) {
    int value = Rng_Range(-8, 13);
    CHECK(value >= -8 && value <= 13);
  }
  CHECK(HwDiv32(-7, 3) == -2 && HwMod32(-7, 3) == -1);
  CHECK(HwDiv32(INT_MIN, -1) == INT_MIN && HwMod32(INT_MIN, -1) == 0);
  CHECK(HwDiv32(7, 0) == -1 && HwDiv32(-7, 0) == 1 && HwMod32(7, 0) == 7);
  for (i = 0; i < 12; ++i) source[i] = i == 11 ? 255 : (u8)i;
  PackNibblePairs(source, packed);
  CHECK(packed[0] == 0x01 && packed[5] == 0xaf);
  UnpackNibblePairs(packed, restored);
  CHECK(memcmp(source, restored, 12) == 0);
  CHECK(port_lz77(stream, sizeof(stream), output, sizeof(output), &written, &consumed) == 0);
  CHECK(written == 6 && consumed == sizeof(stream) && memcmp(output, "ABCABC", 6) == 0);
  CHECK(port_lz77(stream, 9, output, sizeof(output), &written, &consumed) != 0);
  CHECK(port_lz77(stream, sizeof(stream), output, 5, &written, &consumed) != 0);
  tiles[0] = 0x21;
  palette[2] = 31;
  palette[4] = 0xe0;
  palette[5] = 3;
  CHECK(port_text_bg(tiles, 32, map, 2048, palette, 512, 4, 32, 32, 0, 0, pixels) == 0);
  CHECK(pixels[0] == 0xffff0000u && pixels[1] == 0xff00ff00u && pixels[2] == 0);
  map[1] = 4;
  CHECK(port_text_bg(tiles, 32, map, 2048, palette, 512, 4, 32, 32, 0, 0, pixels) == 0);
  CHECK(pixels[6] == 0xff00ff00u && pixels[7] == 0xffff0000u);
  map[1] = 0;
  map[2048] = 1;
  CHECK(port_text_bg(tiles, 32, map, 4096, palette, 512, 4, 64, 32, 256, 0, pixels) != 0);
  memset(map, 0, sizeof(map));
  CHECK(port_text_bg(tiles, 64, map, 4096, palette, 512, 8, 32, 64, 0, 256, pixels) == 0);
  puts("PASS: original ranks, keypad, RNG, nibble packing; division; LZ77; tiled backgrounds");
  return 0;
}
