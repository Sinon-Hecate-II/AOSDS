# `ports/runtime/frontend_force_rank.inc.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/frontend_force_rank.inc.c) · 274 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static void force_rank_load_cycle(void)` | [13–22](../../../ports/runtime/frontend_force_rank.inc.c#L13-L22) | `read_file`, `memcpy`, `free` |
| `static void force_rank_slot_cursor(u32 *pixels,int x,int y)` | [23–30](../../../ports/runtime/frontend_force_rank.inc.c#L23-L30) | `memcpy`, `sprite` |
| `static int force_rank_open_for(unsigned co,unsigned set)` | [32–47](../../../ports/runtime/frontend_force_rank.inc.c#L32-L47) | `port_campaign_skill_rank`, `port_campaign_skill_columns`, `force_rank_load_cycle`, `port_skill_read_for` |
| `static int force_rank_open(unsigned co)` | [49–52](../../../ports/runtime/frontend_force_rank.inc.c#L49-L52) | `force_rank_open_for` |
| `static unsigned force_rank_current(void)` | [54–57](../../../ports/runtime/frontend_force_rank.inc.c#L54-L57) | — |
| `static void force_rank_toggle(void)` | [59–75](../../../ports/runtime/frontend_force_rank.inc.c#L59-L75) | `force_rank_current`, `port_campaign_skill_slots`, `port_unit_audio_effect` |
| `static int force_rank_input(u16 pressed, u16 repeat)` | [77–118](../../../ports/runtime/frontend_force_rank.inc.c#L77-L118) | `port_unit_audio_effect`, `port_skill_write_for`, `port_campaign_skill_slots`, `force_rank_toggle`, `memset` |
| `static int force_rank_pointer(int x, int y)` | [120–149](../../../ports/runtime/frontend_force_rank.inc.c#L120-L149) | `force_rank_input`, `port_campaign_skill_slots`, `port_unit_audio_effect`, `force_rank_toggle` |
| `static void force_rank_icon(u32 *pixels, unsigned skill, int x, int y)` | [151–158](../../../ports/runtime/frontend_force_rank.inc.c#L151-L158) | `sprite` |
| `static void force_rank_description(u32 *pixels, const char *text, int x, int y, unsigned width)` | [160–204](../../../ports/runtime/frontend_force_rank.inc.c#L160-L204) | `port_ui_text`, `memcpy` |
| `static const char *force_rank_name(unsigned skill)` | [206–209](../../../ports/runtime/frontend_force_rank.inc.c#L206-L209) | `Text_Get` |
| `static void force_rank_slot_frame(u32 *p,int x,int y)` | [212–215](../../../ports/runtime/frontend_force_rank.inc.c#L212-L215) | `sprite` |
| `static void force_rank_row(u32 *p,unsigned skill,int y,int empty)` | [216–223](../../../ports/runtime/frontend_force_rank.inc.c#L216-L223) | `force_rank_slot_frame`, `force_rank_icon`, `clipped_name`, `force_rank_name`, `force_rank_description`, `Text_Get` |
| `static int force_rank_draw(u32 *pixels, int top)` | [224–274](../../../ports/runtime/frontend_force_rank.inc.c#L224-L274) | `bg_draw`, `colour`, `force_rank_current`, `port_campaign_skill_slots`, `mode_heading`, `extra_co_portrait_at_flip`, `selector_window`, `force_rank_row`, `port_text_bg`, `campaign_cells`, `selector_icon`, `force_rank_slot_frame`, `force_rank_slot_cursor`, `force_rank_icon`, `sprite`, `memchr`, `corner`, `clipped_name` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static ForceRankScreen force_rank` | [6](../../../ports/runtime/frontend_force_rank.inc.c#L6) | `static ForceRankScreen force_rank;` |
| `static int force_rank_save_failed` | [7](../../../ports/runtime/frontend_force_rank.inc.c#L7) | `static int force_rank_save_failed;` |
| `static unsigned force_rank_set` | [8](../../../ports/runtime/frontend_force_rank.inc.c#L8) | `static unsigned force_rank_set,force_rank_origin;` |
| `static u8 force_rank_cycle_colors[32]` | [11](../../../ports/runtime/frontend_force_rank.inc.c#L11) | `static u8 force_rank_cycle_colors[32];` |
| `static int force_rank_cycle_ready` | [12](../../../ports/runtime/frontend_force_rank.inc.c#L12) | `static int force_rank_cycle_ready;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `force_rank_load_cycle` ([13–22](../../../ports/runtime/frontend_force_rank.inc.c#L13-L22)): `u8 *data` ([16](../../../ports/runtime/frontend_force_rank.inc.c#L16)); `size_t size` ([16](../../../ports/runtime/frontend_force_rank.inc.c#L16))
- `force_rank_slot_cursor` ([23–30](../../../ports/runtime/frontend_force_rank.inc.c#L23-L30)): `unsigned offset` ([25](../../../ports/runtime/frontend_force_rank.inc.c#L25)); `u8 palette[32]` ([27](../../../ports/runtime/frontend_force_rank.inc.c#L27))
- `force_rank_open_for` ([32–47](../../../ports/runtime/frontend_force_rank.inc.c#L32-L47)): `unsigned rank` ([34](../../../ports/runtime/frontend_force_rank.inc.c#L34))
- `force_rank_toggle` ([59–75](../../../ports/runtime/frontend_force_rank.inc.c#L59-L75)): `unsigned skill` ([61](../../../ports/runtime/frontend_force_rank.inc.c#L61)); `unsigned count` ([62](../../../ports/runtime/frontend_force_rank.inc.c#L62))
- `force_rank_input` ([77–118](../../../ports/runtime/frontend_force_rank.inc.c#L77-L118)): `unsigned column` ([79](../../../ports/runtime/frontend_force_rank.inc.c#L79)); `unsigned row` ([80](../../../ports/runtime/frontend_force_rank.inc.c#L80)); `unsigned count` ([81](../../../ports/runtime/frontend_force_rank.inc.c#L81)); `unsigned slots` ([105](../../../ports/runtime/frontend_force_rank.inc.c#L105)); `unsigned step` ([107](../../../ports/runtime/frontend_force_rank.inc.c#L107))
- `force_rank_pointer` ([120–149](../../../ports/runtime/frontend_force_rank.inc.c#L120-L149)): `unsigned slot` ([130](../../../ports/runtime/frontend_force_rank.inc.c#L130)); `unsigned column` ([141](../../../ports/runtime/frontend_force_rank.inc.c#L141)); `unsigned row` ([142](../../../ports/runtime/frontend_force_rank.inc.c#L142))
- `force_rank_icon` ([151–158](../../../ports/runtime/frontend_force_rank.inc.c#L151-L158)): `const u8 *tiles` ([153](../../../ports/runtime/frontend_force_rank.inc.c#L153))
- `force_rank_description` ([160–204](../../../ports/runtime/frontend_force_rank.inc.c#L160-L204)): `extern u8 Ov000_gGlyphWidths[]` ([162](../../../ports/runtime/frontend_force_rank.inc.c#L162)); `char line[80]` ([163](../../../ports/runtime/frontend_force_rank.inc.c#L163)); `unsigned length` ([164](../../../ports/runtime/frontend_force_rank.inc.c#L164)); `int end` ([165](../../../ports/runtime/frontend_force_rank.inc.c#L165)); `unsigned chars` ([177](../../../ports/runtime/frontend_force_rank.inc.c#L177)); `unsigned gap` ([185](../../../ports/runtime/frontend_force_rank.inc.c#L185))
- `force_rank_draw` ([224–274](../../../ports/runtime/frontend_force_rank.inc.c#L224-L274)): `unsigned age` ([228](../../../ports/runtime/frontend_force_rank.inc.c#L228)); `FrontBg *base` ([229](../../../ports/runtime/frontend_force_rank.inc.c#L229)); `u32 a` ([231](../../../ports/runtime/frontend_force_rank.inc.c#L231)); `unsigned r` ([231](../../../ports/runtime/frontend_force_rank.inc.c#L231)); `unsigned skill` ([232](../../../ports/runtime/frontend_force_rank.inc.c#L232)); `unsigned co` ([235](../../../ports/runtime/frontend_force_rank.inc.c#L235)); `int x` ([254](../../../ports/runtime/frontend_force_rank.inc.c#L254)); `const ForceRankColumn *skills` ([261](../../../ports/runtime/frontend_force_rank.inc.c#L261)); `int x` ([261](../../../ports/runtime/frontend_force_rank.inc.c#L261)); `unsigned icon` ([262](../../../ports/runtime/frontend_force_rank.inc.c#L262)); `int y` ([264](../../../ports/runtime/frontend_force_rank.inc.c#L264)); `unsigned id` ([264](../../../ports/runtime/frontend_force_rank.inc.c#L264))
