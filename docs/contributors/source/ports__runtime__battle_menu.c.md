# `ports/runtime/battle_menu.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/battle_menu.c) · 727 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static int war_save_prompt(void)` | [58](../../../ports/runtime/battle_menu.c#L58) | — |
| `static int war_saved_notice(void)` | [59](../../../ports/runtime/battle_menu.c#L59) | — |
| `static void menu_selected(MenuButton *button)` | [89](../../../ports/runtime/battle_menu.c#L89) | `port_unit_audio_effect` |
| `static void intel_return(unsigned row)` | [90–94](../../../ports/runtime/battle_menu.c#L90-L94) | `open_menu`, `MenuButton_Select` |
| `static void cancel(MenuButton *button)` | [96–111](../../../ports/runtime/battle_menu.c#L96-L111) | `port_unit_audio_effect`, `intel_return`, `open_menu`, `MenuButton_Select`, `port_battle_preview_cancel`, `port_battle_cancel` |
| `static void confirm(MenuButton *button)` | [112–187](../../../ports/runtime/battle_menu.c#L112-L187) | `port_campaign_menu`, `port_production_buy`, `port_unit_audio_effect`, `port_power_can_activate`, `port_power_can_tag`, `port_co_select`, `open_menu`, `port_war_setup_active`, `port_front_war_picker_open`, `port_front_hard_picker_open`, `port_campaign_deploy`, `port_power_activate`, `MainLoop_GetFrameCount`, `port_co_slide_init`, `port_map_camera_follow`, `intel_return`, `port_campaign_terms`, `port_campaign_hint` |
| `static void open_menu(int is_battle)` | [190–316](../../../ports/runtime/battle_menu.c#L190-L316) | `memset`, `Text_Get`, `port_battle_support_available`, `port_battle_drop_only`, `port_battle_destination_can_fire`, `port_battle_destination_fire_blocked`, `port_campaign_setup_active`, `port_war_setup_active`, `port_survival_map_index`, `port_co_can_swap`, `port_power_can_tag`, `port_power_can_activate`, `ARRAY_COUNT`, `port_campaign_has_intel_script`, `port_two_front_auto_co`, `roster_rebuild`, `port_survival_can_resume`, `port_battle_save_map_for` |
| `void port_menu_open_factory(void)` | [317](../../../ports/runtime/battle_menu.c#L317) | `port_unit_audio_effect`, `open_menu` |
| `void port_menu_open_destination(void)` | [318](../../../ports/runtime/battle_menu.c#L318) | `port_battle_selection_active`, `port_battle_forced_wait`, `port_unit_audio_effect`, `open_menu` |
| `void port_menu_open_attack(void)` | [319](../../../ports/runtime/battle_menu.c#L319) | `port_battle_selection_active`, `port_battle_forced_wait`, `open_menu` |
| `void port_menu_open_unit(void)` | [320](../../../ports/runtime/battle_menu.c#L320) | `open_menu` |
| `void port_menu_open_battle(void)` | [321](../../../ports/runtime/battle_menu.c#L321) | `port_unit_audio_effect`, `open_menu` |
| `int port_menu_active(void)` | [322](../../../ports/runtime/battle_menu.c#L322) | — |
| `int port_menu_pointer_row(int x,int y)` | [323–341](../../../ports/runtime/battle_menu.c#L323-L341) | `war_saved_notice` |
| `void port_menu_choose_row(int row,int activate)` | [343–366](../../../ports/runtime/battle_menu.c#L343-L366) | `cancel`, `roster_scroll`, `open_menu`, `MenuButton_Select`, `onConfirm` |
| `void port_menu_input(void)` | [368–420](../../../ports/runtime/battle_menu.c#L368-L420) | `war_saved_notice`, `war_save_prompt`, `MenuButton_Select`, `cancel`, `confirm`, `roster_rebuild`, `port_unit_audio_effect`, `roster_scroll`, `co_info_select`, `port_co_slide_tick`, `BuildMenu_OnKeys`, `PopupMenu_HandleKeys` |
| `void port_ui_text(uint32_t *pixels,int x,int y,const char *string,uint32_t color)` | [421–434](../../../ports/runtime/battle_menu.c#L421-L434) | `Font_DrawGlyph` |
| `static void clipped_text(uint32_t *pixels,int x,int y,int width,const char *text,uint32_t colour)` | [435–439](../../../ports/runtime/battle_menu.c#L435-L439) | `port_ui_text` |
| `static uint32_t unit_colour(unsigned colour)` | [440–443](../../../ports/runtime/battle_menu.c#L440-L443) | — |
| `static void player_icon(uint32_t *pixels,unsigned player,unsigned type,int x,int y,int size)` | [444–456](../../../ports/runtime/battle_menu.c#L444-L456) | `Unit3d_GetTextureOffset`, `port_map_animation_units`, `unit_colour` |
| `static int factory_picture(uint32_t *pixels,unsigned type,unsigned player)` | [459–494](../../../ports/runtime/battle_menu.c#L459-L494) | `getenv`, `File_UnpackTo`, `snprintf`, `port_file_register`, `fopen`, `fread`, `fclose`, `unit_colour` |
| `static void intel_icon(uint32_t *pixels,unsigned id,int x,int y,unsigned scale)` | [495–505](../../../ports/runtime/battle_menu.c#L495-L505) | `unit_colour` |
| `void port_front_icon(uint32_t *pixels,unsigned id,int x,int y)` | [506](../../../ports/runtime/battle_menu.c#L506) | `intel_icon` |
| `const u8 *port_front_co_frame_tiles(const u8 **palette)` | [507–511](../../../ports/runtime/battle_menu.c#L507-L511) | — |
| `void port_menu_draw(uint32_t *pixels)` | [515–524](../../../ports/runtime/battle_menu.c#L515-L524) | `co_info_lower`, `popup_draw`, `options_help`, `intel_help`, `factory_draw`, `battle_panel_draw` |
| `int port_menu_take_return(void)` | [526](../../../ports/runtime/battle_menu.c#L526) | — |
| `void port_battle_forecast_draw(uint32_t *pixels)` | [531](../../../ports/runtime/battle_menu.c#L531) | `port_corner_panel_draw` |
| `int port_menu_attack_confirmation_active(void)` | [533–536](../../../ports/runtime/battle_menu.c#L533-L536) | — |
| `void port_battle_draw_field_hud(uint32_t *pixels,int dual_screen)` | [538–547](../../../ports/runtime/battle_menu.c#L538-L547) | `port_battle_selected_unit_slot`, `port_battle_targeting_active`, `port_menu_attack_confirmation_active`, `port_battle_forecast`, `port_power_draw_hud`, `port_battle_forecast_draw` |
| `int port_menu_delete_active(void)` | [550](../../../ports/runtime/battle_menu.c#L550) | — |
| `void port_menu_close(void)` | [551](../../../ports/runtime/battle_menu.c#L551) | — |
| `static void battle_box(uint32_t *pixels,int l,int t,int r,int b)` | [554–556](../../../ports/runtime/battle_menu.c#L554-L556) | — |
| `static void popup_sprite_cell(u32 *pixels,const u8 *tiles,const u8 *pal,int x,int y,unsigned entry)` | [563–572](../../../ports/runtime/battle_menu.c#L563-L572) | `unit_colour` |
| `static void popup_sprite(u32 *pixels,const u8 *tiles,const u8 *pal,int x,int y)` | [574–577](../../../ports/runtime/battle_menu.c#L574-L577) | `popup_sprite_cell` |
| `void port_front_terrain_repair_icon(u32 *pixels,unsigned id,int x,int y)` | [580–589](../../../ports/runtime/battle_menu.c#L580-L589) | `popup_sprite` |
| `static int popup_load(void)` | [591–600](../../../ports/runtime/battle_menu.c#L591-L600) | `File_UnpackTo`, `getenv`, `port_file_register`, `snprintf`, `fopen`, `fread`, `fclose`, `port_lz77` |
| `static void popup_cargo_icon(u32 *pixels,unsigned which,int x,int y)` | [601–616](../../../ports/runtime/battle_menu.c#L601-L616) | `UnitIcons_GetTiles`, `UnitBadges_GetTiles`, `UnitIcon_DrawEntries`, `unit_colour` |
| `static void popup_draw(uint32_t *pixels)` | [617–658](../../../ports/runtime/battle_menu.c#L617-L658) | `popup_load`, `port_task_fault`, `Text_Get`, `popup_sprite`, `popup_cargo_icon`, `intel_icon`, `Font_DrawGlyph`, `unit_colour` |
| `void port_battle_co_portrait(u32 *pixels,unsigned co,int px,int py)` | [660–666](../../../ports/runtime/battle_menu.c#L660-L666) | `File_UnpackTo`, `snprintf`, `port_file_register`, `unit_colour` |
| `static void battle_panel_row(unsigned row,int x,int y,int width)` | [671–677](../../../ports/runtime/battle_menu.c#L671-L677) | — |
| `static void battle_panel_draw(uint32_t *pixels)` | [679–727](../../../ports/runtime/battle_menu.c#L679-L727) | `popup_draw`, `menu_help_draw`, `intel_status_draw`, `roster_draw`, `intel_rules_draw`, `popup_load`, `Text_Get`, `war_saved_notice`, `port_battle_save_message`, `port_front_draw_dialogue_frame`, `port_front_draw_dialogue_portrait`, `port_task_fault`, `co_block`, `war_save_prompt`, `port_front_war_save_choice`, `battle_box`, `port_ui_text`, `port_power_draw_banner` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static PopupMenuTask popup` | [46](../../../ports/runtime/battle_menu.c#L46) | `static PopupMenuTask popup;` |
| `static int active` | [47](../../../ports/runtime/battle_menu.c#L47) | `static int active,battle,return_to_main;` |
| `MenuButton gMenuButtons[MENU_BUTTON_COUNT]` | [48](../../../ports/runtime/battle_menu.c#L48) | `MenuButton gMenuButtons[MENU_BUTTON_COUNT];` |
| `MenuCursor data_0229b38c` | [49](../../../ports/runtime/battle_menu.c#L49) | `MenuCursor data_0229b38c;` |
| `static const char *labels[11]` | [52](../../../ports/runtime/battle_menu.c#L52) | `static const char *labels[11];` |
| `static int destination_actions[12]` | [53](../../../ports/runtime/battle_menu.c#L53) | `static int destination_actions[12];` |
| `static u32 row_refs[11]` | [54](../../../ports/runtime/battle_menu.c#L54) | `static u32 row_refs[11];` |
| `static int main_actions[11]` | [55](../../../ports/runtime/battle_menu.c#L55) | `static int main_actions[11];` |
| `static int delete_pick` | [56](../../../ports/runtime/battle_menu.c#L56) | `static int delete_pick;` |
| `static unsigned war_save_delay` | [57](../../../ports/runtime/battle_menu.c#L57) | `static unsigned war_save_delay;` |
| `static unsigned main_return_row` | [60](../../../ports/runtime/battle_menu.c#L60) | `static unsigned main_return_row,option_return_row,rules_row;` |
| `static unsigned co_info_epoch` | [61](../../../ports/runtime/battle_menu.c#L61) | `static unsigned co_info_epoch;` |
| `static PlayerInfoSpriteTask co_slide` | [63](../../../ports/runtime/battle_menu.c#L63) | `static PlayerInfoSpriteTask co_slide;` |
| `static unsigned intel_actions[11]` | [66](../../../ports/runtime/battle_menu.c#L66) | `static unsigned intel_actions[11],option_actions[5];` |
| `static unsigned roster_top` | [75](../../../ports/runtime/battle_menu.c#L75) | `static unsigned roster_top,roster_count,roster_rows,roster_sort,roster_reverse;` |
| `static unsigned roster_slots[ROSTER_LIMIT]` | [76](../../../ports/runtime/battle_menu.c#L76) | `static unsigned roster_slots[ROSTER_LIMIT],roster_depth[ROSTER_LIMIT];` |
| `static unsigned co_page` | [86](../../../ports/runtime/battle_menu.c#L86) | `static unsigned co_page,co_rows,info_page,info_co_slot,info_scroll;` |
| `static int save_overwrite` | [188](../../../ports/runtime/battle_menu.c#L188) | `static int save_overwrite;` |
| `static u8 factory_picture_tiles[4096]` | [457](../../../ports/runtime/battle_menu.c#L457) | `static u8 factory_picture_tiles[4096],factory_picture_palette[64];` |
| `static unsigned picture_key` | [458](../../../ports/runtime/battle_menu.c#L458) | `static unsigned picture_key;` |
| `static u8 popup_frame[1728]` | [561](../../../ports/runtime/battle_menu.c#L561) | `static u8 popup_frame[1728],popup_palette[32],popup_controls[2560];` |
| `static int popup_assets` | [562](../../../ports/runtime/battle_menu.c#L562) | `static int popup_assets;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `confirm` ([112–187](../../../ports/runtime/battle_menu.c#L112-L187)): `unsigned id` ([113](../../../ports/runtime/battle_menu.c#L113)); `static const unsigned ids[]` ([114](../../../ports/runtime/battle_menu.c#L114)); `int action` ([114](../../../ports/runtime/battle_menu.c#L114)); `int action` ([126](../../../ports/runtime/battle_menu.c#L126)); `MapUnit *u` ([133](../../../ports/runtime/battle_menu.c#L133)); `unsigned action` ([138](../../../ports/runtime/battle_menu.c#L138)); `int ok` ([155](../../../ports/runtime/battle_menu.c#L155)); `int action` ([181](../../../ports/runtime/battle_menu.c#L181))
- `open_menu` ([190–316](../../../ports/runtime/battle_menu.c#L190-L316)): `unsigned i` ([191](../../../ports/runtime/battle_menu.c#L191)); `static const char *names[]` ([200](../../../ports/runtime/battle_menu.c#L200)); `int action` ([201](../../../ports/runtime/battle_menu.c#L201)); `static const int order[]` ([204](../../../ports/runtime/battle_menu.c#L204)); `unsigned index` ([204](../../../ports/runtime/battle_menu.c#L204)); `unsigned row` ([210](../../../ports/runtime/battle_menu.c#L210)); `static const u32 refs[]` ([217](../../../ports/runtime/battle_menu.c#L217)); `unsigned r` ([222](../../../ports/runtime/battle_menu.c#L222)); `unsigned power` ([230](../../../ports/runtime/battle_menu.c#L230)); `static const u32 visual[]` ([238](../../../ports/runtime/battle_menu.c#L238)); `const u32 refs[]` ([239](../../../ports/runtime/battle_menu.c#L239)); `unsigned unit_row` ([262](../../../ports/runtime/battle_menu.c#L262)); `int automatic` ([264](../../../ports/runtime/battle_menu.c#L264)); `unsigned slot` ([269](../../../ports/runtime/battle_menu.c#L269)); `unsigned co` ([281](../../../ports/runtime/battle_menu.c#L281)); `unsigned co` ([287](../../../ports/runtime/battle_menu.c#L287)); `static const u32 refs[]` ([292](../../../ports/runtime/battle_menu.c#L292))
- `port_menu_pointer_row` ([323–341](../../../ports/runtime/battle_menu.c#L323-L341)): `MenuButton *button` ([336](../../../ports/runtime/battle_menu.c#L336))
- `port_menu_choose_row` ([343–366](../../../ports/runtime/battle_menu.c#L343-L366)): `unsigned sort` ([352](../../../ports/runtime/battle_menu.c#L352)); `MenuButton *button` ([364](../../../ports/runtime/battle_menu.c#L364))
- `port_menu_input` ([368–420](../../../ports/runtime/battle_menu.c#L368-L420)): `unsigned pressed` ([382](../../../ports/runtime/battle_menu.c#L382))
- `port_ui_text` ([421–434](../../../ports/runtime/battle_menu.c#L421-L434)): `const unsigned char *p` ([422](../../../ports/runtime/battle_menu.c#L422)); `unsigned guard` ([423](../../../ports/runtime/battle_menu.c#L423)); `u16 glyph[64]` ([425](../../../ports/runtime/battle_menu.c#L425)); `int width` ([426](../../../ports/runtime/battle_menu.c#L426)); `u8 value` ([428](../../../ports/runtime/battle_menu.c#L428))
- `clipped_text` ([435–439](../../../ports/runtime/battle_menu.c#L435-L439)): `char copy[80]` ([436](../../../ports/runtime/battle_menu.c#L436)); `unsigned i` ([436](../../../ports/runtime/battle_menu.c#L436)); `extern u8 Ov000_gGlyphWidths[]` ([436](../../../ports/runtime/battle_menu.c#L436)); `unsigned w` ([437](../../../ports/runtime/battle_menu.c#L437))
- `unit_colour` ([440–443](../../../ports/runtime/battle_menu.c#L440-L443)): `unsigned r` ([441](../../../ports/runtime/battle_menu.c#L441))
- `player_icon` ([444–456](../../../ports/runtime/battle_menu.c#L444-L456)): `extern u16 gArmyPalettes[][16]` ([445](../../../ports/runtime/battle_menu.c#L445)); `unsigned army` ([446](../../../ports/runtime/battle_menu.c#L446)); `int offset` ([447](../../../ports/runtime/battle_menu.c#L447)); `const u8 *image` ([447](../../../ports/runtime/battle_menu.c#L447)); `unsigned sx` ([450](../../../ports/runtime/battle_menu.c#L450))
- `factory_picture` ([459–494](../../../ports/runtime/battle_menu.c#L459-L494)): `static const unsigned sizes[3][4][2]` ([460](../../../ports/runtime/battle_menu.c#L460)); `unsigned style` ([461](../../../ports/runtime/battle_menu.c#L461)); `const FactoryPicture *picture` ([462](../../../ports/runtime/battle_menu.c#L462)); `unsigned key` ([462](../../../ports/runtime/battle_menu.c#L462)); `char path[1024]` ([467](../../../ports/runtime/battle_menu.c#L467)); `FILE *file` ([467](../../../ports/runtime/battle_menu.c#L467)); `const char *root` ([467](../../../ports/runtime/battle_menu.c#L467)); `unsigned a` ([477](../../../ports/runtime/battle_menu.c#L477)); `unsigned w` ([479](../../../ports/runtime/battle_menu.c#L479)); `int x` ([480](../../../ports/runtime/battle_menu.c#L480)); `unsigned sx` ([482](../../../ports/runtime/battle_menu.c#L482)); `unsigned offset` ([483](../../../ports/runtime/battle_menu.c#L483)); `int px` ([484](../../../ports/runtime/battle_menu.c#L484)); `unsigned bank` ([488](../../../ports/runtime/battle_menu.c#L488))
- `intel_icon` ([495–505](../../../ports/runtime/battle_menu.c#L495-L505)): `const FactoryIcon *icon` ([496](../../../ports/runtime/battle_menu.c#L496)); `unsigned dx` ([496](../../../ports/runtime/battle_menu.c#L496)); `unsigned sx` ([500](../../../ports/runtime/battle_menu.c#L500)); `unsigned index` ([501](../../../ports/runtime/battle_menu.c#L501)); `int px` ([501](../../../ports/runtime/battle_menu.c#L501)); `const u8 *pal` ([502](../../../ports/runtime/battle_menu.c#L502))
- `port_menu_take_return` ([526](../../../ports/runtime/battle_menu.c#L526)): `int value` ([526](../../../ports/runtime/battle_menu.c#L526))
- `port_battle_draw_field_hud` ([538–547](../../../ports/runtime/battle_menu.c#L538-L547)): `PortCombatForecast forecast` ([542](../../../ports/runtime/battle_menu.c#L542))
- `battle_box` ([554–556](../../../ports/runtime/battle_menu.c#L554-L556)): `int x` ([555](../../../ports/runtime/battle_menu.c#L555))
- `popup_sprite_cell` ([563–572](../../../ports/runtime/battle_menu.c#L563-L572)): `unsigned sx` ([566](../../../ports/runtime/battle_menu.c#L566)); `unsigned ink` ([567](../../../ports/runtime/battle_menu.c#L567)); `int px` ([568](../../../ports/runtime/battle_menu.c#L568))
- `port_front_terrain_repair_icon` ([580–589](../../../ports/runtime/battle_menu.c#L580-L589)): `const FactoryIcon *icon` ([582](../../../ports/runtime/battle_menu.c#L582)); `const u8 *palette` ([583](../../../ports/runtime/battle_menu.c#L583)); `static const unsigned tile_at[2][3]` ([584](../../../ports/runtime/battle_menu.c#L584))
- `popup_load` ([591–600](../../../ports/runtime/battle_menu.c#L591-L600)): `size_t written` ([592](../../../ports/runtime/battle_menu.c#L592)); `const char *root` ([592](../../../ports/runtime/battle_menu.c#L592)); `char path[1024]` ([592](../../../ports/runtime/battle_menu.c#L592)); `FILE *f` ([592](../../../ports/runtime/battle_menu.c#L592))
- `popup_cargo_icon` ([601–616](../../../ports/runtime/battle_menu.c#L601-L616)): `extern u16 gArmyPalettes[][16]` ([602](../../../ports/runtime/battle_menu.c#L602)); `u16 cells[64]` ([604](../../../ports/runtime/battle_menu.c#L604)); `MapUnit *unit` ([604](../../../ports/runtime/battle_menu.c#L604)); `unsigned cx` ([604](../../../ports/runtime/battle_menu.c#L604)); `unsigned entry` ([608](../../../ports/runtime/battle_menu.c#L608)); `const u8 *data` ([608](../../../ports/runtime/battle_menu.c#L608)); `unsigned sx` ([612](../../../ports/runtime/battle_menu.c#L612)); `int px` ([612](../../../ports/runtime/battle_menu.c#L612))
- `popup_draw` ([617–658](../../../ports/runtime/battle_menu.c#L617-L658)): `extern u8 Ov000_gGlyphWidths[]` ([619](../../../ports/runtime/battle_menu.c#L619)); `unsigned row` ([619](../../../ports/runtime/battle_menu.c#L619)); `int x` ([619](../../../ports/runtime/battle_menu.c#L619)); `unsigned width` ([621](../../../ports/runtime/battle_menu.c#L621)); `const u8 *s` ([621](../../../ports/runtime/battle_menu.c#L621)); `unsigned ch` ([622](../../../ports/runtime/battle_menu.c#L622)); `unsigned tile` ([637](../../../ports/runtime/battle_menu.c#L637)); `const u8 *s` ([643](../../../ports/runtime/battle_menu.c#L643)); `unsigned n` ([643](../../../ports/runtime/battle_menu.c#L643)); `int px` ([643](../../../ports/runtime/battle_menu.c#L643)); `unsigned ch` ([644](../../../ports/runtime/battle_menu.c#L644)); `unsigned cargo` ([644](../../../ports/runtime/battle_menu.c#L644)); `unsigned icon` ([645](../../../ports/runtime/battle_menu.c#L645)); `u16 glyph[64]` ([646](../../../ports/runtime/battle_menu.c#L646)); `int gx` ([646](../../../ports/runtime/battle_menu.c#L646)); `unsigned ink` ([647](../../../ports/runtime/battle_menu.c#L647)); `int sx` ([647](../../../ports/runtime/battle_menu.c#L647)); `unsigned c` ([655](../../../ports/runtime/battle_menu.c#L655)); +1 more candidates in source
- `port_battle_co_portrait` ([660–666](../../../ports/runtime/battle_menu.c#L660-L666)): `extern char port_co_battle_names[CO_COUNT][4]` ([661](../../../ports/runtime/battle_menu.c#L661)); `extern u8 port_co_palettes[CO_COUNT][32]` ([661](../../../ports/runtime/battle_menu.c#L661)); `static u8 tiles[960]` ([662](../../../ports/runtime/battle_menu.c#L662)); `static unsigned loaded` ([662](../../../ports/runtime/battle_menu.c#L662)); `unsigned x` ([662](../../../ports/runtime/battle_menu.c#L662)); `char path[64]` ([664](../../../ports/runtime/battle_menu.c#L664)); `unsigned at` ([665](../../../ports/runtime/battle_menu.c#L665))
- `battle_panel_draw` ([679–727](../../../ports/runtime/battle_menu.c#L679-L727)): `unsigned row` ([680](../../../ports/runtime/battle_menu.c#L680)); `static const u32 help[]` ([683](../../../ports/runtime/battle_menu.c#L683)); `int action` ([684](../../../ports/runtime/battle_menu.c#L684)); `u32 id` ([685](../../../ports/runtime/battle_menu.c#L685)); `const char *text` ([697](../../../ports/runtime/battle_menu.c#L697)); `unsigned picture` ([699](../../../ports/runtime/battle_menu.c#L699)); `unsigned co` ([720](../../../ports/runtime/battle_menu.c#L720))
