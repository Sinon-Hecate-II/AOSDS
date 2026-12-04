# `ports/runtime/frontend_design_tools.inc.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/frontend_design_tools.inc.c) · 680 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static PortDesignRect design_army_button(unsigned army)` | [24–28](../../../ports/runtime/frontend_design_tools.inc.c#L24-L28) | `port_design_retail_army` |
| `static unsigned design_active_armies(void)` | [31–34](../../../ports/runtime/frontend_design_tools.inc.c#L31-L34) | — |
| `static unsigned design_file_slots(void)` | [46](../../../ports/runtime/frontend_design_tools.inc.c#L46) | — |
| `static int design_slot_exists(unsigned slot)` | [47–54](../../../ports/runtime/frontend_design_tools.inc.c#L47-L54) | `port_retail_save_enabled`, `port_retail_design_map`, `design_slot_path`, `design_open_slot`, `fclose` |
| `static int design_read_slot_record(unsigned slot,DesignMapRecord *out)` | [56–70](../../../ports/runtime/frontend_design_tools.inc.c#L56-L70) | `port_retail_design_map`, `port_retail_save_enabled`, `port_retail_design_record_valid`, `design_slot_path`, `design_open_slot`, `fread`, `fgetc`, `ferror`, `fclose` |
| `static void design_refresh_slot_previews(void)` | [71–77](../../../ports/runtime/frontend_design_tools.inc.c#L71-L77) | `memset`, `design_file_slots`, `design_slot_exists`, `design_read_slot_record` |
| `static int design_any_slot(void)` | [78–82](../../../ports/runtime/frontend_design_tools.inc.c#L78-L82) | `design_file_slots` |
| `static void design_show_no_data(void)` | [83–86](../../../ports/runtime/frontend_design_tools.inc.c#L83-L86) | `port_unit_audio_effect` |
| `static int design_no_data_input(void)` | [87–93](../../../ports/runtime/frontend_design_tools.inc.c#L87-L93) | — |
| `static int design_preview_slot(void)` | [94–100](../../../ports/runtime/frontend_design_tools.inc.c#L94-L100) | — |
| `static int design_is_popup(void)` | [101–106](../../../ports/runtime/frontend_design_tools.inc.c#L101-L106) | — |
| `static unsigned design_palette_armies(void)` | [107–110](../../../ports/runtime/frontend_design_tools.inc.c#L107-L110) | `design_active_armies` |
| `static unsigned design_palette_army(void)` | [111–114](../../../ports/runtime/frontend_design_tools.inc.c#L111-L114) | — |
| `static void design_palette_apply_army(unsigned page)` | [115–122](../../../ports/runtime/frontend_design_tools.inc.c#L115-L122) | — |
| `static int design_is_palette(enum DesignPanel p)` | [123](../../../ports/runtime/frontend_design_tools.inc.c#L123) | — |
| `static void design_palette_set_army(unsigned page)` | [124–130](../../../ports/runtime/frontend_design_tools.inc.c#L124-L130) | `design_palette_army`, `port_unit_audio_effect` |
| `static int design_palette_selectable(unsigned i)` | [131–136](../../../ports/runtime/frontend_design_tools.inc.c#L131-L136) | — |
| `static void design_set_panel(enum DesignPanel panel,unsigned selection)` | [137–147](../../../ports/runtime/frontend_design_tools.inc.c#L137-L147) | `design_refresh_slot_previews`, `design_is_palette` |
| `static void design_show_panel(enum DesignPanel panel,unsigned selection)` | [148–169](../../../ports/runtime/frontend_design_tools.inc.c#L148-L169) | `design_is_palette`, `port_unit_audio_effect`, `design_set_panel` |
| `static void design_open_toolbar_panel(enum DesignPanel panel,unsigned selection)` | [170–174](../../../ports/runtime/frontend_design_tools.inc.c#L170-L174) | — |
| `static void design_start_operation(enum DesignTransition kind,unsigned target,unsigned delay)` | [178–183](../../../ports/runtime/frontend_design_tools.inc.c#L178-L183) | `port_unit_audio_effect` |
| `static void design_transition_tick(void)` | [184–227](../../../ports/runtime/frontend_design_tools.inc.c#L184-L227) | `port_design_toolbar_x`, `port_unit_audio_effect`, `port_design_palette_window`, `design_palette_apply_army`, `design_fill_map`, `design_load_slot_checked`, `design_save_slot_checked`, `design_set_panel` |
| `static const u8 *design_confirm_text(void)` | [230–242](../../../ports/runtime/frontend_design_tools.inc.c#L230-L242) | `Text_Get` |
| `static unsigned design_confirm_question(char *out,size_t size)` | [243–249](../../../ports/runtime/frontend_design_tools.inc.c#L243-L249) | `design_confirm_text` |
| `static unsigned design_confirm_visible(void)` | [250–255](../../../ports/runtime/frontend_design_tools.inc.c#L250-L255) | `design_confirm_question` |
| `static int design_confirm_ready(void)` | [256–260](../../../ports/runtime/frontend_design_tools.inc.c#L256-L260) | `design_confirm_question` |
| `static void design_confirm(enum DesignConfirmAction action,unsigned target,enum DesignPanel parent)` | [261–267](../../../ports/runtime/frontend_design_tools.inc.c#L261-L267) | `design_show_panel` |
| `static void design_back_panel(void)` | [268–278](../../../ports/runtime/frontend_design_tools.inc.c#L268-L278) | `design_show_panel` |
| `static void design_begin_name(unsigned slot)` | [279–285](../../../ports/runtime/frontend_design_tools.inc.c#L279-L285) | `port_design_name_copy`, `design_show_panel` |
| `static void design_name_delete(void)` | [286–289](../../../ports/runtime/frontend_design_tools.inc.c#L286-L289) | `strlen`, `port_unit_audio_effect` |
| `static void design_name_activate(unsigned key)` | [290–300](../../../ports/runtime/frontend_design_tools.inc.c#L290-L300) | `design_confirm`, `design_name_delete`, `port_design_name_nonblank`, `Text_GetPrintWidth`, `port_design_name_append`, `port_design_name_char`, `port_unit_audio_effect` |
| `static int design_name_prompt_input(void)` | [303–308](../../../ports/runtime/frontend_design_tools.inc.c#L303-L308) | — |
| `static int design_name_keys(u16 pressed,u16 repeat)` | [309–320](../../../ports/runtime/frontend_design_tools.inc.c#L309-L320) | `design_name_prompt_input`, `port_design_name_move`, `port_unit_audio_effect`, `design_name_delete`, `design_name_activate` |
| `static void design_load_slot_checked(unsigned slot)` | [321–337](../../../ports/runtime/frontend_design_tools.inc.c#L321-L337) | `design_slot_exists`, `memcpy`, `design_load` |
| `static void design_save_slot_checked(unsigned slot)` | [338–352](../../../ports/runtime/frontend_design_tools.inc.c#L338-L352) | `Text_Get`, `memcpy`, `memset`, `strlen`, `design_save`, `strcmp` |
| `static void design_fill_map(unsigned item)` | [353–370](../../../ports/runtime/frontend_design_tools.inc.c#L353-L370) | `memcpy`, `design_generate_map`, `design_find_retail_code`, `design_refit_generated_draft`, `port_map_editor_reset_view` |
| `static unsigned design_panel_count(void)` | [372–385](../../../ports/runtime/frontend_design_tools.inc.c#L372-L385) | `ARRAY_COUNT`, `design_file_slots`, `design_palette_count` |
| `static PortDesignRect design_popup_box(void)` | [387–396](../../../ports/runtime/frontend_design_tools.inc.c#L387-L396) | `design_panel_count` |
| `static PortDesignRect design_popup_row(unsigned row)` | [397–402](../../../ports/runtime/frontend_design_tools.inc.c#L397-L402) | `port_design_slot_row`, `design_popup_box` |
| `static void design_choose_tool(enum DesignToolbarButton tool)` | [403–409](../../../ports/runtime/frontend_design_tools.inc.c#L403-L409) | — |
| `static void design_pick_cursor(int units)` | [413–441](../../../ports/runtime/frontend_design_tools.inc.c#L413-L441) | `design_unit_at`, `design_palette_count`, `design_selected_unit`, `design_choose_tool`, `port_unit_audio_effect`, `design_terrain_at`, `design_brush_tile`, `MAP_TILE_OWNER`, `ARRAY_COUNT`, `MAP_TILE_TERRAIN`, `design_active_armies` |
| `static void design_pick_tool(void)` | [442–445](../../../ports/runtime/frontend_design_tools.inc.c#L442-L445) | `design_pick_cursor` |
| `static void design_use_tool(void)` | [447–459](../../../ports/runtime/frontend_design_tools.inc.c#L447-L459) | `design_pick_tool`, `design_apply_legacy_brush`, `design_retail_place_unit`, `design_retail_paint` |
| `static int design_request_play(void)` | [461–468](../../../ports/runtime/frontend_design_tools.inc.c#L461-L468) | `design_can_play`, `port_diagnostic` |
| `static int design_panel_confirm(void)` | [470–527](../../../ports/runtime/frontend_design_tools.inc.c#L470-L527) | `design_show_panel`, `design_confirm`, `design_begin_name`, `design_any_slot`, `design_show_no_data`, `design_file_slots`, `design_start_operation`, `design_confirm_ready`, `port_unit_audio_effect`, `design_back_panel`, `memset`, `memcpy`, `strlen`, `design_palette_selectable`, `design_choose_tool` |
| `static int design_panel_keys(u16 pressed,u16 repeat)` | [529–568](../../../ports/runtime/frontend_design_tools.inc.c#L529-L568) | `design_no_data_input`, `design_name_keys`, `design_confirm_ready`, `design_back_panel`, `design_panel_confirm`, `design_panel_count`, `port_unit_audio_effect`, `design_is_popup`, `port_design_retail_move`, `design_palette_selectable`, `port_design_palette_move`, `design_palette_armies`, `design_palette_set_army`, `design_palette_army` |
| `static void design_apply_pointer_tile(int x,int y)` | [571–577](../../../ports/runtime/frontend_design_tools.inc.c#L571-L577) | `design_use_tool` |
| `static void design_stroke(int x,int y)` | [579–605](../../../ports/runtime/frontend_design_tools.inc.c#L579-L605) | `port_camera_screen_tile`, `design_width`, `design_height`, `abs`, `design_apply_pointer_tile` |
| `static int design_click(int x,int y)` | [607–680](../../../ports/runtime/frontend_design_tools.inc.c#L607-L680) | `design_guide_advance`, `design_no_data_input`, `design_name_prompt_input`, `port_design_name_hit`, `design_name_activate`, `design_back_panel`, `design_panel_confirm`, `port_design_contains`, `design_show_panel`, `design_palette_armies`, `design_army_button`, `design_palette_set_army`, `port_unit_audio_effect`, `design_panel_count`, `design_palette_selectable`, `port_design_retail_entry`, `port_design_palette_hit`, `design_confirm_ready` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static const unsigned design_fill_terrain[]` | [10](../../../ports/runtime/frontend_design_tools.inc.c#L10) | `static const unsigned design_fill_terrain[]={TERRAIN_SEA,TERRAIN_PLAIN,TERRAIN_MOUNTAIN,TERRAIN_WOOD};` |
| `static enum DesignConfirmAction design_confirm_action` | [12](../../../ports/runtime/frontend_design_tools.inc.c#L12) | `static enum DesignConfirmAction design_confirm_action;` |
| `static unsigned design_confirm_target` | [13](../../../ports/runtime/frontend_design_tools.inc.c#L13) | `static unsigned design_confirm_target;` |
| `static enum DesignPanel design_confirm_parent` | [14](../../../ports/runtime/frontend_design_tools.inc.c#L14) | `static enum DesignPanel design_confirm_parent;` |
| `static const PortDesignRect design_palette_back` | [29](../../../ports/runtime/frontend_design_tools.inc.c#L29) | `static const PortDesignRect design_palette_back={224,160,32,32};` |
| `static int design_slot_present[DESIGN_SLOTS]` | [36](../../../ports/runtime/frontend_design_tools.inc.c#L36) | `static int design_slot_present[DESIGN_SLOTS],design_slot_valid[DESIGN_SLOTS];` |
| `static DesignMapRecord design_slot_records[DESIGN_SLOTS]` | [37](../../../ports/runtime/frontend_design_tools.inc.c#L37) | `static DesignMapRecord design_slot_records[DESIGN_SLOTS];` |
| `static char design_name_edit[PORT_NAME_CAPACITY]` | [38](../../../ports/runtime/frontend_design_tools.inc.c#L38) | `static char design_name_edit[PORT_NAME_CAPACITY];` |
| `static unsigned design_name_target` | [39](../../../ports/runtime/frontend_design_tools.inc.c#L39) | `static unsigned design_name_target,design_name_cursor;` |
| `static int design_name_column` | [40](../../../ports/runtime/frontend_design_tools.inc.c#L40) | `static int design_name_column;` |
| `static const char *design_name_message` | [41](../../../ports/runtime/frontend_design_tools.inc.c#L41) | `static const char *design_name_message;` |
| `static int design_name_intro` | [42](../../../ports/runtime/frontend_design_tools.inc.c#L42) | `static int design_name_intro;` |
| `static unsigned design_name_prompt_frame` | [43](../../../ports/runtime/frontend_design_tools.inc.c#L43) | `static unsigned design_name_prompt_frame;` |
| `static int design_confirm_forced` | [44](../../../ports/runtime/frontend_design_tools.inc.c#L44) | `static int design_confirm_forced;` |
| `static int design_save_success` | [45](../../../ports/runtime/frontend_design_tools.inc.c#L45) | `static int design_save_success;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `design_slot_exists` ([47–54](../../../ports/runtime/frontend_design_tools.inc.c#L47-L54)): `char path[1024]` ([50](../../../ports/runtime/frontend_design_tools.inc.c#L50)); `FILE *f` ([51](../../../ports/runtime/frontend_design_tools.inc.c#L51))
- `design_read_slot_record` ([56–70](../../../ports/runtime/frontend_design_tools.inc.c#L56-L70)): `const DesignMapRecord *imported` ([59](../../../ports/runtime/frontend_design_tools.inc.c#L59)); `char path[1024]` ([64](../../../ports/runtime/frontend_design_tools.inc.c#L64)); `FILE *f` ([65](../../../ports/runtime/frontend_design_tools.inc.c#L65)); `int valid` ([66](../../../ports/runtime/frontend_design_tools.inc.c#L66))
- `design_show_panel` ([148–169](../../../ports/runtime/frontend_design_tools.inc.c#L148-L169)): `int from_name_confirm` ([161](../../../ports/runtime/frontend_design_tools.inc.c#L161))
- `design_transition_tick` ([184–227](../../../ports/runtime/frontend_design_tools.inc.c#L184-L227)): `unsigned age` ([186](../../../ports/runtime/frontend_design_tools.inc.c#L186)); `int finish` ([187](../../../ports/runtime/frontend_design_tools.inc.c#L187)); `enum DesignTransition kind` ([208](../../../ports/runtime/frontend_design_tools.inc.c#L208)); `unsigned tail` ([219](../../../ports/runtime/frontend_design_tools.inc.c#L219))
- `design_confirm_text` ([230–242](../../../ports/runtime/frontend_design_tools.inc.c#L230-L242)): `u32 id` ([232](../../../ports/runtime/frontend_design_tools.inc.c#L232))
- `design_confirm_question` ([243–249](../../../ports/runtime/frontend_design_tools.inc.c#L243-L249)): `const u8 *p` ([245](../../../ports/runtime/frontend_design_tools.inc.c#L245)); `unsigned n` ([245](../../../ports/runtime/frontend_design_tools.inc.c#L245))
- `design_confirm_visible` ([250–255](../../../ports/runtime/frontend_design_tools.inc.c#L250-L255)): `unsigned n` ([252](../../../ports/runtime/frontend_design_tools.inc.c#L252)); `unsigned shown` ([254](../../../ports/runtime/frontend_design_tools.inc.c#L254))
- `design_name_delete` ([286–289](../../../ports/runtime/frontend_design_tools.inc.c#L286-L289)): `size_t n` ([288](../../../ports/runtime/frontend_design_tools.inc.c#L288))
- `design_name_keys` ([309–320](../../../ports/runtime/frontend_design_tools.inc.c#L309-L320)): `int dx` ([312](../../../ports/runtime/frontend_design_tools.inc.c#L312)); `unsigned old` ([313](../../../ports/runtime/frontend_design_tools.inc.c#L313))
- `design_load_slot_checked` ([321–337](../../../ports/runtime/frontend_design_tools.inc.c#L321-L337)): `DesignMapRecord old` ([325](../../../ports/runtime/frontend_design_tools.inc.c#L325)); `u8 old_tiles[sizeof(design_tiles)]` ([326](../../../ports/runtime/frontend_design_tools.inc.c#L326)); `unsigned old_slot` ([328](../../../ports/runtime/frontend_design_tools.inc.c#L328)); `int dirty` ([329](../../../ports/runtime/frontend_design_tools.inc.c#L329))
- `design_save_slot_checked` ([338–352](../../../ports/runtime/frontend_design_tools.inc.c#L338-L352)): `unsigned old_slot` ([340](../../../ports/runtime/frontend_design_tools.inc.c#L340)); `int dirty` ([340](../../../ports/runtime/frontend_design_tools.inc.c#L340)); `char old_name[16]` ([341](../../../ports/runtime/frontend_design_tools.inc.c#L341)); `u8 old_terminator` ([341](../../../ports/runtime/frontend_design_tools.inc.c#L341)); `int temporary_name` ([341](../../../ports/runtime/frontend_design_tools.inc.c#L341)); `const char *fallback` ([343](../../../ports/runtime/frontend_design_tools.inc.c#L343)); `size_t n` ([345](../../../ports/runtime/frontend_design_tools.inc.c#L345))
- `design_fill_map` ([353–370](../../../ports/runtime/frontend_design_tools.inc.c#L353-L370)): `char name[sizeof(design_retail_map->name)]` ([357](../../../ports/runtime/frontend_design_tools.inc.c#L357)); `unsigned code` ([362](../../../ports/runtime/frontend_design_tools.inc.c#L362)); `unsigned n` ([364](../../../ports/runtime/frontend_design_tools.inc.c#L364))
- `design_popup_box` ([387–396](../../../ports/runtime/frontend_design_tools.inc.c#L387-L396)): `unsigned n` ([389](../../../ports/runtime/frontend_design_tools.inc.c#L389))
- `design_popup_row` ([397–402](../../../ports/runtime/frontend_design_tools.inc.c#L397-L402)): `PortDesignRect box` ([400](../../../ports/runtime/frontend_design_tools.inc.c#L400))
- `design_choose_tool` ([403–409](../../../ports/runtime/frontend_design_tools.inc.c#L403-L409)): `int units` ([405](../../../ports/runtime/frontend_design_tools.inc.c#L405))
- `design_pick_cursor` ([413–441](../../../ports/runtime/frontend_design_tools.inc.c#L413-L441)): `unsigned code` ([416](../../../ports/runtime/frontend_design_tools.inc.c#L416)); `unsigned owner` ([418](../../../ports/runtime/frontend_design_tools.inc.c#L418)); `unsigned tile` ([429](../../../ports/runtime/frontend_design_tools.inc.c#L429)); `unsigned owner` ([432](../../../ports/runtime/frontend_design_tools.inc.c#L432))
- `design_panel_confirm` ([470–527](../../../ports/runtime/frontend_design_tools.inc.c#L470-L527)): `enum DesignPanel panel` ([472](../../../ports/runtime/frontend_design_tools.inc.c#L472)); `unsigned item` ([473](../../../ports/runtime/frontend_design_tools.inc.c#L473))
- `design_panel_keys` ([529–568](../../../ports/runtime/frontend_design_tools.inc.c#L529-L568)): `unsigned count` ([539](../../../ports/runtime/frontend_design_tools.inc.c#L539)); `int dx` ([541](../../../ports/runtime/frontend_design_tools.inc.c#L541)); `int dy` ([542](../../../ports/runtime/frontend_design_tools.inc.c#L542)); `unsigned old` ([544](../../../ports/runtime/frontend_design_tools.inc.c#L544)); `int delta` ([544](../../../ports/runtime/frontend_design_tools.inc.c#L544)); `int delta` ([548](../../../ports/runtime/frontend_design_tools.inc.c#L548)); `unsigned old` ([551](../../../ports/runtime/frontend_design_tools.inc.c#L551)); `unsigned armies` ([559](../../../ports/runtime/frontend_design_tools.inc.c#L559))
- `design_stroke` ([579–605](../../../ports/runtime/frontend_design_tools.inc.c#L579-L605)): `int tile_x` ([581](../../../ports/runtime/frontend_design_tools.inc.c#L581)); `int current_x` ([588](../../../ports/runtime/frontend_design_tools.inc.c#L588)); `int dx` ([596](../../../ports/runtime/frontend_design_tools.inc.c#L596)); `int step_x` ([597](../../../ports/runtime/frontend_design_tools.inc.c#L597)); `int error` ([598](../../../ports/runtime/frontend_design_tools.inc.c#L598)); `int twice` ([600](../../../ports/runtime/frontend_design_tools.inc.c#L600))
- `design_click` ([607–680](../../../ports/runtime/frontend_design_tools.inc.c#L607-L680)): `int key` ([614](../../../ports/runtime/frontend_design_tools.inc.c#L614)); `unsigned active` ([621](../../../ports/runtime/frontend_design_tools.inc.c#L621)); `unsigned count` ([629](../../../ports/runtime/frontend_design_tools.inc.c#L629)); `unsigned item` ([630](../../../ports/runtime/frontend_design_tools.inc.c#L630)); `int left` ([640](../../../ports/runtime/frontend_design_tools.inc.c#L640)); `enum DesignToolbarButton button` ([652](../../../ports/runtime/frontend_design_tools.inc.c#L652)); `unsigned brush` ([663](../../../ports/runtime/frontend_design_tools.inc.c#L663)); `int tile_x` ([673](../../../ports/runtime/frontend_design_tools.inc.c#L673)); `int picking` ([675](../../../ports/runtime/frontend_design_tools.inc.c#L675))
