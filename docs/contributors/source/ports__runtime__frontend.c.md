# `ports/runtime/frontend.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/frontend.c) · 874 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static void versus_mode(int ds)` | [67–74](../../../ports/runtime/frontend.c#L67-L74) | `memset` |
| `static unsigned versus_start(void)` | [75](../../../ports/runtime/frontend.c#L75) | — |
| `static unsigned versus_count(void)` | [76](../../../ports/runtime/frontend.c#L76) | — |
| `static unsigned versus_neighbor(unsigned list,int right)` | [77–80](../../../ports/runtime/frontend.c#L77-L80) | — |
| `static void versus_cycle(int right)` | [81–86](../../../ports/runtime/frontend.c#L81-L86) | `versus_start`, `versus_neighbor` |
| `int port_front_opening(void)` | [104](../../../ports/runtime/frontend.c#L104) | — |
| `void port_front_intro_steps(unsigned count)` | [109](../../../ports/runtime/frontend.c#L109) | — |
| `void port_front_intro_enable(int enabled)` | [113](../../../ports/runtime/frontend.c#L113) | — |
| `int port_front_intro_active(void)` | [114](../../../ports/runtime/frontend.c#L114) | `port_boot_sequence_active` |
| `int port_front_intro_frame(void)` | [115](../../../ports/runtime/frontend.c#L115) | `port_boot_sequence_active` |
| `u32 port_front_music(void)` | [117](../../../ports/runtime/frontend.c#L117) | `sound_room_music`, `campaign_music`, `port_boot_sequence_active`, `port_boot_sequence_music` |
| `static int menu_row_y(unsigned row)` | [122](../../../ports/runtime/frontend.c#L122) | — |
| `static unsigned map_page_size(void)` | [123](../../../ports/runtime/frontend.c#L123) | — |
| `void port_front_dual(int enabled)` | [124](../../../ports/runtime/frontend.c#L124) | — |
| `static void versus_page(int next)` | [125–131](../../../ports/runtime/frontend.c#L125-L131) | `map_page_size`, `versus_count`, `versus_start` |
| `void port_front_setup_enable(int value)` | [135](../../../ports/runtime/frontend.c#L135) | — |
| `static int setup_open(void)` | [136](../../../ports/runtime/frontend.c#L136) | `setup_validate_teams`, `setup_begin_cos` |
| `static int versus_pick(void)` | [137–140](../../../ports/runtime/frontend.c#L137-L140) | `memset`, `setup_open` |
| `static void versus_back(void)` | [141–144](../../../ports/runtime/frontend.c#L141-L144) | — |
| `static int versus_input(void)` | [145–175](../../../ports/runtime/frontend.c#L145-L175) | `versus_back`, `versus_cycle`, `versus_start`, `versus_count`, `map_page_size`, `versus_page`, `single_map_visible_start`, `versus_pick` |
| `static int read_file(const char *name,u8 **data,size_t *size)` | [200–209](../../../ports/runtime/frontend.c#L200-L209) | `getenv`, `snprintf`, `fopen`, `fseek`, `ftell`, `fclose`, `malloc`, `fread`, `free` |
| `static int load(const char *name,u8 *destination,size_t capacity,int compressed)` | [210–220](../../../ports/runtime/frontend.c#L210-L220) | `read_file`, `port_diagnostic`, `port_lz77`, `memcpy`, `free` |
| `static u32 colour(const u8 *palette,unsigned i)` | [221–224](../../../ports/runtime/frontend.c#L221-L224) | — |
| `static int load_bg(const char *tiles_path,const char *map_path,const char *palette_path,unsigned w,unsigned h,size_t ts,size_t ps,u32 *out)` | [225–231](../../../ports/runtime/frontend.c#L225-L231) | `malloc`, `load`, `port_text_bg`, `free` |
| `static int bg_load(FrontBg *bg,const char *tiles,const char *map,const char *pal,size_t ts,size_t ps,unsigned width)` | [239–242](../../../ports/runtime/frontend.c#L239-L242) | `load` |
| `static int bg_draw(FrontBg *bg,unsigned x,u32 *pixels)` | [243](../../../ports/runtime/frontend.c#L243) | `port_text_bg` |
| `static int title_bg_draw(FrontBg *bg,unsigned scroll,unsigned period,u32 *pixels)` | [246–252](../../../ports/runtime/frontend.c#L246-L252) | `bg_draw`, `memcpy` |
| `static int extra_resources(void)` | [257–288](../../../ports/runtime/frontend.c#L257-L288) | `map_skin_load`, `port_lz77`, `load`, `bg_load`, `read_file`, `free`, `memcpy`, `port_front_wallpaper_load`, `wallpaper_read` |
| `static void sprite(u32 *pixels,int x,int y,unsigned w,unsigned h,const u8 *tiles,const u8 *pal)` | [290–296](../../../ports/runtime/frontend.c#L290-L296) | `colour` |
| `static void setup_frame(u32 *pixels,int x,int y)` | [298–307](../../../ports/runtime/frontend.c#L298-L307) | `port_front_co_frame_tiles`, `sprite` |
| `static void corner(u32 *pixels,int x,int y,int flipx,int flipy)` | [310–313](../../../ports/runtime/frontend.c#L310-L313) | `sprite` |
| `static void back_button(u32 *pixels)` | [314](../../../ports/runtime/frontend.c#L314) | `sprite` |
| `static int wallpaper(u32 *pixels,int upper)` | [315–324](../../../ports/runtime/frontend.c#L315-L324) | `bg_draw`, `colour` |
| `static void mode_heading(u32 *pixels,u32 text_id)` | [325–334](../../../ports/runtime/frontend.c#L325-L334) | `Text_Get`, `sprite` |
| `int port_front_two_maps(void)` | [343](../../../ports/runtime/frontend.c#L343) | — |
| `unsigned port_front_first_map(void)` | [344](../../../ports/runtime/frontend.c#L344) | — |
| `unsigned port_front_second_map(void)` | [345](../../../ports/runtime/frontend.c#L345) | — |
| `unsigned port_front_map_count(void)` | [346](../../../ports/runtime/frontend.c#L346) | — |
| `unsigned port_front_map_id(void)` | [347](../../../ports/runtime/frontend.c#L347) | `port_front_war_map`, `port_survival_current_map` |
| `int port_front_title_entry_active(void)` | [349](../../../ports/runtime/frontend.c#L349) | `title_entry_active` |
| `static int title_prompt_draw(u32 *pixels,int offset)` | [352–359](../../../ports/runtime/frontend.c#L352-L359) | `port_text_bg` |
| `static int title_draw(u32 *pixels,int upper)` | [360–377](../../../ports/runtime/frontend.c#L360-L377) | `title_bg_draw`, `colour`, `title_entry_logo_at`, `sprite`, `title_prompt_draw`, `title_entry_white`, `title_idle_black` |
| `void HelpText_Show(u32 id,int tile)` | [378](../../../ports/runtime/frontend.c#L378) | — |
| `void MainMenu_ShowRecordHelp(int value)` | [379](../../../ports/runtime/frontend.c#L379) | `port_task_fault` |
| `void MainMenu_DrawRankIcon(int x,int y,int value)` | [380](../../../ports/runtime/frontend.c#L380) | `port_task_fault` |
| `static void menu_palette_tick(void)` | [381–388](../../../ports/runtime/frontend.c#L381-L388) | `memcpy` |
| `static void build_page(unsigned number)` | [403–433](../../../ports/runtime/frontend.c#L403-L433) | `MainMenu_BuildPage0`, `MainMenu_BuildPage1`, `MainMenu_BuildPage2`, `MainMenu_BuildPage3`, `MainMenu_BuildPage4`, `MainMenu_BuildPage5`, `MainMenu_BuildPage6`, `MainMenu_BuildPage7`, `MainMenu_BuildPage8`, `MainMenu_BuildPage9`, `MainMenu_BuildPage13`, `port_task_fault`, `campaign_slots_refresh`, `port_battle_save_map_for`, `port_survival_can_resume`, `cm_can_resume`, `bind_buttons` |
| `void MainMenu_StartPageFlip(int next,int slide)` | [434–439](../../../ports/runtime/frontend.c#L434-L439) | — |
| `static const char *mode_name(unsigned p)` | [440](../../../ports/runtime/frontend.c#L440) | — |
| `static void confirm(MenuButton *button)` | [441–477](../../../ports/runtime/frontend.c#L441-L477) | `MainMenu_StartPageFlip`, `port_battle_save_map_for`, `port_battle_save_select`, `build_page`, `GameFlag_IsSet`, `port_retail_save_enabled`, `campaign_difficulty_open`, `campaign_slots_open`, `cm_open`, `port_diagnostic`, `cm_resume`, `cm_manual_open`, `survival_resume_front`, `survival_open`, `war_open`, `history_open`, `shop_open`, `gallery_open` |
| `static void cancel(MenuButton *button)` | [478–485](../../../ports/runtime/frontend.c#L478-L485) | `build_page`, `MainMenu_StartPageFlip`, `title_entry_begin` |
| `static void bind_buttons(void)` | [486–493](../../../ports/runtime/frontend.c#L486-L493) | `memset`, `MenuButton_Select`, `MainMenu_ShowHelpText` |
| `void port_front_resume(void)` | [494–496](../../../ports/runtime/frontend.c#L494-L496) | `build_page`, `port_input_init` |
| `int port_front_init(void)` | [497–538](../../../ports/runtime/frontend.c#L497-L538) | `port_native_ui_load`, `port_native_presentation_load`, `port_versus_catalog_load`, `port_front_close`, `versus_mode`, `extra_resources`, `load_bg`, `memcpy`, `load`, `read_file`, `port_lz77`, `free`, `port_text_bg`, `memset`, `MainMenu_Init`, `build_page`, `port_boot_sequence_begin`, `port_task_fault` |
| `void port_front_close(void)` | [539](../../../ports/runtime/frontend.c#L539) | `port_map_editor_close`, `port_audio_music_fade`, `port_boot_sequence_close`, `memset` |
| `int port_front_screen(void)` | [540](../../../ports/runtime/frontend.c#L540) | — |
| `unsigned port_front_campaign_mission(void)` | [541](../../../ports/runtime/frontend.c#L541) | — |
| `unsigned port_front_campaign_phase(void)` | [542](../../../ports/runtime/frontend.c#L542) | — |
| `unsigned port_front_campaign_text_id(void)` | [543](../../../ports/runtime/frontend.c#L543) | `ending_text_id`, `campaign_current_dialogue` |
| `unsigned port_front_page(void)` | [544](../../../ports/runtime/frontend.c#L544) | — |
| `unsigned port_front_selection(void)` | [545](../../../ports/runtime/frontend.c#L545) | — |
| `static int design_front_action(int action)` | [546–559](../../../ports/runtime/frontend.c#L546-L559) | `port_map_editor_suspend`, `port_map_editor_close`, `build_page` |
| `int port_front_input(u16 held)` | [561–596](../../../ports/runtime/frontend.c#L561-L596) | `port_input_update`, `gallery_keys`, `cm_keys`, `survival_keys`, `sound_keys`, `dc_keys`, `shop_keys`, `war_keys`, `history_keys`, `display_keys`, `campaign_difficulty_keys`, `campaign_slots_keys`, `design_front_action`, `design_input`, `campaign_keys`, `port_audio_music_fade`, `build_page`, `port_boot_sequence_active` |
| `void Gx_DrawTexturedQuadFormat(int x,int y,int z,int size_s,int size_t,int format,u32 address,u32 palette,int flip_x,int flip_y)` | [599–619](../../../ports/runtime/frontend.c#L599-L619) | `port_task_fault`, `colour` |
| `static void text_center(u32 *pixels,int y,const char *text)` | [620–624](../../../ports/runtime/frontend.c#L620-L624) | `port_ui_text` |
| `static void help_at(u32 *pixels,int y)` | [625–637](../../../ports/runtime/frontend.c#L625-L637) | `Text_Get`, `port_ui_text` |
| `int port_front_draw(u32 *pixels)` | [639–723](../../../ports/runtime/frontend.c#L639-L723) | `gallery_draw`, `cm_draw`, `survival_draw`, `sound_draw`, `dc_draw`, `shop_draw`, `war_draw`, `history_draw`, `display_draw`, `campaign_difficulty_draw`, `campaign_slots_draw`, `design_draw`, `campaign_draw`, `port_boot_sequence_active`, `port_boot_sequence_step`, `port_task_fault`, `port_boot_sequence_error`, `title_entry_begin` |
| `static int versus_pointer_index(int x,int y)` | [725–737](../../../ports/runtime/frontend.c#L725-L737) | `versus_start`, `single_map_visible_start`, `versus_count` |
| `int port_front_click(int x,int y)` | [739–798](../../../ports/runtime/frontend.c#L739-L798) | `gallery_click`, `cm_click`, `survival_click`, `sound_click`, `dc_click`, `shop_click`, `war_click`, `history_click`, `display_click`, `campaign_difficulty_click`, `campaign_slots_click`, `design_front_action`, `design_click`, `campaign_click`, `build_page`, `port_boot_sequence_active`, `port_boot_sequence_input`, `title_entry_active` |
| `int port_front_pointer(const PortPointerEvent *event)` | [800–844](../../../ports/runtime/frontend.c#L800-L844) | `gallery_pointer`, `single_map_track_hit`, `single_map_scroll_begin`, `versus_pointer_index`, `port_front_click`, `single_map_scroll_to`, `design_stroke`, `versus_pick` |
| `int port_front_draw_top(u32 *pixels)` | [847–874](../../../ports/runtime/frontend.c#L847-L874) | `port_boot_sequence_active`, `port_boot_sequence_draw`, `gallery_draw`, `cm_draw`, `survival_draw`, `sound_draw`, `dc_draw`, `shop_draw`, `war_draw`, `history_draw`, `display_draw`, `campaign_difficulty_draw`, `campaign_slots_draw`, `design_draw`, `campaign_draw`, `title_draw`, `setup_draw`, `map_selector_top` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static VersusMap versus_maps[PORT_VERSUS_CATALOG_COUNT]` | [44](../../../ports/runtime/frontend.c#L44) | `static VersusMap versus_maps[PORT_VERSUS_CATALOG_COUNT];` |
| `static unsigned versus_visible_count` | [45](../../../ports/runtime/frontend.c#L45) | `static unsigned versus_visible_count;` |
| `static int versus_ds` | [46](../../../ports/runtime/frontend.c#L46) | `static int versus_ds,setup_blocked;` |
| `static unsigned ds_first_map` | [47](../../../ports/runtime/frontend.c#L47) | `static unsigned ds_first_map,ds_first_choice;` |
| `static unsigned versus_choice` | [48](../../../ports/runtime/frontend.c#L48) | `static unsigned versus_choice,versus_playlist,versus_saved[6];` |
| `static unsigned single_map_first` | [62](../../../ports/runtime/frontend.c#L62) | `static unsigned single_map_first;` |
| `static MainMenuPage page` | [89](../../../ports/runtime/frontend.c#L89) | `static MainMenuPage page;` |
| `static MainMenuPage *page_pointer` | [90](../../../ports/runtime/frontend.c#L90) | `static MainMenuPage *page_pointer=&page;` |
| `MainMenuPage **data_0229c71c` | [91](../../../ports/runtime/frontend.c#L91) | `MainMenuPage **data_0229c71c=&page_pointer;` |
| `SaveGameFlagsMid gGameFlagsMid` | [92](../../../ports/runtime/frontend.c#L92) | `SaveGameFlagsMid gGameFlagsMid;` |
| `u8 gGameFlagsHigh[8]` | [93](../../../ports/runtime/frontend.c#L93) | `u8 gGameFlagsHigh[8];` |
| `Unk_0229e148 data_0229e148` | [94](../../../ports/runtime/frontend.c#L94) | `Unk_0229e148 data_0229e148;` |
| `static int screen` | [95](../../../ports/runtime/frontend.c#L95) | `static int screen,loaded,draw_failed,block_confirm,launch_pending;` |
| `static unsigned campaign_phase` | [96](../../../ports/runtime/frontend.c#L96) | `static unsigned campaign_phase,campaign_mission;` |
| `static int hard_shop` | [99](../../../ports/runtime/frontend.c#L99) | `static int hard_shop;` |
| `static unsigned frame` | [100](../../../ports/runtime/frontend.c#L100) | `static unsigned frame,notice_page,wallpaper_origin,opening;` |
| `static int intro_translate` | [101](../../../ports/runtime/frontend.c#L101) | `static int intro_translate,intro_scale=4096;` |
| `static unsigned band_scroll` | [102](../../../ports/runtime/frontend.c#L102) | `static unsigned band_scroll,band_timer,band_step,band_picture;` |
| `static u8 band_tiles[2048]` | [103](../../../ports/runtime/frontend.c#L103) | `static u8 band_tiles[2048];` |
| `static int intro_enabled` | [105](../../../ports/runtime/frontend.c#L105) | `static int intro_enabled,boot_presented;` |
| `static unsigned intro_steps` | [106](../../../ports/runtime/frontend.c#L106) | `static unsigned intro_steps=1;` |
| `static int title_entry_engaged` | [110](../../../ports/runtime/frontend.c#L110) | `static int title_entry_engaged,title_entry_skipped;` |
| `static unsigned title_entry_age` | [111](../../../ports/runtime/frontend.c#L111) | `static unsigned title_entry_age;` |
| `static int dual_layout` | [118](../../../ports/runtime/frontend.c#L118) | `static int dual_layout;` |
| `static int setup_enabled` | [133](../../../ports/runtime/frontend.c#L133) | `static int setup_enabled=1;` |
| `static unsigned setup_co[4]` | [134](../../../ports/runtime/frontend.c#L134) | `static unsigned setup_co[4]={CO_JAKE,CO_SASHA,CO_JAVIER,CO_GRIMM},setup_partner[4]={CO_RACHEL,CO_COLIN,CO_EAGLE,CO_SENSEI},setup_cpu[4]={0,1,1,1},setup_te…` |
| `static u32 help_id` | [176](../../../ports/runtime/frontend.c#L176) | `static u32 help_id;` |
| `static u8 cursors[14]` | [177](../../../ports/runtime/frontend.c#L177) | `static u8 cursors[14];` |
| `static const char *notice_title` | [178](../../../ports/runtime/frontend.c#L178) | `static const char *notice_title;` |
| `static u32 title_background[256*192]` | [179](../../../ports/runtime/frontend.c#L179) | `static u32 title_background[256*192],wall[256*192],scratch[256*192];` |
| `static u8 labels[0x1a300]` | [180](../../../ports/runtime/frontend.c#L180) | `static u8 labels[0x1a300],palettes[19*32],menu_resource[1116];` |
| `static u8 logo[32768]` | [181](../../../ports/runtime/frontend.c#L181) | `static u8 logo[32768],logo_palette[512],prompt_tiles[8192],prompt_map[2048],prompt_palette[32],copyright_tiles[2048],copyright_palette[32];` |
| `static u32 *draw_pixels` | [182](../../../ports/runtime/frontend.c#L182) | `static u32 *draw_pixels;` |
| `static FrontBg title_layers[4]` | [233](../../../ports/runtime/frontend.c#L233) | `static FrontBg title_layers[4],wall_layers[3];` |
| `static unsigned wallpaper_selection` | [234](../../../ports/runtime/frontend.c#L234) | `static unsigned wallpaper_selection,wallpaper_phase_offset;` |
| `static u8 tp_icons[4096]` | [236](../../../ports/runtime/frontend.c#L236) | `static u8 tp_icons[4096],tp_icons2[2048],ui_palette[32];` |
| `static u8 mode_letters[7168]` | [237](../../../ports/runtime/frontend.c#L237) | `static u8 mode_letters[7168],mode_ends[4096],mode_palettes[64],medal_tiles[128],medal_panel[2048],medal_palettes[64];` |
| `static u32 wrap_pixels[256*192]` | [244](../../../ports/runtime/frontend.c#L244) | `static u32 wrap_pixels[256*192];` |
| `static u8 common_controls[2560]` | [255](../../../ports/runtime/frontend.c#L255) | `static u8 common_controls[2560];` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `versus_mode` ([67–74](../../../ports/runtime/frontend.c#L67-L74)): `const VersusMap *m` ([70](../../../ports/runtime/frontend.c#L70))
- `versus_start` ([75](../../../ports/runtime/frontend.c#L75)): `unsigned i` ([75](../../../ports/runtime/frontend.c#L75))
- `versus_count` ([76](../../../ports/runtime/frontend.c#L76)): `unsigned i` ([76](../../../ports/runtime/frontend.c#L76))
- `versus_page` ([125–131](../../../ports/runtime/frontend.c#L125-L131)): `unsigned size` ([126](../../../ports/runtime/frontend.c#L126)); `unsigned page` ([128](../../../ports/runtime/frontend.c#L128))
- `versus_input` ([145–175](../../../ports/runtime/frontend.c#L145-L175)): `unsigned start` ([146](../../../ports/runtime/frontend.c#L146)); `unsigned base` ([153](../../../ports/runtime/frontend.c#L153))
- `read_file` ([200–209](../../../ports/runtime/frontend.c#L200-L209)): `const char *root` ([201](../../../ports/runtime/frontend.c#L201)); `char path[1024]` ([201](../../../ports/runtime/frontend.c#L201)); `FILE *file` ([201](../../../ports/runtime/frontend.c#L201)); `long length` ([201](../../../ports/runtime/frontend.c#L201))
- `load` ([210–220](../../../ports/runtime/frontend.c#L210-L220)): `u8 *data` ([211](../../../ports/runtime/frontend.c#L211)); `size_t size` ([211](../../../ports/runtime/frontend.c#L211)); `int result` ([211](../../../ports/runtime/frontend.c#L211))
- `colour` ([221–224](../../../ports/runtime/frontend.c#L221-L224)): `unsigned v` ([222](../../../ports/runtime/frontend.c#L222))
- `load_bg` ([225–231](../../../ports/runtime/frontend.c#L225-L231)): `u8 *tiles` ([226](../../../ports/runtime/frontend.c#L226)); `int result` ([226](../../../ports/runtime/frontend.c#L226))
- `title_bg_draw` ([246–252](../../../ports/runtime/frontend.c#L246-L252)): `unsigned y` ([247](../../../ports/runtime/frontend.c#L247))
- `extra_resources` ([257–288](../../../ports/runtime/frontend.c#L257-L288)): `u8 *data` ([258](../../../ports/runtime/frontend.c#L258)); `size_t size` ([258](../../../ports/runtime/frontend.c#L258)); `unsigned i` ([267](../../../ports/runtime/frontend.c#L267)); `const unsigned offsets[2][2]` ([267](../../../ports/runtime/frontend.c#L267)); `FrontBg *b` ([268](../../../ports/runtime/frontend.c#L268))
- `sprite` ([290–296](../../../ports/runtime/frontend.c#L290-L296)): `unsigned dx` ([291](../../../ports/runtime/frontend.c#L291)); `int px` ([292](../../../ports/runtime/frontend.c#L292)); `unsigned at` ([292](../../../ports/runtime/frontend.c#L292)); `unsigned ink` ([293](../../../ports/runtime/frontend.c#L293))
- `setup_frame` ([298–307](../../../ports/runtime/frontend.c#L298-L307)): `const u8 *palette` ([300](../../../ports/runtime/frontend.c#L300)); `const u8 *tiles` ([302](../../../ports/runtime/frontend.c#L302))
- `corner` ([310–313](../../../ports/runtime/frontend.c#L310-L313)): `unsigned part` ([311](../../../ports/runtime/frontend.c#L311))
- `wallpaper` ([315–324](../../../ports/runtime/frontend.c#L315-L324)): `unsigned age` ([316](../../../ports/runtime/frontend.c#L316)); `unsigned i` ([317](../../../ports/runtime/frontend.c#L317)); `unsigned scroll` ([318](../../../ports/runtime/frontend.c#L318)); `u32 a` ([320](../../../ports/runtime/frontend.c#L320)); `unsigned r` ([320](../../../ports/runtime/frontend.c#L320))
- `mode_heading` ([325–334](../../../ports/runtime/frontend.c#L325-L334)): `const char *text` ([326](../../../ports/runtime/frontend.c#L326)); `unsigned i` ([326](../../../ports/runtime/frontend.c#L326)); `int x` ([326](../../../ports/runtime/frontend.c#L326)); `unsigned ch` ([327](../../../ports/runtime/frontend.c#L327)); `unsigned ch` ([330](../../../ports/runtime/frontend.c#L330))
- `title_prompt_draw` ([352–359](../../../ports/runtime/frontend.c#L352-L359)): `int x` ([353](../../../ports/runtime/frontend.c#L353)); `int py` ([355](../../../ports/runtime/frontend.c#L355))
- `title_draw` ([360–377](../../../ports/runtime/frontend.c#L360-L377)): `unsigned i` ([361](../../../ports/runtime/frontend.c#L361)); `u32 a` ([364](../../../ports/runtime/frontend.c#L364)); `unsigned wa` ([364](../../../ports/runtime/frontend.c#L364))
- `menu_palette_tick` ([381–388](../../../ports/runtime/frontend.c#L381-L388)): `unsigned colour_offset` ([384](../../../ports/runtime/frontend.c#L384))
- `MainMenu_StartPageFlip` ([434–439](../../../ports/runtime/frontend.c#L434-L439)): `unsigned current` ([435](../../../ports/runtime/frontend.c#L435))
- `mode_name` ([440](../../../ports/runtime/frontend.c#L440)): `static const char *names[]` ([440](../../../ports/runtime/frontend.c#L440))
- `confirm` ([441–477](../../../ports/runtime/frontend.c#L441-L477)): `unsigned p` ([442](../../../ports/runtime/frontend.c#L442)); `int mode` ([447](../../../ports/runtime/frontend.c#L447)); `unsigned saved` ([448](../../../ports/runtime/frontend.c#L448)); `static const unsigned modes[]` ([463](../../../ports/runtime/frontend.c#L463)); `static const unsigned first[]` ([473](../../../ports/runtime/frontend.c#L473)); `static const char *names[]` ([474](../../../ports/runtime/frontend.c#L474))
- `cancel` ([478–485](../../../ports/runtime/frontend.c#L478-L485)): `unsigned p` ([479](../../../ports/runtime/frontend.c#L479))
- `bind_buttons` ([486–493](../../../ports/runtime/frontend.c#L486-L493)): `unsigned i` ([487](../../../ports/runtime/frontend.c#L487))
- `port_front_init` ([497–538](../../../ports/runtime/frontend.c#L497-L538)): `u8 *packed` ([499](../../../ports/runtime/frontend.c#L499)); `size_t size` ([499](../../../ports/runtime/frontend.c#L499)); `unsigned i` ([499](../../../ports/runtime/frontend.c#L499)); `int y` ([507](../../../ports/runtime/frontend.c#L507)); `unsigned x` ([507](../../../ports/runtime/frontend.c#L507)); `unsigned r` ([510](../../../ports/runtime/frontend.c#L510)); `u32 cloud` ([511](../../../ports/runtime/frontend.c#L511)); `u8 tiles[8192]` ([528](../../../ports/runtime/frontend.c#L528))
- `port_front_input` ([561–596](../../../ports/runtime/frontend.c#L561-L596)): `unsigned previous` ([562](../../../ports/runtime/frontend.c#L562)); `int launch` ([568](../../../ports/runtime/frontend.c#L568)); `int launch` ([572](../../../ports/runtime/frontend.c#L572)); `int action` ([579](../../../ports/runtime/frontend.c#L579)); `int launch` ([595](../../../ports/runtime/frontend.c#L595))
- `Gx_DrawTexturedQuadFormat` ([599–619](../../../ports/runtime/frontend.c#L599-L619)): `unsigned w` ([600](../../../ports/runtime/frontend.c#L600)); `int top` ([600](../../../ports/runtime/frontend.c#L600)); `int px` ([608](../../../ports/runtime/frontend.c#L608)); `unsigned sx` ([610](../../../ports/runtime/frontend.c#L610)); `int phase` ([612](../../../ports/runtime/frontend.c#L612))
- `text_center` ([620–624](../../../ports/runtime/frontend.c#L620-L624)): `unsigned width` ([621](../../../ports/runtime/frontend.c#L621)); `extern u8 Ov000_gGlyphWidths[]` ([621](../../../ports/runtime/frontend.c#L621))
- `help_at` ([625–637](../../../ports/runtime/frontend.c#L625-L637)): `const u8 *p` ([626](../../../ports/runtime/frontend.c#L626)); `char line[64]` ([626](../../../ports/runtime/frontend.c#L626)); `unsigned used` ([626](../../../ports/runtime/frontend.c#L626)); `extern u8 Ov000_gGlyphWidths[]` ([626](../../../ports/runtime/frontend.c#L626)); `unsigned guard` ([627](../../../ports/runtime/frontend.c#L627)); `unsigned ch` ([629](../../../ports/runtime/frontend.c#L629))
- `port_front_draw` ([639–723](../../../ports/runtime/frontend.c#L639-L723)): `unsigned i` ([640](../../../ports/runtime/frontend.c#L640)); `unsigned steps` ([656](../../../ports/runtime/frontend.c#L656)); `unsigned piece` ([680](../../../ports/runtime/frontend.c#L680)); `int row` ([702](../../../ports/runtime/frontend.c#L702)); `int state` ([708](../../../ports/runtime/frontend.c#L708)); `char balance[32]` ([710](../../../ports/runtime/frontend.c#L710))
- `versus_pointer_index` ([725–737](../../../ports/runtime/frontend.c#L725-L737)): `unsigned index` ([727](../../../ports/runtime/frontend.c#L727))
- `port_front_click` ([739–798](../../../ports/runtime/frontend.c#L739-L798)): `int launch` ([742](../../../ports/runtime/frontend.c#L742)); `int launch` ([746](../../../ports/runtime/frontend.c#L746)); `int action` ([752](../../../ports/runtime/frontend.c#L752)); `unsigned row` ([753](../../../ports/runtime/frontend.c#L753)); `int index` ([773](../../../ports/runtime/frontend.c#L773)); `int top` ([793](../../../ports/runtime/frontend.c#L793)); `int height` ([794](../../../ports/runtime/frontend.c#L794)); `MenuButton *b` ([795](../../../ports/runtime/frontend.c#L795)); `int launch` ([795](../../../ports/runtime/frontend.c#L795))
- `port_front_pointer` ([800–844](../../../ports/runtime/frontend.c#L800-L844)): `static int list_press` ([802](../../../ports/runtime/frontend.c#L802)); `int x` ([803](../../../ports/runtime/frontend.c#L803)); `int index` ([811](../../../ports/runtime/frontend.c#L811)); `int index` ([834](../../../ports/runtime/frontend.c#L834))
- `port_front_draw_top` ([847–874](../../../ports/runtime/frontend.c#L847-L874)): `unsigned x` ([849](../../../ports/runtime/frontend.c#L849))
