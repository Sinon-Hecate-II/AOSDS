# `ports/runtime/design_ui_layout.h`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/design_ui_layout.h) · 204 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static inline int port_design_contains(PortDesignRect r,int x,int y)` | [7–10](../../../ports/runtime/design_ui_layout.h#L7-L10) | — |
| `static inline PortDesignRect port_design_palette_rect(unsigned item,int units,unsigned count)` | [11–25](../../../ports/runtime/design_ui_layout.h#L11-L25) | — |
| `static inline unsigned port_design_palette_hit(int x,int y,int units,unsigned count)` | [26–31](../../../ports/runtime/design_ui_layout.h#L26-L31) | `port_design_contains`, `port_design_palette_rect` |
| `static inline PortDesignRect port_design_retail_entry(unsigned item,int units,unsigned count)` | [34–47](../../../ports/runtime/design_ui_layout.h#L34-L47) | — |
| `static inline PortDesignRect port_design_retail_army(int units,unsigned owner)` | [49–55](../../../ports/runtime/design_ui_layout.h#L49-L55) | — |
| `static inline unsigned port_design_retail_move(unsigned item,int units,unsigned count,int dx,int dy)` | [59–80](../../../ports/runtime/design_ui_layout.h#L59-L80) | — |
| `static inline unsigned port_design_palette_move(unsigned selected,unsigned count,int units,int dx,int dy)` | [83–103](../../../ports/runtime/design_ui_layout.h#L83-L103) | `port_design_palette_rect` |
| `static inline int port_design_scroll_axis(int scroll,unsigned cursor,unsigned length,unsigned view)` | [106–121](../../../ports/runtime/design_ui_layout.h#L106-L121) | — |
| `static inline int port_design_cursor_axis(int current,int target)` | [122–129](../../../ports/runtime/design_ui_layout.h#L122-L129) | — |
| `static inline int port_design_toolbar_x(unsigned button,unsigned age,int closing)` | [131–141](../../../ports/runtime/design_ui_layout.h#L131-L141) | — |
| `static inline PortDesignRect port_design_slot_row(unsigned slot)` | [142–145](../../../ports/runtime/design_ui_layout.h#L142-L145) | — |
| `static inline unsigned port_design_name_fade(unsigned age,int leaving)` | [146–150](../../../ports/runtime/design_ui_layout.h#L146-L150) | — |
| `static inline PortDesignWindow port_design_palette_window(unsigned age,int units,int closing)` | [156–175](../../../ports/runtime/design_ui_layout.h#L156-L175) | — |
| `static inline unsigned port_design_palette_scale(unsigned age)` | [178–182](../../../ports/runtime/design_ui_layout.h#L178-L182) | — |
| `static inline int port_design_preview_unit_visible(unsigned age,unsigned row,unsigned height)` | [198–202](../../../ports/runtime/design_ui_layout.h#L198-L202) | — |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

No conventional file-scope declaration matched.

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `port_design_palette_rect` ([11–25](../../../ports/runtime/design_ui_layout.h#L11-L25)): `unsigned index` ([15](../../../ports/runtime/design_ui_layout.h#L15)); `unsigned first` ([16](../../../ports/runtime/design_ui_layout.h#L16))
- `port_design_retail_entry` ([34–47](../../../ports/runtime/design_ui_layout.h#L34-L47)): `unsigned index` ([38](../../../ports/runtime/design_ui_layout.h#L38)); `static const int y[]` ([44](../../../ports/runtime/design_ui_layout.h#L44))
- `port_design_retail_army` ([49–55](../../../ports/runtime/design_ui_layout.h#L49-L55)): `static const PortDesignRect terrain[]` ([51](../../../ports/runtime/design_ui_layout.h#L51)); `static const PortDesignRect unit[]` ([52](../../../ports/runtime/design_ui_layout.h#L52))
- `port_design_retail_move` ([59–80](../../../ports/runtime/design_ui_layout.h#L59-L80)): `unsigned index` ([69](../../../ports/runtime/design_ui_layout.h#L69)); `unsigned column` ([71](../../../ports/runtime/design_ui_layout.h#L71)); `static const signed char up25[]` ([73](../../../ports/runtime/design_ui_layout.h#L73)); `static const signed char down25[]` ([74](../../../ports/runtime/design_ui_layout.h#L74)); `static const signed char up26[]` ([75](../../../ports/runtime/design_ui_layout.h#L75)); `static const signed char down26[]` ([76](../../../ports/runtime/design_ui_layout.h#L76)); `const signed char *steps` ([78](../../../ports/runtime/design_ui_layout.h#L78))
- `port_design_palette_move` ([83–103](../../../ports/runtime/design_ui_layout.h#L83-L103)): `PortDesignRect from` ([89](../../../ports/runtime/design_ui_layout.h#L89)); `int best_row` ([90](../../../ports/runtime/design_ui_layout.h#L90)); `unsigned best` ([91](../../../ports/runtime/design_ui_layout.h#L91)); `PortDesignRect to` ([94](../../../ports/runtime/design_ui_layout.h#L94)); `int row` ([95](../../../ports/runtime/design_ui_layout.h#L95)); `int distance` ([97](../../../ports/runtime/design_ui_layout.h#L97))
- `port_design_scroll_axis` ([106–121](../../../ports/runtime/design_ui_layout.h#L106-L121)): `int max` ([108](../../../ports/runtime/design_ui_layout.h#L108)); `int pos` ([110](../../../ports/runtime/design_ui_layout.h#L110)); `int left` ([115](../../../ports/runtime/design_ui_layout.h#L115))
- `port_design_cursor_axis` ([122–129](../../../ports/runtime/design_ui_layout.h#L122-L129)): `int delta` ([124](../../../ports/runtime/design_ui_layout.h#L124))
- `port_design_toolbar_x` ([131–141](../../../ports/runtime/design_ui_layout.h#L131-L141)): `int target` ([133](../../../ports/runtime/design_ui_layout.h#L133)); `int goal` ([134](../../../ports/runtime/design_ui_layout.h#L134))
- `port_design_name_fade` ([146–150](../../../ports/runtime/design_ui_layout.h#L146-L150)): `unsigned level` ([148](../../../ports/runtime/design_ui_layout.h#L148))
- `port_design_palette_window` ([156–175](../../../ports/runtime/design_ui_layout.h#L156-L175)): `PortDesignWindow w` ([158](../../../ports/runtime/design_ui_layout.h#L158)); `unsigned ticks` ([160](../../../ports/runtime/design_ui_layout.h#L160))
- `port_design_palette_scale` ([178–182](../../../ports/runtime/design_ui_layout.h#L178-L182)): `static const unsigned steps[]` ([180](../../../ports/runtime/design_ui_layout.h#L180))
- `port_design_preview_unit_visible` ([198–202](../../../ports/runtime/design_ui_layout.h#L198-L202)): `unsigned phase` ([200](../../../ports/runtime/design_ui_layout.h#L200))
