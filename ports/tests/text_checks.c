#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "game/text_ref.h"

const void *Text_Get(u32 textId);

static int read32(FILE *file, uint32_t *value) {
  unsigned char bytes[4];
  if (fread(bytes, 1, 4, file) != 4) return -1;
  *value = bytes[0] | ((uint32_t)bytes[1] << 8) |
           ((uint32_t)bytes[2] << 16) | ((uint32_t)bytes[3] << 24);
  return 0;
}

int main(int argc, char **argv) {
  FILE *file;
  char magic[4];
  uint32_t count, i;
  int status = 1;
  if (argc != 2 || !(file = fopen(argv[1], "rb"))) {
    fprintf(stderr, "Usage: awds_text_checks TEXT_CHECKS.bin\n"); return 1;
  }
  if (fread(magic, 1, 4, file) != 4 || memcmp(magic, "AWTC", 4) || read32(file, &count)) goto done;
  for (i = 0; i < count; ++i) {
    uint32_t id, length;
    const char *actual;
    char *expected;
    if (read32(file, &id) || read32(file, &length)) goto done;
    actual = Text_Get(id);
    if (length == UINT32_MAX) {
      if (actual) goto done;
      continue;
    }
    if (!actual || length > 1048576) goto done;
    expected = malloc((size_t)length + 1);
    if (!expected) goto done;
    if (fread(expected, 1, length, file) != length) { free(expected); goto done; }
    expected[length] = 0;
    if (strlen(actual) != length || memcmp(actual, expected, length)) {
      fprintf(stderr, "Text lookup mismatch at %08x\n", id);
      free(expected); goto done;
    }
    free(expected);
  }
  if (fgetc(file) != EOF) goto done;
  printf("PASS: %u original Text_Get lookups match ROM bytes; native pointers %zu-bit\n", count, sizeof(void *) * 8);
  status = 0;
done:
  if (status) fprintf(stderr, "Text check failed\n");
  fclose(file);
  return status;
}
