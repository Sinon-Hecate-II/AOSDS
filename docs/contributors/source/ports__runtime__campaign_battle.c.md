# `ports/runtime/campaign_battle.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/campaign_battle.c) · 690 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `void port_campaign_enable_linked(int enabled)` | [47–54](../../../ports/runtime/campaign_battle.c#L47-L54) | — |
| `static void linked_story_completed(unsigned won,void *context)` | [56–60](../../../ports/runtime/campaign_battle.c#L56-L60) | `port_front_campaign_return` |
| `static CampaignUnitHistory *current_unit_history(void)` | [70–73](../../../ports/runtime/campaign_battle.c#L70-L73) | `port_two_front_active`, `port_two_front_current` |
| `static void remember_units(void)` | [75–82](../../../ports/runtime/campaign_battle.c#L75-L82) | `current_unit_history` |
| `int port_campaign_map(unsigned map)` | [109–113](../../../ports/runtime/campaign_battle.c#L109-L113) | — |
| `int port_campaign_playable(unsigned map)` | [114–123](../../../ports/runtime/campaign_battle.c#L114-L123) | `port_campaign_map`, `port_battle_campaign_second_map` |
| `void port_campaign_reset(void)` | [124–125](../../../ports/runtime/campaign_battle.c#L124-L125) | `port_campaign_finale_reset`, `port_satellite_view_reset`, `port_campaign_experience_reset`, `port_audio_music_fade`, `memset`, `port_front_event_close` |
| `int port_campaign_active(void)` | [126](../../../ports/runtime/campaign_battle.c#L126) | — |
| `int port_campaign_linked(void)` | [127](../../../ports/runtime/campaign_battle.c#L127) | — |
| `int port_campaign_busy(void)` | [128–135](../../../ports/runtime/campaign_battle.c#L128-L135) | `port_campaign_satellite_busy`, `port_satellite_view_busy`, `port_campaign_heal_view_pending`, `PortBlast_ScriptedMissilePending`, `EventScript_IsRunning` |
| `int port_survival_intro_active(void)` | [136](../../../ports/runtime/campaign_battle.c#L136) | — |
| `unsigned port_campaign_text_id(void)` | [137](../../../ports/runtime/campaign_battle.c#L137) | — |
| `unsigned port_campaign_music(unsigned fallback)` | [138](../../../ports/runtime/campaign_battle.c#L138) | — |
| `static void campaign_set_song(unsigned track)` | [139–144](../../../ports/runtime/campaign_battle.c#L139-L144) | `port_audio_music_fade` |
| `static int prepare_linked_story(unsigned main_map,unsigned second_map)` | [148–189](../../../ports/runtime/campaign_battle.c#L148-L189) | `port_front_campaign_hard`, `port_battle_prepare_hard_campaign`, `port_battle_prepare_two_maps`, `port_front_campaign_loaded`, `SetupMapRules`, `Map_LoadHeaderSetup`, `port_front_campaign_slot_co`, `port_co_set_pair`, `port_campaign_objects_setup`, `Map_RebuildUnitTiles`, `port_campaign_skill_apply`, `port_co_refresh`, `memset` |
| `int port_campaign_prepare(unsigned map)` | [190–228](../../../ports/runtime/campaign_battle.c#L190-L228) | `port_campaign_playable`, `port_battle_campaign_checkpoint_reset`, `port_campaign_reset`, `port_battle_campaign_second_map`, `prepare_linked_story`, `port_front_campaign_hard`, `port_battle_prepare_hard_campaign`, `port_battle_prepare`, `memset`, `port_campaign_satellite_reset`, `port_front_campaign_loaded`, `SetupMapRules`, `Map_LoadHeaderSetup`, `port_battle_no_co_init`, `port_front_campaign_slot_co`, `port_co_set_pair`, `port_diagnostic`, `port_task_fault` |
| `int port_campaign_resume(void)` | [229–269](../../../ports/runtime/campaign_battle.c#L229-L269) | `port_two_front_current`, `port_campaign_map`, `port_campaign_reset`, `port_front_campaign_loaded`, `port_front_campaign_restore_slot`, `port_two_front_active`, `port_battle_campaign_second_map`, `port_match_start`, `campaign_set_song`, `remember_units`, `port_campaign_satellite_destroyed`, `port_satellite_view_show` |
| `static const MapScript *script(void)` | [270–279](../../../ports/runtime/campaign_battle.c#L270-L279) | `port_two_front_current` |
| `static void run(const EventTrigger *list,MapUnit *unit,int id)` | [280](../../../ports/runtime/campaign_battle.c#L280) | `EventTriggers_Run` |
| `void func_020f5878(int x, int y)` | [282–285](../../../ports/runtime/campaign_battle.c#L282-L285) | `port_camera_scroll_tile` |
| `void port_campaign_turn(void)` | [287–297](../../../ports/runtime/campaign_battle.c#L287-L297) | `script`, `remember_units`, `port_campaign_objects_turn`, `run`, `campaign_set_song` |
| `int port_survival_events_begin(int intro)` | [300–311](../../../ports/runtime/campaign_battle.c#L300-L311) | `port_native_campaign_load`, `port_campaign_reset`, `port_day_banner_reset`, `run` |
| `int port_campaign_begin(void)` | [312–324](../../../ports/runtime/campaign_battle.c#L312-L324) | `port_native_campaign_load`, `port_campaign_map`, `port_campaign_begin_linked`, `port_front_campaign_loaded`, `port_match_start`, `port_campaign_turn` |
| `int port_campaign_begin_linked(const PortLinkedCampaign *mission)` | [325–355](../../../ports/runtime/campaign_battle.c#L325-L355) | `port_native_campaign_load`, `port_two_front_active`, `port_campaign_reset`, `port_two_front_begin`, `script`, `run`, `port_campaign_turn` |
| `void port_campaign_selected(MapUnit *unit)` | [357](../../../ports/runtime/campaign_battle.c#L357) | `script`, `run` |
| `int port_campaign_menu(unsigned id,MapUnit *unit)` | [358](../../../ports/runtime/campaign_battle.c#L358) | `script`, `EventTriggers_Run` |
| `void port_campaign_terms(void)` | [359–361](../../../ports/runtime/campaign_battle.c#L359-L361) | `port_two_front_current`, `EventScript_StartOrQueue` |
| `int port_campaign_has_intel_script(int hint)` | [362–367](../../../ports/runtime/campaign_battle.c#L362-L367) | `port_two_front_current` |
| `void port_campaign_hint(void)` | [369–374](../../../ports/runtime/campaign_battle.c#L369-L374) | `port_campaign_has_intel_script`, `port_two_front_current`, `EventScript_StartOrQueue` |
| `static void stop(EventScriptSlot *slot)` | [376](../../../ports/runtime/campaign_battle.c#L376) | `memset` |
| `static BOOL command(s16 index)` | [377–484](../../../ports/runtime/campaign_battle.c#L377-L484) | `int`, `EventScript_JumpIfCos`, `port_two_front_active`, `LinkPlayers_DefeatTeam`, `port_match_check`, `port_camera_scroll_tile`, `port_task_fault`, `EventScript_SetTimeLimit`, `EventScript_ClearTimeLimit`, `EventScript_SkipUnlessCo`, `port_unit_audio_effect`, `port_satellite_view_show`, `port_campaign_finale_effect_busy`, `void`, `stop`, `port_map_camera_follow`, `GameFlag_Set`, `GameFlag_IsSet` |
| `int port_campaign_tick(unsigned held)` | [486–562](../../../ports/runtime/campaign_battle.c#L486-L562) | `port_satellite_view_tick`, `port_day_banner_active`, `PortBlast_ScriptedMissilePending`, `port_match_finished`, `script`, `EventTriggers_Run`, `Counter_IncrementCapped`, `port_satellite_view_busy`, `port_campaign_satellite_busy`, `port_campaign_satellite_tick`, `port_cutscene_active`, `port_battle_motion_active`, `port_camera_busy`, `port_campaign_busy`, `port_menu_active`, `current_unit_history`, `run`, `Game_EnterState20` |
| `int port_campaign_draw(u32 *pixels)` | [563–567](../../../ports/runtime/campaign_battle.c#L563-L567) | `port_feedback_marker`, `port_front_event_draw` |
| `int port_campaign_draw_field_scene(u32 *pixels)` | [568–571](../../../ports/runtime/campaign_battle.c#L568-L571) | `port_satellite_view_busy`, `port_satellite_view_draw` |
| `int port_campaign_draw_upper(u32 *pixels)` | [572–599](../../../ports/runtime/campaign_battle.c#L572-L599) | `port_front_survival_intro_wall`, `port_menu_active`, `port_satellite_view_busy`, `port_satellite_view_draw`, `TimeLimit_GetRemaining`, `snprintf`, `port_campaign_satellite_missiles_left`, `port_campaign_satellite_nearly_charged`, `port_ui_text` |
| `int port_campaign_return(void)` | [600–622](../../../ports/runtime/campaign_battle.c#L600-L622) | `port_two_front_current`, `port_match_finished`, `port_campaign_busy`, `port_match_winner`, `port_campaign_experience_commit`, `port_campaign_reset`, `completed`, `port_front_campaign_return` |
| `void port_campaign_leave(void)` | [624–632](../../../ports/runtime/campaign_battle.c#L624-L632) | `port_campaign_setup_active`, `port_campaign_reset`, `port_front_campaign_return`, `port_front_resume` |
| `BOOL EventCmd_Jump(s16 index)` | [635](../../../ports/runtime/campaign_battle.c#L635) | — |
| `void func_020eee1c(int x,int y,int damage,void *parent)` | [636–643](../../../ports/runtime/campaign_battle.c#L636-L643) | `PortBlast_ScriptedMissileStart`, `port_task_fault` |
| `int port_campaign_check_pointer(void)` | [645](../../../ports/runtime/campaign_battle.c#L645) | — |
| `void LinkPlayerDefeatTask_Create(int player, int reason)` | [647–652](../../../ports/runtime/campaign_battle.c#L647-L652) | `LinkPlayer_MarkDefeated`, `port_match_check` |
| `int port_campaign_setup_active(void)` | [654–658](../../../ports/runtime/campaign_battle.c#L654-L658) | — |
| `int port_campaign_apply_setup(void)` | [660–676](../../../ports/runtime/campaign_battle.c#L660-L676) | `port_front_campaign_slot_co`, `port_co_set_pair`, `port_campaign_skill_apply` |
| `int port_campaign_deploy(void)` | [678–690](../../../ports/runtime/campaign_battle.c#L678-L690) | `port_campaign_setup_active`, `port_campaign_apply_setup`, `port_turn_start_battle`, `port_campaign_begin` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static int active` | [43](../../../ports/runtime/campaign_battle.c#L43) | `static int active,debrief,dialogue,window,armed,survival_events,survival_intro;` |
| `static unsigned survival_intro_age` | [44](../../../ports/runtime/campaign_battle.c#L44) | `static unsigned survival_intro_age;` |
| `static int linked_campaign_enabled` | [45](../../../ports/runtime/campaign_battle.c#L45) | `static int linked_campaign_enabled;` |
| `static unsigned picture` | [61](../../../ports/runtime/campaign_battle.c#L61) | `static unsigned picture,song,last_keys,text_id,window_screen,window_army=1,fade_left,muted_song;` |
| `static CampaignUnitHistory unit_history[2]` | [67](../../../ports/runtime/campaign_battle.c#L67) | `static CampaignUnitHistory unit_history[2];` |
| `static PortLinkedCampaign linked_mission` | [68](../../../ports/runtime/campaign_battle.c#L68) | `static PortLinkedCampaign linked_mission;` |
| `static unsigned helper_count` | [84](../../../ports/runtime/campaign_battle.c#L84) | `static unsigned helper_count,timer_scene;` |
| `extern u8 gGameFlagsLow[4]` | [106](../../../ports/runtime/campaign_battle.c#L106) | `extern u8 gGameFlagsLow[4];` |
| `extern s16 gEventScriptOwnsInput` | [107](../../../ports/runtime/campaign_battle.c#L107) | `extern s16 gEventScriptOwnsInput;extern u16 gEventScriptKeys;` |
| `extern u16 gEventScriptKeys` | [107](../../../ports/runtime/campaign_battle.c#L107) | `extern u16 gEventScriptKeys;` |
| `EventCmdFunc data_021585c0[EVENT_OP_COUNT]` | [485](../../../ports/runtime/campaign_battle.c#L485) | `EventCmdFunc data_021585c0[EVENT_OP_COUNT];` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `current_unit_history` ([70–73](../../../ports/runtime/campaign_battle.c#L70-L73)): `unsigned front` ([71](../../../ports/runtime/campaign_battle.c#L71))
- `remember_units` ([75–82](../../../ports/runtime/campaign_battle.c#L75-L82)): `CampaignUnitHistory *history` ([76](../../../ports/runtime/campaign_battle.c#L76)); `const MapUnit *unit` ([78](../../../ports/runtime/campaign_battle.c#L78))
- `port_campaign_playable` ([114–123](../../../ports/runtime/campaign_battle.c#L114-L123)): `unsigned second` ([121](../../../ports/runtime/campaign_battle.c#L121))
- `prepare_linked_story` ([148–189](../../../ports/runtime/campaign_battle.c#L148-L189)): `int hard` ([150](../../../ports/runtime/campaign_battle.c#L150)); `const unsigned map` ([158](../../../ports/runtime/campaign_battle.c#L158)); `const MapHeader *header` ([159](../../../ports/runtime/campaign_battle.c#L159)); `unsigned co` ([169](../../../ports/runtime/campaign_battle.c#L169)); `unsigned controller` ([170](../../../ports/runtime/campaign_battle.c#L170))
- `port_campaign_prepare` ([190–228](../../../ports/runtime/campaign_battle.c#L190-L228)): `unsigned second` ([194](../../../ports/runtime/campaign_battle.c#L194)); `int hard` ([196](../../../ports/runtime/campaign_battle.c#L196)); `unsigned co` ([208](../../../ports/runtime/campaign_battle.c#L208)); `unsigned partner` ([209](../../../ports/runtime/campaign_battle.c#L209))
- `port_campaign_resume` ([229–269](../../../ports/runtime/campaign_battle.c#L229-L269)): `unsigned front` ([230](../../../ports/runtime/campaign_battle.c#L230)); `unsigned map` ([231](../../../ports/runtime/campaign_battle.c#L231)); `unsigned partner` ([238](../../../ports/runtime/campaign_battle.c#L238))
- `port_campaign_turn` ([287–297](../../../ports/runtime/campaign_battle.c#L287-L297)): `const MapScript *s` ([292](../../../ports/runtime/campaign_battle.c#L292))
- `port_survival_events_begin` ([300–311](../../../ports/runtime/campaign_battle.c#L300-L311)): `const MapScript *s` ([302](../../../ports/runtime/campaign_battle.c#L302))
- `port_campaign_begin` ([312–324](../../../ports/runtime/campaign_battle.c#L312-L324)): `unsigned map` ([314](../../../ports/runtime/campaign_battle.c#L314)); `const PortLinkedCampaign mission` ([316](../../../ports/runtime/campaign_battle.c#L316))
- `port_campaign_begin_linked` ([325–355](../../../ports/runtime/campaign_battle.c#L325-L355)): `PortLinkedCampaign config` ([336](../../../ports/runtime/campaign_battle.c#L336)); `const MapScript *current_script` ([343](../../../ports/runtime/campaign_battle.c#L343))
- `port_campaign_selected` ([357](../../../ports/runtime/campaign_battle.c#L357)): `const MapScript *s` ([357](../../../ports/runtime/campaign_battle.c#L357))
- `port_campaign_menu` ([358](../../../ports/runtime/campaign_battle.c#L358)): `const MapScript *s` ([358](../../../ports/runtime/campaign_battle.c#L358))
- `port_campaign_terms` ([359–361](../../../ports/runtime/campaign_battle.c#L359-L361)): `unsigned map` ([360](../../../ports/runtime/campaign_battle.c#L360))
- `port_campaign_has_intel_script` ([362–367](../../../ports/runtime/campaign_battle.c#L362-L367)): `unsigned map` ([365](../../../ports/runtime/campaign_battle.c#L365))
- `port_campaign_hint` ([369–374](../../../ports/runtime/campaign_battle.c#L369-L374)): `unsigned map` ([372](../../../ports/runtime/campaign_battle.c#L372))
- `command` ([377–484](../../../ports/runtime/campaign_battle.c#L377-L484)): `EventScriptSlot *slot` ([378](../../../ports/runtime/campaign_battle.c#L378)); `const EventScriptCommand *pc` ([378](../../../ports/runtime/campaign_battle.c#L378)); `unsigned player` ([387](../../../ports/runtime/campaign_battle.c#L387)); `int front` ([388](../../../ports/runtime/campaign_battle.c#L388)); `unsigned player` ([398](../../../ports/runtime/campaign_battle.c#L398)); `unsigned p` ([453](../../../ports/runtime/campaign_battle.c#L453)); `unsigned player` ([473](../../../ports/runtime/campaign_battle.c#L473))
- `port_campaign_tick` ([486–562](../../../ports/runtime/campaign_battle.c#L486-L562)): `const MapScript *s` ([497](../../../ports/runtime/campaign_battle.c#L497)); `int fired` ([498](../../../ports/runtime/campaign_battle.c#L498)); `unsigned pressed` ([505](../../../ports/runtime/campaign_battle.c#L505)); `const MapScript *s` ([508](../../../ports/runtime/campaign_battle.c#L508)); `CampaignUnitHistory *history` ([510](../../../ports/runtime/campaign_battle.c#L510)); `MapUnit *unit` ([512](../../../ports/runtime/campaign_battle.c#L512)); `unsigned waited` ([513](../../../ports/runtime/campaign_battle.c#L513)); `MapUnit *saved_actor` ([516](../../../ports/runtime/campaign_battle.c#L516)); `const MapScript *current_script` ([532](../../../ports/runtime/campaign_battle.c#L532)); `int consumed` ([538](../../../ports/runtime/campaign_battle.c#L538)); `const EventScriptCommand *next` ([545](../../../ports/runtime/campaign_battle.c#L545))
- `port_campaign_draw_upper` ([572–599](../../../ports/runtime/campaign_battle.c#L572-L599)): `u32 frames` ([578](../../../ports/runtime/campaign_battle.c#L578)); `char text[24]` ([582](../../../ports/runtime/campaign_battle.c#L582)); `unsigned seconds` ([583](../../../ports/runtime/campaign_battle.c#L583)); `unsigned satellite` ([584](../../../ports/runtime/campaign_battle.c#L584)); `unsigned top` ([585](../../../ports/runtime/campaign_battle.c#L585)); `u32 color` ([593](../../../ports/runtime/campaign_battle.c#L593))
- `port_campaign_return` ([600–622](../../../ports/runtime/campaign_battle.c#L600-L622)): `PortLinkedCampaign completed_mission` ([608](../../../ports/runtime/campaign_battle.c#L608)); `unsigned won` ([609](../../../ports/runtime/campaign_battle.c#L609)); `unsigned won` ([617](../../../ports/runtime/campaign_battle.c#L617))
- `port_campaign_leave` ([624–632](../../../ports/runtime/campaign_battle.c#L624-L632)): `int return_to_mission_map` ([625](../../../ports/runtime/campaign_battle.c#L625))
- `port_campaign_apply_setup` ([660–676](../../../ports/runtime/campaign_battle.c#L660-L676)): `unsigned front` ([662](../../../ports/runtime/campaign_battle.c#L662)); `unsigned fronts` ([663](../../../ports/runtime/campaign_battle.c#L663)); `unsigned first` ([667](../../../ports/runtime/campaign_battle.c#L667)); `unsigned second` ([668](../../../ports/runtime/campaign_battle.c#L668))
- `port_campaign_deploy` ([678–690](../../../ports/runtime/campaign_battle.c#L678-L690)): `unsigned front` ([681](../../../ports/runtime/campaign_battle.c#L681)); `unsigned fronts` ([682](../../../ports/runtime/campaign_battle.c#L682))
