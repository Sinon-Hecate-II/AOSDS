# `ports/runtime/frontend.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/frontend.c) · 879 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static void versus_mode(int ds)` | [68–75](../../../ports/runtime/frontend.c#L68-L75) | `memset` |
| `static unsigned versus_start(void)` | [76](../../../ports/runtime/frontend.c#L76) | — |
| `static unsigned versus_count(void)` | [77](../../../ports/runtime/frontend.c#L77) | — |
| `static unsigned versus_neighbor(unsigned list,int right)` | [78–81](../../../ports/runtime/frontend.c#L78-L81) | — |
| `static void versus_cycle(int right)` | [82–87](../../../ports/runtime/frontend.c#L82-L87) | `versus_start`, `versus_neighbor` |
| `int port_front_opening(void)` | [105](../../../ports/runtime/frontend.c#L105) | — |
| `void port_front_intro_steps(unsigned count)` | [110](../../../ports/runtime/frontend.c#L110) | — |
| `void port_front_intro_enable(int enabled)` | [114](../../../ports/runtime/frontend.c#L114) | — |
| `int port_front_intro_active(void)` | [115](../../../ports/runtime/frontend.c#L115) | `port_boot_sequence_active` |
| `int port_front_intro_frame(void)` | [116](../../../ports/runtime/frontend.c#L116) | `port_boot_sequence_active` |
| `u32 port_front_music(void)` | [118](../../../ports/runtime/frontend.c#L118) | `sound_room_music`, `campaign_music`, `port_boot_sequence_active`, `port_boot_sequence_music` |
| `static int menu_row_y(unsigned row)` | [123](../../../ports/runtime/frontend.c#L123) | — |
| `static unsigned map_page_size(void)` | [124](../../../ports/runtime/frontend.c#L124) | — |
| `void port_front_dual(int enabled)` | [125](../../../ports/runtime/frontend.c#L125) | — |
| `int port_front_screen_swap_allowed(void)` | [128](../../../ports/runtime/frontend.c#L128) | — |
| `static void versus_page(int next)` | [129–135](../../../ports/runtime/frontend.c#L129-L135) | `map_page_size`, `versus_count`, `versus_start` |
| `void port_front_setup_enable(int value)` | [139](../../../ports/runtime/frontend.c#L139) | — |
| `static int setup_open(void)` | [140](../../../ports/runtime/frontend.c#L140) | `setup_validate_teams`, `setup_begin_cos` |
| `static int versus_pick(void)` | [141–144](../../../ports/runtime/frontend.c#L141-L144) | `memset`, `setup_open` |
| `static void versus_back(void)` | [145–148](../../../ports/runtime/frontend.c#L145-L148) | — |
| `static int versus_input(void)` | [149–179](../../../ports/runtime/frontend.c#L149-L179) | `versus_back`, `versus_cycle`, `versus_start`, `versus_count`, `map_page_size`, `versus_page`, `single_map_visible_start`, `versus_pick` |
| `static int read_file(const char *name,u8 **data,size_t *size)` | [204–213](../../../ports/runtime/frontend.c#L204-L213) | `getenv`, `snprintf`, `fopen`, `fseek`, `ftell`, `fclose`, `malloc`, `fread`, `free` |
| `static int load(const char *name,u8 *destination,size_t capacity,int compressed)` | [214–224](../../../ports/runtime/frontend.c#L214-L224) | `read_file`, `port_diagnostic`, `port_lz77`, `memcpy`, `free` |
| `static u32 colour(const u8 *palette,unsigned i)` | [225–228](../../../ports/runtime/frontend.c#L225-L228) | — |
| `static int load_bg(const char *tiles_path,const char *map_path,const char *palette_path,unsigned w,unsigned h,size_t ts,size_t ps,u32 *out)` | [229–235](../../../ports/runtime/frontend.c#L229-L235) | `malloc`, `load`, `port_text_bg`, `free` |
| `static int bg_load(FrontBg *bg,const char *tiles,const char *map,const char *pal,size_t ts,size_t ps,unsigned width)` | [243–246](../../../ports/runtime/frontend.c#L243-L246) | `load` |
| `static int bg_draw(FrontBg *bg,unsigned x,u32 *pixels)` | [247](../../../ports/runtime/frontend.c#L247) | `port_text_bg` |
| `static int title_bg_draw(FrontBg *bg,unsigned scroll,unsigned period,u32 *pixels)` | [250–256](../../../ports/runtime/frontend.c#L250-L256) | `bg_draw`, `memcpy` |
| `static int extra_resources(void)` | [261–292](../../../ports/runtime/frontend.c#L261-L292) | `map_skin_load`, `port_lz77`, `load`, `bg_load`, `read_file`, `free`, `memcpy`, `port_front_wallpaper_load`, `wallpaper_read` |
| `static void sprite(u32 *pixels,int x,int y,unsigned w,unsigned h,const u8 *tiles,const u8 *pal)` | [294–300](../../../ports/runtime/frontend.c#L294-L300) | `colour` |
| `static void setup_frame(u32 *pixels,int x,int y)` | [302–311](../../../ports/runtime/frontend.c#L302-L311) | `port_front_co_frame_tiles`, `sprite` |
| `static void corner(u32 *pixels,int x,int y,int flipx,int flipy)` | [314–317](../../../ports/runtime/frontend.c#L314-L317) | `sprite` |
| `static void back_button(u32 *pixels)` | [318](../../../ports/runtime/frontend.c#L318) | `sprite` |
| `static int wallpaper(u32 *pixels,int upper)` | [319–328](../../../ports/runtime/frontend.c#L319-L328) | `bg_draw`, `colour` |
| `static void mode_heading(u32 *pixels,u32 text_id)` | [329–338](../../../ports/runtime/frontend.c#L329-L338) | `Text_Get`, `sprite` |
| `int port_front_two_maps(void)` | [347](../../../ports/runtime/frontend.c#L347) | — |
| `unsigned port_front_first_map(void)` | [348](../../../ports/runtime/frontend.c#L348) | — |
| `unsigned port_front_second_map(void)` | [349](../../../ports/runtime/frontend.c#L349) | — |
| `unsigned port_front_map_count(void)` | [350](../../../ports/runtime/frontend.c#L350) | — |
| `unsigned port_front_map_id(void)` | [351](../../../ports/runtime/frontend.c#L351) | `port_front_war_map`, `port_survival_current_map` |
| `int port_front_title_entry_active(void)` | [353](../../../ports/runtime/frontend.c#L353) | `title_entry_active` |
| `static int title_prompt_draw(u32 *pixels,int offset)` | [356–363](../../../ports/runtime/frontend.c#L356-L363) | `port_text_bg` |
| `static int title_draw(u32 *pixels,int upper)` | [364–381](../../../ports/runtime/frontend.c#L364-L381) | `title_bg_draw`, `colour`, `title_entry_logo_at`, `sprite`, `title_prompt_draw`, `title_entry_white`, `title_idle_black` |
| `void HelpText_Show(u32 id,int tile)` | [382](../../../ports/runtime/frontend.c#L382) | — |
| `void MainMenu_ShowRecordHelp(int value)` | [383](../../../ports/runtime/frontend.c#L383) | `port_task_fault` |
| `void MainMenu_DrawRankIcon(int x,int y,int value)` | [384](../../../ports/runtime/frontend.c#L384) | `port_task_fault` |
| `static void menu_palette_tick(void)` | [385–392](../../../ports/runtime/frontend.c#L385-L392) | `memcpy` |
| `static void build_page(unsigned number)` | [407–437](../../../ports/runtime/frontend.c#L407-L437) | `MainMenu_BuildPage0`, `MainMenu_BuildPage1`, `MainMenu_BuildPage2`, `MainMenu_BuildPage3`, `MainMenu_BuildPage4`, `MainMenu_BuildPage5`, `MainMenu_BuildPage6`, `MainMenu_BuildPage7`, `MainMenu_BuildPage8`, `MainMenu_BuildPage9`, `MainMenu_BuildPage13`, `port_task_fault`, `campaign_slots_refresh`, `port_battle_save_map_for`, `port_survival_can_resume`, `cm_can_resume`, `bind_buttons` |
| `void MainMenu_StartPageFlip(int next,int slide)` | [438–443](../../../ports/runtime/frontend.c#L438-L443) | — |
| `static const char *mode_name(unsigned p)` | [444](../../../ports/runtime/frontend.c#L444) | — |
| `static void confirm(MenuButton *button)` | [445–481](../../../ports/runtime/frontend.c#L445-L481) | `MainMenu_StartPageFlip`, `port_battle_save_map_for`, `port_battle_save_select`, `build_page`, `GameFlag_IsSet`, `port_retail_save_enabled`, `campaign_difficulty_open`, `campaign_slots_open`, `cm_open`, `port_diagnostic`, `cm_resume`, `cm_manual_open`, `survival_resume_front`, `survival_open`, `war_open`, `history_open`, `shop_open`, `gallery_open` |
| `static void cancel(MenuButton *button)` | [482–489](../../../ports/runtime/frontend.c#L482-L489) | `build_page`, `MainMenu_StartPageFlip`, `title_entry_begin` |
| `static void bind_buttons(void)` | [490–497](../../../ports/runtime/frontend.c#L490-L497) | `memset`, `MenuButton_Select`, `MainMenu_ShowHelpText` |
| `void port_front_resume(void)` | [498–500](../../../ports/runtime/frontend.c#L498-L500) | `build_page`, `port_input_init` |
| `int port_front_init(void)` | [501–542](../../../ports/runtime/frontend.c#L501-L542) | `port_native_ui_load`, `port_native_presentation_load`, `port_versus_catalog_load`, `port_front_close`, `versus_mode`, `extra_resources`, `load_bg`, `memcpy`, `load`, `read_file`, `port_lz77`, `free`, `port_text_bg`, `memset`, `MainMenu_Init`, `build_page`, `port_boot_sequence_begin`, `port_task_fault` |
| `void port_front_close(void)` | [543](../../../ports/runtime/frontend.c#L543) | `port_map_editor_close`, `port_audio_music_fade`, `port_boot_sequence_close`, `memset` |
| `int port_front_screen(void)` | [544](../../../ports/runtime/frontend.c#L544) | — |
| `unsigned port_front_campaign_mission(void)` | [545](../../../ports/runtime/frontend.c#L545) | — |
| `unsigned port_front_campaign_phase(void)` | [546](../../../ports/runtime/frontend.c#L546) | — |
| `unsigned port_front_campaign_text_id(void)` | [547](../../../ports/runtime/frontend.c#L547) | `ending_text_id`, `campaign_current_dialogue` |
| `unsigned port_front_page(void)` | [548](../../../ports/runtime/frontend.c#L548) | — |
| `unsigned port_front_selection(void)` | [549](../../../ports/runtime/frontend.c#L549) | — |
| `static int design_front_action(int action)` | [550–563](../../../ports/runtime/frontend.c#L550-L563) | `port_map_editor_suspend`, `port_map_editor_close`, `build_page` |
| `int port_front_input(u16 held)` | [565–600](../../../ports/runtime/frontend.c#L565-L600) | `port_input_update`, `gallery_keys`, `cm_keys`, `survival_keys`, `sound_keys`, `dc_keys`, `shop_keys`, `war_keys`, `history_keys`, `display_keys`, `campaign_difficulty_keys`, `campaign_slots_keys`, `design_front_action`, `design_input`, `campaign_keys`, `port_audio_music_fade`, `build_page`, `port_boot_sequence_active` |
| `void Gx_DrawTexturedQuadFormat(int x,int y,int z,int size_s,int size_t,int format,u32 address,u32 palette,int flip_x,int flip_y)` | [603–623](../../../ports/runtime/frontend.c#L603-L623) | `port_task_fault`, `colour` |
| `static void text_center(u32 *pixels,int y,const char *text)` | [624–628](../../../ports/runtime/frontend.c#L624-L628) | `port_ui_text` |
| `static void help_at(u32 *pixels,int y)` | [629–641](../../../ports/runtime/frontend.c#L629-L641) | `Text_Get`, `port_ui_text` |
| `int port_front_draw(u32 *pixels)` | [643–727](../../../ports/runtime/frontend.c#L643-L727) | `gallery_draw`, `cm_draw`, `survival_draw`, `sound_draw`, `dc_draw`, `shop_draw`, `war_draw`, `history_draw`, `display_draw`, `campaign_difficulty_draw`, `campaign_slots_draw`, `design_draw`, `campaign_draw`, `port_boot_sequence_active`, `port_boot_sequence_step`, `port_task_fault`, `port_boot_sequence_error`, `title_entry_begin` |
| `static int versus_pointer_index(int x,int y)` | [729–741](../../../ports/runtime/frontend.c#L729-L741) | `versus_start`, `single_map_visible_start`, `versus_count` |
| `int port_front_click(int x,int y)` | [743–802](../../../ports/runtime/frontend.c#L743-L802) | `gallery_click`, `cm_click`, `survival_click`, `sound_click`, `dc_click`, `shop_click`, `war_click`, `history_click`, `display_click`, `campaign_difficulty_click`, `campaign_slots_click`, `design_front_action`, `design_click`, `campaign_click`, `build_page`, `port_boot_sequence_active`, `port_boot_sequence_input`, `title_entry_active` |
| `int port_front_pointer(const PortPointerEvent *event)` | [804–848](../../../ports/runtime/frontend.c#L804-L848) | `gallery_pointer`, `single_map_track_hit`, `single_map_scroll_begin`, `versus_pointer_index`, `port_front_click`, `single_map_scroll_to`, `design_stroke`, `versus_pick` |
| `int port_front_draw_top(u32 *pixels)` | [851–879](../../../ports/runtime/frontend.c#L851-L879) | `port_boot_sequence_active`, `port_boot_sequence_draw`, `gallery_draw`, `cm_draw`, `survival_draw`, `sound_draw`, `dc_draw`, `shop_draw`, `war_draw`, `history_draw`, `display_draw`, `campaign_difficulty_draw`, `campaign_slots_draw`, `design_draw`, `campaign_draw`, `title_draw`, `setup_draw`, `map_selector_top` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static VersusMap versus_maps[PORT_VERSUS_CATALOG_COUNT]` | [45](../../../ports/runtime/frontend.c#L45) | `static VersusMap versus_maps[PORT_VERSUS_CATALOG_COUNT];` |
| `static unsigned versus_visible_count` | [46](../../../ports/runtime/frontend.c#L46) | `static unsigned versus_visible_count;` |
| `static int versus_ds` | [47](../../../ports/runtime/frontend.c#L47) | `static int versus_ds,setup_blocked;` |
| `static unsigned ds_first_map` | [48](../../../ports/runtime/frontend.c#L48) | `static unsigned ds_first_map,ds_first_choice;` |
| `static unsigned versus_choice` | [49](../../../ports/runtime/frontend.c#L49) | `static unsigned versus_choice,versus_playlist,versus_saved[6];` |
| `static unsigned single_map_first` | [63](../../../ports/runtime/frontend.c#L63) | `static unsigned single_map_first;` |
| `static MainMenuPage page` | [90](../../../ports/runtime/frontend.c#L90) | `static MainMenuPage page;` |
| `static MainMenuPage *page_pointer` | [91](../../../ports/runtime/frontend.c#L91) | `static MainMenuPage *page_pointer=&page;` |
| `MainMenuPage **data_0229c71c` | [92](../../../ports/runtime/frontend.c#L92) | `MainMenuPage **data_0229c71c=&page_pointer;` |
| `SaveGameFlagsMid gGameFlagsMid` | [93](../../../ports/runtime/frontend.c#L93) | `SaveGameFlagsMid gGameFlagsMid;` |
| `u8 gGameFlagsHigh[8]` | [94](../../../ports/runtime/frontend.c#L94) | `u8 gGameFlagsHigh[8];` |
| `Unk_0229e148 data_0229e148` | [95](../../../ports/runtime/frontend.c#L95) | `Unk_0229e148 data_0229e148;` |
| `static int screen` | [96](../../../ports/runtime/frontend.c#L96) | `static int screen,loaded,draw_failed,block_confirm,launch_pending;` |
| `static unsigned campaign_phase` | [97](../../../ports/runtime/frontend.c#L97) | `static unsigned campaign_phase,campaign_mission;` |
| `static int hard_shop` | [100](../../../ports/runtime/frontend.c#L100) | `static int hard_shop;` |
| `static unsigned frame` | [101](../../../ports/runtime/frontend.c#L101) | `static unsigned frame,notice_page,wallpaper_origin,opening;` |
| `static int intro_translate` | [102](../../../ports/runtime/frontend.c#L102) | `static int intro_translate,intro_scale=4096;` |
| `static unsigned band_scroll` | [103](../../../ports/runtime/frontend.c#L103) | `static unsigned band_scroll,band_timer,band_step,band_picture;` |
| `static u8 band_tiles[2048]` | [104](../../../ports/runtime/frontend.c#L104) | `static u8 band_tiles[2048];` |
| `static int intro_enabled` | [106](../../../ports/runtime/frontend.c#L106) | `static int intro_enabled,boot_presented;` |
| `static unsigned intro_steps` | [107](../../../ports/runtime/frontend.c#L107) | `static unsigned intro_steps=1;` |
| `static int title_entry_engaged` | [111](../../../ports/runtime/frontend.c#L111) | `static int title_entry_engaged,title_entry_skipped;` |
| `static unsigned title_entry_age` | [112](../../../ports/runtime/frontend.c#L112) | `static unsigned title_entry_age;` |
| `static int dual_layout` | [119](../../../ports/runtime/frontend.c#L119) | `static int dual_layout;` |
| `static int setup_enabled` | [137](../../../ports/runtime/frontend.c#L137) | `static int setup_enabled=1;` |
| `static unsigned setup_co[4]` | [138](../../../ports/runtime/frontend.c#L138) | `static unsigned setup_co[4]={CO_JAKE,CO_SASHA,CO_JAVIER,CO_GRIMM},setup_partner[4]={CO_RACHEL,CO_COLIN,CO_EAGLE,CO_SENSEI},setup_cpu[4]={0,1,1,1},setup_te…` |
| `static u32 help_id` | [180](../../../ports/runtime/frontend.c#L180) | `static u32 help_id;` |
| `static u8 cursors[14]` | [181](../../../ports/runtime/frontend.c#L181) | `static u8 cursors[14];` |
| `static const char *notice_title` | [182](../../../ports/runtime/frontend.c#L182) | `static const char *notice_title;` |
| `static u32 title_background[256*192]` | [183](../../../ports/runtime/frontend.c#L183) | `static u32 title_background[256*192],wall[256*192],scratch[256*192];` |
| `static u8 labels[0x1a300]` | [184](../../../ports/runtime/frontend.c#L184) | `static u8 labels[0x1a300],palettes[19*32],menu_resource[1116];` |
| `static u8 logo[32768]` | [185](../../../ports/runtime/frontend.c#L185) | `static u8 logo[32768],logo_palette[512],prompt_tiles[8192],prompt_map[2048],prompt_palette[32],copyright_tiles[2048],copyright_palette[32];` |
| `static u32 *draw_pixels` | [186](../../../ports/runtime/frontend.c#L186) | `static u32 *draw_pixels;` |
| `static FrontBg title_layers[4]` | [237](../../../ports/runtime/frontend.c#L237) | `static FrontBg title_layers[4],wall_layers[3];` |
| `static unsigned wallpaper_selection` | [238](../../../ports/runtime/frontend.c#L238) | `static unsigned wallpaper_selection,wallpaper_phase_offset;` |
| `static u8 tp_icons[4096]` | [240](../../../ports/runtime/frontend.c#L240) | `static u8 tp_icons[4096],tp_icons2[2048],ui_palette[32];` |
| `static u8 mode_letters[7168]` | [241](../../../ports/runtime/frontend.c#L241) | `static u8 mode_letters[7168],mode_ends[4096],mode_palettes[64],medal_tiles[128],medal_panel[2048],medal_palettes[64];` |
| `static u32 wrap_pixels[256*192]` | [248](../../../ports/runtime/frontend.c#L248) | `static u32 wrap_pixels[256*192];` |
| `static u8 common_controls[2560]` | [259](../../../ports/runtime/frontend.c#L259) | `static u8 common_controls[2560];` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `versus_mode` ([68–75](../../../ports/runtime/frontend.c#L68-L75)): `const VersusMap *m` ([71](../../../ports/runtime/frontend.c#L71))
- `versus_start` ([76](../../../ports/runtime/frontend.c#L76)): `unsigned i` ([76](../../../ports/runtime/frontend.c#L76))
- `versus_count` ([77](../../../ports/runtime/frontend.c#L77)): `unsigned i` ([77](../../../ports/runtime/frontend.c#L77))
- `versus_page` ([129–135](../../../ports/runtime/frontend.c#L129-L135)): `unsigned size` ([130](../../../ports/runtime/frontend.c#L130)); `unsigned page` ([132](../../../ports/runtime/frontend.c#L132))
- `versus_input` ([149–179](../../../ports/runtime/frontend.c#L149-L179)): `unsigned start` ([150](../../../ports/runtime/frontend.c#L150)); `unsigned base` ([157](../../../ports/runtime/frontend.c#L157))
- `read_file` ([204–213](../../../ports/runtime/frontend.c#L204-L213)): `const char *root` ([205](../../../ports/runtime/frontend.c#L205)); `char path[1024]` ([205](../../../ports/runtime/frontend.c#L205)); `FILE *file` ([205](../../../ports/runtime/frontend.c#L205)); `long length` ([205](../../../ports/runtime/frontend.c#L205))
- `load` ([214–224](../../../ports/runtime/frontend.c#L214-L224)): `u8 *data` ([215](../../../ports/runtime/frontend.c#L215)); `size_t size` ([215](../../../ports/runtime/frontend.c#L215)); `int result` ([215](../../../ports/runtime/frontend.c#L215))
- `colour` ([225–228](../../../ports/runtime/frontend.c#L225-L228)): `unsigned v` ([226](../../../ports/runtime/frontend.c#L226))
- `load_bg` ([229–235](../../../ports/runtime/frontend.c#L229-L235)): `u8 *tiles` ([230](../../../ports/runtime/frontend.c#L230)); `int result` ([230](../../../ports/runtime/frontend.c#L230))
- `title_bg_draw` ([250–256](../../../ports/runtime/frontend.c#L250-L256)): `unsigned y` ([251](../../../ports/runtime/frontend.c#L251))
- `extra_resources` ([261–292](../../../ports/runtime/frontend.c#L261-L292)): `u8 *data` ([262](../../../ports/runtime/frontend.c#L262)); `size_t size` ([262](../../../ports/runtime/frontend.c#L262)); `unsigned i` ([271](../../../ports/runtime/frontend.c#L271)); `const unsigned offsets[2][2]` ([271](../../../ports/runtime/frontend.c#L271)); `FrontBg *b` ([272](../../../ports/runtime/frontend.c#L272))
- `sprite` ([294–300](../../../ports/runtime/frontend.c#L294-L300)): `unsigned dx` ([295](../../../ports/runtime/frontend.c#L295)); `int px` ([296](../../../ports/runtime/frontend.c#L296)); `unsigned at` ([296](../../../ports/runtime/frontend.c#L296)); `unsigned ink` ([297](../../../ports/runtime/frontend.c#L297))
- `setup_frame` ([302–311](../../../ports/runtime/frontend.c#L302-L311)): `const u8 *palette` ([304](../../../ports/runtime/frontend.c#L304)); `const u8 *tiles` ([306](../../../ports/runtime/frontend.c#L306))
- `corner` ([314–317](../../../ports/runtime/frontend.c#L314-L317)): `unsigned part` ([315](../../../ports/runtime/frontend.c#L315))
- `wallpaper` ([319–328](../../../ports/runtime/frontend.c#L319-L328)): `unsigned age` ([320](../../../ports/runtime/frontend.c#L320)); `unsigned i` ([321](../../../ports/runtime/frontend.c#L321)); `unsigned scroll` ([322](../../../ports/runtime/frontend.c#L322)); `u32 a` ([324](../../../ports/runtime/frontend.c#L324)); `unsigned r` ([324](../../../ports/runtime/frontend.c#L324))
- `mode_heading` ([329–338](../../../ports/runtime/frontend.c#L329-L338)): `const char *text` ([330](../../../ports/runtime/frontend.c#L330)); `unsigned i` ([330](../../../ports/runtime/frontend.c#L330)); `int x` ([330](../../../ports/runtime/frontend.c#L330)); `unsigned ch` ([331](../../../ports/runtime/frontend.c#L331)); `unsigned ch` ([334](../../../ports/runtime/frontend.c#L334))
- `title_prompt_draw` ([356–363](../../../ports/runtime/frontend.c#L356-L363)): `int x` ([357](../../../ports/runtime/frontend.c#L357)); `int py` ([359](../../../ports/runtime/frontend.c#L359))
- `title_draw` ([364–381](../../../ports/runtime/frontend.c#L364-L381)): `unsigned i` ([365](../../../ports/runtime/frontend.c#L365)); `u32 a` ([368](../../../ports/runtime/frontend.c#L368)); `unsigned wa` ([368](../../../ports/runtime/frontend.c#L368))
- `menu_palette_tick` ([385–392](../../../ports/runtime/frontend.c#L385-L392)): `unsigned colour_offset` ([388](../../../ports/runtime/frontend.c#L388))
- `MainMenu_StartPageFlip` ([438–443](../../../ports/runtime/frontend.c#L438-L443)): `unsigned current` ([439](../../../ports/runtime/frontend.c#L439))
- `mode_name` ([444](../../../ports/runtime/frontend.c#L444)): `static const char *names[]` ([444](../../../ports/runtime/frontend.c#L444))
- `confirm` ([445–481](../../../ports/runtime/frontend.c#L445-L481)): `unsigned p` ([446](../../../ports/runtime/frontend.c#L446)); `int mode` ([451](../../../ports/runtime/frontend.c#L451)); `unsigned saved` ([452](../../../ports/runtime/frontend.c#L452)); `static const unsigned modes[]` ([467](../../../ports/runtime/frontend.c#L467)); `static const unsigned first[]` ([477](../../../ports/runtime/frontend.c#L477)); `static const char *names[]` ([478](../../../ports/runtime/frontend.c#L478))
- `cancel` ([482–489](../../../ports/runtime/frontend.c#L482-L489)): `unsigned p` ([483](../../../ports/runtime/frontend.c#L483))
- `bind_buttons` ([490–497](../../../ports/runtime/frontend.c#L490-L497)): `unsigned i` ([491](../../../ports/runtime/frontend.c#L491))
- `port_front_init` ([501–542](../../../ports/runtime/frontend.c#L501-L542)): `u8 *packed` ([503](../../../ports/runtime/frontend.c#L503)); `size_t size` ([503](../../../ports/runtime/frontend.c#L503)); `unsigned i` ([503](../../../ports/runtime/frontend.c#L503)); `int y` ([511](../../../ports/runtime/frontend.c#L511)); `unsigned x` ([511](../../../ports/runtime/frontend.c#L511)); `unsigned r` ([514](../../../ports/runtime/frontend.c#L514)); `u32 cloud` ([515](../../../ports/runtime/frontend.c#L515)); `u8 tiles[8192]` ([532](../../../ports/runtime/frontend.c#L532))
- `port_front_input` ([565–600](../../../ports/runtime/frontend.c#L565-L600)): `unsigned previous` ([566](../../../ports/runtime/frontend.c#L566)); `int launch` ([572](../../../ports/runtime/frontend.c#L572)); `int launch` ([576](../../../ports/runtime/frontend.c#L576)); `int action` ([583](../../../ports/runtime/frontend.c#L583)); `int launch` ([599](../../../ports/runtime/frontend.c#L599))
- `Gx_DrawTexturedQuadFormat` ([603–623](../../../ports/runtime/frontend.c#L603-L623)): `unsigned w` ([604](../../../ports/runtime/frontend.c#L604)); `int top` ([604](../../../ports/runtime/frontend.c#L604)); `int px` ([612](../../../ports/runtime/frontend.c#L612)); `unsigned sx` ([614](../../../ports/runtime/frontend.c#L614)); `int phase` ([616](../../../ports/runtime/frontend.c#L616))
- `text_center` ([624–628](../../../ports/runtime/frontend.c#L624-L628)): `unsigned width` ([625](../../../ports/runtime/frontend.c#L625)); `extern u8 Ov000_gGlyphWidths[]` ([625](../../../ports/runtime/frontend.c#L625))
- `help_at` ([629–641](../../../ports/runtime/frontend.c#L629-L641)): `const u8 *p` ([630](../../../ports/runtime/frontend.c#L630)); `char line[64]` ([630](../../../ports/runtime/frontend.c#L630)); `unsigned used` ([630](../../../ports/runtime/frontend.c#L630)); `extern u8 Ov000_gGlyphWidths[]` ([630](../../../ports/runtime/frontend.c#L630)); `unsigned guard` ([631](../../../ports/runtime/frontend.c#L631)); `unsigned ch` ([633](../../../ports/runtime/frontend.c#L633))
- `port_front_draw` ([643–727](../../../ports/runtime/frontend.c#L643-L727)): `unsigned i` ([644](../../../ports/runtime/frontend.c#L644)); `unsigned steps` ([660](../../../ports/runtime/frontend.c#L660)); `unsigned piece` ([684](../../../ports/runtime/frontend.c#L684)); `int row` ([706](../../../ports/runtime/frontend.c#L706)); `int state` ([712](../../../ports/runtime/frontend.c#L712)); `char balance[32]` ([714](../../../ports/runtime/frontend.c#L714))
- `versus_pointer_index` ([729–741](../../../ports/runtime/frontend.c#L729-L741)): `unsigned index` ([731](../../../ports/runtime/frontend.c#L731))
- `port_front_click` ([743–802](../../../ports/runtime/frontend.c#L743-L802)): `int launch` ([746](../../../ports/runtime/frontend.c#L746)); `int launch` ([750](../../../ports/runtime/frontend.c#L750)); `int action` ([756](../../../ports/runtime/frontend.c#L756)); `unsigned row` ([757](../../../ports/runtime/frontend.c#L757)); `int index` ([777](../../../ports/runtime/frontend.c#L777)); `int top` ([797](../../../ports/runtime/frontend.c#L797)); `int height` ([798](../../../ports/runtime/frontend.c#L798)); `MenuButton *b` ([799](../../../ports/runtime/frontend.c#L799)); `int launch` ([799](../../../ports/runtime/frontend.c#L799))
- `port_front_pointer` ([804–848](../../../ports/runtime/frontend.c#L804-L848)): `static int list_press` ([806](../../../ports/runtime/frontend.c#L806)); `int x` ([807](../../../ports/runtime/frontend.c#L807)); `int index` ([815](../../../ports/runtime/frontend.c#L815)); `int index` ([838](../../../ports/runtime/frontend.c#L838))
- `port_front_draw_top` ([851–879](../../../ports/runtime/frontend.c#L851-L879)): `unsigned x` ([853](../../../ports/runtime/frontend.c#L853))
