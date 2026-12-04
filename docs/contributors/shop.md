# Battle Maps — shop and unlocks

[Contributor guide index](README.md)

The System Menu entry with kind 5 opens the shop. It sells maps, COs, colours and other unlocks based on original catalog conditions. `NativeShopItem` contains icon/text IDs, price, unlock condition, action kind and action argument. `shop_for_sale` checks prerequisites and ownership; `shop_refresh` builds the available-index list, clamps page/row and handles empty lists. `shop_ask` opens confirmation; `shop_buy` revalidates eligibility and funds before applying an action and saving. On write failure it restores the previous `gGameFlagsMid` and points. `shop_owned` and `shop_apply` interpret the action's storage namespace. `shop_seed_flags`/`shop_seed_co_flags` establish default retail unlock state for initial profiles.

| Identifier | Meaning |
|---|---|
| `shop_catalog` | Complete item definitions, not the current available list. |
| `shop_items[]`, `shop_count` | Catalog indices satisfying current sale conditions and count. |
| `shop_page`, `shop_row` | Six-row page and row selection. |
| `shop_prompt`, `shop_no` | Confirmation mode and No selection. |
| `shop_message` | Current notice text. |
| `shop_hachi`, `shop_layer`, `shop_assets_ready` | Shop portrait/tile graphics and cached load state. |
| `gGameFlagsMid.value` | Original flags; offsets/bit indices must match retail format. |

`shop_bit`/`shop_set_bit` use byte offset plus `arg/8`, bit `arg%8`; don't replace with a global flat bit numbering scheme. Test insufficient funds, cancelled purchase, already owned items, fresh profile, unlock after campaign clear, save failure and reopening after restart.

## Annotated code blocks

These source links identify the complete relevant block. Read the statements in order; the annotations explain the key locals, branches and invariants.

- [`shop_buy` — lines 171–178](../../ports/runtime/frontend_shop.inc.c#L171-L178): `it` is the current item and must still be eligible. `old` and `points` snapshot flags and funds. After applying the action and deducting price, failure to persist restores those snapshots. Only success refreshes the available list.

## Source files and line references

- [`ports/runtime/frontend_shop.inc.c`](../../ports/runtime/frontend_shop.inc.c) — [function/state reference](source/ports__runtime__frontend_shop.inc.c.md)
- [`ports/runtime/retail_save.c`](../../ports/runtime/retail_save.c) — [function/state reference](source/ports__runtime__retail_save.c.md)
- [`ports/runtime/frontend_campaign_slots.inc.c`](../../ports/runtime/frontend_campaign_slots.inc.c) — [function/state reference](source/ports__runtime__frontend_campaign_slots.inc.c.md)

## Tests and fixtures

These are validation entry points, not recorded test results. Some standalone sources need explicit compilation or inclusion in a test target; check CMake first.

- [`ports/tests/battle_menu_checks.c`](../../ports/tests/battle_menu_checks.c)
- [`ports/tools/verify_extra_rooms.py`](../../ports/tools/verify_extra_rooms.py)
