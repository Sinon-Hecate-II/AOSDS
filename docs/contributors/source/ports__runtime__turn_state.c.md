# `ports/runtime/turn_state.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/turn_state.c) · 197 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `void CurrentPlayer_LoadPalettes(void)` | [46](../../../ports/runtime/turn_state.c#L46) | `Palette_LoadPlayerArmyBgRow` |
| `static int refill(MapUnit *u)` | [65](../../../ports/runtime/turn_state.c#L65) | `Unit_Rearm`, `Unit_Refuel` |
| `static void supply_notice(MapUnit *u,int cost)` | [66–72](../../../ports/runtime/turn_state.c#L66-L72) | `PortRetailAi_DailyQueue` |
| `void port_turn_repair(void)` | [75–83](../../../ports/runtime/turn_state.c#L75-L83) | `MAP_TILE_OWNER`, `MAP_TILE_TERRAIN`, `refill`, `Unit_Repair`, `Player_GetDailyRepairHp`, `supply_notice` |
| `void port_turn_supply(void)` | [84–94](../../../ports/runtime/turn_state.c#L84-L94) | `refill`, `supply_notice`, `abs` |
| `void port_turn_burn_fuel(void)` | [102–111](../../../ports/runtime/turn_state.c#L102-L111) | `Unit_BurnDailyFuel`, `PortNative_UnitDestroyed`, `Map_RebuildUnitTiles` |
| `void port_turn_resume_front(void)` | [112–119](../../../ports/runtime/turn_state.c#L112-L119) | `port_co_refresh`, `Map_CountPlayerProperties`, `CurrentPlayer_SyncState`, `CurrentPlayer_StartTurn`, `port_power_refresh_units`, `port_turn_burn_fuel`, `port_match_check`, `port_match_finished`, `port_turn_repair`, `port_turn_supply`, `Map_RebuildUnitTiles`, `port_day_banner_start`, `port_campaign_turn` |
| `void port_turn_start_battle(void)` | [120–135](../../../ports/runtime/turn_state.c#L120-L135) | `port_co_refresh`, `Map_CountPlayerProperties`, `CurrentPlayer_SyncState`, `CurrentPlayer_StartTurn`, `port_power_refresh_units`, `port_turn_burn_fuel`, `port_match_check`, `port_match_finished`, `port_turn_repair`, `port_turn_supply`, `Map_RebuildUnitTiles`, `port_day_banner_start` |
| `static int turn_end_commit(int weather_prepared)` | [136–171](../../../ports/runtime/turn_state.c#L136-L171) | `PortRetailAi_DailyPending`, `port_day_banner_active`, `PortRetailAi_CaptureViewPending`, `port_cutscene_active`, `port_power_present_active`, `port_match_finished`, `port_two_front_active`, `port_task_fault`, `port_two_front_can_act`, `port_campaign_busy`, `Player_IsInGame`, `port_match_end_day`, `port_cpu_reset_profile`, `port_battle_cancel`, `port_weather_prepare_next`, `Turn_AdvanceToNextPlayer`, `port_two_front_after_advance`, `CurrentPlayer_SyncState` |
| `int port_turn_end(void)` | [173](../../../ports/runtime/turn_state.c#L173) | `port_campaign_menu`, `turn_end_commit` |
| `int port_turn_can_end_ai(void)` | [177–193](../../../ports/runtime/turn_state.c#L177-L193) | `PortRetailAi_DailyPending`, `port_day_banner_active`, `PortRetailAi_CaptureViewPending`, `port_cutscene_active`, `port_power_present_active`, `port_match_finished`, `port_campaign_linked`, `port_two_front_can_act`, `port_campaign_busy`, `Player_IsInGame` |
| `int port_turn_end_ai(void)` | [194–197](../../../ports/runtime/turn_state.c#L194-L197) | `port_turn_can_end_ai`, `turn_end_commit` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `u8 gSlotControllers[ARMY_SLOT_COUNT]` | [20](../../../ports/runtime/turn_state.c#L20) | `u8 gSlotControllers[ARMY_SLOT_COUNT];` |
| `extern u16 data_02139348[8]` | [22](../../../ports/runtime/turn_state.c#L22) | `extern u16 data_02139348[8];` |
| `u16 data_02139348[]` | [24](../../../ports/runtime/turn_state.c#L24) | `u16 data_02139348[]={` |
| `extern s8 Ov000_gIncomeTerrain[32]` | [29](../../../ports/runtime/turn_state.c#L29) | `extern s8 Ov000_gIncomeTerrain[32];` |
| `s8 Ov000_gIncomeTerrain[]` | [31](../../../ports/runtime/turn_state.c#L31) | `s8 Ov000_gIncomeTerrain[]={` |
| `unsigned port_player_ui_dirty` | [35](../../../ports/runtime/turn_state.c#L35) | `unsigned port_player_ui_dirty;` |
| `extern u8 port_direct_data_ov000_022f5cac[28]` | [50](../../../ports/runtime/turn_state.c#L50) | `extern u8 port_direct_data_ov000_022f5cac[28];` |
| `static const u8 supplied_types[]` | [53](../../../ports/runtime/turn_state.c#L53) | `static const u8 supplied_types[]={` |
| `extern u8 port_direct_data_ov000_022f5ce4[28]` | [58](../../../ports/runtime/turn_state.c#L58) | `extern u8 port_direct_data_ov000_022f5ce4[28];` |
| `static const u8 supplier_types[]` | [61](../../../ports/runtime/turn_state.c#L61) | `static const u8 supplier_types[]={` |
| `extern u8 Ov000_gFuelFreeTerrain[28]` | [96](../../../ports/runtime/turn_state.c#L96) | `extern u8 Ov000_gFuelFreeTerrain[28];` |
| `u8 Ov000_gFuelFreeTerrain[]` | [98](../../../ports/runtime/turn_state.c#L98) | `u8 Ov000_gFuelFreeTerrain[]={` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `refill` ([65](../../../ports/runtime/turn_state.c#L65)): `int cost` ([65](../../../ports/runtime/turn_state.c#L65))
- `port_turn_repair` ([75–83](../../../ports/runtime/turn_state.c#L75-L83)): `unsigned i` ([76](../../../ports/runtime/turn_state.c#L76)); `MapUnit *u` ([77](../../../ports/runtime/turn_state.c#L77)); `unsigned tile` ([77](../../../ports/runtime/turn_state.c#L77)); `int cost` ([81](../../../ports/runtime/turn_state.c#L81))
- `port_turn_supply` ([84–94](../../../ports/runtime/turn_state.c#L84-L94)): `unsigned i` ([85](../../../ports/runtime/turn_state.c#L85)); `MapUnit *u` ([87](../../../ports/runtime/turn_state.c#L87)); `int cost` ([88](../../../ports/runtime/turn_state.c#L88)); `MapUnit *other` ([90](../../../ports/runtime/turn_state.c#L90)); `int cost` ([91](../../../ports/runtime/turn_state.c#L91))
- `port_turn_burn_fuel` ([102–111](../../../ports/runtime/turn_state.c#L102-L111)): `unsigned i` ([104](../../../ports/runtime/turn_state.c#L104)); `MapUnit *unit` ([107](../../../ports/runtime/turn_state.c#L107))
- `port_turn_start_battle` ([120–135](../../../ports/runtime/turn_state.c#L120-L135)): `unsigned p` ([121](../../../ports/runtime/turn_state.c#L121))
- `turn_end_commit` ([136–171](../../../ports/runtime/turn_state.c#L136-L171)): `unsigned p` ([137](../../../ports/runtime/turn_state.c#L137))
- `port_turn_can_end_ai` ([177–193](../../../ports/runtime/turn_state.c#L177-L193)): `unsigned player` ([178](../../../ports/runtime/turn_state.c#L178))
