# `ports/runtime/battle_state.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/battle_state.c) · 549 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `void PortNative_ValidateMapData(void)` | [40–50](../../../ports/runtime/battle_state.c#L40-L50) | `port_task_fault` |
| `int port_battle_is_design(void)` | [53](../../../ports/runtime/battle_state.c#L53) | — |
| `static void design_rebuild_sites(void)` | [55–63](../../../ports/runtime/battle_state.c#L55-L63) | `func_020c4448`, `memset` |
| `int port_battle_apply_design_cells(const u16 *codes,const u8 *tiles, unsigned width,unsigned height)` | [65–79](../../../ports/runtime/battle_state.c#L65-L79) | `MAP_TILE_OWNER`, `Map_BuildRowStarts`, `memcpy`, `design_rebuild_sites` |
| `int port_battle_apply_design_terrain(const u8 *tiles,const unsigned *terrain, unsigned terrain_count,unsigned width,unsigned height)` | [81–106](../../../ports/runtime/battle_state.c#L81-L106) | `Map_BuildRowStarts`, `port_design_refit_map`, `design_rebuild_sites` |
| `static int prepare_map(unsigned map_id,int hard_campaign)` | [108–140](../../../ports/runtime/battle_state.c#L108-L140) | `port_battle_map_supported`, `port_task_fault`, `port_native_maps_load`, `port_native_presentation_load`, `port_native_campaign_load`, `Screen_SetCurrentBoth`, `port_two_front_reset`, `port_day_banner_reset`, `port_corner_panel_reset`, `port_match_reset`, `port_memory_reset`, `port_native_register_map_tiles`, `Game_ResetSettings`, `Map_SetCoSelectPhase`, `VersusTask_SetDefaultRules`, `TileCodeTable_Load`, `Map_LoadIntoState` |
| `int port_battle_prepare(unsigned map_id)` | [141–144](../../../ports/runtime/battle_state.c#L141-L144) | `prepare_map` |
| `unsigned port_battle_campaign_second_map(unsigned map)` | [149–153](../../../ports/runtime/battle_state.c#L149-L153) | `port_battle_map_supported` |
| `int port_battle_versus_ds_map(unsigned map)` | [154–158](../../../ports/runtime/battle_state.c#L154-L158) | `port_battle_map_supported`, `port_battle_map_players` |
| `static void prepare_deployment(int hard_campaign)` | [159–170](../../../ports/runtime/battle_state.c#L159-L170) | `memset`, `SetupMapRules`, `Map_LoadHeaderSetup`, `Map_SetCoSelectPhase`, `port_battle_no_co_init`, `Map_LoadPredeployedUnits` |
| `static int prepare_two_maps(unsigned main_map,unsigned second_map,int hard_campaign)` | [172–205](../../../ports/runtime/battle_state.c#L172-L205) | `port_battle_map_supported`, `port_battle_map_players`, `Screen_SetCurrentBoth`, `prepare_map`, `MapRules_SetDefaults`, `TileCodeTable_Load`, `Map_LoadIntoState`, `prepare_deployment`, `Screen_SetCurrent`, `Screen_SetCurrentGfx` |
| `int port_battle_prepare_two_maps(unsigned main_map,unsigned second_map)` | [206–209](../../../ports/runtime/battle_state.c#L206-L209) | `prepare_two_maps` |
| `int port_battle_prepare_hard_campaign(unsigned map_id)` | [213–222](../../../ports/runtime/battle_state.c#L213-L222) | `port_battle_map_supported`, `port_battle_campaign_second_map`, `prepare_two_maps`, `prepare_map`, `prepare_deployment` |
| `void Map_LoadCustomIntoState(int id)` | [227–258](../../../ports/runtime/battle_state.c#L227-L258) | `port_custom_map_record`, `port_task_fault`, `MAP_TILE_OWNER`, `MAP_TILE_TERRAIN`, `port_battle_apply_design_cells`, `memset`, `memcpy`, `Camera_ResetToPreset0` |
| `const PortSurvivalSummary *port_survival_summary(void)` | [289](../../../ports/runtime/battle_state.c#L289) | — |
| `int port_survival_active(void)` | [295](../../../ports/runtime/battle_state.c#L295) | — |
| `unsigned port_survival_course_mode(void)` | [296](../../../ports/runtime/battle_state.c#L296) | — |
| `unsigned port_survival_map_index(void)` | [297](../../../ports/runtime/battle_state.c#L297) | — |
| `unsigned port_survival_current_map(void)` | [298](../../../ports/runtime/battle_state.c#L298) | `Survival_GetMapId` |
| `static void survival_snapshot_progress(void)` | [299–302](../../../ports/runtime/battle_state.c#L299-L302) | `memcpy` |
| `void port_survival_saved(void)` | [303](../../../ports/runtime/battle_state.c#L303) | `survival_snapshot_progress` |
| `static int survival_read_checkpoint(Unk_022a7b80 *run)` | [304–313](../../../ports/runtime/battle_state.c#L304-L313) | `port_survival_progress_read`, `Survival_GetModeBudget`, `Survival_GetMapCount`, `port_battle_save_map_for`, `Survival_GetMapId` |
| `int port_survival_can_resume(void)` | [314](../../../ports/runtime/battle_state.c#L314) | `survival_read_checkpoint` |
| `int port_survival_resume(void)` | [315–320](../../../ports/runtime/battle_state.c#L315-L320) | `survival_read_checkpoint`, `survival_snapshot_progress` |
| `int port_survival_save_battle(const BattleSaveRecord *battle)` | [321–328](../../../ports/runtime/battle_state.c#L321-L328) | `port_survival_progress_commit`, `port_survival_saved` |
| `int port_survival_start(unsigned mode)` | [329–336](../../../ports/runtime/battle_state.c#L329-L336) | `GameFlag_IsSet`, `survival_snapshot_progress`, `memset`, `Survival_GetModeBudget` |
| `void port_survival_abandon(void)` | [337–342](../../../ports/runtime/battle_state.c#L337-L342) | `memcpy`, `port_campaign_reset` |
| `unsigned port_survival_remaining(void)` | [343–349](../../../ports/runtime/battle_state.c#L343-L349) | `port_match_finished`, `Survival_GetTimeLeft`, `Survival_GetMapCost` |
| `void port_survival_tick(void)` | [350–352](../../../ports/runtime/battle_state.c#L350-L352) | `port_campaign_busy`, `port_match_finished`, `Counter_IncrementCapped` |
| `int port_survival_budget_spent(void)` | [353](../../../ports/runtime/battle_state.c#L353) | `Survival_IsBudgetSpent` |
| `int port_survival_prepare(void)` | [354–389](../../../ports/runtime/battle_state.c#L354-L389) | `port_survival_current_map`, `port_battle_map_supported`, `port_battle_prepare`, `memset`, `SetupMapRules`, `Map_LoadHeaderSetup`, `port_battle_no_co_init`, `port_co_set_pair`, `Map_LoadPredeployedUnits`, `Map_AddBlockedObject`, `Map_FindObjectCovering`, `MAP_TILE_TERRAIN`, `MAP_TILE_AT`, `Map_CountPlayerProperties`, `CurrentPlayer_SyncState` |
| `static void survival_record_win(void)` | [392–409](../../../ports/runtime/battle_state.c#L392-L409) | `Survival_GetRecordIndex`, `memcpy` |
| `int port_survival_finish(unsigned winner)` | [410–439](../../../ports/runtime/battle_state.c#L410-L439) | `port_match_finished`, `BattleScore_Compute`, `PlayRecords_AddCoins`, `survival_record_win`, `Survival_RecordMapResult`, `Survival_GetMapCount`, `GameFlag_Set`, `Survival_GetGrade`, `Survival_GetExperienceBonus`, `Survival_SaveRecord`, `Survival_AwardCoExperience`, `port_survival_progress_commit`, `survival_snapshot_progress` |
| `int port_war_setup_active(void)` | [441](../../../ports/runtime/battle_state.c#L441) | — |
| `int port_war_co_available(unsigned co)` | [442](../../../ports/runtime/battle_state.c#L442) | — |
| `unsigned port_war_second_map(unsigned map)` | [443–447](../../../ports/runtime/battle_state.c#L443-L447) | `port_battle_map_supported`, `port_battle_map_players` |
| `int port_war_requires_partner(void)` | [448](../../../ports/runtime/battle_state.c#L448) | — |
| `unsigned port_war_setup_partner(void)` | [449–451](../../../ports/runtime/battle_state.c#L449-L451) | — |
| `int port_war_choose_cos(unsigned co,unsigned partner)` | [452–461](../../../ports/runtime/battle_state.c#L452-L461) | `port_war_setup_active`, `port_war_co_available`, `port_war_requires_partner`, `port_co_set_pair` |
| `int port_war_prepare(unsigned map,unsigned rules)` | [462–505](../../../ports/runtime/battle_state.c#L462-L505) | `port_battle_map_supported`, `port_war_second_map`, `port_battle_prepare_two_maps`, `port_battle_prepare`, `memset`, `SetupMapRules`, `SetMapWeather`, `Map_LoadHeaderSetup`, `port_battle_no_co_init`, `port_co_set_pair`, `port_war_co_available`, `Map_LoadPredeployedUnits`, `Map_CountPlayerProperties`, `CurrentPlayer_SyncState` |
| `int port_war_deploy(void)` | [506–526](../../../ports/runtime/battle_state.c#L506-L526) | `port_war_setup_active`, `port_war_requires_partner`, `port_war_setup_partner`, `Survival_LoadFunds`, `port_match_start`, `port_turn_start_battle`, `port_survival_events_begin`, `port_task_fault`, `port_war_skill_apply`, `port_two_front_begin` |
| `int port_war_record_result(unsigned winner)` | [527–549](../../../ports/runtime/battle_state.c#L527-L549) | `BattleScore_Compute`, `BattleResults_AwardExperience`, `PlayRecords_AddCoins`, `port_war_progress_finish`, `port_battle_save_clear_war`, `port_diagnostic` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `Unk_02290118 data_02290118` | [28](../../../ports/runtime/battle_state.c#L28) | `Unk_02290118 data_02290118;` |
| `Camera data_022a7d5c` | [29](../../../ports/runtime/battle_state.c#L29) | `Camera data_022a7d5c;` |
| `int gCameraPresetIndex` | [30](../../../ports/runtime/battle_state.c#L30) | `int gCameraPresetIndex;` |
| `MapData *data_0229eadc` | [31](../../../ports/runtime/battle_state.c#L31) | `MapData *data_0229eadc;` |
| `static int design_battle` | [51](../../../ports/runtime/battle_state.c#L51) | `static int design_battle;` |
| `unsigned width` | [66](../../../ports/runtime/battle_state.c#L66) | `unsigned width,unsigned height)` |
| `unsigned terrain_count` | [82](../../../ports/runtime/battle_state.c#L82) | `unsigned terrain_count,unsigned width,unsigned height)` |
| `extern Unk_022a7b80 data_022a7b80` | [273](../../../ports/runtime/battle_state.c#L273) | `extern Unk_022a7b80 data_022a7b80;` |
| `static int survival_session` | [287](../../../ports/runtime/battle_state.c#L287) | `static int survival_session,survival_waiting;` |
| `static PortSurvivalSummary survival_summary` | [288](../../../ports/runtime/battle_state.c#L288) | `static PortSurvivalSummary survival_summary;` |
| `static PlayRecords survival_original_records` | [290](../../../ports/runtime/battle_state.c#L290) | `static PlayRecords survival_original_records;` |
| `static SaveGameFlagsMid survival_original_flags` | [291](../../../ports/runtime/battle_state.c#L291) | `static SaveGameFlagsMid survival_original_flags;` |
| `extern u8 gGameFlagsLow[GAME_FLAGS_LOW_SIZE]` | [292](../../../ports/runtime/battle_state.c#L292) | `extern u8 gGameFlagsLow[GAME_FLAGS_LOW_SIZE];` |
| `static u8 survival_original_low[GAME_FLAGS_LOW_SIZE]` | [293](../../../ports/runtime/battle_state.c#L293) | `static u8 survival_original_low[GAME_FLAGS_LOW_SIZE];` |
| `static Unk_022a7b80 survival_original_run` | [294](../../../ports/runtime/battle_state.c#L294) | `static Unk_022a7b80 survival_original_run;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `PortNative_ValidateMapData` ([40–50](../../../ports/runtime/battle_state.c#L40-L50)): `unsigned i` ([41](../../../ports/runtime/battle_state.c#L41))
- `port_battle_apply_design_terrain` ([81–106](../../../ports/runtime/battle_state.c#L81-L106)): `u16 codes[32]` ([84](../../../ports/runtime/battle_state.c#L84)); `unsigned code` ([91](../../../ports/runtime/battle_state.c#L91))
- `port_battle_campaign_second_map` ([149–153](../../../ports/runtime/battle_state.c#L149-L153)): `unsigned second` ([151](../../../ports/runtime/battle_state.c#L151))
- `port_battle_versus_ds_map` ([154–158](../../../ports/runtime/battle_state.c#L154-L158)): `unsigned category` ([156](../../../ports/runtime/battle_state.c#L156))
- `prepare_two_maps` ([172–205](../../../ports/runtime/battle_state.c#L172-L205)): `Unk_02080440 *saved` ([173](../../../ports/runtime/battle_state.c#L173)); `Unk_027c0280 *saved_gfx` ([174](../../../ports/runtime/battle_state.c#L174)); `unsigned i` ([175](../../../ports/runtime/battle_state.c#L175))
- `port_battle_prepare_hard_campaign` ([213–222](../../../ports/runtime/battle_state.c#L213-L222)): `unsigned second` ([217](../../../ports/runtime/battle_state.c#L217))
- `Map_LoadCustomIntoState` ([227–258](../../../ports/runtime/battle_state.c#L227-L258)): `const DesignMapRecord *r` ([229](../../../ports/runtime/battle_state.c#L229)); `u8 tiles[600]` ([231](../../../ports/runtime/battle_state.c#L231)); `unsigned count` ([231](../../../ports/runtime/battle_state.c#L231)); `extern s8 Ov000_gUrbanTerrain[]` ([232](../../../ports/runtime/battle_state.c#L232)); `unsigned tile` ([234](../../../ports/runtime/battle_state.c#L234))
- `survival_read_checkpoint` ([304–313](../../../ports/runtime/battle_state.c#L304-L313)): `int battle` ([305](../../../ports/runtime/battle_state.c#L305))
- `port_survival_can_resume` ([314](../../../ports/runtime/battle_state.c#L314)): `Unk_022a7b80 run` ([314](../../../ports/runtime/battle_state.c#L314))
- `port_survival_resume` ([315–320](../../../ports/runtime/battle_state.c#L315-L320)): `Unk_022a7b80 run` ([316](../../../ports/runtime/battle_state.c#L316)); `int kind` ([316](../../../ports/runtime/battle_state.c#L316))
- `port_survival_save_battle` ([321–328](../../../ports/runtime/battle_state.c#L321-L328)): `Unk_022a7b80 before` ([323](../../../ports/runtime/battle_state.c#L323))
- `port_survival_start` ([329–336](../../../ports/runtime/battle_state.c#L329-L336)): `static const unsigned unlock[]` ([330](../../../ports/runtime/battle_state.c#L330))
- `port_survival_remaining` ([343–349](../../../ports/runtime/battle_state.c#L343-L349)): `unsigned cost` ([348](../../../ports/runtime/battle_state.c#L348))
- `port_survival_prepare` ([354–389](../../../ports/runtime/battle_state.c#L354-L389)): `unsigned map` ([355](../../../ports/runtime/battle_state.c#L355)); `const MapHeader *h` ([357](../../../ports/runtime/battle_state.c#L357)); `unsigned objects` ([376](../../../ports/runtime/battle_state.c#L376))
- `survival_record_win` ([392–409](../../../ports/runtime/battle_state.c#L392-L409)): `unsigned mode` ([393](../../../ports/runtime/battle_state.c#L393)); `u32 words[3]` ([395](../../../ports/runtime/battle_state.c#L395)); `const Player *p` ([396](../../../ports/runtime/battle_state.c#L396)); `unsigned co` ([397](../../../ports/runtime/battle_state.c#L397)); `unsigned value` ([398](../../../ports/runtime/battle_state.c#L398)); `unsigned value` ([401](../../../ports/runtime/battle_state.c#L401)); `unsigned value` ([404](../../../ports/runtime/battle_state.c#L404))
- `port_survival_finish` ([410–439](../../../ports/runtime/battle_state.c#L410-L439)): `PlayRecords previous` ([412](../../../ports/runtime/battle_state.c#L412)); `SaveGameFlagsMid flags` ([412](../../../ports/runtime/battle_state.c#L412)); `Unk_022a7b80 run` ([412](../../../ports/runtime/battle_state.c#L412)); `unsigned mode` ([414](../../../ports/runtime/battle_state.c#L414)); `static const unsigned counters[]` ([414](../../../ports/runtime/battle_state.c#L414)); `unsigned complete` ([417](../../../ports/runtime/battle_state.c#L417)); `int next` ([420](../../../ports/runtime/battle_state.c#L420)); `PortSurvivalSummary summary` ([421](../../../ports/runtime/battle_state.c#L421))
- `port_war_second_map` ([443–447](../../../ports/runtime/battle_state.c#L443-L447)): `unsigned second` ([445](../../../ports/runtime/battle_state.c#L445))
- `port_war_choose_cos` ([452–461](../../../ports/runtime/battle_state.c#L452-L461)): `unsigned old` ([457](../../../ports/runtime/battle_state.c#L457)); `int ok` ([458](../../../ports/runtime/battle_state.c#L458))
- `port_war_prepare` ([462–505](../../../ports/runtime/battle_state.c#L462-L505)): `const MapHeader *h` ([464](../../../ports/runtime/battle_state.c#L464)); `unsigned second` ([464](../../../ports/runtime/battle_state.c#L464)); `const MapHeader *sh` ([479](../../../ports/runtime/battle_state.c#L479))
- `port_war_deploy` ([506–526](../../../ports/runtime/battle_state.c#L506-L526)): `Player *p` ([508](../../../ports/runtime/battle_state.c#L508)); `unsigned linked` ([508](../../../ports/runtime/battle_state.c#L508))
- `port_war_record_result` ([527–549](../../../ports/runtime/battle_state.c#L527-L549)): `unsigned map` ([529](../../../ports/runtime/battle_state.c#L529)); `PlayRecords previous` ([531](../../../ports/runtime/battle_state.c#L531)); `WarRoomRecord *table` ([534](../../../ports/runtime/battle_state.c#L534)); `unsigned score` ([535](../../../ports/runtime/battle_state.c#L535)); `u32 *counter` ([543](../../../ports/runtime/battle_state.c#L543))
