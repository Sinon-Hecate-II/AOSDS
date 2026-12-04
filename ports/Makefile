# Host-only route when CMake or SDL2 development files are unavailable.
CC ?= cc
CFLAGS ?= -std=c17 -Wall -Wextra -Werror -O2
ROOT := $(abspath $(dir $(lastword $(MAKEFILE_LIST)))/..)
OUT := $(ROOT)/build/native
CORE := $(ROOT)/ports/common/math.c $(ROOT)/ports/common/video.c $(ROOT)/ports/common/compose.c $(ROOT)/ports/common/assets.c \
 $(ROOT)/src/game/pack_nibbles.c $(ROOT)/src/game/main/unpack_nibble_pairs.c \
 $(ROOT)/src/game/main/keypad_update_state.c \
 $(ROOT)/src/game/main/score_to_rank.c $(ROOT)/src/game/main/score_to_rank_020e5428.c \
 $(ROOT)/src/game/main/skills/experience_to_rank.c \
 $(wildcard $(ROOT)/src/game/main/rng/*.c)
.PHONY: test clean
test: $(OUT)/awds_core_checks
	$(OUT)/awds_core_checks
$(OUT)/awds_core_checks: $(CORE) $(ROOT)/ports/tests/core_checks.c $(wildcard $(ROOT)/ports/common/*.h) $(ROOT)/include/game/keypad.h $(ROOT)/ports/compat/types.h
	mkdir -p $(OUT)
	$(CC) $(CFLAGS) -iquote $(ROOT)/ports/compat -iquote $(ROOT)/include -I$(ROOT)/ports/common $(CORE) $(ROOT)/ports/tests/core_checks.c -o $@
clean:
	rm -f $(OUT)/awds_core_checks $(OUT)/awds_text_checks $(OUT)/awds_compose_checks $(OUT)/awds_font_checks $(OUT)/awds_render_check

TEXT_SOURCES := $(ROOT)/src/game/ov000/text/text_get.c \
 $(ROOT)/src/game/ov000/text/text_banks.c $(ROOT)/src/game/ov000/text/text_bss.c \
 $(wildcard $(ROOT)/src/game/ov000/text/banks/*.c)
.PHONY: test-text
test-text: $(OUT)/awds_text_checks
	$(OUT)/awds_text_checks $(OUT)/text_checks.bin
$(OUT)/awds_text_checks: $(TEXT_SOURCES) $(ROOT)/ports/tests/text_checks.c $(ROOT)/ports/compat/game/text_ref.h $(ROOT)/ports/compat/types.h $(wildcard $(ROOT)/build/gen/text/*)
	mkdir -p $(OUT)
	$(CC) $(CFLAGS) -Wno-missing-braces -iquote $(ROOT)/ports/compat -iquote $(ROOT)/include -I$(ROOT)/build/gen $(TEXT_SOURCES) $(ROOT)/ports/tests/text_checks.c -o $@

.PHONY: test-compose test-font
test-compose: $(OUT)/awds_compose_checks
	$(OUT)/awds_compose_checks
$(OUT)/awds_compose_checks: $(ROOT)/ports/common/video.c $(ROOT)/ports/common/compose.c $(ROOT)/ports/common/compose.h $(ROOT)/ports/tests/compose_checks.c
	mkdir -p $(OUT)
	$(CC) $(CFLAGS) -I$(ROOT)/ports/common $(ROOT)/ports/common/video.c $(ROOT)/ports/common/compose.c $(ROOT)/ports/tests/compose_checks.c -o $@
FONT_SOURCES := $(ROOT)/src/game/main/text/font_draw_glyph.c $(ROOT)/src/game/main/text/text_get_print_width.c $(ROOT)/build/gen/native/font_data.c
test-font: $(OUT)/awds_font_checks
	$(OUT)/awds_font_checks
$(OUT)/awds_font_checks: $(FONT_SOURCES) $(ROOT)/ports/tests/font_checks.c $(ROOT)/ports/common/font.h
	mkdir -p $(OUT)
	$(CC) $(CFLAGS) -DAWDS_NATIVE=1 -iquote $(ROOT)/ports/compat -iquote $(ROOT)/include -I$(ROOT)/ports/common $(FONT_SOURCES) $(ROOT)/ports/tests/font_checks.c -o $@

.PHONY: render-check
render-check: $(OUT)/awds_render_check
	$(OUT)/awds_render_check $(ROOT)/build/native-assets/res_wall_john_0.awbg $(ROOT)/build/native-assets/jake_portrait.awsp $(OUT)/render-check.ppm
$(OUT)/awds_render_check: $(ROOT)/ports/common/assets.c $(ROOT)/ports/common/compose.c $(ROOT)/ports/common/video.c $(ROOT)/ports/tests/render_check.c $(wildcard $(ROOT)/ports/common/*.h)
	mkdir -p $(OUT)
	$(CC) $(CFLAGS) -I$(ROOT)/ports/common $(ROOT)/ports/common/assets.c $(ROOT)/ports/common/compose.c $(ROOT)/ports/common/video.c $(ROOT)/ports/tests/render_check.c -o $@

.PHONY: test-tasks check-startup
test-tasks:
	cd $(ROOT) && python3 ports/runtime/build_task_runtime.py ports/tests/task_checks.c --out build/native/awds_task_checks
	$(OUT)/awds_task_checks
check-startup:
	cd $(ROOT) && python3 ports/runtime/build_boot.py
	cd $(ROOT) && python3 ports/runtime/check_boot.py
