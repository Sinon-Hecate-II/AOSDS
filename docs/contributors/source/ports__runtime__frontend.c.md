# `ports/runtime/frontend.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/frontend.c) · 872 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static void versus_mode(int ds)` | [52–59](../../../ports/runtime/frontend.c#L52-L59) | `memset` |
| `static unsigned versus_start(void)` | [60](../../../ports/runtime/frontend.c#L60) | — |
| `static unsigned versus_count(void)` | [61](../../../ports/runtime/frontend.c#L61) | — |
| `static unsigned versus_neighbor(unsigned list,int right)` | [62–65](../../../ports/runtime/frontend.c#L62-L65) | — |
| `static void versus_cycle(int right)` | [66–70](../../../ports/runtime/frontend.c#L66-L70) | `versus_start`, `versus_neighbor` |
| `int port_front_opening(void)` | [88](../../../ports/runtime/frontend.c#L88) | — |
| `void port_front_intro_steps(unsigned count)` | [93](../../../ports/runtime/frontend.c#L93) | — |
| `void port_front_intro_enable(int enabled)` | [97](../../../ports/runtime/frontend.c#L97) | — |
| `int port_front_intro_active(void)` | [98](../../../ports/runtime/frontend.c#L98) | `port_boot_sequence_active` |
| `int port_front_intro_frame(void)` | [99](../../../ports/runtime/frontend.c#L99) | `port_boot_sequence_active` |
| `u32 port_front_music(void)` | [101](../../../ports/runtime/frontend.c#L101) | `sound_room_music`, `campaign_music`, `port_boot_sequence_active`, `port_boot_sequence_music` |
| `static int menu_row_y(unsigned row)` | [106](../../../ports/runtime/frontend.c#L106) | — |
| `static unsigned map_page_size(void)` | [107](../../../ports/runtime/frontend.c#L107) | — |
| `void port_front_dual(int enabled)` | [108](../../../ports/runtime/frontend.c#L108) | — |
| `static void versus_page(int next)` | [109–114](../../../ports/runtime/frontend.c#L109-L114) | `map_page_size`, `versus_count`, `versus_start` |
| `void port_front_setup_enable(int value)` | [118](../../../ports/runtime/frontend.c#L118) | — |
| `static int setup_open(void)` | [119](../../../ports/runtime/frontend.c#L119) | `setup_validate_teams`, `setup_begin_cos` |
| `static int versus_pick(void)` | [120–123](../../../ports/runtime/frontend.c#L120-L123) | `memset`, `setup_open` |
| `static void versus_back(void)` | [124–127](../../../ports/runtime/frontend.c#L124-L127) | — |
| `static int versus_input(void)` | [128–154](../../../ports/runtime/frontend.c#L128-L154) | `versus_back`, `versus_cycle`, `versus_start`, `versus_count`, `map_page_size`, `versus_page`, `versus_pick` |
| `static int read_file(const char *name,u8 **data,size_t *size)` | [179–188](../../../ports/runtime/frontend.c#L179-L188) | `getenv`, `snprintf`, `fopen`, `fseek`, `ftell`, `fclose`, `malloc`, `fread`, `free` |
| `static int load(const char *name,u8 *destination,size_t capacity,int compressed)` | [189–199](../../../ports/runtime/frontend.c#L189-L199) | `read_file`, `port_diagnostic`, `port_lz77`, `memcpy`, `free` |
| `static u32 colour(const u8 *palette,unsigned i)` | [200–203](../../../ports/runtime/frontend.c#L200-L203) | — |
| `static int load_bg(const char *tiles_path,const char *map_path,const char *palette_path,unsigned w,unsigned h,size_t ts,size_t ps,u32 *out)` | [204–210](../../../ports/runtime/frontend.c#L204-L210) | `malloc`, `load`, `port_text_bg`, `free` |
| `static int bg_load(FrontBg *bg,const char *tiles,const char *map,const char *pal,size_t ts,size_t ps,unsigned width)` | [218–221](../../../ports/runtime/frontend.c#L218-L221) | `load` |
| `static int bg_draw(FrontBg *bg,unsigned x,u32 *pixels)` | [222](../../../ports/runtime/frontend.c#L222) | `port_text_bg` |
| `static int title_bg_draw(FrontBg *bg,unsigned scroll,unsigned period,u32 *pixels)` | [225–231](../../../ports/runtime/frontend.c#L225-L231) | `bg_draw`, `memcpy` |
| `static int extra_resources(void)` | [236–267](../../../ports/runtime/frontend.c#L236-L267) | `map_skin_load`, `port_lz77`, `load`, `bg_load`, `read_file`, `free`, `memcpy`, `port_front_wallpaper_load`, `wallpaper_read` |
| `static void sprite(u32 *pixels,int x,int y,unsigned w,unsigned h,const u8 *tiles,const u8 *pal)` | [269–275](../../../ports/runtime/frontend.c#L269-L275) | `colour` |
| `static void setup_frame(u32 *pixels,int x,int y)` | [277–286](../../../ports/runtime/frontend.c#L277-L286) | `port_front_co_frame_tiles`, `sprite` |
| `static void corner(u32 *pixels,int x,int y,int flipx,int flipy)` | [289–292](../../../ports/runtime/frontend.c#L289-L292) | `sprite` |
| `static void back_button(u32 *pixels)` | [293](../../../ports/runtime/frontend.c#L293) | `sprite` |
| `static int wallpaper(u32 *pixels,int upper)` | [294–303](../../../ports/runtime/frontend.c#L294-L303) | `bg_draw`, `colour` |
| `static void mode_heading(u32 *pixels,u32 text_id)` | [304–313](../../../ports/runtime/frontend.c#L304-L313) | `Text_Get`, `sprite` |
| `int port_front_two_maps(void)` | [321](../../../ports/runtime/frontend.c#L321) | — |
| `unsigned port_front_first_map(void)` | [322](../../../ports/runtime/frontend.c#L322) | — |
| `unsigned port_front_second_map(void)` | [323](../../../ports/runtime/frontend.c#L323) | — |
| `unsigned port_front_map_count(void)` | [324](../../../ports/runtime/frontend.c#L324) | — |
| `unsigned port_front_map_id(void)` | [325](../../../ports/runtime/frontend.c#L325) | `port_front_war_map`, `port_survival_current_map` |
| `int port_front_title_entry_active(void)` | [327](../../../ports/runtime/frontend.c#L327) | `title_entry_active` |
| `static int title_prompt_draw(u32 *pixels,int offset)` | [330–337](../../../ports/runtime/frontend.c#L330-L337) | `port_text_bg` |
| `static int title_draw(u32 *pixels,int upper)` | [338–355](../../../ports/runtime/frontend.c#L338-L355) | `title_bg_draw`, `colour`, `title_entry_logo_at`, `sprite`, `title_prompt_draw`, `title_entry_white`, `title_idle_black` |
| `void HelpText_Show(u32 id,int tile)` | [356](../../../ports/runtime/frontend.c#L356) | — |
| `void MainMenu_ShowRecordHelp(int value)` | [357](../../../ports/runtime/frontend.c#L357) | `port_task_fault` |
| `void MainMenu_DrawRankIcon(int x,int y,int value)` | [358](../../../ports/runtime/frontend.c#L358) | `port_task_fault` |
| `static void menu_palette_tick(void)` | [359–366](../../../ports/runtime/frontend.c#L359-L366) | `memcpy` |
| `static void build_page(unsigned number)` | [381–411](../../../ports/runtime/frontend.c#L381-L411) | `MainMenu_BuildPage0`, `MainMenu_BuildPage1`, `MainMenu_BuildPage2`, `MainMenu_BuildPage3`, `MainMenu_BuildPage4`, `MainMenu_BuildPage5`, `MainMenu_BuildPage6`, `MainMenu_BuildPage7`, `MainMenu_BuildPage8`, `MainMenu_BuildPage9`, `MainMenu_BuildPage13`, `port_task_fault`, `campaign_slots_refresh`, `port_battle_save_map_for`, `port_survival_can_resume`, `cm_can_resume`, `bind_buttons` |
| `void MainMenu_StartPageFlip(int next,int slide)` | [412–417](../../../ports/runtime/frontend.c#L412-L417) | — |
| `static const char *mode_name(unsigned p)` | [418](../../../ports/runtime/frontend.c#L418) | — |
| `static void confirm(MenuButton *button)` | [419–455](../../../ports/runtime/frontend.c#L419-L455) | `MainMenu_StartPageFlip`, `port_battle_save_map_for`, `port_battle_save_select`, `build_page`, `GameFlag_IsSet`, `port_retail_save_enabled`, `campaign_difficulty_open`, `campaign_slots_open`, `cm_open`, `port_diagnostic`, `cm_resume`, `cm_manual_open`, `survival_resume_front`, `survival_open`, `war_open`, `history_open`, `shop_open`, `gallery_open` |
| `static void cancel(MenuButton *button)` | [456–463](../../../ports/runtime/frontend.c#L456-L463) | `build_page`, `MainMenu_StartPageFlip`, `title_entry_begin` |
| `static void bind_buttons(void)` | [464–471](../../../ports/runtime/frontend.c#L464-L471) | `memset`, `MenuButton_Select`, `MainMenu_ShowHelpText` |
| `void port_front_resume(void)` | [472–474](../../../ports/runtime/frontend.c#L472-L474) | `build_page`, `port_input_init` |
| `int port_front_init(void)` | [475–516](../../../ports/runtime/frontend.c#L475-L516) | `port_native_ui_load`, `port_native_presentation_load`, `port_versus_catalog_load`, `port_front_close`, `versus_mode`, `extra_resources`, `load_bg`, `memcpy`, `load`, `read_file`, `port_lz77`, `free`, `port_text_bg`, `memset`, `MainMenu_Init`, `build_page`, `port_boot_sequence_begin`, `port_task_fault` |
| `void port_front_close(void)` | [517](../../../ports/runtime/frontend.c#L517) | `port_map_editor_close`, `port_audio_music_fade`, `port_boot_sequence_close`, `memset` |
| `int port_front_screen(void)` | [518](../../../ports/runtime/frontend.c#L518) | — |
| `unsigned port_front_campaign_mission(void)` | [519](../../../ports/runtime/frontend.c#L519) | — |
| `unsigned port_front_campaign_phase(void)` | [520](../../../ports/runtime/frontend.c#L520) | — |
| `unsigned port_front_campaign_text_id(void)` | [521](../../../ports/runtime/frontend.c#L521) | `ending_text_id`, `campaign_current_dialogue` |
| `unsigned port_front_page(void)` | [522](../../../ports/runtime/frontend.c#L522) | — |
| `unsigned port_front_selection(void)` | [523](../../../ports/runtime/frontend.c#L523) | — |
| `static int design_front_action(int action)` | [524–537](../../../ports/runtime/frontend.c#L524-L537) | `port_map_editor_suspend`, `port_map_editor_close`, `build_page` |
| `int port_front_input(u16 held)` | [539–574](../../../ports/runtime/frontend.c#L539-L574) | `port_input_update`, `gallery_keys`, `cm_keys`, `survival_keys`, `sound_keys`, `dc_keys`, `shop_keys`, `war_keys`, `history_keys`, `display_keys`, `campaign_difficulty_keys`, `campaign_slots_keys`, `design_front_action`, `design_input`, `campaign_keys`, `port_audio_music_fade`, `build_page`, `port_boot_sequence_active` |
| `void Gx_DrawTexturedQuadFormat(int x,int y,int z,int size_s,int size_t,int format,u32 address,u32 palette,int flip_x,int flip_y)` | [577–597](../../../ports/runtime/frontend.c#L577-L597) | `port_task_fault`, `colour` |
| `static void text_center(u32 *pixels,int y,const char *text)` | [598–602](../../../ports/runtime/frontend.c#L598-L602) | `port_ui_text` |
| `static void help_at(u32 *pixels,int y)` | [603–615](../../../ports/runtime/frontend.c#L603-L615) | `Text_Get`, `port_ui_text` |
| `static void versus_draw(u32 *pixels)` | [616–639](../../../ports/runtime/frontend.c#L616-L639) | `versus_start`, `port_ui_text`, `versus_count`, `Text_Get`, `snprintf` |
| `int port_front_draw(u32 *pixels)` | [641–725](../../../ports/runtime/frontend.c#L641-L725) | `gallery_draw`, `cm_draw`, `survival_draw`, `sound_draw`, `dc_draw`, `shop_draw`, `war_draw`, `history_draw`, `display_draw`, `campaign_difficulty_draw`, `campaign_slots_draw`, `design_draw`, `campaign_draw`, `port_boot_sequence_active`, `port_boot_sequence_step`, `port_task_fault`, `port_boot_sequence_error`, `title_entry_begin` |
| `static int versus_pointer_index(int x,int y)` | [727–738](../../../ports/runtime/frontend.c#L727-L738) | `versus_start`, `versus_count` |
| `int port_front_click(int x,int y)` | [740–791](../../../ports/runtime/frontend.c#L740-L791) | `gallery_click`, `cm_click`, `survival_click`, `sound_click`, `dc_click`, `shop_click`, `war_click`, `history_click`, `display_click`, `campaign_difficulty_click`, `campaign_slots_click`, `design_front_action`, `design_click`, `campaign_click`, `build_page`, `port_boot_sequence_active`, `port_boot_sequence_input`, `title_entry_active` |
| `int port_front_pointer(const PortPointerEvent *event)` | [793–828](../../../ports/runtime/frontend.c#L793-L828) | `gallery_pointer`, `versus_pointer_index`, `port_front_click`, `design_stroke`, `versus_pick` |
| `int port_front_draw_top(u32 *pixels)` | [831–872](../../../ports/runtime/frontend.c#L831-L872) | `port_boot_sequence_active`, `port_boot_sequence_draw`, `gallery_draw`, `cm_draw`, `survival_draw`, `sound_draw`, `dc_draw`, `shop_draw`, `war_draw`, `history_draw`, `display_draw`, `campaign_difficulty_draw`, `campaign_slots_draw`, `design_draw`, `campaign_draw`, `title_draw`, `setup_draw`, `map_selector_top` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static VersusMap versus_maps[PORT_VERSUS_CATALOG_COUNT]` | [44](../../../ports/runtime/frontend.c#L44) | `static VersusMap versus_maps[PORT_VERSUS_CATALOG_COUNT];` |
| `static unsigned versus_visible_count` | [45](../../../ports/runtime/frontend.c#L45) | `static unsigned versus_visible_count;` |
| `static int versus_ds` | [46](../../../ports/runtime/frontend.c#L46) | `static int versus_ds,setup_blocked;` |
| `static unsigned ds_first_map` | [47](../../../ports/runtime/frontend.c#L47) | `static unsigned ds_first_map,ds_first_choice;` |
| `static unsigned versus_choice` | [48](../../../ports/runtime/frontend.c#L48) | `static unsigned versus_choice,versus_playlist,versus_saved[6];` |
| `static MainMenuPage page` | [73](../../../ports/runtime/frontend.c#L73) | `static MainMenuPage page;` |
| `static MainMenuPage *page_pointer` | [74](../../../ports/runtime/frontend.c#L74) | `static MainMenuPage *page_pointer=&page;` |
| `MainMenuPage **data_0229c71c` | [75](../../../ports/runtime/frontend.c#L75) | `MainMenuPage **data_0229c71c=&page_pointer;` |
| `SaveGameFlagsMid gGameFlagsMid` | [76](../../../ports/runtime/frontend.c#L76) | `SaveGameFlagsMid gGameFlagsMid;` |
| `u8 gGameFlagsHigh[8]` | [77](../../../ports/runtime/frontend.c#L77) | `u8 gGameFlagsHigh[8];` |
| `Unk_0229e148 data_0229e148` | [78](../../../ports/runtime/frontend.c#L78) | `Unk_0229e148 data_0229e148;` |
| `static int screen` | [79](../../../ports/runtime/frontend.c#L79) | `static int screen,loaded,draw_failed,block_confirm,launch_pending;` |
| `static unsigned campaign_phase` | [80](../../../ports/runtime/frontend.c#L80) | `static unsigned campaign_phase,campaign_mission;` |
| `static int hard_shop` | [83](../../../ports/runtime/frontend.c#L83) | `static int hard_shop;` |
| `static unsigned frame` | [84](../../../ports/runtime/frontend.c#L84) | `static unsigned frame,notice_page,wallpaper_origin,opening;` |
| `static int intro_translate` | [85](../../../ports/runtime/frontend.c#L85) | `static int intro_translate,intro_scale=4096;` |
| `static unsigned band_scroll` | [86](../../../ports/runtime/frontend.c#L86) | `static unsigned band_scroll,band_timer,band_step,band_picture;` |
| `static u8 band_tiles[2048]` | [87](../../../ports/runtime/frontend.c#L87) | `static u8 band_tiles[2048];` |
| `static int intro_enabled` | [89](../../../ports/runtime/frontend.c#L89) | `static int intro_enabled,boot_presented;` |
| `static unsigned intro_steps` | [90](../../../ports/runtime/frontend.c#L90) | `static unsigned intro_steps=1;` |
| `static int title_entry_engaged` | [94](../../../ports/runtime/frontend.c#L94) | `static int title_entry_engaged,title_entry_skipped;` |
| `static unsigned title_entry_age` | [95](../../../ports/runtime/frontend.c#L95) | `static unsigned title_entry_age;` |
| `static int dual_layout` | [102](../../../ports/runtime/frontend.c#L102) | `static int dual_layout;` |
| `static int setup_enabled` | [116](../../../ports/runtime/frontend.c#L116) | `static int setup_enabled=1;` |
| `static unsigned setup_co[4]` | [117](../../../ports/runtime/frontend.c#L117) | `static unsigned setup_co[4]={CO_JAKE,CO_SASHA,CO_JAVIER,CO_GRIMM},setup_partner[4]={CO_RACHEL,CO_COLIN,CO_EAGLE,CO_SENSEI},setup_cpu[4]={0,1,1,1},setup_te…` |
| `static u32 help_id` | [155](../../../ports/runtime/frontend.c#L155) | `static u32 help_id;` |
| `static u8 cursors[14]` | [156](../../../ports/runtime/frontend.c#L156) | `static u8 cursors[14];` |
| `static const char *notice_title` | [157](../../../ports/runtime/frontend.c#L157) | `static const char *notice_title;` |
| `static u32 title_background[256*192]` | [158](../../../ports/runtime/frontend.c#L158) | `static u32 title_background[256*192],wall[256*192],scratch[256*192];` |
| `static u8 labels[0x1a300]` | [159](../../../ports/runtime/frontend.c#L159) | `static u8 labels[0x1a300],palettes[19*32],menu_resource[1116];` |
| `static u8 logo[32768]` | [160](../../../ports/runtime/frontend.c#L160) | `static u8 logo[32768],logo_palette[512],prompt_tiles[8192],prompt_map[2048],prompt_palette[32],copyright_tiles[2048],copyright_palette[32];` |
| `static u32 *draw_pixels` | [161](../../../ports/runtime/frontend.c#L161) | `static u32 *draw_pixels;` |
| `static FrontBg title_layers[4]` | [212](../../../ports/runtime/frontend.c#L212) | `static FrontBg title_layers[4],wall_layers[3];` |
| `static unsigned wallpaper_selection` | [213](../../../ports/runtime/frontend.c#L213) | `static unsigned wallpaper_selection,wallpaper_phase_offset;` |
| `static u8 tp_icons[4096]` | [215](../../../ports/runtime/frontend.c#L215) | `static u8 tp_icons[4096],tp_icons2[2048],ui_palette[32];` |
| `static u8 mode_letters[7168]` | [216](../../../ports/runtime/frontend.c#L216) | `static u8 mode_letters[7168],mode_ends[4096],mode_palettes[64],medal_tiles[128],medal_panel[2048],medal_palettes[64];` |
| `static u32 wrap_pixels[256*192]` | [223](../../../ports/runtime/frontend.c#L223) | `static u32 wrap_pixels[256*192];` |
| `static u8 common_controls[2560]` | [234](../../../ports/runtime/frontend.c#L234) | `static u8 common_controls[2560];` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `versus_mode` ([52–59](../../../ports/runtime/frontend.c#L52-L59)): `const VersusMap *m` ([55](../../../ports/runtime/frontend.c#L55))
- `versus_start` ([60](../../../ports/runtime/frontend.c#L60)): `unsigned i` ([60](../../../ports/runtime/frontend.c#L60))
- `versus_count` ([61](../../../ports/runtime/frontend.c#L61)): `unsigned i` ([61](../../../ports/runtime/frontend.c#L61))
- `versus_page` ([109–114](../../../ports/runtime/frontend.c#L109-L114)): `unsigned size` ([110](../../../ports/runtime/frontend.c#L110)); `unsigned page` ([111](../../../ports/runtime/frontend.c#L111))
- `versus_input` ([128–154](../../../ports/runtime/frontend.c#L128-L154)): `unsigned start` ([129](../../../ports/runtime/frontend.c#L129)); `unsigned base` ([135](../../../ports/runtime/frontend.c#L135))
- `read_file` ([179–188](../../../ports/runtime/frontend.c#L179-L188)): `const char *root` ([180](../../../ports/runtime/frontend.c#L180)); `char path[1024]` ([180](../../../ports/runtime/frontend.c#L180)); `FILE *file` ([180](../../../ports/runtime/frontend.c#L180)); `long length` ([180](../../../ports/runtime/frontend.c#L180))
- `load` ([189–199](../../../ports/runtime/frontend.c#L189-L199)): `u8 *data` ([190](../../../ports/runtime/frontend.c#L190)); `size_t size` ([190](../../../ports/runtime/frontend.c#L190)); `int result` ([190](../../../ports/runtime/frontend.c#L190))
- `colour` ([200–203](../../../ports/runtime/frontend.c#L200-L203)): `unsigned v` ([201](../../../ports/runtime/frontend.c#L201))
- `load_bg` ([204–210](../../../ports/runtime/frontend.c#L204-L210)): `u8 *tiles` ([205](../../../ports/runtime/frontend.c#L205)); `int result` ([205](../../../ports/runtime/frontend.c#L205))
- `title_bg_draw` ([225–231](../../../ports/runtime/frontend.c#L225-L231)): `unsigned y` ([226](../../../ports/runtime/frontend.c#L226))
- `extra_resources` ([236–267](../../../ports/runtime/frontend.c#L236-L267)): `u8 *data` ([237](../../../ports/runtime/frontend.c#L237)); `size_t size` ([237](../../../ports/runtime/frontend.c#L237)); `unsigned i` ([246](../../../ports/runtime/frontend.c#L246)); `const unsigned offsets[2][2]` ([246](../../../ports/runtime/frontend.c#L246)); `FrontBg *b` ([247](../../../ports/runtime/frontend.c#L247))
- `sprite` ([269–275](../../../ports/runtime/frontend.c#L269-L275)): `unsigned dx` ([270](../../../ports/runtime/frontend.c#L270)); `int px` ([271](../../../ports/runtime/frontend.c#L271)); `unsigned at` ([271](../../../ports/runtime/frontend.c#L271)); `unsigned ink` ([272](../../../ports/runtime/frontend.c#L272))
- `setup_frame` ([277–286](../../../ports/runtime/frontend.c#L277-L286)): `const u8 *palette` ([279](../../../ports/runtime/frontend.c#L279)); `const u8 *tiles` ([281](../../../ports/runtime/frontend.c#L281))
- `corner` ([289–292](../../../ports/runtime/frontend.c#L289-L292)): `unsigned part` ([290](../../../ports/runtime/frontend.c#L290))
- `wallpaper` ([294–303](../../../ports/runtime/frontend.c#L294-L303)): `unsigned age` ([295](../../../ports/runtime/frontend.c#L295)); `unsigned i` ([296](../../../ports/runtime/frontend.c#L296)); `unsigned scroll` ([297](../../../ports/runtime/frontend.c#L297)); `u32 a` ([299](../../../ports/runtime/frontend.c#L299)); `unsigned r` ([299](../../../ports/runtime/frontend.c#L299))
- `mode_heading` ([304–313](../../../ports/runtime/frontend.c#L304-L313)): `const char *text` ([305](../../../ports/runtime/frontend.c#L305)); `unsigned i` ([305](../../../ports/runtime/frontend.c#L305)); `int x` ([305](../../../ports/runtime/frontend.c#L305)); `unsigned ch` ([306](../../../ports/runtime/frontend.c#L306)); `unsigned ch` ([309](../../../ports/runtime/frontend.c#L309))
- `title_prompt_draw` ([330–337](../../../ports/runtime/frontend.c#L330-L337)): `int x` ([331](../../../ports/runtime/frontend.c#L331)); `int py` ([333](../../../ports/runtime/frontend.c#L333))
- `title_draw` ([338–355](../../../ports/runtime/frontend.c#L338-L355)): `unsigned i` ([339](../../../ports/runtime/frontend.c#L339)); `u32 a` ([342](../../../ports/runtime/frontend.c#L342)); `unsigned wa` ([342](../../../ports/runtime/frontend.c#L342))
- `menu_palette_tick` ([359–366](../../../ports/runtime/frontend.c#L359-L366)): `unsigned colour_offset` ([362](../../../ports/runtime/frontend.c#L362))
- `MainMenu_StartPageFlip` ([412–417](../../../ports/runtime/frontend.c#L412-L417)): `unsigned current` ([413](../../../ports/runtime/frontend.c#L413))
- `mode_name` ([418](../../../ports/runtime/frontend.c#L418)): `static const char *names[]` ([418](../../../ports/runtime/frontend.c#L418))
- `confirm` ([419–455](../../../ports/runtime/frontend.c#L419-L455)): `unsigned p` ([420](../../../ports/runtime/frontend.c#L420)); `int mode` ([425](../../../ports/runtime/frontend.c#L425)); `unsigned saved` ([426](../../../ports/runtime/frontend.c#L426)); `static const unsigned modes[]` ([441](../../../ports/runtime/frontend.c#L441)); `static const unsigned first[]` ([451](../../../ports/runtime/frontend.c#L451)); `static const char *names[]` ([452](../../../ports/runtime/frontend.c#L452))
- `cancel` ([456–463](../../../ports/runtime/frontend.c#L456-L463)): `unsigned p` ([457](../../../ports/runtime/frontend.c#L457))
- `bind_buttons` ([464–471](../../../ports/runtime/frontend.c#L464-L471)): `unsigned i` ([465](../../../ports/runtime/frontend.c#L465))
- `port_front_init` ([475–516](../../../ports/runtime/frontend.c#L475-L516)): `u8 *packed` ([477](../../../ports/runtime/frontend.c#L477)); `size_t size` ([477](../../../ports/runtime/frontend.c#L477)); `unsigned i` ([477](../../../ports/runtime/frontend.c#L477)); `int y` ([485](../../../ports/runtime/frontend.c#L485)); `unsigned x` ([485](../../../ports/runtime/frontend.c#L485)); `unsigned r` ([488](../../../ports/runtime/frontend.c#L488)); `u32 cloud` ([489](../../../ports/runtime/frontend.c#L489)); `u8 tiles[8192]` ([506](../../../ports/runtime/frontend.c#L506))
- `port_front_input` ([539–574](../../../ports/runtime/frontend.c#L539-L574)): `unsigned previous` ([540](../../../ports/runtime/frontend.c#L540)); `int launch` ([546](../../../ports/runtime/frontend.c#L546)); `int launch` ([550](../../../ports/runtime/frontend.c#L550)); `int action` ([557](../../../ports/runtime/frontend.c#L557)); `int launch` ([573](../../../ports/runtime/frontend.c#L573))
- `Gx_DrawTexturedQuadFormat` ([577–597](../../../ports/runtime/frontend.c#L577-L597)): `unsigned w` ([578](../../../ports/runtime/frontend.c#L578)); `int top` ([578](../../../ports/runtime/frontend.c#L578)); `int px` ([586](../../../ports/runtime/frontend.c#L586)); `unsigned sx` ([588](../../../ports/runtime/frontend.c#L588)); `int phase` ([590](../../../ports/runtime/frontend.c#L590))
- `text_center` ([598–602](../../../ports/runtime/frontend.c#L598-L602)): `unsigned width` ([599](../../../ports/runtime/frontend.c#L599)); `extern u8 Ov000_gGlyphWidths[]` ([599](../../../ports/runtime/frontend.c#L599))
- `help_at` ([603–615](../../../ports/runtime/frontend.c#L603-L615)): `const u8 *p` ([604](../../../ports/runtime/frontend.c#L604)); `char line[64]` ([604](../../../ports/runtime/frontend.c#L604)); `unsigned used` ([604](../../../ports/runtime/frontend.c#L604)); `extern u8 Ov000_gGlyphWidths[]` ([604](../../../ports/runtime/frontend.c#L604)); `unsigned guard` ([605](../../../ports/runtime/frontend.c#L605)); `unsigned ch` ([607](../../../ports/runtime/frontend.c#L607))
- `versus_draw` ([616–639](../../../ports/runtime/frontend.c#L616-L639)): `const VersusMap *m` ([617](../../../ports/runtime/frontend.c#L617)); `unsigned x` ([617](../../../ports/runtime/frontend.c#L617)); `char text[48]` ([617](../../../ports/runtime/frontend.c#L617)); `unsigned at` ([621](../../../ports/runtime/frontend.c#L621)); `int top` ([621](../../../ports/runtime/frontend.c#L621)); `unsigned t` ([625](../../../ports/runtime/frontend.c#L625)); `unsigned size` ([626](../../../ports/runtime/frontend.c#L626)); `unsigned ox` ([627](../../../ports/runtime/frontend.c#L627)); `unsigned tile` ([628](../../../ports/runtime/frontend.c#L628)); `u32 ink` ([629](../../../ports/runtime/frontend.c#L629))
- `port_front_draw` ([641–725](../../../ports/runtime/frontend.c#L641-L725)): `unsigned i` ([642](../../../ports/runtime/frontend.c#L642)); `unsigned steps` ([658](../../../ports/runtime/frontend.c#L658)); `unsigned piece` ([682](../../../ports/runtime/frontend.c#L682)); `int row` ([704](../../../ports/runtime/frontend.c#L704)); `int state` ([710](../../../ports/runtime/frontend.c#L710)); `char balance[32]` ([712](../../../ports/runtime/frontend.c#L712))
- `versus_pointer_index` ([727–738](../../../ports/runtime/frontend.c#L727-L738)): `unsigned index` ([729](../../../ports/runtime/frontend.c#L729))
- `port_front_click` ([740–791](../../../ports/runtime/frontend.c#L740-L791)): `int launch` ([743](../../../ports/runtime/frontend.c#L743)); `int launch` ([747](../../../ports/runtime/frontend.c#L747)); `int action` ([753](../../../ports/runtime/frontend.c#L753)); `unsigned row` ([754](../../../ports/runtime/frontend.c#L754)); `int index` ([766](../../../ports/runtime/frontend.c#L766)); `int top` ([786](../../../ports/runtime/frontend.c#L786)); `int height` ([787](../../../ports/runtime/frontend.c#L787)); `MenuButton *b` ([788](../../../ports/runtime/frontend.c#L788)); `int launch` ([788](../../../ports/runtime/frontend.c#L788))
- `port_front_pointer` ([793–828](../../../ports/runtime/frontend.c#L793-L828)): `static int list_press` ([795](../../../ports/runtime/frontend.c#L795)); `int x` ([796](../../../ports/runtime/frontend.c#L796)); `int index` ([801](../../../ports/runtime/frontend.c#L801)); `int index` ([818](../../../ports/runtime/frontend.c#L818))
- `port_front_draw_top` ([831–872](../../../ports/runtime/frontend.c#L831-L872)): `unsigned x` ([833](../../../ports/runtime/frontend.c#L833)); `const VersusMap *m` ([854](../../../ports/runtime/frontend.c#L854)); `unsigned size` ([854](../../../ports/runtime/frontend.c#L854)); `unsigned tile` ([860](../../../ports/runtime/frontend.c#L860)); `u32 ink` ([861](../../../ports/runtime/frontend.c#L861))
