# `ports/runtime/frontend_shop.inc.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/frontend_shop.inc.c) · 225 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static unsigned shop_bit(unsigned offset,unsigned arg)` | [108](../../../ports/runtime/frontend_shop.inc.c#L108) | — |
| `static void shop_set_bit(unsigned offset,unsigned arg,int value)` | [109](../../../ports/runtime/frontend_shop.inc.c#L109) | — |
| `static int shop_owned(const NativeShopItem *it)` | [110–117](../../../ports/runtime/frontend_shop.inc.c#L110-L117) | `GameFlag_IsSet`, `shop_bit` |
| `static void shop_apply(const NativeShopItem *it,int value)` | [118–126](../../../ports/runtime/frontend_shop.inc.c#L118-L126) | `GameFlag_Set`, `shop_set_bit` |
| `static void shop_seed_co_flags(void)` | [129–133](../../../ports/runtime/frontend_shop.inc.c#L129-L133) | `shop_set_bit`, `ARRAY_COUNT`, `shop_apply` |
| `static void shop_seed_flags(void)` | [134–140](../../../ports/runtime/frontend_shop.inc.c#L134-L140) | `shop_set_bit`, `ARRAY_COUNT`, `shop_apply` |
| `static int shop_for_sale(const NativeShopItem *it)` | [141–158](../../../ports/runtime/frontend_shop.inc.c#L141-L158) | `shop_owned`, `GameFlag_IsSet`, `shop_bit` |
| `static unsigned shop_pages(void)` | [159](../../../ports/runtime/frontend_shop.inc.c#L159) | — |
| `static unsigned shop_rows(void)` | [160](../../../ports/runtime/frontend_shop.inc.c#L160) | — |
| `static const NativeShopItem *shop_selected(void)` | [161](../../../ports/runtime/frontend_shop.inc.c#L161) | — |
| `static void shop_refresh(void)` | [162](../../../ports/runtime/frontend_shop.inc.c#L162) | `ARRAY_COUNT`, `shop_for_sale`, `shop_pages`, `shop_rows` |
| `static int shop_open(void)` | [163–167](../../../ports/runtime/frontend_shop.inc.c#L163-L167) | `load`, `read_file`, `port_lz77`, `free`, `shop_seed_flags`, `shop_refresh` |
| `static void shop_leave(void)` | [168](../../../ports/runtime/frontend_shop.inc.c#L168) | `build_page` |
| `static void shop_change_page(int delta)` | [169](../../../ports/runtime/frontend_shop.inc.c#L169) | `shop_pages`, `shop_rows` |
| `static void shop_ask(void)` | [170](../../../ports/runtime/frontend_shop.inc.c#L170) | `shop_selected` |
| `static void shop_buy(void)` | [171–178](../../../ports/runtime/frontend_shop.inc.c#L171-L178) | `shop_selected`, `shop_for_sale`, `shop_apply`, `port_war_progress_save`, `shop_refresh` |
| `static void shop_keys(unsigned pressed,unsigned repeat)` | [179–189](../../../ports/runtime/frontend_shop.inc.c#L179-L189) | `shop_buy`, `shop_leave`, `shop_change_page`, `shop_rows`, `shop_ask` |
| `static void shop_click(int x,int y)` | [190–195](../../../ports/runtime/frontend_shop.inc.c#L190-L195) | `shop_buy`, `shop_leave`, `shop_change_page`, `shop_rows`, `shop_ask` |
| `static void shop_box(u32 *p,int x,int y,int w,int h,u32 fill)` | [196](../../../ports/runtime/frontend_shop.inc.c#L196) | — |
| `static int shop_draw(u32 *p,int upper)` | [197–220](../../../ports/runtime/frontend_shop.inc.c#L197-L220) | `wallpaper`, `mode_heading`, `campaign_cells`, `port_text_bg`, `shop_box`, `selector_map_name`, `snprintf`, `clipped_name`, `strlen`, `shop_rows`, `Text_Get`, `shop_pages`, `corner`, `sprite`, `port_front_draw_dialogue_frame`, `port_front_draw_dialogue_portrait`, `shop_selected`, `port_ui_text` |
| `unsigned port_front_shop_count(void)` | [222](../../../ports/runtime/frontend_shop.inc.c#L222) | — |
| `unsigned port_front_shop_price(void)` | [223](../../../ports/runtime/frontend_shop.inc.c#L223) | `shop_selected` |
| `unsigned port_front_shop_page(void)` | [224](../../../ports/runtime/frontend_shop.inc.c#L224) | — |
| `unsigned port_front_shop_prompt(void)` | [225](../../../ports/runtime/frontend_shop.inc.c#L225) | — |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static const NativeShopItem shop_catalog[]` | [6](../../../ports/runtime/frontend_shop.inc.c#L6) | `static const NativeShopItem shop_catalog[]={` |
| `static unsigned shop_items[ARRAY_COUNT(shop_catalog)]` | [104](../../../ports/runtime/frontend_shop.inc.c#L104) | `static unsigned shop_items[ARRAY_COUNT(shop_catalog)],shop_count,shop_page,shop_row,shop_prompt,shop_no;` |
| `static const char *shop_message` | [105](../../../ports/runtime/frontend_shop.inc.c#L105) | `static const char *shop_message;` |
| `static u8 shop_hachi[0x3600]` | [106](../../../ports/runtime/frontend_shop.inc.c#L106) | `static u8 shop_hachi[0x3600],shop_layer[2048];` |
| `static int shop_assets_ready` | [107](../../../ports/runtime/frontend_shop.inc.c#L107) | `static int shop_assets_ready;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `shop_set_bit` ([109](../../../ports/runtime/frontend_shop.inc.c#L109)): `u8 *b` ([109](../../../ports/runtime/frontend_shop.inc.c#L109))
- `shop_seed_co_flags` ([129–133](../../../ports/runtime/frontend_shop.inc.c#L129-L133)): `unsigned have` ([130](../../../ports/runtime/frontend_shop.inc.c#L130))
- `shop_seed_flags` ([134–140](../../../ports/runtime/frontend_shop.inc.c#L134-L140)): `unsigned have` ([135](../../../ports/runtime/frontend_shop.inc.c#L135))
- `shop_rows` ([160](../../../ports/runtime/frontend_shop.inc.c#L160)): `unsigned n` ([160](../../../ports/runtime/frontend_shop.inc.c#L160))
- `shop_open` ([163–167](../../../ports/runtime/frontend_shop.inc.c#L163-L167)): `u8 *data` ([164](../../../ports/runtime/frontend_shop.inc.c#L164)); `size_t size` ([164](../../../ports/runtime/frontend_shop.inc.c#L164)); `int ok` ([165](../../../ports/runtime/frontend_shop.inc.c#L165))
- `shop_buy` ([171–178](../../../ports/runtime/frontend_shop.inc.c#L171-L178)): `const NativeShopItem *it` ([171](../../../ports/runtime/frontend_shop.inc.c#L171)); `SaveGameFlagsMid old` ([173](../../../ports/runtime/frontend_shop.inc.c#L173)); `u32 points` ([173](../../../ports/runtime/frontend_shop.inc.c#L173))
- `shop_click` ([190–195](../../../ports/runtime/frontend_shop.inc.c#L190-L195)): `unsigned row` ([194](../../../ports/runtime/frontend_shop.inc.c#L194))
- `shop_draw` ([197–220](../../../ports/runtime/frontend_shop.inc.c#L197-L220)): `char n[24]` ([204](../../../ports/runtime/frontend_shop.inc.c#L204)); `int y` ([206](../../../ports/runtime/frontend_shop.inc.c#L206)); `const NativeShopItem *it` ([207](../../../ports/runtime/frontend_shop.inc.c#L207)); `int y` ([213](../../../ports/runtime/frontend_shop.inc.c#L213)); `const NativeShopItem *it` ([216](../../../ports/runtime/frontend_shop.inc.c#L216))
- `port_front_shop_price` ([223](../../../ports/runtime/frontend_shop.inc.c#L223)): `const NativeShopItem *it` ([223](../../../ports/runtime/frontend_shop.inc.c#L223))
