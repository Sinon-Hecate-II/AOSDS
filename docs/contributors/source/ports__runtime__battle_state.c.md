# `ports/runtime/battle_state.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/battle_state.c) · 517 lines.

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
| `static int prepare_two_maps(unsigned main_map,unsigned second_map,int hard_campaign)` | [172–204](../../../ports/runtime/battle_state.c#L172-L204) | `port_battle_map_supported`, `port_battle_map_players`, `Screen_SetCurrentBoth`, `prepare_map`, `MapRules_SetDefaults`, `TileCodeTable_Load`, `Map_LoadIntoState`, `prepare_deployment`, `Screen_SetCurrent`, `Screen_SetCurrentGfx` |
| `int port_battle_prepare_two_maps(unsigned main_map,unsigned second_map)` | [205–208](../../../ports/runtime/battle_state.c#L205-L208) | `prepare_two_maps` |
| `int port_battle_prepare_hard_campaign(unsigned map_id)` | [212–221](../../../ports/runtime/battle_state.c#L212-L221) | `port_battle_map_supported`, `port_battle_campaign_second_map`, `prepare_two_maps`, `prepare_map`, `prepare_deployment` |
| `void Map_LoadCustomIntoState(int id)` | [224](../../../ports/runtime/battle_state.c#L224) | `port_task_fault` |
| `const void *DesignMap_GetName(u8 id)` | [225](../../../ports/runtime/battle_state.c#L225) | `port_task_fault` |
| `u8 DesignMap_GetPlayerCount(u8 id)` | [226](../../../ports/runtime/battle_state.c#L226) | `port_task_fault` |
| `const PortSurvivalSummary *port_survival_summary(void)` | [257](../../../ports/runtime/battle_state.c#L257) | — |
| `int port_survival_active(void)` | [263](../../../ports/runtime/battle_state.c#L263) | — |
| `unsigned port_survival_course_mode(void)` | [264](../../../ports/runtime/battle_state.c#L264) | — |
| `unsigned port_survival_map_index(void)` | [265](../../../ports/runtime/battle_state.c#L265) | — |
| `unsigned port_survival_current_map(void)` | [266](../../../ports/runtime/battle_state.c#L266) | `Survival_GetMapId` |
| `static void survival_snapshot_progress(void)` | [267–270](../../../ports/runtime/battle_state.c#L267-L270) | `memcpy` |
| `void port_survival_saved(void)` | [271](../../../ports/runtime/battle_state.c#L271) | `survival_snapshot_progress` |
| `static int survival_read_checkpoint(Unk_022a7b80 *run)` | [272–281](../../../ports/runtime/battle_state.c#L272-L281) | `port_survival_progress_read`, `Survival_GetModeBudget`, `Survival_GetMapCount`, `port_battle_save_map_for`, `Survival_GetMapId` |
| `int port_survival_can_resume(void)` | [282](../../../ports/runtime/battle_state.c#L282) | `survival_read_checkpoint` |
| `int port_survival_resume(void)` | [283–288](../../../ports/runtime/battle_state.c#L283-L288) | `survival_read_checkpoint`, `survival_snapshot_progress` |
| `int port_survival_save_battle(const BattleSaveRecord *battle)` | [289–296](../../../ports/runtime/battle_state.c#L289-L296) | `port_survival_progress_commit`, `port_survival_saved` |
| `int port_survival_start(unsigned mode)` | [297–304](../../../ports/runtime/battle_state.c#L297-L304) | `GameFlag_IsSet`, `survival_snapshot_progress`, `memset`, `Survival_GetModeBudget` |
| `void port_survival_abandon(void)` | [305–310](../../../ports/runtime/battle_state.c#L305-L310) | `memcpy`, `port_campaign_reset` |
| `unsigned port_survival_remaining(void)` | [311–317](../../../ports/runtime/battle_state.c#L311-L317) | `port_match_finished`, `Survival_GetTimeLeft`, `Survival_GetMapCost` |
| `void port_survival_tick(void)` | [318–320](../../../ports/runtime/battle_state.c#L318-L320) | `port_campaign_busy`, `port_match_finished`, `Counter_IncrementCapped` |
| `int port_survival_budget_spent(void)` | [321](../../../ports/runtime/battle_state.c#L321) | `Survival_IsBudgetSpent` |
| `int port_survival_prepare(void)` | [322–357](../../../ports/runtime/battle_state.c#L322-L357) | `port_survival_current_map`, `port_battle_map_supported`, `port_battle_prepare`, `memset`, `SetupMapRules`, `Map_LoadHeaderSetup`, `port_battle_no_co_init`, `port_co_set_pair`, `Map_LoadPredeployedUnits`, `Map_AddBlockedObject`, `Map_FindObjectCovering`, `MAP_TILE_TERRAIN`, `MAP_TILE_AT`, `Map_CountPlayerProperties`, `CurrentPlayer_SyncState` |
| `static void survival_record_win(void)` | [360–377](../../../ports/runtime/battle_state.c#L360-L377) | `Survival_GetRecordIndex`, `memcpy` |
| `int port_survival_finish(unsigned winner)` | [378–407](../../../ports/runtime/battle_state.c#L378-L407) | `port_match_finished`, `BattleScore_Compute`, `PlayRecords_AddCoins`, `survival_record_win`, `Survival_RecordMapResult`, `Survival_GetMapCount`, `GameFlag_Set`, `Survival_GetGrade`, `Survival_GetExperienceBonus`, `Survival_SaveRecord`, `Survival_AwardCoExperience`, `port_survival_progress_commit`, `survival_snapshot_progress` |
| `int port_war_setup_active(void)` | [409](../../../ports/runtime/battle_state.c#L409) | — |
| `int port_war_co_available(unsigned co)` | [410](../../../ports/runtime/battle_state.c#L410) | — |
| `unsigned port_war_second_map(unsigned map)` | [411–415](../../../ports/runtime/battle_state.c#L411-L415) | `port_battle_map_supported`, `port_battle_map_players` |
| `int port_war_requires_partner(void)` | [416](../../../ports/runtime/battle_state.c#L416) | — |
| `unsigned port_war_setup_partner(void)` | [417–419](../../../ports/runtime/battle_state.c#L417-L419) | — |
| `int port_war_choose_cos(unsigned co,unsigned partner)` | [420–429](../../../ports/runtime/battle_state.c#L420-L429) | `port_war_setup_active`, `port_war_co_available`, `port_war_requires_partner`, `port_co_set_pair` |
| `int port_war_prepare(unsigned map,unsigned rules)` | [430–473](../../../ports/runtime/battle_state.c#L430-L473) | `port_battle_map_supported`, `port_war_second_map`, `port_battle_prepare_two_maps`, `port_battle_prepare`, `memset`, `SetupMapRules`, `SetMapWeather`, `Map_LoadHeaderSetup`, `port_battle_no_co_init`, `port_co_set_pair`, `port_war_co_available`, `Map_LoadPredeployedUnits`, `Map_CountPlayerProperties`, `CurrentPlayer_SyncState` |
| `int port_war_deploy(void)` | [474–494](../../../ports/runtime/battle_state.c#L474-L494) | `port_war_setup_active`, `port_war_requires_partner`, `port_war_setup_partner`, `Survival_LoadFunds`, `port_match_start`, `port_turn_start_battle`, `port_survival_events_begin`, `port_task_fault`, `port_war_skill_apply`, `port_two_front_begin` |
| `int port_war_record_result(unsigned winner)` | [495–517](../../../ports/runtime/battle_state.c#L495-L517) | `BattleScore_Compute`, `BattleResults_AwardExperience`, `PlayRecords_AddCoins`, `port_war_progress_finish`, `port_battle_save_clear_war`, `port_diagnostic` |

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
| `extern Unk_022a7b80 data_022a7b80` | [241](../../../ports/runtime/battle_state.c#L241) | `extern Unk_022a7b80 data_022a7b80;` |
| `static int survival_session` | [255](../../../ports/runtime/battle_state.c#L255) | `static int survival_session,survival_waiting;` |
| `static PortSurvivalSummary survival_summary` | [256](../../../ports/runtime/battle_state.c#L256) | `static PortSurvivalSummary survival_summary;` |
| `static PlayRecords survival_original_records` | [258](../../../ports/runtime/battle_state.c#L258) | `static PlayRecords survival_original_records;` |
| `static SaveGameFlagsMid survival_original_flags` | [259](../../../ports/runtime/battle_state.c#L259) | `static SaveGameFlagsMid survival_original_flags;` |
| `extern u8 gGameFlagsLow[GAME_FLAGS_LOW_SIZE]` | [260](../../../ports/runtime/battle_state.c#L260) | `extern u8 gGameFlagsLow[GAME_FLAGS_LOW_SIZE];` |
| `static u8 survival_original_low[GAME_FLAGS_LOW_SIZE]` | [261](../../../ports/runtime/battle_state.c#L261) | `static u8 survival_original_low[GAME_FLAGS_LOW_SIZE];` |
| `static Unk_022a7b80 survival_original_run` | [262](../../../ports/runtime/battle_state.c#L262) | `static Unk_022a7b80 survival_original_run;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `PortNative_ValidateMapData` ([40–50](../../../ports/runtime/battle_state.c#L40-L50)): `unsigned i` ([41](../../../ports/runtime/battle_state.c#L41))
- `port_battle_apply_design_terrain` ([81–106](../../../ports/runtime/battle_state.c#L81-L106)): `u16 codes[32]` ([84](../../../ports/runtime/battle_state.c#L84)); `unsigned code` ([91](../../../ports/runtime/battle_state.c#L91))
- `port_battle_campaign_second_map` ([149–153](../../../ports/runtime/battle_state.c#L149-L153)): `unsigned second` ([151](../../../ports/runtime/battle_state.c#L151))
- `port_battle_versus_ds_map` ([154–158](../../../ports/runtime/battle_state.c#L154-L158)): `unsigned category` ([156](../../../ports/runtime/battle_state.c#L156))
- `prepare_two_maps` ([172–204](../../../ports/runtime/battle_state.c#L172-L204)): `Unk_02080440 *saved` ([173](../../../ports/runtime/battle_state.c#L173)); `Unk_027c0280 *saved_gfx` ([174](../../../ports/runtime/battle_state.c#L174)); `unsigned i` ([175](../../../ports/runtime/battle_state.c#L175))
- `port_battle_prepare_hard_campaign` ([212–221](../../../ports/runtime/battle_state.c#L212-L221)): `unsigned second` ([216](../../../ports/runtime/battle_state.c#L216))
- `survival_read_checkpoint` ([272–281](../../../ports/runtime/battle_state.c#L272-L281)): `int battle` ([273](../../../ports/runtime/battle_state.c#L273))
- `port_survival_can_resume` ([282](../../../ports/runtime/battle_state.c#L282)): `Unk_022a7b80 run` ([282](../../../ports/runtime/battle_state.c#L282))
- `port_survival_resume` ([283–288](../../../ports/runtime/battle_state.c#L283-L288)): `Unk_022a7b80 run` ([284](../../../ports/runtime/battle_state.c#L284)); `int kind` ([284](../../../ports/runtime/battle_state.c#L284))
- `port_survival_save_battle` ([289–296](../../../ports/runtime/battle_state.c#L289-L296)): `Unk_022a7b80 before` ([291](../../../ports/runtime/battle_state.c#L291))
- `port_survival_start` ([297–304](../../../ports/runtime/battle_state.c#L297-L304)): `static const unsigned unlock[]` ([298](../../../ports/runtime/battle_state.c#L298))
- `port_survival_remaining` ([311–317](../../../ports/runtime/battle_state.c#L311-L317)): `unsigned cost` ([316](../../../ports/runtime/battle_state.c#L316))
- `port_survival_prepare` ([322–357](../../../ports/runtime/battle_state.c#L322-L357)): `unsigned map` ([323](../../../ports/runtime/battle_state.c#L323)); `const MapHeader *h` ([325](../../../ports/runtime/battle_state.c#L325)); `unsigned objects` ([344](../../../ports/runtime/battle_state.c#L344))
- `survival_record_win` ([360–377](../../../ports/runtime/battle_state.c#L360-L377)): `unsigned mode` ([361](../../../ports/runtime/battle_state.c#L361)); `u32 words[3]` ([363](../../../ports/runtime/battle_state.c#L363)); `const Player *p` ([364](../../../ports/runtime/battle_state.c#L364)); `unsigned co` ([365](../../../ports/runtime/battle_state.c#L365)); `unsigned value` ([366](../../../ports/runtime/battle_state.c#L366)); `unsigned value` ([369](../../../ports/runtime/battle_state.c#L369)); `unsigned value` ([372](../../../ports/runtime/battle_state.c#L372))
- `port_survival_finish` ([378–407](../../../ports/runtime/battle_state.c#L378-L407)): `PlayRecords previous` ([380](../../../ports/runtime/battle_state.c#L380)); `SaveGameFlagsMid flags` ([380](../../../ports/runtime/battle_state.c#L380)); `Unk_022a7b80 run` ([380](../../../ports/runtime/battle_state.c#L380)); `unsigned mode` ([382](../../../ports/runtime/battle_state.c#L382)); `static const unsigned counters[]` ([382](../../../ports/runtime/battle_state.c#L382)); `unsigned complete` ([385](../../../ports/runtime/battle_state.c#L385)); `int next` ([388](../../../ports/runtime/battle_state.c#L388)); `PortSurvivalSummary summary` ([389](../../../ports/runtime/battle_state.c#L389))
- `port_war_second_map` ([411–415](../../../ports/runtime/battle_state.c#L411-L415)): `unsigned second` ([413](../../../ports/runtime/battle_state.c#L413))
- `port_war_choose_cos` ([420–429](../../../ports/runtime/battle_state.c#L420-L429)): `unsigned old` ([425](../../../ports/runtime/battle_state.c#L425)); `int ok` ([426](../../../ports/runtime/battle_state.c#L426))
- `port_war_prepare` ([430–473](../../../ports/runtime/battle_state.c#L430-L473)): `const MapHeader *h` ([432](../../../ports/runtime/battle_state.c#L432)); `unsigned second` ([432](../../../ports/runtime/battle_state.c#L432)); `const MapHeader *sh` ([447](../../../ports/runtime/battle_state.c#L447))
- `port_war_deploy` ([474–494](../../../ports/runtime/battle_state.c#L474-L494)): `Player *p` ([476](../../../ports/runtime/battle_state.c#L476)); `unsigned linked` ([476](../../../ports/runtime/battle_state.c#L476))
- `port_war_record_result` ([495–517](../../../ports/runtime/battle_state.c#L495-L517)): `unsigned map` ([497](../../../ports/runtime/battle_state.c#L497)); `PlayRecords previous` ([499](../../../ports/runtime/battle_state.c#L499)); `WarRoomRecord *table` ([502](../../../ports/runtime/battle_state.c#L502)); `unsigned score` ([503](../../../ports/runtime/battle_state.c#L503)); `u32 *counter` ([511](../../../ports/runtime/battle_state.c#L511))
