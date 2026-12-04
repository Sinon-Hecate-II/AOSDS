# `ports/runtime/co_info_view.inc.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/co_info_view.inc.c) · 191 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static unsigned info_player(void)` | [14](../../../ports/runtime/co_info_view.inc.c#L14) | — |
| `static unsigned info_slot(void)` | [15](../../../ports/runtime/co_info_view.inc.c#L15) | — |
| `static unsigned info_id(void)` | [16](../../../ports/runtime/co_info_view.inc.c#L16) | `info_player`, `info_slot` |
| `static unsigned info_army(void)` | [17](../../../ports/runtime/co_info_view.inc.c#L17) | `info_player` |
| `static int preview_has_skill(unsigned skill)` | [18](../../../ports/runtime/co_info_view.inc.c#L18) | — |
| `static void co_info_select(int direction)` | [19–22](../../../ports/runtime/co_info_view.inc.c#L19-L22) | `info_id`, `port_unit_audio_effect` |
| `static void co_piece(u32 *pixels,const u8 *tiles,unsigned length,const u8 *pal,const u8 *oam,int x,int y,int flip)` | [23–35](../../../ports/runtime/co_info_view.inc.c#L23-L35) | `unit_colour` |
| `static void co_text(u32 *pixels,int x,int y,const char *s)` | [36–42](../../../ports/runtime/co_info_view.inc.c#L36-L42) | `Font_DrawGlyph`, `unit_colour` |
| `static void co_block(u32 *pixels,const char *text,int x,int y,unsigned width,int bottom)` | [43–58](../../../ports/runtime/co_info_view.inc.c#L43-L58) | `co_text` |
| `static void co_number(u32 *p,unsigned value,int x,int y,unsigned first)` | [59](../../../ports/runtime/co_info_view.inc.c#L59) | `snprintf`, `intel_icon` |
| `static void co_unit_icon(u32 *p,unsigned owner,unsigned type,int x,int y)` | [60–68](../../../ports/runtime/co_info_view.inc.c#L60-L68) | `UnitIcons_GetTiles`, `Player_GetUnitIconTile`, `unit_colour` |
| `static void co_info_lower(u32 *pixels)` | [69–115](../../../ports/runtime/co_info_view.inc.c#L69-L115) | `info_id`, `MainLoop_GetFrameCount`, `Co_GetSavedPictureVariant`, `Co_GetSavedPaletteVariant`, `popup_load`, `port_front_battle_background`, `port_text_bg`, `popup_sprite`, `intel_icon`, `co_piece`, `info_player`, `info_slot`, `co_number`, `co_block`, `Text_Get`, `co_text`, `Skills_AreDisabled`, `preview_has_skill` |
| `int port_menu_draw_upper(u32 *pixels)` | [116–141](../../../ports/runtime/co_info_view.inc.c#L116-L141) | `MainLoop_GetFrameCount`, `Co_GetSavedPictureVariant`, `Co_GetSavedPaletteVariant`, `Co_GetTagStars`, `ExperienceToRank`, `File_UnpackTo`, `factory_upper`, `port_front_battle_rules`, `port_task_fault`, `info_id`, `info_army`, `port_front_battle_background`, `memcpy`, `port_text_bg`, `co_piece`, `intel_icon`, `co_number`, `snprintf` |
| `int port_menu_co_preview_draw(u32 *pixels,int top,unsigned co,unsigned page,unsigned slot,unsigned count,const u8 *cos,const u8 *armies)` | [142–149](../../../ports/runtime/co_info_view.inc.c#L142-L149) | `memcpy`, `port_skill_read_for`, `port_menu_draw_upper`, `co_info_lower` |
| `static void options_help(u32 *pixels)` | [150–160](../../../ports/runtime/co_info_view.inc.c#L150-L160) | `menu_help_draw` |
| `int port_menu_field_input(unsigned pressed)` | [161–184](../../../ports/runtime/co_info_view.inc.c#L161-L184) | `PortRetailAi_CaptureViewPending`, `MAP_TILE_INDEX`, `PortTile_DeleteStart`, `Unit_Remove`, `Map_RebuildUnitTiles`, `port_match_check` |
| `const u8 *port_co_small_face(unsigned co)` | [186–191](../../../ports/runtime/co_info_view.inc.c#L186-L191) | `Co_GetSavedPictureVariant` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static unsigned preview_co` | [7](../../../ports/runtime/co_info_view.inc.c#L7) | `static unsigned preview_co,preview_army,preview_slot,preview_count;` |
| `static u8 preview_cos[8]` | [8](../../../ports/runtime/co_info_view.inc.c#L8) | `static u8 preview_cos[8],preview_armies[4];` |
| `static ForceRankSet preview_skills` | [9](../../../ports/runtime/co_info_view.inc.c#L9) | `static ForceRankSet preview_skills;` |
| `static u8 co_body[16384]` | [11](../../../ports/runtime/co_info_view.inc.c#L11) | `static u8 co_body[16384];` |
| `static unsigned co_body_key` | [12](../../../ports/runtime/co_info_view.inc.c#L12) | `static unsigned co_body_key,co_body_size;` |
| `static u32 co_layer[256*192]` | [13](../../../ports/runtime/co_info_view.inc.c#L13) | `static u32 co_layer[256*192];` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `info_id` ([16](../../../ports/runtime/co_info_view.inc.c#L16)): `Player *p` ([16](../../../ports/runtime/co_info_view.inc.c#L16))
- `co_info_select` ([19–22](../../../ports/runtime/co_info_view.inc.c#L19-L22)): `unsigned i` ([20](../../../ports/runtime/co_info_view.inc.c#L20))
- `co_piece` ([23–35](../../../ports/runtime/co_info_view.inc.c#L23-L35)): `static const u8 widths[3][4]` ([24](../../../ports/runtime/co_info_view.inc.c#L24)); `unsigned i` ([25](../../../ports/runtime/co_info_view.inc.c#L25)); `unsigned a` ([26](../../../ports/runtime/co_info_view.inc.c#L26)); `int ox` ([26](../../../ports/runtime/co_info_view.inc.c#L26)); `unsigned sx` ([31](../../../ports/runtime/co_info_view.inc.c#L31)); `int px` ([31](../../../ports/runtime/co_info_view.inc.c#L31)); `unsigned ink` ([32](../../../ports/runtime/co_info_view.inc.c#L32))
- `co_text` ([36–42](../../../ports/runtime/co_info_view.inc.c#L36-L42)): `u16 glyph[64]` ([37](../../../ports/runtime/co_info_view.inc.c#L37)); `unsigned ch` ([37](../../../ports/runtime/co_info_view.inc.c#L37)); `int gx` ([37](../../../ports/runtime/co_info_view.inc.c#L37)); `unsigned ink` ([38](../../../ports/runtime/co_info_view.inc.c#L38)); `int px` ([38](../../../ports/runtime/co_info_view.inc.c#L38))
- `co_block` ([43–58](../../../ports/runtime/co_info_view.inc.c#L43-L58)): `extern u8 Ov000_gGlyphWidths[]` ([44](../../../ports/runtime/co_info_view.inc.c#L44)); `char line[128]` ([44](../../../ports/runtime/co_info_view.inc.c#L44)); `unsigned n` ([44](../../../ports/runtime/co_info_view.inc.c#L44)); `unsigned ch` ([45](../../../ports/runtime/co_info_view.inc.c#L45)); `unsigned j` ([50](../../../ports/runtime/co_info_view.inc.c#L50))
- `co_number` ([59](../../../ports/runtime/co_info_view.inc.c#L59)): `char s[12]` ([59](../../../ports/runtime/co_info_view.inc.c#L59)); `unsigned i` ([59](../../../ports/runtime/co_info_view.inc.c#L59))
- `co_unit_icon` ([60–68](../../../ports/runtime/co_info_view.inc.c#L60-L68)): `extern u16 gArmyPalettes[][16]` ([61](../../../ports/runtime/co_info_view.inc.c#L61)); `unsigned dx` ([61](../../../ports/runtime/co_info_view.inc.c#L61)); `extern u16 data_ov000_022f5d88[][27]` ([62](../../../ports/runtime/co_info_view.inc.c#L62)); `unsigned sx` ([64](../../../ports/runtime/co_info_view.inc.c#L64)); `int px` ([64](../../../ports/runtime/co_info_view.inc.c#L64))
- `co_info_lower` ([69–115](../../../ports/runtime/co_info_view.inc.c#L69-L115)): `unsigned i` ([70](../../../ports/runtime/co_info_view.inc.c#L70)); `extern u8 port_co_mood_palettes[CO_COUNT][8][32]` ([71](../../../ports/runtime/co_info_view.inc.c#L71)); `u8 map[2048]` ([75](../../../ports/runtime/co_info_view.inc.c#L75)); `u32 a` ([77](../../../ports/runtime/co_info_view.inc.c#L77)); `unsigned t` ([80](../../../ports/runtime/co_info_view.inc.c#L80)); `unsigned c` ([81](../../../ports/runtime/co_info_view.inc.c#L81)); `unsigned army` ([81](../../../ports/runtime/co_info_view.inc.c#L81)); `unsigned palette` ([84](../../../ports/runtime/co_info_view.inc.c#L84)); `unsigned c` ([85](../../../ports/runtime/co_info_view.inc.c#L85)); `int x` ([85](../../../ports/runtime/co_info_view.inc.c#L85)); `unsigned skill` ([88](../../../ports/runtime/co_info_view.inc.c#L88)); `unsigned t` ([91](../../../ports/runtime/co_info_view.inc.c#L91)); `int y` ([91](../../../ports/runtime/co_info_view.inc.c#L91)); `unsigned power` ([95](../../../ports/runtime/co_info_view.inc.c#L95)); `int y` ([95](../../../ports/runtime/co_info_view.inc.c#L95)); `unsigned type` ([98](../../../ports/runtime/co_info_view.inc.c#L98)); `int x` ([98](../../../ports/runtime/co_info_view.inc.c#L98)); `int move` ([101](../../../ports/runtime/co_info_view.inc.c#L101)); +3 more candidates in source
- `port_menu_draw_upper` ([116–141](../../../ports/runtime/co_info_view.inc.c#L116-L141)): `unsigned i` ([117](../../../ports/runtime/co_info_view.inc.c#L117)); `u8 map[2048]` ([117](../../../ports/runtime/co_info_view.inc.c#L117)); `extern u8 port_co_mood_palettes[CO_COUNT][8][32]` ([118](../../../ports/runtime/co_info_view.inc.c#L118)); `const u8 *block` ([129](../../../ports/runtime/co_info_view.inc.c#L129)); `unsigned x` ([129](../../../ports/runtime/co_info_view.inc.c#L129)); `int y` ([129](../../../ports/runtime/co_info_view.inc.c#L129)); `unsigned target` ([130](../../../ports/runtime/co_info_view.inc.c#L130)); `int stars` ([135](../../../ports/runtime/co_info_view.inc.c#L135)); `unsigned exp` ([137](../../../ports/runtime/co_info_view.inc.c#L137)); `Player *shown` ([138](../../../ports/runtime/co_info_view.inc.c#L138)); `unsigned id` ([138](../../../ports/runtime/co_info_view.inc.c#L138)); `unsigned key` ([139](../../../ports/runtime/co_info_view.inc.c#L139)); `char path[64]` ([139](../../../ports/runtime/co_info_view.inc.c#L139))
- `port_menu_co_preview_draw` ([142–149](../../../ports/runtime/co_info_view.inc.c#L142-L149)): `unsigned old_page` ([144](../../../ports/runtime/co_info_view.inc.c#L144)); `int result` ([147](../../../ports/runtime/co_info_view.inc.c#L147))
- `options_help` ([150–160](../../../ports/runtime/co_info_view.inc.c#L150-L160)): `static const u32 visual[]` ([152](../../../ports/runtime/co_info_view.inc.c#L152)); `unsigned action` ([153](../../../ports/runtime/co_info_view.inc.c#L153)); `const u32 help[]` ([154](../../../ports/runtime/co_info_view.inc.c#L154)); `u32 ref` ([156](../../../ports/runtime/co_info_view.inc.c#L156))
- `port_menu_field_input` ([161–184](../../../ports/runtime/co_info_view.inc.c#L161-L184)): `unsigned slot` ([162](../../../ports/runtime/co_info_view.inc.c#L162))
- `port_co_small_face` ([186–191](../../../ports/runtime/co_info_view.inc.c#L186-L191)): `unsigned variant` ([189](../../../ports/runtime/co_info_view.inc.c#L189))
