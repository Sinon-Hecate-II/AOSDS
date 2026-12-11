cmake_minimum_required(VERSION 3.20)
project(AWDSNative LANGUAGES C)
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
include(ports/windows/product_version.cmake)
# Keep source/build locations out of distributed native Release binaries.
if(WIN32 AND CMAKE_C_COMPILER_ID STREQUAL "GNU")
  add_compile_options("$<$<AND:$<CONFIG:Release>,$<COMPILE_LANGUAGE:C>>:-g0>"
    "$<$<AND:$<CONFIG:Release>,$<COMPILE_LANGUAGE:C>>:-ffile-prefix-map=${CMAKE_CURRENT_SOURCE_DIR}=.>"
    "$<$<AND:$<CONFIG:Release>,$<COMPILE_LANGUAGE:C>>:-ffile-prefix-map=${CMAKE_CURRENT_BINARY_DIR}=./build>")
  add_link_options("$<$<CONFIG:Release>:-Wl,--strip-debug>")
endif()
option(AWDS_BUILD_LAUNCHER "Build the standalone Windows launcher" ON)
if(WIN32 AND AWDS_BUILD_LAUNCHER)
  enable_language(RC)
  add_executable(awds_launcher WIN32 ports/windows/launcher.c ports/windows/launcher_artwork.c ports/windows/controller_input.c)
  target_link_libraries(awds_launcher PRIVATE user32 gdi32 comdlg32 shell32 comctl32 windowscodecs ole32 uuid msimg32)
  target_compile_definitions(awds_launcher PRIVATE _WIN32_WINNT=0x0601 WINVER=0x0601)
  aosds_version_resource(awds_launcher "Launcher")
  # Bundle the project logo independently of the optional setup worker.
  set(logo_resource "${CMAKE_CURRENT_BINARY_DIR}/launcher_logo.rc")
  configure_file(ports/windows/launcher_logo.rc.in "${logo_resource}" @ONLY)
  set_source_files_properties("${logo_resource}" PROPERTIES
    OBJECT_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/ports/windows/assets/aosds-logo.png;${CMAKE_CURRENT_SOURCE_DIR}/ports/windows/launcher_logo_resource.h")
  target_sources(awds_launcher PRIVATE "${logo_resource}")
  set(AWDS_UPDATE_REPO "Sinon-Hecate-II/AOSDS" CACHE STRING "Public GitHub owner/repo for automatic updates (empty disables)")
  set(AWDS_RELEASE_VERSION "" CACHE STRING "Installed release tag (empty follows checkpoint)")
  if(AWDS_RELEASE_VERSION STREQUAL "")
    aosds_checkpoint_release_tag(AWDS_RELEASE_VERSION)
  endif()
  if(NOT AWDS_UPDATE_REPO STREQUAL "" AND NOT AWDS_UPDATE_REPO MATCHES "^[A-Za-z0-9_-]+/[A-Za-z0-9_.-]+$")
    message(FATAL_ERROR "AWDS_UPDATE_REPO must be owner/repo")
  endif()
  if(NOT AWDS_RELEASE_VERSION MATCHES "^v(0|[1-9][0-9]*)\\.(0|[1-9][0-9]*)\\.(0|[1-9][0-9]*)(-rc[1-9][0-9]*)?$")
    message(FATAL_ERROR "AWDS_RELEASE_VERSION must be vMAJOR.MINOR.PATCH or vMAJOR.MINOR.PATCH-rcN")
  endif()
  configure_file(ports/windows/launcher_update_config.h.in launcher_update_config.h @ONLY)
  target_include_directories(awds_launcher PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
  set(AWDS_LAUNCHER_WORKER "" CACHE FILEPATH "Frozen first-run extractor to embed")
  option(AWDS_EMBED_AUDIO_WORKER "Build and embed the bundled first-run worker" OFF)
  if(AWDS_EMBED_AUDIO_WORKER)
    if(AWDS_LAUNCHER_WORKER)
      message(FATAL_ERROR "Choose AWDS_EMBED_AUDIO_WORKER or AWDS_LAUNCHER_WORKER, not both")
    endif()
    find_program(AWDS_POWERSHELL NAMES powershell.exe powershell REQUIRED)
    set(worker_dir "${CMAKE_CURRENT_BINARY_DIR}/launcher-worker-sdat")
    set(AWDS_LAUNCHER_WORKER_PATH "${worker_dir}/awds_prepare_assets.exe")
    file(GLOB_RECURSE worker_inputs CONFIGURE_DEPENDS
      "${CMAKE_CURRENT_SOURCE_DIR}/ports/tools/*.py"
      "${CMAKE_CURRENT_SOURCE_DIR}/ports/audio_driver/*.py"
      "${CMAKE_CURRENT_SOURCE_DIR}/tools/*.py"
      "${CMAKE_CURRENT_SOURCE_DIR}/config/AWRE/*"
      "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/*layout*"
      "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/campaign_event_symbols.inc")
    add_custom_command(OUTPUT "${AWDS_LAUNCHER_WORKER_PATH}"
      COMMAND "${CMAKE_COMMAND}" -E make_directory "${worker_dir}"
      COMMAND "${AWDS_POWERSHELL}" -NoProfile -ExecutionPolicy Bypass
        -File "${CMAKE_CURRENT_SOURCE_DIR}/ports/windows/build-launcher-worker.ps1"
        -OutputDirectory "${worker_dir}"
      DEPENDS ${worker_inputs}
        "${CMAKE_CURRENT_SOURCE_DIR}/ports/windows/build-launcher-worker.ps1"
      VERBATIM)
    add_custom_target(awds_launcher_worker DEPENDS "${AWDS_LAUNCHER_WORKER_PATH}")
    add_dependencies(awds_launcher awds_launcher_worker)
  elseif(AWDS_LAUNCHER_WORKER)
    get_filename_component(AWDS_LAUNCHER_WORKER_PATH "${AWDS_LAUNCHER_WORKER}" ABSOLUTE)
    if(NOT EXISTS "${AWDS_LAUNCHER_WORKER_PATH}")
      message(FATAL_ERROR "The selected launcher worker does not exist")
    endif()
  endif()
  if(AWDS_EMBED_AUDIO_WORKER OR AWDS_LAUNCHER_WORKER)
    enable_language(RC)
    set(worker_resource "${CMAKE_CURRENT_BINARY_DIR}/launcher_worker.rc")
    configure_file(ports/windows/launcher_worker.rc.in "${worker_resource}" @ONLY)
    set_source_files_properties("${worker_resource}" PROPERTIES
      OBJECT_DEPENDS "${AWDS_LAUNCHER_WORKER_PATH}")
    target_sources(awds_launcher PRIVATE "${worker_resource}")
  endif()
endif()

option(AWDS_BUILD_SDL "Build SDL2 asset and input diagnostic" ON)
add_library(awds_portable STATIC
  ports/common/math.c ports/common/video.c ports/common/compose.c ports/common/assets.c
  ports/runtime/combat_mode_setup.c
  ports/runtime/combat_arena.c
  src/game/pack_nibbles.c src/game/main/unpack_nibble_pairs.c
  src/game/main/keypad_update_state.c
  src/game/main/score_to_rank.c src/game/main/score_to_rank_020e5428.c
  src/game/main/skills/experience_to_rank.c
  src/game/main/rng/rng_next.c src/game/main/rng/rng_next_mixed.c
  src/game/main/rng/rng_set_state.c src/game/main/rng/rng_range.c
  src/game/main/rng/rng_roll_tier.c)
# Keep the original MSL stdarg.h, stdio.h and other C library headers off
# the native compiler's include path.
file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/native-include")
configure_file(ports/compat/types.h native-include/types.h COPYONLY)
file(COPY include/game include/sdk DESTINATION "${CMAKE_CURRENT_BINARY_DIR}/native-include")
file(COPY include/hw_div.h include/hw_sqrt.h DESTINATION "${CMAKE_CURRENT_BINARY_DIR}/native-include")
target_compile_definitions(awds_portable PUBLIC AWDS_NATIVE=1)
target_include_directories(awds_portable PUBLIC
  ports/compat "${CMAKE_CURRENT_BINARY_DIR}/native-include" ports/common)
add_executable(awds_core_checks ports/tests/core_checks.c)
target_link_libraries(awds_core_checks PRIVATE awds_portable)
enable_testing()
add_test(NAME original_core_and_video COMMAND awds_core_checks)
add_executable(awds_combat_mode_checks ports/tests/combat_mode_checks.c)
target_include_directories(awds_combat_mode_checks PRIVATE ports/runtime)
target_link_libraries(awds_combat_mode_checks PRIVATE awds_portable)
add_test(NAME native_combat_mode_setup COMMAND awds_combat_mode_checks)
add_executable(awds_combat_arena_checks ports/tests/combat_arena_checks.c)
target_include_directories(awds_combat_arena_checks PRIVATE ports/runtime)
target_link_libraries(awds_combat_arena_checks PRIVATE awds_portable)
add_test(NAME native_combat_arena COMMAND awds_combat_arena_checks)
add_executable(awds_launcher_update_schedule_checks ports/tests/launcher_update_schedule_checks.c)
add_test(NAME launcher_update_daily_schedule COMMAND awds_launcher_update_schedule_checks)
add_executable(awds_campaign_rank_checks ports/tests/campaign_rank_checks.c)
add_test(NAME campaign_rank_order_and_timeline COMMAND awds_campaign_rank_checks)
add_executable(awds_campaign_dialogue_skip_checks ports/tests/campaign_dialogue_skip_checks.c)
target_include_directories(awds_campaign_dialogue_skip_checks PRIVATE ports/runtime)
target_link_libraries(awds_campaign_dialogue_skip_checks PRIVATE awds_portable)
add_test(NAME campaign_dialogue_skip_policy COMMAND awds_campaign_dialogue_skip_checks)
add_executable(awds_war_record_overlay_checks ports/tests/war_record_overlay_checks.c)
target_include_directories(awds_war_record_overlay_checks PRIVATE ports/runtime)
add_test(NAME war_room_record_overlay_policy COMMAND awds_war_record_overlay_checks)
add_executable(awds_input_bindings_checks ports/tests/input_bindings_checks.c)
add_test(NAME input_bindings_and_controller_mapping COMMAND awds_input_bindings_checks)
add_executable(awds_launcher_ui_checks ports/tests/launcher_ui_checks.c)
add_test(NAME launcher_ui_geometry COMMAND awds_launcher_ui_checks)
add_executable(awds_launcher_setup_progress_checks ports/tests/launcher_setup_progress_checks.c)
add_test(NAME launcher_setup_progress_records COMMAND awds_launcher_setup_progress_checks)
add_executable(awds_design_ui_checks ports/tests/design_ui_checks.c)
add_test(NAME native_design_ui_geometry_and_cursor COMMAND awds_design_ui_checks)
add_executable(awds_design_connected_checks ports/tests/design_connected_checks.c ports/runtime/design_connected.c)
target_link_libraries(awds_design_connected_checks PRIVATE awds_portable)
add_test(NAME native_design_connected_terrain COMMAND awds_design_connected_checks)
add_executable(awds_intro_wallpaper_checks ports/tests/intro_wallpaper_checks.c)
target_link_libraries(awds_intro_wallpaper_checks PRIVATE awds_portable)
add_test(NAME intro_wallpaper_parser COMMAND awds_intro_wallpaper_checks)
add_executable(awds_intro_data_reader_checks ports/tests/intro_data_reader_checks.c
  ports/runtime/intro_original/intro_data_reader.c)
target_include_directories(awds_intro_data_reader_checks PRIVATE ports/runtime/intro_original)
add_test(NAME intro_data_reader COMMAND awds_intro_data_reader_checks)

if(AWDS_BUILD_SDL)
  find_package(SDL2 CONFIG REQUIRED)
  add_executable(awds_asset_viewer ports/windows/main.c)
  target_link_libraries(awds_asset_viewer PRIVATE awds_portable SDL2::SDL2)
endif()

option(AWDS_BUILD_ROM_TESTS "Build original text tests using locally extracted game data" OFF)
if(AWDS_BUILD_ROM_TESTS)
  add_executable(awds_text_checks ports/tests/text_checks.c
    ports/runtime/native_data.c ports/runtime/native_ui_data.c)
  target_link_libraries(awds_text_checks PRIVATE awds_portable)
  add_test(NAME original_text_against_rom COMMAND awds_text_checks
    "${CMAKE_CURRENT_SOURCE_DIR}/build/native/text_checks.bin")
  set_tests_properties(original_text_against_rom PROPERTIES WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
endif()

add_executable(awds_compose_checks ports/tests/compose_checks.c)
target_link_libraries(awds_compose_checks PRIVATE awds_portable)
add_test(NAME background_and_sprite_composition COMMAND awds_compose_checks)
if(AWDS_BUILD_ROM_TESTS)
  add_executable(awds_font_checks ports/tests/font_checks.c
    src/game/main/text/font_draw_glyph.c src/game/main/text/text_get_print_width.c
    ports/runtime/native_data.c ports/runtime/native_ui_data.c)
  target_include_directories(awds_font_checks PRIVATE ports/runtime)
  target_compile_definitions(awds_font_checks PRIVATE AWDS_NATIVE=1)
  target_link_libraries(awds_font_checks PRIVATE awds_portable)
  add_test(NAME original_font_rendering COMMAND awds_font_checks)
  set_tests_properties(original_font_rendering PROPERTIES WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
endif()

add_executable(awds_render_check ports/tests/render_check.c)
target_link_libraries(awds_render_check PRIVATE awds_portable)
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/build/native-assets/jake_portrait.awsp")
  add_test(NAME native_asset_load_and_render COMMAND awds_render_check
    "${CMAKE_CURRENT_SOURCE_DIR}/build/native-assets/res_wall_john_0.awbg"
    "${CMAKE_CURRENT_SOURCE_DIR}/build/native-assets/jake_portrait.awsp"
    "${CMAKE_CURRENT_BINARY_DIR}/render-check.ppm")
endif()

# The original task interpreter is independent of extracted cartridge data.
file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/task_sources.txt" AWDS_TASK_SOURCES)
add_library(awds_tasks STATIC ${AWDS_TASK_SOURCES} ports/runtime/task_runtime.c)
target_include_directories(awds_tasks PUBLIC ports/runtime)
target_link_libraries(awds_tasks PUBLIC awds_portable)
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
  target_compile_options(awds_tasks PRIVATE -fno-strict-aliasing)
endif()
add_executable(awds_task_checks ports/tests/task_checks.c)
target_link_libraries(awds_task_checks PRIVATE awds_tasks)
add_test(NAME original_task_scheduler COMMAND awds_task_checks)
add_executable(awds_linked_display_checks ports/tests/linked_display_checks.c)
add_test(NAME native_linked_display_policy COMMAND awds_linked_display_checks)

option(AWDS_RETAIL_AI_INTEGRATION "Use original retail AI; OFF selects legacy CPU" ON)
option(AWDS_BUILD_BATTLE "Build experimental native menu and battle integration" OFF)
if(AWDS_BUILD_BATTLE)
  find_package(Python3 COMPONENTS Interpreter REQUIRED)
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/campaign_scope.py")
  file(GLOB AWDS_CAMPAIGN_NEW_MAPS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/extracted/AWRE/assets/maps/campaign/0e*.yaml" "${CMAKE_CURRENT_SOURCE_DIR}/extracted/AWRE/assets/maps/campaign/0f*.yaml" "${CMAKE_CURRENT_SOURCE_DIR}/extracted/AWRE/assets/maps/campaign/100*.yaml")
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${AWDS_CAMPAIGN_NEW_MAPS})
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/prepare_corner_panel.py" "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/prepare_day_banner.py" "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/prepare_campaign_entry.py" "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/prepare_campaign_effects.py" "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/prepare_campaign_front.py" "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/prepare_campaign_events.py" "${CMAKE_CURRENT_SOURCE_DIR}/extracted/AWRE/data/main/gCoGraphics_soldiers.inc.c" "${CMAKE_CURRENT_SOURCE_DIR}/extracted/AWRE/assets/maps/campaign/0e1_the_new_black.yaml" "${CMAKE_CURRENT_SOURCE_DIR}/extracted/AWRE/assets/maps/campaign/0e2_max_attacks.yaml" "${CMAKE_CURRENT_SOURCE_DIR}/extracted/AWRE/data/ov001/Ov001_gMissionScript_0e0.inc.c" "${CMAKE_CURRENT_SOURCE_DIR}/extracted/AWRE/data/ov001/Ov001_gMissionScript_0e1.inc.c" "${CMAKE_CURRENT_SOURCE_DIR}/extracted/AWRE/data/ov001/Ov001_gMissionScript_0e2.inc.c" "${CMAKE_CURRENT_SOURCE_DIR}/extracted/AWRE/data/ov001/Ov001_gMapTermsScript_0e0.inc.c" "${CMAKE_CURRENT_SOURCE_DIR}/extracted/AWRE/data/ov001/Ov001_gMapTermsScript_0e1.inc.c" "${CMAKE_CURRENT_SOURCE_DIR}/extracted/AWRE/data/ov001/Ov001_gMapTermsScript_0e2.inc.c" "${CMAKE_CURRENT_SOURCE_DIR}/extracted/AWRE/data/main/gCoGraphics.inc.c" "${CMAKE_CURRENT_SOURCE_DIR}/extracted/AWRE/assets/maps/campaign/0e0_jakes_trial.yaml" "${CMAKE_CURRENT_SOURCE_DIR}/extracted/AWRE/data/main/gCampaignMissions.inc.c" "${CMAKE_CURRENT_SOURCE_DIR}/extracted/AWRE/data/ov001/Ov001_gMissionScript_0e0.inc.c" "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/prepare_intro_original.py" "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/intro_original/ds_offsets.json" "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/prepare_co_info.py" "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/prepare_land.py" "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/prepare_factory.py" "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/battle_sources.txt")
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/extract/arm9_overlays/ov000.bin" AND
     NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/build/native/ui_data.bin")
    execute_process(COMMAND "${Python3_EXECUTABLE}" ports/tools/prepare_native_ui.py
      WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" COMMAND_ERROR_IS_FATAL ANY)
  endif()
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/extract/arm9_overlays/ov001.bin" AND
     (NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/build/native/campaign_events.bin" OR
      NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/build/native/campaign_credits.bin" OR
      NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/build/native/map_catalog.bin"))
    execute_process(COMMAND "${Python3_EXECUTABLE}" ports/tools/prepare_native_campaign.py
      WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" COMMAND_ERROR_IS_FATAL ANY)
  endif()
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/extract/arm9_overlays/ov000.bin" AND
     (NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/build/native/presentation.bin" OR
      NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/build/native/commander_rules.bin" OR
      NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/build/native/startup.bin" OR
      NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/build/native/survival.bin"))
    execute_process(COMMAND "${Python3_EXECUTABLE}" ports/tools/prepare_native_presentation.py
      WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" COMMAND_ERROR_IS_FATAL ANY)
  endif()
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/extract/arm9_overlays/ov004.bin" AND
     NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/build/native/intro_data_v2.bin")
    execute_process(COMMAND "${Python3_EXECUTABLE}" ports/tools/prepare_native_intro.py
      WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" COMMAND_ERROR_IS_FATAL ANY)
  endif()
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/extract/arm9_overlays/ov002.bin" AND
     (NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/build/native/land.bin" OR
      NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/build/native/factory.bin" OR
      NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/build/native/corner.bin" OR
      NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/build/native/cutscene.bin" OR
      NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/build/native/field_v3.bin" OR
      NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/build/native/cpu.bin" OR
      NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/build/native/day.bin" OR
      NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/build/native/tilefx.bin" OR
      NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/build/native/capture.bin" OR
      NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/build/native/objectfx.bin" OR
      NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/build/native/blastfx.bin" OR
      NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/build/native/cargo.bin"))
    execute_process(COMMAND "${Python3_EXECUTABLE}" ports/tools/prepare_native_battle_art.py
      WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" COMMAND_ERROR_IS_FATAL ANY)
  endif()
  foreach(AWDS_PREPARE prepare_battle.py)
    execute_process(COMMAND "${Python3_EXECUTABLE}" "ports/runtime/${AWDS_PREPARE}"
      WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" RESULT_VARIABLE AWDS_PREPARE_STATUS)
    if(NOT AWDS_PREPARE_STATUS EQUAL 0)
      message(FATAL_ERROR "Prepare local native assets with ports/tools/setup_native_assets.py (see docs/setup.md), or restore the private test bundle")
    endif()
  endforeach()
  file(GLOB AWDS_CAPTURE_SOURCE_INPUTS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/game/main/units/capture_*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/game/main/units/property_picture_load.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/game/main/graphics/sprite_anim_*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/game/main/map/map_sprite_task_*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/game/main/map/tile_effect_task_*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/game/main/screen/screen_*shake*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/game/main/screen/screen_flash_*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/game/main/units/unit_crash_scroll_to_unit.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/game/main/units/unit_destroy_task_play_effect_and_remove.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/game/main/tile_effect_task_destroy.c")
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/effect_data_codegen.py"
    "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/prepare_retail_capture.py"
    "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/prepare_tile_effects.py"
    ${AWDS_CAPTURE_SOURCE_INPUTS})
  foreach(AWDS_TILE_SCRIPT gTileEffectTaskScript gScreenShakeScript data_02157480 data_02168f48)
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/extracted/AWRE/data/main/${AWDS_TILE_SCRIPT}.inc.c")
  endforeach()
  file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/boot_sources.txt" AWDS_BOOT_SOURCES)
  file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/battle_sources.txt" AWDS_BATTLE_SOURCES)
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/config/AWRE/data_inc.txt"
    "${CMAKE_CURRENT_SOURCE_DIR}/config/AWRE/arm9/overlays/ov004/symbols.txt"
    "${CMAKE_CURRENT_SOURCE_DIR}/config/AWRE/arm9/overlays/ov004/relocs.txt")
  file(GLOB AWDS_INTRO_SOURCE_INPUTS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/game/ov004/*.c")
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${AWDS_INTRO_SOURCE_INPUTS} "${CMAKE_CURRENT_SOURCE_DIR}/include/game/Unk_ov004_022bf158.h")
  file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/build/gen/native-intro/sources.txt" AWDS_INTRO_SOURCES)
  list(APPEND AWDS_BATTLE_SOURCES ${AWDS_INTRO_SOURCES})
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/prepare_results.py"
    "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/prepare_cos.py")
  if(AWDS_RETAIL_AI_INTEGRATION)
    file(GLOB AWDS_BLAST_SOURCE_INPUTS CONFIGURE_DEPENDS
      "${CMAKE_CURRENT_SOURCE_DIR}/src/game/main/silo/*.c"
      "${CMAKE_CURRENT_SOURCE_DIR}/src/game/main/units/black_bomb_*.c"
      "${CMAKE_CURRENT_SOURCE_DIR}/src/game/main/map/map_object_*hit*.c"
      "${CMAKE_CURRENT_SOURCE_DIR}/src/game/main/map/map_object_destroy_*.c"
      "${CMAKE_CURRENT_SOURCE_DIR}/src/game/main/map/map_hit_task_*.c"
      "${CMAKE_CURRENT_SOURCE_DIR}/src/game/main/map/pipe_seam_*.c"
      "${CMAKE_CURRENT_SOURCE_DIR}/src/game/main/map/func_020ed*.c"
      "${CMAKE_CURRENT_SOURCE_DIR}/src/game/main/func_020ed*.c"
      "${CMAKE_CURRENT_SOURCE_DIR}/src/game/main/units/object_attack_show_hit.c"
      "${CMAKE_CURRENT_SOURCE_DIR}/src/game/main/units/acting_unit_attack_object.c"
      "${CMAKE_CURRENT_SOURCE_DIR}/src/game/main/units/acting_unit_attack_tile.c"
      "${CMAKE_CURRENT_SOURCE_DIR}/src/game/main/graphics/sprite_anim_task_*.c")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${AWDS_BLAST_SOURCE_INPUTS})
    foreach(AWDS_BLAST_SCRIPT data_02168e48 data_02168e78 data_02168f10 data_02168f90 data_02169344 data_02158838 data_02168380 data_02168d68 data_02168e18)
      set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/extracted/AWRE/data/main/${AWDS_BLAST_SCRIPT}.inc.c")
    endforeach()
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
      "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/prepare_retail_ai.py"
      "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/prepare_blast_effects.py"
      "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/prepare_object_effects.py"
      "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/prepare_retail_capture.py"
      "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/prepare_retail_cargo.py"
      "${CMAKE_CURRENT_SOURCE_DIR}/ports/tools/resolve_retail_ai_support.py")
    foreach(AWDS_AI_PREPARE prepare_retail_ai.py ../tools/resolve_retail_ai_support.py)
      execute_process(COMMAND "${Python3_EXECUTABLE}" "ports/runtime/${AWDS_AI_PREPARE}"
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" RESULT_VARIABLE AWDS_AI_STATUS)
      if(NOT AWDS_AI_STATUS EQUAL 0)
        message(FATAL_ERROR "Original AI source preparation failed")
      endif()
    endforeach()
    list(FILTER AWDS_BATTLE_SOURCES EXCLUDE REGEX "^src/game/main/ai/")
    list(FILTER AWDS_BATTLE_SOURCES EXCLUDE REGEX "^build/gen/native-battle/cpu_")
    list(REMOVE_ITEM AWDS_BATTLE_SOURCES ports/runtime/cpu_policy.c ports/runtime/cpu_jump.c)
    file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/retail_ai_sources.txt" AWDS_AI_SOURCES)
    file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/retail_ai_support_sources.txt" AWDS_AI_SUPPORT)
    list(APPEND AWDS_BATTLE_SOURCES ${AWDS_AI_SOURCES} ${AWDS_AI_SUPPORT})
  endif()
  list(APPEND AWDS_BATTLE_SOURCES ${AWDS_BOOT_SOURCES})
  list(REMOVE_DUPLICATES AWDS_BATTLE_SOURCES)
  get_target_property(AWDS_EXISTING_CORE_SOURCES awds_portable SOURCES)
  list(REMOVE_ITEM AWDS_BATTLE_SOURCES ${AWDS_EXISTING_CORE_SOURCES})
  add_library(awds_battle_runtime STATIC ${AWDS_BATTLE_SOURCES})
  target_compile_options(awds_battle_runtime PRIVATE -Wno-unknown-pragmas)
  target_link_libraries(awds_battle_runtime PUBLIC awds_tasks)
  if(AWDS_RETAIL_AI_INTEGRATION)
    target_compile_definitions(awds_battle_runtime PRIVATE AWDS_RETAIL_AI_INTEGRATION=1)
    if(MSVC)
      message(FATAL_ERROR "Original AI SDK setjmp shadowing requires the GNU include transport")
    else()
      # Quote roots must precede the project's SDK headers: libc jump buffers
      # must never be compiled against the original ARM SDK setjmp layout.
      target_compile_options(awds_battle_runtime BEFORE PRIVATE
        "-iquote${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/retail_ai/include"
        "-iquote${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/retail_ai")
    endif()
  endif()
  if(NOT WIN32)
    target_link_libraries(awds_battle_runtime PUBLIC m)
  endif()
  target_include_directories(awds_battle_runtime PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/retail_ai"
    "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/intro_original"
    "${CMAKE_CURRENT_SOURCE_DIR}/build/gen/native-intro"
    "${CMAKE_CURRENT_SOURCE_DIR}/build/gen" "${CMAKE_CURRENT_SOURCE_DIR}/extracted/AWRE")
  if(MSVC)
    target_compile_options(awds_battle_runtime PRIVATE
      "/FI${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/native_startup.h")
  else()
    target_compile_options(awds_battle_runtime PRIVATE -fno-strict-aliasing
      -include "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/native_startup.h")
  endif()
  option(AWDS_EXTENDED_CHECKS "Build historical and extended regression fixtures" OFF)
  option(AWDS_BUILD_ARCHIVED_CHECKS "Build obsolete legacy fixture for historical investigation" OFF)
  if(AWDS_BUILD_ARCHIVED_CHECKS AND NOT AWDS_RETAIL_AI_INTEGRATION)
    add_executable(awds_battle_checks ports/tests/archive/battle_checks.c)
    target_include_directories(awds_battle_checks PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/build/gen")
    target_link_libraries(awds_battle_checks PRIVATE awds_battle_runtime)
    add_test(NAME archived_native_battle_integration COMMAND awds_battle_checks)
    set_tests_properties(archived_native_battle_integration PROPERTIES WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" LABELS "archive")
  endif()
  if(AWDS_RETAIL_AI_INTEGRATION AND AWDS_EXTENDED_CHECKS)
    add_executable(awds_sub_audio_checks ports/tests/sub_audio_checks.c)
    target_link_libraries(awds_sub_audio_checks PRIVATE awds_battle_runtime)
    add_test(NAME native_sub_audio_channel COMMAND awds_sub_audio_checks)
    add_executable(awds_retail_ai_checks ports/tests/retail_ai_checks.c)
    target_link_libraries(awds_retail_ai_checks PRIVATE awds_battle_runtime)
    target_include_directories(awds_retail_ai_checks PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/retail_ai")
    target_compile_options(awds_retail_ai_checks BEFORE PRIVATE "-iquote${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/retail_ai/include")
    add_test(NAME native_retail_ai_services COMMAND awds_retail_ai_checks)
    set_tests_properties(native_retail_ai_services PROPERTIES WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
  endif()
  set(AWDS_CURRENT_CHECKS battle_menu single_menu single_map versus_co_layout)
  if(AWDS_EXTENDED_CHECKS)
    list(APPEND AWDS_CURRENT_CHECKS cutscene co menu versus fuel weather match)
  endif()
  foreach(AWDS_CHECK ${AWDS_CURRENT_CHECKS})
    add_executable(awds_${AWDS_CHECK}_checks ports/tests/${AWDS_CHECK}_checks.c)
    target_link_libraries(awds_${AWDS_CHECK}_checks PRIVATE awds_battle_runtime)
    if(AWDS_RETAIL_AI_INTEGRATION AND AWDS_CHECK STREQUAL "battle_menu")
      target_compile_definitions(awds_battle_menu_checks PRIVATE AWDS_RETAIL_AI_INTEGRATION=1)
      if(NOT MSVC)
        target_compile_options(awds_battle_menu_checks BEFORE PRIVATE "-iquote${CMAKE_CURRENT_SOURCE_DIR}/ports/runtime/retail_ai/include")
      endif()
    endif()
    add_test(NAME native_${AWDS_CHECK}_integration COMMAND awds_${AWDS_CHECK}_checks)
    set_tests_properties(native_${AWDS_CHECK}_integration PROPERTIES WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
  endforeach()
  set_tests_properties(native_versus_co_layout_integration PROPERTIES ENVIRONMENT
    "AWDS_SAVE_FORMAT=native;AWDS_VERSUS_SKILLS=${CMAKE_CURRENT_BINARY_DIR}/versus-co-layout.skills;AWDS_NATIVE_IMPORT=${CMAKE_CURRENT_BINARY_DIR}/versus-co-layout.seed")
  add_test(NAME native_optional_free_transport COMMAND awds_battle_menu_checks --free-transport)
  set_tests_properties(native_optional_free_transport PROPERTIES WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" ENVIRONMENT "AWDS_SAVE=${CMAKE_CURRENT_BINARY_DIR}/free-transport-regression.save")
  add_test(NAME native_optional_free_transport_native_save COMMAND awds_battle_menu_checks --free-transport-save)
  set_tests_properties(native_optional_free_transport_native_save PROPERTIES WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" ENVIRONMENT "AWDS_SAVE_FORMAT=native;AWDS_SAVE=${CMAKE_CURRENT_BINARY_DIR}/free-transport-native.save")
  add_test(NAME native_optional_free_transport_retail_save COMMAND awds_battle_menu_checks --free-transport-save)
  set_tests_properties(native_optional_free_transport_retail_save PROPERTIES WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" ENVIRONMENT "AWDS_SAVE_FORMAT=retail;AWDS_SAVE=${CMAKE_CURRENT_BINARY_DIR}/free-transport-retail-unused.save;AWDS_RETAIL_SAVE=${CMAKE_CURRENT_BINARY_DIR}/free-transport-retail.sav")
  foreach(AWDS_CUSTOM_FORMAT native retail)
    set(AWDS_CUSTOM_DIR "${CMAKE_CURRENT_BINARY_DIR}/custom-versus-${AWDS_CUSTOM_FORMAT}")
    file(MAKE_DIRECTORY "${AWDS_CUSTOM_DIR}")
    add_test(NAME native_custom_versus_${AWDS_CUSTOM_FORMAT} COMMAND awds_battle_menu_checks --custom-versus)
    set_tests_properties(native_custom_versus_${AWDS_CUSTOM_FORMAT} PROPERTIES
      WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
      ENVIRONMENT "AWDS_DESIGN_DIR=${AWDS_CUSTOM_DIR};AWDS_SAVE_FORMAT=${AWDS_CUSTOM_FORMAT};AWDS_SAVE=${AWDS_CUSTOM_DIR}/battle.save;AWDS_RETAIL_SAVE=${AWDS_CUSTOM_DIR}/retail.sav;AWDS_NATIVE_IMPORT=${AWDS_CUSTOM_DIR}/import.save;AWDS_VERSUS_SKILLS=${AWDS_CUSTOM_DIR}/skills")
  endforeach()
  add_test(NAME native_history_integration COMMAND awds_battle_menu_checks --history)
  set_tests_properties(native_history_integration PROPERTIES WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" ENVIRONMENT "AWDS_SAVE=${CMAKE_CURRENT_BINARY_DIR}/history-regression.save")
  add_test(NAME native_war_room_integration COMMAND awds_battle_menu_checks --war-room)
  set_tests_properties(native_war_room_integration PROPERTIES WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" ENVIRONMENT "AWDS_SAVE=${CMAKE_CURRENT_BINARY_DIR}/war-room-regression.save")
  if(AWDS_RETAIL_AI_INTEGRATION)
    add_test(NAME native_delete_unit_and_clouds COMMAND awds_battle_menu_checks --delete-unit)
    set_tests_properties(native_delete_unit_and_clouds PROPERTIES WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" ENVIRONMENT "AWDS_SAVE=${CMAKE_CURRENT_BINARY_DIR}/delete-unit-regression.save")
  endif()
  add_test(NAME native_battlefield_ambient COMMAND awds_battle_menu_checks --ambient)
  set_tests_properties(native_battlefield_ambient PROPERTIES WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" ENVIRONMENT "AWDS_SAVE=${CMAKE_CURRENT_BINARY_DIR}/ambient-regression.save")
  add_test(NAME native_hq_army_styles COMMAND awds_battle_menu_checks --hq-styles)
  set_tests_properties(native_hq_army_styles PROPERTIES WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" ENVIRONMENT "AWDS_SAVE=${CMAKE_CURRENT_BINARY_DIR}/hq-style-regression.save")
  add_test(NAME native_retail_results COMMAND awds_battle_menu_checks --retail-results)
  add_test(NAME native_campaign_power_meter COMMAND awds_battle_menu_checks --campaign-power-meter)
  set_tests_properties(native_campaign_power_meter PROPERTIES
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    ENVIRONMENT "AWDS_SAVE=${CMAKE_CURRENT_BINARY_DIR}/campaign-power-meter.save;AWDS_CAMPAIGN_SAVE=${CMAKE_CURRENT_BINARY_DIR}/campaign-power-meter.progress")
  if(AWDS_RETAIL_AI_INTEGRATION)
    # Each mission has an isolated process and disposable native profile.
    foreach(AWDS_AUDIT_HARD RANGE 0 1)
      foreach(AWDS_AUDIT_MISSION RANGE 1 28)
        set(AWDS_AUDIT_TEST "native_campaign_opening_${AWDS_AUDIT_HARD}_${AWDS_AUDIT_MISSION}")
        add_test(NAME ${AWDS_AUDIT_TEST} COMMAND awds_battle_menu_checks --campaign-opening-audit ${AWDS_AUDIT_MISSION} ${AWDS_AUDIT_HARD})
        set_tests_properties(${AWDS_AUDIT_TEST} PROPERTIES
          WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" TIMEOUT 30
          ENVIRONMENT "AWDS_SAVE_FORMAT=native;AWDS_SAVE=${CMAKE_CURRENT_BINARY_DIR}/${AWDS_AUDIT_TEST}.save;AWDS_CAMPAIGN_SAVE=${CMAKE_CURRENT_BINARY_DIR}/${AWDS_AUDIT_TEST}.progress")
      endforeach()
    endforeach()
    foreach(AWDS_AUDIT_CASE early-battles after-10 after-12 mission9)
      if(AWDS_AUDIT_CASE STREQUAL "mission9")
        set(AWDS_AUDIT_ARG "--mission9")
      else()
        set(AWDS_AUDIT_ARG "--campaign-${AWDS_AUDIT_CASE}")
      endif()
      add_test(NAME native_campaign_audit_${AWDS_AUDIT_CASE} COMMAND awds_battle_menu_checks ${AWDS_AUDIT_ARG})
      set_tests_properties(native_campaign_audit_${AWDS_AUDIT_CASE} PROPERTIES
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" TIMEOUT 120
        ENVIRONMENT "AWDS_SAVE_FORMAT=native;AWDS_SAVE=${CMAKE_CURRENT_BINARY_DIR}/campaign-audit-${AWDS_AUDIT_CASE}.save;AWDS_CAMPAIGN_SAVE=${CMAKE_CURRENT_BINARY_DIR}/campaign-audit-${AWDS_AUDIT_CASE}.progress")
    endforeach()
  endif()
  add_test(NAME native_power_highlight_timing COMMAND awds_battle_menu_checks --power-highlight-timing)
  add_test(NAME native_active_power_glow COMMAND awds_battle_menu_checks --active-power-glow)
  if(AWDS_RETAIL_AI_INTEGRATION)
    add_test(NAME native_repeated_dual_strikes COMMAND awds_battle_menu_checks --repeated-tags)
  endif()
  add_test(NAME native_co_music_integration COMMAND awds_battle_menu_checks --co-music)
  set_tests_properties(native_co_music_integration PROPERTIES
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    ENVIRONMENT "AWDS_SAVE=${CMAKE_CURRENT_BINARY_DIR}/co-music-regression.save")
  if(AWDS_RETAIL_AI_INTEGRATION)
    add_test(NAME native_field_destruction COMMAND awds_battle_menu_checks --field-destruction)
    set_tests_properties(native_field_destruction PROPERTIES WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
    add_test(NAME native_retail_special_suspend COMMAND awds_battle_menu_checks --retail-special-suspend)
    set_tests_properties(native_retail_special_suspend PROPERTIES WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
    add_test(NAME native_campaign_finale COMMAND awds_battle_menu_checks --campaign-finale)
    set_tests_properties(native_campaign_finale PROPERTIES
      WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
      ENVIRONMENT "AWDS_SAVE=${CMAKE_CURRENT_BINARY_DIR}/campaign-finale.save;AWDS_CAMPAIGN_SAVE=${CMAKE_CURRENT_BINARY_DIR}/campaign-finale.progress")
    add_test(NAME native_campaign_after_omens COMMAND awds_battle_menu_checks --campaign-after-15)
    set_tests_properties(native_campaign_after_omens PROPERTIES
      WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
      ENVIRONMENT "AWDS_SAVE=${CMAKE_CURRENT_BINARY_DIR}/campaign-after-omens.save;AWDS_CAMPAIGN_SAVE=${CMAKE_CURRENT_BINARY_DIR}/campaign-after-omens.progress")
    add_test(NAME native_campaign_labs COMMAND awds_battle_menu_checks --campaign-labs)
    set_tests_properties(native_campaign_labs PROPERTIES
      WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
      ENVIRONMENT "AWDS_SAVE=${CMAKE_CURRENT_BINARY_DIR}/campaign-labs.save")
  endif()
  if(AWDS_EXTENDED_CHECKS)
  add_test(NAME native_battle_reactions COMMAND awds_cutscene_checks --reactions)
  set_tests_properties(native_battle_reactions PROPERTIES WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
  endif()
  # Optional virtual-device exercise of the same dynamically loaded SDL backend.
  if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    add_library(awds_controller_virtual SHARED ports/windows/controller_input.c)
    target_link_libraries(awds_controller_virtual PRIVATE ${CMAKE_DL_LIBS})
    add_test(NAME native_sdl_virtual_controller COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/ports/tests/test_controller_virtual.py" "$<TARGET_FILE:awds_controller_virtual>")
    set_tests_properties(native_sdl_virtual_controller PROPERTIES SKIP_RETURN_CODE 77)
  endif()
  add_executable(awds_battle_live ports/windows/battle_main.c ports/windows/sdl_runtime.c ports/windows/controller_input.c)
  if(WIN32)
    enable_language(RC)
    # Embed the game icon in the executable for Explorer and Windows shortcuts.
    # Explicitly depend on the artwork so icon edits trigger a resource rebuild.
    set(game_icon_resource "${CMAKE_CURRENT_BINARY_DIR}/game_icon.rc")
    configure_file(ports/windows/game_icon.rc.in "${game_icon_resource}" @ONLY)
    set_source_files_properties("${game_icon_resource}" PROPERTIES
      OBJECT_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/ports/windows/assets/aosds-game-icon.ico")
    target_sources(awds_battle_live PRIVATE "${game_icon_resource}")
  endif()
  aosds_version_resource(awds_battle_live "Native game")
  target_link_libraries(awds_battle_live PRIVATE awds_battle_runtime ${CMAKE_DL_LIBS})
  if(TARGET awds_launcher)
    # Building the playable EXE also builds its companion launcher.
    add_dependencies(awds_battle_live awds_launcher)
  endif()
  if(AWDS_RETAIL_AI_INTEGRATION)
    # Renderer/tick hooks in battle_main.c must match the selected library.
    target_compile_definitions(awds_battle_live PRIVATE AWDS_RETAIL_AI_INTEGRATION=1)
  endif()
  add_test(NAME native_release_startup_diagnostics COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/ports/tests/check_release_startup.py" "$<TARGET_FILE:awds_battle_live>")
  add_test(NAME native_display_default_integration COMMAND awds_battle_live --display-smoke)
  add_test(NAME native_audio_integration COMMAND awds_battle_live --audio-smoke)
  set_tests_properties(native_display_default_integration native_audio_integration PROPERTIES
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    ENVIRONMENT "SDL_VIDEODRIVER=dummy;SDL_AUDIODRIVER=dummy")
  if(AWDS_RETAIL_AI_INTEGRATION)
    foreach(layout single dual)
      if(layout STREQUAL "single")
        set(ds_display_arg -s)
      else()
        set(ds_display_arg -ds)
      endif()
      add_test(NAME native_ds_battle_${layout}_integration COMMAND awds_battle_live ${ds_display_arg} --ds-launch-smoke)
      set_tests_properties(native_ds_battle_${layout}_integration PROPERTIES
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        RUN_SERIAL TRUE
        ENVIRONMENT "SDL_VIDEODRIVER=dummy;SDL_AUDIODRIVER=dummy;AWDS_SAVE_FORMAT=native;AWDS_SAVE=${CMAKE_CURRENT_BINARY_DIR}/ds-${layout}.save;AWDS_NATIVE_IMPORT=${CMAKE_CURRENT_BINARY_DIR}/ds-${layout}.seed;AWDS_RETAIL_SAVE=${CMAKE_CURRENT_BINARY_DIR}/ds-${layout}.sav;AWDS_VERSUS_SKILLS=${CMAKE_CURRENT_BINARY_DIR}/ds-${layout}.skills;AWDS_CAMPAIGN_SAVE=${CMAKE_CURRENT_BINARY_DIR}/ds-${layout}.progress")
    endforeach()
    add_test(NAME native_linked_campaign_single_integration COMMAND awds_battle_live -s --campaign-smoke-9)
    set_tests_properties(native_linked_campaign_single_integration PROPERTIES
      WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" RUN_SERIAL TRUE
      ENVIRONMENT "SDL_VIDEODRIVER=dummy;SDL_AUDIODRIVER=dummy;AWDS_SAVE_FORMAT=native;AWDS_SAVE=${CMAKE_CURRENT_BINARY_DIR}/linked-campaign-single.save;AWDS_RETAIL_SAVE=${CMAKE_CURRENT_BINARY_DIR}/linked-campaign-single.sav;AWDS_NATIVE_IMPORT=${CMAKE_CURRENT_BINARY_DIR}/linked-campaign-single.seed;AWDS_CAMPAIGN_SAVE=${CMAKE_CURRENT_BINARY_DIR}/linked-campaign-single.progress;AWDS_VERSUS_SKILLS=${CMAKE_CURRENT_BINARY_DIR}/linked-campaign-single.skills")
  endif()
  if(AWDS_EXTENDED_CHECKS)
    add_test(NAME native_display_single_integration COMMAND awds_battle_live -s --display-smoke)
    set_tests_properties(native_display_single_integration PROPERTIES
      WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
      ENVIRONMENT "SDL_VIDEODRIVER=dummy;SDL_AUDIODRIVER=dummy")
  endif()
endif()

# Real-time SDAT driver.
option(AWDS_BUILD_AUDIO_DRIVER_PROBE "Build the experimental real-time SDAT driver probe" OFF)
# Ignore old opt-in switch even if a pre-V2.19 CMake cache retained OFF.
if(AWDS_BUILD_AUDIO_DRIVER_PROBE OR AWDS_BUILD_BATTLE)
  add_library(awds_audio_driver_probe STATIC
    ports/audio_driver/driver_probe.c
    ports/audio_driver/driver_stream.c
    ports/audio_driver/driver_runtime.c
    third_party/khdays-sound/channels.c
    third_party/khdays-sound/mix_ds.c
    third_party/khdays-sound/mix_pc.c
    third_party/khdays-sound/snd7_alarm.c
    third_party/khdays-sound/snd7_bank.c
    third_party/khdays-sound/snd7_channel.c
    third_party/khdays-sound/snd7_command.c
    third_party/khdays-sound/snd7_driver.c
    third_party/khdays-sound/snd7_hw.c
    third_party/khdays-sound/snd7_os.c
    third_party/khdays-sound/snd7_seq.c
    third_party/khdays-sound/snd7_tables.c)
  target_include_directories(awds_audio_driver_probe PUBLIC ports/audio_driver PRIVATE third_party/khdays-sound)
  if(NOT MSVC)
    target_link_libraries(awds_audio_driver_probe PUBLIC m)
  endif()
  add_executable(awds_audio_probe ports/audio_driver/probe_main.c)
  target_link_libraries(awds_audio_probe PRIVATE awds_audio_driver_probe)
  add_executable(awds_audio_runtime_checks ports/audio_driver/runtime_checks.c)
  target_link_libraries(awds_audio_runtime_checks PRIVATE awds_audio_driver_probe)
endif()

if(TARGET awds_battle_live)
  target_link_libraries(awds_battle_live PRIVATE awds_audio_driver_probe)
endif()
