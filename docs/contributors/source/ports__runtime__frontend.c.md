# `ports/runtime/frontend.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/frontend.c) · 905 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static unsigned versus_category(unsigned list)` | [69](../../../ports/runtime/frontend.c#L69) | — |
| `static unsigned versus_list(unsigned category)` | [70](../../../ports/runtime/frontend.c#L70) | — |
| `static void versus_mode(int ds)` | [71–84](../../../ports/runtime/frontend.c#L71-L84) | `port_custom_maps_refresh`, `port_custom_map_preview`, `memset` |
| `static unsigned versus_start(void)` | [85](../../../ports/runtime/frontend.c#L85) | `versus_category` |
| `static unsigned versus_count(void)` | [86](../../../ports/runtime/frontend.c#L86) | `versus_category` |
| `static unsigned versus_neighbor(unsigned list,int right)` | [87–90](../../../ports/runtime/frontend.c#L87-L90) | `versus_category` |
| `static void versus_cycle(int right)` | [91–96](../../../ports/runtime/frontend.c#L91-L96) | `versus_start`, `versus_neighbor` |
| `int port_front_opening(void)` | [114](../../../ports/runtime/frontend.c#L114) | — |
| `void port_front_intro_steps(unsigned count)` | [119](../../../ports/runtime/frontend.c#L119) | — |
| `void port_front_intro_enable(int enabled)` | [123](../../../ports/runtime/frontend.c#L123) | — |
| `int port_front_intro_active(void)` | [124](../../../ports/runtime/frontend.c#L124) | `port_boot_sequence_active` |
| `int port_front_intro_frame(void)` | [125](../../../ports/runtime/frontend.c#L125) | `port_boot_sequence_active` |
| `u32 port_front_music(void)` | [127](../../../ports/runtime/frontend.c#L127) | `sound_room_music`, `campaign_music`, `port_boot_sequence_active`, `port_boot_sequence_music` |
| `static int menu_row_y(unsigned row)` | [132](../../../ports/runtime/frontend.c#L132) | — |
| `static unsigned map_page_size(void)` | [133](../../../ports/runtime/frontend.c#L133) | — |
| `void port_front_dual(int enabled)` | [134](../../../ports/runtime/frontend.c#L134) | — |
| `int port_front_screen_swap_allowed(void)` | [137](../../../ports/runtime/frontend.c#L137) | — |
| `static void versus_page(int next)` | [138–144](../../../ports/runtime/frontend.c#L138-L144) | `map_page_size`, `versus_count`, `versus_start` |
| `void port_front_setup_enable(int value)` | [148](../../../ports/runtime/frontend.c#L148) | — |
| `static int setup_open(void)` | [149](../../../ports/runtime/frontend.c#L149) | `setup_validate_teams`, `setup_begin_cos` |
| `static int versus_pick(void)` | [150–153](../../../ports/runtime/frontend.c#L150-L153) | `memset`, `setup_open` |
| `static void versus_back(void)` | [154–157](../../../ports/runtime/frontend.c#L154-L157) | `versus_list` |
| `static int versus_input(void)` | [158–188](../../../ports/runtime/frontend.c#L158-L188) | `versus_back`, `versus_cycle`, `versus_start`, `versus_count`, `map_page_size`, `versus_page`, `single_map_visible_start`, `versus_pick` |
| `static int read_file(const char *name,u8 **data,size_t *size)` | [213–222](../../../ports/runtime/frontend.c#L213-L222) | `getenv`, `snprintf`, `fopen`, `fseek`, `ftell`, `fclose`, `malloc`, `fread`, `free` |
| `static int load(const char *name,u8 *destination,size_t capacity,int compressed)` | [223–233](../../../ports/runtime/frontend.c#L223-L233) | `read_file`, `port_diagnostic`, `port_lz77`, `memcpy`, `free` |
| `static u32 colour(const u8 *palette,unsigned i)` | [234–237](../../../ports/runtime/frontend.c#L234-L237) | — |
| `static int load_bg(const char *tiles_path,const char *map_path,const char *palette_path,unsigned w,unsigned h,size_t ts,size_t ps,u32 *out)` | [238–244](../../../ports/runtime/frontend.c#L238-L244) | `malloc`, `load`, `port_text_bg`, `free` |
| `static int bg_load(FrontBg *bg,const char *tiles,const char *map,const char *pal,size_t ts,size_t ps,unsigned width)` | [252–255](../../../ports/runtime/frontend.c#L252-L255) | `load` |
| `static int bg_draw(FrontBg *bg,unsigned x,u32 *pixels)` | [256](../../../ports/runtime/frontend.c#L256) | `port_text_bg` |
| `static int title_bg_draw(FrontBg *bg,unsigned scroll,unsigned period,u32 *pixels)` | [259–265](../../../ports/runtime/frontend.c#L259-L265) | `bg_draw`, `memcpy` |
| `static int extra_resources(void)` | [270–301](../../../ports/runtime/frontend.c#L270-L301) | `map_skin_load`, `port_lz77`, `load`, `bg_load`, `read_file`, `free`, `memcpy`, `port_front_wallpaper_load`, `wallpaper_read` |
| `static void sprite(u32 *pixels,int x,int y,unsigned w,unsigned h,const u8 *tiles,const u8 *pal)` | [303–309](../../../ports/runtime/frontend.c#L303-L309) | `colour` |
| `static void setup_frame(u32 *pixels,int x,int y)` | [311–320](../../../ports/runtime/frontend.c#L311-L320) | `port_front_co_frame_tiles`, `sprite` |
| `static void corner(u32 *pixels,int x,int y,int flipx,int flipy)` | [323–326](../../../ports/runtime/frontend.c#L323-L326) | `sprite` |
| `static void back_button(u32 *pixels)` | [327](../../../ports/runtime/frontend.c#L327) | `sprite` |
| `static int wallpaper(u32 *pixels,int upper)` | [328–337](../../../ports/runtime/frontend.c#L328-L337) | `bg_draw`, `colour` |
| `static void mode_heading(u32 *pixels,u32 text_id)` | [338–347](../../../ports/runtime/frontend.c#L338-L347) | `Text_Get`, `sprite` |
| `int port_front_two_maps(void)` | [356](../../../ports/runtime/frontend.c#L356) | — |
| `unsigned port_front_first_map(void)` | [357](../../../ports/runtime/frontend.c#L357) | — |
| `unsigned port_front_second_map(void)` | [358](../../../ports/runtime/frontend.c#L358) | — |
| `unsigned port_front_map_count(void)` | [359](../../../ports/runtime/frontend.c#L359) | — |
| `unsigned port_front_map_id(void)` | [360](../../../ports/runtime/frontend.c#L360) | `port_front_war_map`, `port_survival_current_map` |
| `int port_front_title_entry_active(void)` | [362](../../../ports/runtime/frontend.c#L362) | `title_entry_active` |
| `static int title_prompt_draw(u32 *pixels,int offset)` | [365–372](../../../ports/runtime/frontend.c#L365-L372) | `port_text_bg` |
| `static int title_draw(u32 *pixels,int upper)` | [373–390](../../../ports/runtime/frontend.c#L373-L390) | `title_bg_draw`, `colour`, `title_entry_logo_at`, `sprite`, `title_prompt_draw`, `title_entry_white`, `title_idle_black` |
| `void HelpText_Show(u32 id,int tile)` | [391](../../../ports/runtime/frontend.c#L391) | — |
| `void MainMenu_ShowRecordHelp(int value)` | [392](../../../ports/runtime/frontend.c#L392) | `port_task_fault` |
| `void MainMenu_DrawRankIcon(int x,int y,int value)` | [393](../../../ports/runtime/frontend.c#L393) | `port_task_fault` |
| `static void menu_palette_tick(void)` | [394–401](../../../ports/runtime/frontend.c#L394-L401) | `memcpy` |
| `static void build_page(unsigned number)` | [416–446](../../../ports/runtime/frontend.c#L416-L446) | `MainMenu_BuildPage0`, `MainMenu_BuildPage1`, `MainMenu_BuildPage2`, `MainMenu_BuildPage3`, `MainMenu_BuildPage4`, `MainMenu_BuildPage5`, `MainMenu_BuildPage6`, `MainMenu_BuildPage7`, `MainMenu_BuildPage8`, `MainMenu_BuildPage9`, `MainMenu_BuildPage13`, `port_task_fault`, `campaign_slots_refresh`, `port_battle_save_map_for`, `port_survival_can_resume`, `cm_can_resume`, `bind_buttons` |
| `void MainMenu_StartPageFlip(int next,int slide)` | [447–452](../../../ports/runtime/frontend.c#L447-L452) | — |
| `static const char *mode_name(unsigned p)` | [453](../../../ports/runtime/frontend.c#L453) | — |
| `static void confirm(MenuButton *button)` | [454–490](../../../ports/runtime/frontend.c#L454-L490) | `MainMenu_StartPageFlip`, `port_battle_save_map_for`, `port_battle_save_select`, `build_page`, `GameFlag_IsSet`, `port_retail_save_enabled`, `campaign_difficulty_open`, `campaign_slots_open`, `cm_open`, `port_diagnostic`, `cm_resume`, `cm_manual_open`, `survival_resume_front`, `survival_open`, `war_open`, `history_open`, `shop_open`, `gallery_open` |
| `static void cancel(MenuButton *button)` | [491–498](../../../ports/runtime/frontend.c#L491-L498) | `build_page`, `MainMenu_StartPageFlip`, `title_entry_begin` |
| `static void bind_buttons(void)` | [499–506](../../../ports/runtime/frontend.c#L499-L506) | `memset`, `MenuButton_Select`, `MainMenu_ShowHelpText` |
| `void port_front_resume(void)` | [507–509](../../../ports/runtime/frontend.c#L507-L509) | `build_page`, `port_input_init` |
| `int port_front_init(void)` | [510–551](../../../ports/runtime/frontend.c#L510-L551) | `port_native_ui_load`, `port_native_presentation_load`, `port_versus_catalog_load`, `port_front_close`, `versus_mode`, `extra_resources`, `load_bg`, `memcpy`, `load`, `read_file`, `port_lz77`, `free`, `port_text_bg`, `memset`, `MainMenu_Init`, `build_page`, `port_boot_sequence_begin`, `port_task_fault` |
| `void port_front_close(void)` | [552](../../../ports/runtime/frontend.c#L552) | `port_map_editor_close`, `port_audio_music_fade`, `port_boot_sequence_close`, `memset` |
| `int port_front_screen(void)` | [553](../../../ports/runtime/frontend.c#L553) | — |
| `unsigned port_front_campaign_mission(void)` | [554](../../../ports/runtime/frontend.c#L554) | — |
| `unsigned port_front_campaign_phase(void)` | [555](../../../ports/runtime/frontend.c#L555) | — |
| `unsigned port_front_campaign_text_id(void)` | [556](../../../ports/runtime/frontend.c#L556) | `ending_text_id`, `campaign_current_dialogue` |
| `unsigned port_front_page(void)` | [557](../../../ports/runtime/frontend.c#L557) | — |
| `unsigned port_front_selection(void)` | [558](../../../ports/runtime/frontend.c#L558) | — |
| `static int design_front_action(int action)` | [559–572](../../../ports/runtime/frontend.c#L559-L572) | `port_map_editor_suspend`, `port_map_editor_close`, `build_page` |
| `int port_front_input(u16 held)` | [574–609](../../../ports/runtime/frontend.c#L574-L609) | `port_input_update`, `gallery_keys`, `cm_keys`, `survival_keys`, `sound_keys`, `dc_keys`, `shop_keys`, `war_keys`, `history_keys`, `display_keys`, `campaign_difficulty_keys`, `campaign_slots_keys`, `design_front_action`, `design_input`, `campaign_keys`, `port_audio_music_fade`, `build_page`, `port_boot_sequence_active` |
| `void Gx_DrawTexturedQuadFormat(int x,int y,int z,int size_s,int size_t,int format,u32 address,u32 palette,int flip_x,int flip_y)` | [612–632](../../../ports/runtime/frontend.c#L612-L632) | `port_task_fault`, `colour` |
| `static void text_center(u32 *pixels,int y,const char *text)` | [633–637](../../../ports/runtime/frontend.c#L633-L637) | `port_ui_text` |
| `static void help_at(u32 *pixels,int y)` | [638–650](../../../ports/runtime/frontend.c#L638-L650) | `Text_Get`, `port_ui_text` |
| `int port_front_draw(u32 *pixels)` | [652–736](../../../ports/runtime/frontend.c#L652-L736) | `gallery_draw`, `cm_draw`, `survival_draw`, `sound_draw`, `dc_draw`, `shop_draw`, `war_draw`, `history_draw`, `display_draw`, `campaign_difficulty_draw`, `campaign_slots_draw`, `design_draw`, `campaign_draw`, `port_boot_sequence_active`, `port_boot_sequence_step`, `port_task_fault`, `port_boot_sequence_error`, `title_entry_begin` |
| `static int versus_pointer_index(int x,int y)` | [738–750](../../../ports/runtime/frontend.c#L738-L750) | `versus_start`, `single_map_visible_start`, `versus_count` |
| `int port_front_click(int x,int y)` | [752–811](../../../ports/runtime/frontend.c#L752-L811) | `gallery_click`, `cm_click`, `survival_click`, `sound_click`, `dc_click`, `shop_click`, `war_click`, `history_click`, `display_click`, `campaign_difficulty_click`, `campaign_slots_click`, `design_front_action`, `design_click`, `campaign_click`, `build_page`, `port_boot_sequence_active`, `port_boot_sequence_input`, `title_entry_active` |
| `int port_front_pointer(const PortPointerEvent *event)` | [813–874](../../../ports/runtime/frontend.c#L813-L874) | `gallery_pointer`, `port_front_click`, `single_map_track_hit`, `war_scroll_begin`, `war_pointer_index`, `single_map_scroll_begin`, `versus_pointer_index`, `single_map_scroll_to`, `war_scroll_to`, `design_stroke`, `war_confirm`, `versus_pick` |
| `int port_front_draw_top(u32 *pixels)` | [877–905](../../../ports/runtime/frontend.c#L877-L905) | `port_boot_sequence_active`, `port_boot_sequence_draw`, `gallery_draw`, `cm_draw`, `survival_draw`, `sound_draw`, `dc_draw`, `shop_draw`, `war_draw`, `history_draw`, `display_draw`, `campaign_difficulty_draw`, `campaign_slots_draw`, `design_draw`, `campaign_draw`, `title_draw`, `setup_draw`, `map_selector_top` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static VersusMap versus_maps[PORT_VERSUS_CATALOG_COUNT+LINK_DESIGN_MAPS_PER_PLAYER]` | [46](../../../ports/runtime/frontend.c#L46) | `static VersusMap versus_maps[PORT_VERSUS_CATALOG_COUNT+LINK_DESIGN_MAPS_PER_PLAYER];` |
| `static unsigned versus_visible_count` | [47](../../../ports/runtime/frontend.c#L47) | `static unsigned versus_visible_count;` |
| `static int versus_ds` | [48](../../../ports/runtime/frontend.c#L48) | `static int versus_ds,setup_blocked;` |
| `static unsigned ds_first_map` | [49](../../../ports/runtime/frontend.c#L49) | `static unsigned ds_first_map,ds_first_choice;` |
| `static unsigned versus_choice` | [50](../../../ports/runtime/frontend.c#L50) | `static unsigned versus_choice,versus_playlist,versus_saved[VERSUS_LIST_COUNT];` |
| `static unsigned single_map_first` | [64](../../../ports/runtime/frontend.c#L64) | `static unsigned single_map_first;` |
| `static MainMenuPage page` | [99](../../../ports/runtime/frontend.c#L99) | `static MainMenuPage page;` |
| `static MainMenuPage *page_pointer` | [100](../../../ports/runtime/frontend.c#L100) | `static MainMenuPage *page_pointer=&page;` |
| `MainMenuPage **data_0229c71c` | [101](../../../ports/runtime/frontend.c#L101) | `MainMenuPage **data_0229c71c=&page_pointer;` |
| `SaveGameFlagsMid gGameFlagsMid` | [102](../../../ports/runtime/frontend.c#L102) | `SaveGameFlagsMid gGameFlagsMid;` |
| `u8 gGameFlagsHigh[8]` | [103](../../../ports/runtime/frontend.c#L103) | `u8 gGameFlagsHigh[8];` |
| `Unk_0229e148 data_0229e148` | [104](../../../ports/runtime/frontend.c#L104) | `Unk_0229e148 data_0229e148;` |
| `static int screen` | [105](../../../ports/runtime/frontend.c#L105) | `static int screen,loaded,draw_failed,block_confirm,launch_pending;` |
| `static unsigned campaign_phase` | [106](../../../ports/runtime/frontend.c#L106) | `static unsigned campaign_phase,campaign_mission;` |
| `static int hard_shop` | [109](../../../ports/runtime/frontend.c#L109) | `static int hard_shop;` |
| `static unsigned frame` | [110](../../../ports/runtime/frontend.c#L110) | `static unsigned frame,notice_page,wallpaper_origin,opening;` |
| `static int intro_translate` | [111](../../../ports/runtime/frontend.c#L111) | `static int intro_translate,intro_scale=4096;` |
| `static unsigned band_scroll` | [112](../../../ports/runtime/frontend.c#L112) | `static unsigned band_scroll,band_timer,band_step,band_picture;` |
| `static u8 band_tiles[2048]` | [113](../../../ports/runtime/frontend.c#L113) | `static u8 band_tiles[2048];` |
| `static int intro_enabled` | [115](../../../ports/runtime/frontend.c#L115) | `static int intro_enabled,boot_presented;` |
| `static unsigned intro_steps` | [116](../../../ports/runtime/frontend.c#L116) | `static unsigned intro_steps=1;` |
| `static int title_entry_engaged` | [120](../../../ports/runtime/frontend.c#L120) | `static int title_entry_engaged,title_entry_skipped;` |
| `static unsigned title_entry_age` | [121](../../../ports/runtime/frontend.c#L121) | `static unsigned title_entry_age;` |
| `static int dual_layout` | [128](../../../ports/runtime/frontend.c#L128) | `static int dual_layout;` |
| `static int setup_enabled` | [146](../../../ports/runtime/frontend.c#L146) | `static int setup_enabled=1;` |
| `static unsigned setup_co[4]` | [147](../../../ports/runtime/frontend.c#L147) | `static unsigned setup_co[4]={CO_JAKE,CO_SASHA,CO_JAVIER,CO_GRIMM},setup_partner[4]={CO_RACHEL,CO_COLIN,CO_EAGLE,CO_SENSEI},setup_cpu[4]={0,1,1,1},setup_te…` |
| `static u32 help_id` | [189](../../../ports/runtime/frontend.c#L189) | `static u32 help_id;` |
| `static u8 cursors[14]` | [190](../../../ports/runtime/frontend.c#L190) | `static u8 cursors[14];` |
| `static const char *notice_title` | [191](../../../ports/runtime/frontend.c#L191) | `static const char *notice_title;` |
| `static u32 title_background[256*192]` | [192](../../../ports/runtime/frontend.c#L192) | `static u32 title_background[256*192],wall[256*192],scratch[256*192];` |
| `static u8 labels[0x1a300]` | [193](../../../ports/runtime/frontend.c#L193) | `static u8 labels[0x1a300],palettes[19*32],menu_resource[1116];` |
| `static u8 logo[32768]` | [194](../../../ports/runtime/frontend.c#L194) | `static u8 logo[32768],logo_palette[512],prompt_tiles[8192],prompt_map[2048],prompt_palette[32],copyright_tiles[2048],copyright_palette[32];` |
| `static u32 *draw_pixels` | [195](../../../ports/runtime/frontend.c#L195) | `static u32 *draw_pixels;` |
| `static FrontBg title_layers[4]` | [246](../../../ports/runtime/frontend.c#L246) | `static FrontBg title_layers[4],wall_layers[3];` |
| `static unsigned wallpaper_selection` | [247](../../../ports/runtime/frontend.c#L247) | `static unsigned wallpaper_selection,wallpaper_phase_offset;` |
| `static u8 tp_icons[4096]` | [249](../../../ports/runtime/frontend.c#L249) | `static u8 tp_icons[4096],tp_icons2[2048],ui_palette[32];` |
| `static u8 mode_letters[7168]` | [250](../../../ports/runtime/frontend.c#L250) | `static u8 mode_letters[7168],mode_ends[4096],mode_palettes[64],medal_tiles[128],medal_panel[2048],medal_palettes[64];` |
| `static u32 wrap_pixels[256*192]` | [257](../../../ports/runtime/frontend.c#L257) | `static u32 wrap_pixels[256*192];` |
| `static u8 common_controls[2560]` | [268](../../../ports/runtime/frontend.c#L268) | `static u8 common_controls[2560];` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `versus_mode` ([71–84](../../../ports/runtime/frontend.c#L71-L84)): `const VersusMap *m` ([75](../../../ports/runtime/frontend.c#L75)); `VersusMap m` ([79](../../../ports/runtime/frontend.c#L79))
- `versus_start` ([85](../../../ports/runtime/frontend.c#L85)): `unsigned i` ([85](../../../ports/runtime/frontend.c#L85))
- `versus_count` ([86](../../../ports/runtime/frontend.c#L86)): `unsigned i` ([86](../../../ports/runtime/frontend.c#L86))
- `versus_page` ([138–144](../../../ports/runtime/frontend.c#L138-L144)): `unsigned size` ([139](../../../ports/runtime/frontend.c#L139)); `unsigned page` ([141](../../../ports/runtime/frontend.c#L141))
- `versus_input` ([158–188](../../../ports/runtime/frontend.c#L158-L188)): `unsigned start` ([159](../../../ports/runtime/frontend.c#L159)); `unsigned base` ([166](../../../ports/runtime/frontend.c#L166))
- `read_file` ([213–222](../../../ports/runtime/frontend.c#L213-L222)): `const char *root` ([214](../../../ports/runtime/frontend.c#L214)); `char path[1024]` ([214](../../../ports/runtime/frontend.c#L214)); `FILE *file` ([214](../../../ports/runtime/frontend.c#L214)); `long length` ([214](../../../ports/runtime/frontend.c#L214))
- `load` ([223–233](../../../ports/runtime/frontend.c#L223-L233)): `u8 *data` ([224](../../../ports/runtime/frontend.c#L224)); `size_t size` ([224](../../../ports/runtime/frontend.c#L224)); `int result` ([224](../../../ports/runtime/frontend.c#L224))
- `colour` ([234–237](../../../ports/runtime/frontend.c#L234-L237)): `unsigned v` ([235](../../../ports/runtime/frontend.c#L235))
- `load_bg` ([238–244](../../../ports/runtime/frontend.c#L238-L244)): `u8 *tiles` ([239](../../../ports/runtime/frontend.c#L239)); `int result` ([239](../../../ports/runtime/frontend.c#L239))
- `title_bg_draw` ([259–265](../../../ports/runtime/frontend.c#L259-L265)): `unsigned y` ([260](../../../ports/runtime/frontend.c#L260))
- `extra_resources` ([270–301](../../../ports/runtime/frontend.c#L270-L301)): `u8 *data` ([271](../../../ports/runtime/frontend.c#L271)); `size_t size` ([271](../../../ports/runtime/frontend.c#L271)); `unsigned i` ([280](../../../ports/runtime/frontend.c#L280)); `const unsigned offsets[2][2]` ([280](../../../ports/runtime/frontend.c#L280)); `FrontBg *b` ([281](../../../ports/runtime/frontend.c#L281))
- `sprite` ([303–309](../../../ports/runtime/frontend.c#L303-L309)): `unsigned dx` ([304](../../../ports/runtime/frontend.c#L304)); `int px` ([305](../../../ports/runtime/frontend.c#L305)); `unsigned at` ([305](../../../ports/runtime/frontend.c#L305)); `unsigned ink` ([306](../../../ports/runtime/frontend.c#L306))
- `setup_frame` ([311–320](../../../ports/runtime/frontend.c#L311-L320)): `const u8 *palette` ([313](../../../ports/runtime/frontend.c#L313)); `const u8 *tiles` ([315](../../../ports/runtime/frontend.c#L315))
- `corner` ([323–326](../../../ports/runtime/frontend.c#L323-L326)): `unsigned part` ([324](../../../ports/runtime/frontend.c#L324))
- `wallpaper` ([328–337](../../../ports/runtime/frontend.c#L328-L337)): `unsigned age` ([329](../../../ports/runtime/frontend.c#L329)); `unsigned i` ([330](../../../ports/runtime/frontend.c#L330)); `unsigned scroll` ([331](../../../ports/runtime/frontend.c#L331)); `u32 a` ([333](../../../ports/runtime/frontend.c#L333)); `unsigned r` ([333](../../../ports/runtime/frontend.c#L333))
- `mode_heading` ([338–347](../../../ports/runtime/frontend.c#L338-L347)): `const char *text` ([339](../../../ports/runtime/frontend.c#L339)); `unsigned i` ([339](../../../ports/runtime/frontend.c#L339)); `int x` ([339](../../../ports/runtime/frontend.c#L339)); `unsigned ch` ([340](../../../ports/runtime/frontend.c#L340)); `unsigned ch` ([343](../../../ports/runtime/frontend.c#L343))
- `title_prompt_draw` ([365–372](../../../ports/runtime/frontend.c#L365-L372)): `int x` ([366](../../../ports/runtime/frontend.c#L366)); `int py` ([368](../../../ports/runtime/frontend.c#L368))
- `title_draw` ([373–390](../../../ports/runtime/frontend.c#L373-L390)): `unsigned i` ([374](../../../ports/runtime/frontend.c#L374)); `u32 a` ([377](../../../ports/runtime/frontend.c#L377)); `unsigned wa` ([377](../../../ports/runtime/frontend.c#L377))
- `menu_palette_tick` ([394–401](../../../ports/runtime/frontend.c#L394-L401)): `unsigned colour_offset` ([397](../../../ports/runtime/frontend.c#L397))
- `MainMenu_StartPageFlip` ([447–452](../../../ports/runtime/frontend.c#L447-L452)): `unsigned current` ([448](../../../ports/runtime/frontend.c#L448))
- `mode_name` ([453](../../../ports/runtime/frontend.c#L453)): `static const char *names[]` ([453](../../../ports/runtime/frontend.c#L453))
- `confirm` ([454–490](../../../ports/runtime/frontend.c#L454-L490)): `unsigned p` ([455](../../../ports/runtime/frontend.c#L455)); `int mode` ([460](../../../ports/runtime/frontend.c#L460)); `unsigned saved` ([461](../../../ports/runtime/frontend.c#L461)); `static const unsigned modes[]` ([476](../../../ports/runtime/frontend.c#L476)); `static const unsigned first[]` ([486](../../../ports/runtime/frontend.c#L486)); `static const char *names[]` ([487](../../../ports/runtime/frontend.c#L487))
- `cancel` ([491–498](../../../ports/runtime/frontend.c#L491-L498)): `unsigned p` ([492](../../../ports/runtime/frontend.c#L492))
- `bind_buttons` ([499–506](../../../ports/runtime/frontend.c#L499-L506)): `unsigned i` ([500](../../../ports/runtime/frontend.c#L500))
- `port_front_init` ([510–551](../../../ports/runtime/frontend.c#L510-L551)): `u8 *packed` ([512](../../../ports/runtime/frontend.c#L512)); `size_t size` ([512](../../../ports/runtime/frontend.c#L512)); `unsigned i` ([512](../../../ports/runtime/frontend.c#L512)); `int y` ([520](../../../ports/runtime/frontend.c#L520)); `unsigned x` ([520](../../../ports/runtime/frontend.c#L520)); `unsigned r` ([523](../../../ports/runtime/frontend.c#L523)); `u32 cloud` ([524](../../../ports/runtime/frontend.c#L524)); `u8 tiles[8192]` ([541](../../../ports/runtime/frontend.c#L541))
- `port_front_input` ([574–609](../../../ports/runtime/frontend.c#L574-L609)): `unsigned previous` ([575](../../../ports/runtime/frontend.c#L575)); `int launch` ([581](../../../ports/runtime/frontend.c#L581)); `int launch` ([585](../../../ports/runtime/frontend.c#L585)); `int action` ([592](../../../ports/runtime/frontend.c#L592)); `int launch` ([608](../../../ports/runtime/frontend.c#L608))
- `Gx_DrawTexturedQuadFormat` ([612–632](../../../ports/runtime/frontend.c#L612-L632)): `unsigned w` ([613](../../../ports/runtime/frontend.c#L613)); `int top` ([613](../../../ports/runtime/frontend.c#L613)); `int px` ([621](../../../ports/runtime/frontend.c#L621)); `unsigned sx` ([623](../../../ports/runtime/frontend.c#L623)); `int phase` ([625](../../../ports/runtime/frontend.c#L625))
- `text_center` ([633–637](../../../ports/runtime/frontend.c#L633-L637)): `unsigned width` ([634](../../../ports/runtime/frontend.c#L634)); `extern u8 Ov000_gGlyphWidths[]` ([634](../../../ports/runtime/frontend.c#L634))
- `help_at` ([638–650](../../../ports/runtime/frontend.c#L638-L650)): `const u8 *p` ([639](../../../ports/runtime/frontend.c#L639)); `char line[64]` ([639](../../../ports/runtime/frontend.c#L639)); `unsigned used` ([639](../../../ports/runtime/frontend.c#L639)); `extern u8 Ov000_gGlyphWidths[]` ([639](../../../ports/runtime/frontend.c#L639)); `unsigned guard` ([640](../../../ports/runtime/frontend.c#L640)); `unsigned ch` ([642](../../../ports/runtime/frontend.c#L642))
- `port_front_draw` ([652–736](../../../ports/runtime/frontend.c#L652-L736)): `unsigned i` ([653](../../../ports/runtime/frontend.c#L653)); `unsigned steps` ([669](../../../ports/runtime/frontend.c#L669)); `unsigned piece` ([693](../../../ports/runtime/frontend.c#L693)); `int row` ([715](../../../ports/runtime/frontend.c#L715)); `int state` ([721](../../../ports/runtime/frontend.c#L721)); `char balance[32]` ([723](../../../ports/runtime/frontend.c#L723))
- `versus_pointer_index` ([738–750](../../../ports/runtime/frontend.c#L738-L750)): `unsigned index` ([740](../../../ports/runtime/frontend.c#L740))
- `port_front_click` ([752–811](../../../ports/runtime/frontend.c#L752-L811)): `int launch` ([755](../../../ports/runtime/frontend.c#L755)); `int launch` ([759](../../../ports/runtime/frontend.c#L759)); `int action` ([765](../../../ports/runtime/frontend.c#L765)); `unsigned row` ([766](../../../ports/runtime/frontend.c#L766)); `int index` ([786](../../../ports/runtime/frontend.c#L786)); `int top` ([806](../../../ports/runtime/frontend.c#L806)); `int height` ([807](../../../ports/runtime/frontend.c#L807)); `MenuButton *b` ([808](../../../ports/runtime/frontend.c#L808)); `int launch` ([808](../../../ports/runtime/frontend.c#L808))
- `port_front_pointer` ([813–874](../../../ports/runtime/frontend.c#L813-L874)): `static int list_press` ([815](../../../ports/runtime/frontend.c#L815)); `int x` ([816](../../../ports/runtime/frontend.c#L816)); `int index` ([823](../../../ports/runtime/frontend.c#L823)); `int index` ([830](../../../ports/runtime/frontend.c#L830)); `int index` ([855](../../../ports/runtime/frontend.c#L855)); `int launch` ([859](../../../ports/runtime/frontend.c#L859)); `int index` ([864](../../../ports/runtime/frontend.c#L864))
- `port_front_draw_top` ([877–905](../../../ports/runtime/frontend.c#L877-L905)): `unsigned x` ([879](../../../ports/runtime/frontend.c#L879))
