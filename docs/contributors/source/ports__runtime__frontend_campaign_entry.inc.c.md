# `ports/runtime/frontend_campaign_entry.inc.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/frontend_campaign_entry.inc.c) · 79 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static void campaign_entry_begin(void)` | [5](../../../ports/runtime/frontend_campaign_entry.inc.c#L5) | — |
| `static void campaign_entry_tick(void)` | [6–10](../../../ports/runtime/frontend_campaign_entry.inc.c#L6-L10) | — |
| `static u32 entry_mix(u32 a,u32 b,unsigned eva,unsigned evb)` | [11–14](../../../ports/runtime/frontend_campaign_entry.inc.c#L11-L14) | — |
| `static void entry_cells(u32 *p,const u8 *tiles,unsigned size,const u8 *palette,const u8 *cells,unsigned base,int x,int y,unsigned scale_x,unsigned scale_y…` | [15–28](../../../ports/runtime/frontend_campaign_entry.inc.c#L15-L28) | `port_task_fault`, `colour` |
| `static int entry_walls(u32 *p,int top)` | [29–35](../../../ports/runtime/frontend_campaign_entry.inc.c#L29-L35) | `port_text_bg`, `colour` |
| `static void entry_ring(u32 *p,int top)` | [36–41](../../../ports/runtime/frontend_campaign_entry.inc.c#L36-L41) | `Math_Ease`, `BgAffine_FromParams`, `entry_mix`, `colour` |
| `static unsigned entry_digit_width(unsigned d)` | [42](../../../ports/runtime/frontend_campaign_entry.inc.c#L42) | — |
| `static void entry_title(u32 *p,unsigned n)` | [43–53](../../../ports/runtime/frontend_campaign_entry.inc.c#L43-L53) | `Math_Ease`, `campaign_display_number`, `entry_digit_width`, `entry_cells`, `Text_Get` |
| `static int campaign_entry_draw(u32 *p,int top)` | [54–73](../../../ports/runtime/frontend_campaign_entry.inc.c#L54-L73) | `entry_walls`, `entry_ring`, `Math_Ease`, `entry_cells`, `port_text_bg`, `entry_mix`, `entry_title`, `campaign_wipe_draw` |
| `void port_front_draw_dialogue_frame(u32 *p,int window_y)` | [74–77](../../../ports/runtime/frontend_campaign_entry.inc.c#L74-L77) | `map_skin_load`, `colour` |
| `unsigned port_front_campaign_entry_age(void)` | [78](../../../ports/runtime/frontend_campaign_entry.inc.c#L78) | — |
| `unsigned port_front_campaign_wipe(void)` | [79](../../../ports/runtime/frontend_campaign_entry.inc.c#L79) | — |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static unsigned campaign_entry_age` | [3](../../../ports/runtime/frontend_campaign_entry.inc.c#L3) | `static unsigned campaign_entry_age,campaign_entry_wiping;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `entry_mix` ([11–14](../../../ports/runtime/frontend_campaign_entry.inc.c#L11-L14)): `unsigned r` ([12](../../../ports/runtime/frontend_campaign_entry.inc.c#L12))
- `entry_cells` ([15–28](../../../ports/runtime/frontend_campaign_entry.inc.c#L15-L28)): `static const u8 widths[3][4]` ([16](../../../ports/runtime/frontend_campaign_entry.inc.c#L16)); `unsigned count` ([17](../../../ports/runtime/frontend_campaign_entry.inc.c#L17)); `const u8 *c` ([18](../../../ports/runtime/frontend_campaign_entry.inc.c#L18)); `unsigned a` ([18](../../../ports/runtime/frontend_campaign_entry.inc.c#L18)); `unsigned w` ([19](../../../ports/runtime/frontend_campaign_entry.inc.c#L19)); `int ox` ([19](../../../ports/runtime/frontend_campaign_entry.inc.c#L19)); `int sx` ([20](../../../ports/runtime/frontend_campaign_entry.inc.c#L20)); `unsigned at` ([24](../../../ports/runtime/frontend_campaign_entry.inc.c#L24))
- `entry_walls` ([29–35](../../../ports/runtime/frontend_campaign_entry.inc.c#L29-L35)): `const u8 *t1` ([30](../../../ports/runtime/frontend_campaign_entry.inc.c#L30)); `unsigned scroll` ([31](../../../ports/runtime/frontend_campaign_entry.inc.c#L31))
- `entry_ring` ([36–41](../../../ports/runtime/frontend_campaign_entry.inc.c#L36-L41)): `unsigned t` ([37](../../../ports/runtime/frontend_campaign_entry.inc.c#L37)); `AffineParams params` ([38](../../../ports/runtime/frontend_campaign_entry.inc.c#L38)); `BgAffine matrix` ([38](../../../ports/runtime/frontend_campaign_entry.inc.c#L38)); `unsigned eva` ([39](../../../ports/runtime/frontend_campaign_entry.inc.c#L39)); `unsigned sx` ([40](../../../ports/runtime/frontend_campaign_entry.inc.c#L40))
- `entry_title` ([43–53](../../../ports/runtime/frontend_campaign_entry.inc.c#L43-L53)): `unsigned scale` ([45](../../../ports/runtime/frontend_campaign_entry.inc.c#L45)); `int x` ([45](../../../ports/runtime/frontend_campaign_entry.inc.c#L45)); `const u8 *name` ([49](../../../ports/runtime/frontend_campaign_entry.inc.c#L49)); `unsigned indices[64]` ([49](../../../ports/runtime/frontend_campaign_entry.inc.c#L49)); `unsigned j` ([50](../../../ports/runtime/frontend_campaign_entry.inc.c#L50)); `unsigned j` ([52](../../../ports/runtime/frontend_campaign_entry.inc.c#L52))
- `campaign_entry_draw` ([54–73](../../../ports/runtime/frontend_campaign_entry.inc.c#L54-L73)): `unsigned t` ([57](../../../ports/runtime/frontend_campaign_entry.inc.c#L57)); `static const int xs[]` ([58](../../../ports/runtime/frontend_campaign_entry.inc.c#L58)); `unsigned f` ([58](../../../ports/runtime/frontend_campaign_entry.inc.c#L58)); `unsigned sx` ([59](../../../ports/runtime/frontend_campaign_entry.inc.c#L59)); `unsigned n` ([61](../../../ports/runtime/frontend_campaign_entry.inc.c#L61)); `int slide` ([62](../../../ports/runtime/frontend_campaign_entry.inc.c#L62)); `unsigned eva` ([62](../../../ports/runtime/frontend_campaign_entry.inc.c#L62)); `unsigned scale` ([66](../../../ports/runtime/frontend_campaign_entry.inc.c#L66)); `unsigned gain` ([70](../../../ports/runtime/frontend_campaign_entry.inc.c#L70))
- `port_front_draw_dialogue_frame` ([74–77](../../../ports/runtime/frontend_campaign_entry.inc.c#L74-L77)): `unsigned e` ([76](../../../ports/runtime/frontend_campaign_entry.inc.c#L76))
