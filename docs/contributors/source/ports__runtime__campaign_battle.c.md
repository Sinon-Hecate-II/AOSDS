# `ports/runtime/campaign_battle.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/campaign_battle.c) · 746 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `void port_campaign_enable_linked(int enabled)` | [48–55](../../../ports/runtime/campaign_battle.c#L48-L55) | — |
| `static void linked_story_completed(unsigned won,void *context)` | [57–61](../../../ports/runtime/campaign_battle.c#L57-L61) | `port_front_campaign_return` |
| `static CampaignUnitHistory *current_unit_history(void)` | [71–74](../../../ports/runtime/campaign_battle.c#L71-L74) | `port_two_front_active`, `port_two_front_current` |
| `static void remember_units(void)` | [76–83](../../../ports/runtime/campaign_battle.c#L76-L83) | `current_unit_history` |
| `int port_campaign_map(unsigned map)` | [111–115](../../../ports/runtime/campaign_battle.c#L111-L115) | — |
| `int port_campaign_playable(unsigned map)` | [116–125](../../../ports/runtime/campaign_battle.c#L116-L125) | `port_campaign_map`, `port_battle_campaign_second_map` |
| `void port_campaign_reset(void)` | [126–127](../../../ports/runtime/campaign_battle.c#L126-L127) | `port_campaign_finale_reset`, `port_satellite_view_reset`, `port_campaign_experience_reset`, `port_audio_music_fade`, `memset`, `port_front_event_close` |
| `int port_campaign_active(void)` | [128](../../../ports/runtime/campaign_battle.c#L128) | — |
| `int port_campaign_linked(void)` | [129](../../../ports/runtime/campaign_battle.c#L129) | — |
| `int port_campaign_busy(void)` | [130–137](../../../ports/runtime/campaign_battle.c#L130-L137) | `port_campaign_satellite_busy`, `port_satellite_view_busy`, `port_campaign_heal_view_pending`, `PortBlast_ScriptedMissilePending`, `EventScript_IsRunning` |
| `int port_survival_intro_active(void)` | [138](../../../ports/runtime/campaign_battle.c#L138) | — |
| `unsigned port_campaign_text_id(void)` | [139](../../../ports/runtime/campaign_battle.c#L139) | — |
| `unsigned port_campaign_music(unsigned fallback)` | [140](../../../ports/runtime/campaign_battle.c#L140) | — |
| `static void campaign_set_song(unsigned track)` | [141–146](../../../ports/runtime/campaign_battle.c#L141-L146) | `port_audio_music_fade` |
| `static int prepare_linked_story(unsigned main_map,unsigned second_map)` | [150–191](../../../ports/runtime/campaign_battle.c#L150-L191) | `port_front_campaign_hard`, `port_battle_prepare_hard_campaign`, `port_battle_prepare_two_maps`, `port_front_campaign_loaded`, `SetupMapRules`, `Map_LoadHeaderSetup`, `port_front_campaign_slot_co`, `port_co_set_pair`, `port_campaign_objects_setup`, `Map_RebuildUnitTiles`, `port_campaign_skill_apply`, `port_co_refresh`, `memset` |
| `int port_campaign_prepare(unsigned map)` | [192–230](../../../ports/runtime/campaign_battle.c#L192-L230) | `port_campaign_playable`, `port_battle_campaign_checkpoint_reset`, `port_campaign_reset`, `port_battle_campaign_second_map`, `prepare_linked_story`, `port_front_campaign_hard`, `port_battle_prepare_hard_campaign`, `port_battle_prepare`, `memset`, `port_campaign_satellite_reset`, `port_front_campaign_loaded`, `SetupMapRules`, `Map_LoadHeaderSetup`, `port_battle_no_co_init`, `port_front_campaign_slot_co`, `port_co_set_pair`, `port_diagnostic`, `port_task_fault` |
| `int port_campaign_resume(void)` | [231–271](../../../ports/runtime/campaign_battle.c#L231-L271) | `port_two_front_current`, `port_campaign_map`, `port_campaign_reset`, `port_front_campaign_loaded`, `port_front_campaign_restore_slot`, `port_two_front_active`, `port_battle_campaign_second_map`, `port_match_start`, `campaign_set_song`, `remember_units`, `port_campaign_satellite_destroyed`, `port_satellite_view_show` |
| `static const MapScript *script(void)` | [272–281](../../../ports/runtime/campaign_battle.c#L272-L281) | `port_two_front_current` |
| `static void run(const EventTrigger *list,MapUnit *unit,int id)` | [282](../../../ports/runtime/campaign_battle.c#L282) | `EventTriggers_Run` |
| `void func_020f5878(int x, int y)` | [284–287](../../../ports/runtime/campaign_battle.c#L284-L287) | `port_camera_scroll_tile` |
| `void port_campaign_turn(void)` | [289–299](../../../ports/runtime/campaign_battle.c#L289-L299) | `script`, `remember_units`, `port_campaign_objects_turn`, `run`, `campaign_set_song` |
| `int port_survival_events_begin(int intro)` | [302–313](../../../ports/runtime/campaign_battle.c#L302-L313) | `port_native_campaign_load`, `port_campaign_reset`, `port_day_banner_reset`, `run` |
| `int port_campaign_begin(void)` | [314–326](../../../ports/runtime/campaign_battle.c#L314-L326) | `port_native_campaign_load`, `port_campaign_map`, `port_campaign_begin_linked`, `port_front_campaign_loaded`, `port_match_start`, `port_campaign_turn` |
| `int port_campaign_begin_linked(const PortLinkedCampaign *mission)` | [327–357](../../../ports/runtime/campaign_battle.c#L327-L357) | `port_native_campaign_load`, `port_two_front_active`, `port_campaign_reset`, `port_two_front_begin`, `script`, `run`, `port_campaign_turn` |
| `void port_campaign_selected(MapUnit *unit)` | [359](../../../ports/runtime/campaign_battle.c#L359) | `script`, `run` |
| `int port_campaign_menu(unsigned id,MapUnit *unit)` | [360](../../../ports/runtime/campaign_battle.c#L360) | `script`, `EventTriggers_Run` |
| `void port_campaign_terms(void)` | [361–363](../../../ports/runtime/campaign_battle.c#L361-L363) | `port_two_front_current`, `EventScript_StartOrQueue` |
| `int port_campaign_has_intel_script(int hint)` | [364–369](../../../ports/runtime/campaign_battle.c#L364-L369) | `port_two_front_current` |
| `void port_campaign_hint(void)` | [371–376](../../../ports/runtime/campaign_battle.c#L371-L376) | `port_campaign_has_intel_script`, `port_two_front_current`, `EventScript_StartOrQueue` |
| `static int campaign_dialogue_skip_allowed(void)` | [382–393](../../../ports/runtime/campaign_battle.c#L382-L393) | `port_campaign_finale_choice` |
| `static void campaign_finish_dialogue(int skipping)` | [395–407](../../../ports/runtime/campaign_battle.c#L395-L407) | `port_front_event_close` |
| `static void stop(EventScriptSlot *slot)` | [409](../../../ports/runtime/campaign_battle.c#L409) | `memset` |
| `static BOOL command(s16 index)` | [410–529](../../../ports/runtime/campaign_battle.c#L410-L529) | `port_event_skip_command`, `int`, `EventScript_JumpIfCos`, `port_two_front_active`, `LinkPlayers_DefeatTeam`, `port_match_check`, `port_camera_scroll_tile`, `port_task_fault`, `EventScript_SetTimeLimit`, `EventScript_ClearTimeLimit`, `EventScript_SkipUnlessCo`, `port_unit_audio_effect`, `port_satellite_view_show`, `port_campaign_finale_effect_busy`, `void`, `stop`, `port_map_camera_follow`, `GameFlag_Set` |
| `int port_campaign_tick(unsigned held)` | [531–618](../../../ports/runtime/campaign_battle.c#L531-L618) | `port_satellite_view_tick`, `port_day_banner_active`, `PortBlast_ScriptedMissilePending`, `port_match_finished`, `script`, `EventTriggers_Run`, `Counter_IncrementCapped`, `port_satellite_view_busy`, `port_campaign_satellite_busy`, `port_campaign_satellite_tick`, `port_cutscene_active`, `port_battle_motion_active`, `port_camera_busy`, `port_campaign_busy`, `port_menu_active`, `current_unit_history`, `run`, `Game_EnterState20` |
| `int port_campaign_draw(u32 *pixels)` | [619–623](../../../ports/runtime/campaign_battle.c#L619-L623) | `port_feedback_marker`, `port_front_event_draw` |
| `int port_campaign_draw_field_scene(u32 *pixels)` | [624–627](../../../ports/runtime/campaign_battle.c#L624-L627) | `port_satellite_view_busy`, `port_satellite_view_draw` |
| `int port_campaign_draw_upper(u32 *pixels)` | [628–655](../../../ports/runtime/campaign_battle.c#L628-L655) | `port_front_survival_intro_wall`, `port_menu_active`, `port_satellite_view_busy`, `port_satellite_view_draw`, `TimeLimit_GetRemaining`, `snprintf`, `port_campaign_satellite_missiles_left`, `port_campaign_satellite_nearly_charged`, `port_ui_text` |
| `int port_campaign_return(void)` | [656–678](../../../ports/runtime/campaign_battle.c#L656-L678) | `port_two_front_current`, `port_match_finished`, `port_campaign_busy`, `port_match_winner`, `port_campaign_experience_commit`, `port_campaign_reset`, `completed`, `port_front_campaign_return` |
| `void port_campaign_leave(void)` | [680–688](../../../ports/runtime/campaign_battle.c#L680-L688) | `port_campaign_setup_active`, `port_campaign_reset`, `port_front_campaign_return`, `port_front_resume` |
| `BOOL EventCmd_Jump(s16 index)` | [691](../../../ports/runtime/campaign_battle.c#L691) | — |
| `void func_020eee1c(int x,int y,int damage,void *parent)` | [692–699](../../../ports/runtime/campaign_battle.c#L692-L699) | `PortBlast_ScriptedMissileStart`, `port_task_fault` |
| `int port_campaign_check_pointer(void)` | [701](../../../ports/runtime/campaign_battle.c#L701) | — |
| `void LinkPlayerDefeatTask_Create(int player, int reason)` | [703–708](../../../ports/runtime/campaign_battle.c#L703-L708) | `LinkPlayer_MarkDefeated`, `port_match_check` |
| `int port_campaign_setup_active(void)` | [710–714](../../../ports/runtime/campaign_battle.c#L710-L714) | — |
| `int port_campaign_apply_setup(void)` | [716–732](../../../ports/runtime/campaign_battle.c#L716-L732) | `port_front_campaign_slot_co`, `port_co_set_pair`, `port_campaign_skill_apply` |
| `int port_campaign_deploy(void)` | [734–746](../../../ports/runtime/campaign_battle.c#L734-L746) | `port_campaign_setup_active`, `port_campaign_apply_setup`, `port_turn_start_battle`, `port_campaign_begin` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static int active` | [44](../../../ports/runtime/campaign_battle.c#L44) | `static int active,debrief,dialogue,window,armed,survival_events,survival_intro;` |
| `static unsigned survival_intro_age` | [45](../../../ports/runtime/campaign_battle.c#L45) | `static unsigned survival_intro_age;` |
| `static int linked_campaign_enabled` | [46](../../../ports/runtime/campaign_battle.c#L46) | `static int linked_campaign_enabled;` |
| `static unsigned picture` | [62](../../../ports/runtime/campaign_battle.c#L62) | `static unsigned picture,song,last_keys,text_id,window_screen,window_army=1,fade_left,muted_song;` |
| `static CampaignUnitHistory unit_history[2]` | [68](../../../ports/runtime/campaign_battle.c#L68) | `static CampaignUnitHistory unit_history[2];` |
| `static PortLinkedCampaign linked_mission` | [69](../../../ports/runtime/campaign_battle.c#L69) | `static PortLinkedCampaign linked_mission;` |
| `static unsigned helper_count` | [85](../../../ports/runtime/campaign_battle.c#L85) | `static unsigned helper_count,timer_scene;` |
| `extern u8 gGameFlagsLow[4]` | [107](../../../ports/runtime/campaign_battle.c#L107) | `extern u8 gGameFlagsLow[4];` |
| `extern s16 gEventScriptOwnsInput` | [108](../../../ports/runtime/campaign_battle.c#L108) | `extern s16 gEventScriptOwnsInput;extern u16 gEventScriptKeys;` |
| `extern u16 gEventScriptKeys` | [108](../../../ports/runtime/campaign_battle.c#L108) | `extern u16 gEventScriptKeys;` |
| `EventCmdFunc data_021585c0[EVENT_OP_COUNT]` | [530](../../../ports/runtime/campaign_battle.c#L530) | `EventCmdFunc data_021585c0[EVENT_OP_COUNT];` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `current_unit_history` ([71–74](../../../ports/runtime/campaign_battle.c#L71-L74)): `unsigned front` ([72](../../../ports/runtime/campaign_battle.c#L72))
- `remember_units` ([76–83](../../../ports/runtime/campaign_battle.c#L76-L83)): `CampaignUnitHistory *history` ([77](../../../ports/runtime/campaign_battle.c#L77)); `const MapUnit *unit` ([79](../../../ports/runtime/campaign_battle.c#L79))
- `port_campaign_playable` ([116–125](../../../ports/runtime/campaign_battle.c#L116-L125)): `unsigned second` ([123](../../../ports/runtime/campaign_battle.c#L123))
- `prepare_linked_story` ([150–191](../../../ports/runtime/campaign_battle.c#L150-L191)): `int hard` ([152](../../../ports/runtime/campaign_battle.c#L152)); `const unsigned map` ([160](../../../ports/runtime/campaign_battle.c#L160)); `const MapHeader *header` ([161](../../../ports/runtime/campaign_battle.c#L161)); `unsigned co` ([171](../../../ports/runtime/campaign_battle.c#L171)); `unsigned controller` ([172](../../../ports/runtime/campaign_battle.c#L172))
- `port_campaign_prepare` ([192–230](../../../ports/runtime/campaign_battle.c#L192-L230)): `unsigned second` ([196](../../../ports/runtime/campaign_battle.c#L196)); `int hard` ([198](../../../ports/runtime/campaign_battle.c#L198)); `unsigned co` ([210](../../../ports/runtime/campaign_battle.c#L210)); `unsigned partner` ([211](../../../ports/runtime/campaign_battle.c#L211))
- `port_campaign_resume` ([231–271](../../../ports/runtime/campaign_battle.c#L231-L271)): `unsigned front` ([232](../../../ports/runtime/campaign_battle.c#L232)); `unsigned map` ([233](../../../ports/runtime/campaign_battle.c#L233)); `unsigned partner` ([240](../../../ports/runtime/campaign_battle.c#L240))
- `port_campaign_turn` ([289–299](../../../ports/runtime/campaign_battle.c#L289-L299)): `const MapScript *s` ([294](../../../ports/runtime/campaign_battle.c#L294))
- `port_survival_events_begin` ([302–313](../../../ports/runtime/campaign_battle.c#L302-L313)): `const MapScript *s` ([304](../../../ports/runtime/campaign_battle.c#L304))
- `port_campaign_begin` ([314–326](../../../ports/runtime/campaign_battle.c#L314-L326)): `unsigned map` ([316](../../../ports/runtime/campaign_battle.c#L316)); `const PortLinkedCampaign mission` ([318](../../../ports/runtime/campaign_battle.c#L318))
- `port_campaign_begin_linked` ([327–357](../../../ports/runtime/campaign_battle.c#L327-L357)): `PortLinkedCampaign config` ([338](../../../ports/runtime/campaign_battle.c#L338)); `const MapScript *current_script` ([345](../../../ports/runtime/campaign_battle.c#L345))
- `port_campaign_selected` ([359](../../../ports/runtime/campaign_battle.c#L359)): `const MapScript *s` ([359](../../../ports/runtime/campaign_battle.c#L359))
- `port_campaign_menu` ([360](../../../ports/runtime/campaign_battle.c#L360)): `const MapScript *s` ([360](../../../ports/runtime/campaign_battle.c#L360))
- `port_campaign_terms` ([361–363](../../../ports/runtime/campaign_battle.c#L361-L363)): `unsigned map` ([362](../../../ports/runtime/campaign_battle.c#L362))
- `port_campaign_has_intel_script` ([364–369](../../../ports/runtime/campaign_battle.c#L364-L369)): `unsigned map` ([367](../../../ports/runtime/campaign_battle.c#L367))
- `port_campaign_hint` ([371–376](../../../ports/runtime/campaign_battle.c#L371-L376)): `unsigned map` ([374](../../../ports/runtime/campaign_battle.c#L374))
- `campaign_dialogue_skip_allowed` ([382–393](../../../ports/runtime/campaign_battle.c#L382-L393)): `unsigned map` ([386](../../../ports/runtime/campaign_battle.c#L386)); `const MapHeader *header` ([387](../../../ports/runtime/campaign_battle.c#L387)); `const EventScriptCommand *start` ([389](../../../ports/runtime/campaign_battle.c#L389))
- `command` ([410–529](../../../ports/runtime/campaign_battle.c#L410-L529)): `EventScriptSlot *slot` ([411](../../../ports/runtime/campaign_battle.c#L411)); `const EventScriptCommand *pc` ([411](../../../ports/runtime/campaign_battle.c#L411)); `unsigned player` ([421](../../../ports/runtime/campaign_battle.c#L421)); `int front` ([422](../../../ports/runtime/campaign_battle.c#L422)); `unsigned player` ([432](../../../ports/runtime/campaign_battle.c#L432)); `unsigned p` ([498](../../../ports/runtime/campaign_battle.c#L498)); `unsigned player` ([518](../../../ports/runtime/campaign_battle.c#L518))
- `port_campaign_tick` ([531–618](../../../ports/runtime/campaign_battle.c#L531-L618)): `const MapScript *s` ([542](../../../ports/runtime/campaign_battle.c#L542)); `int fired` ([543](../../../ports/runtime/campaign_battle.c#L543)); `unsigned pressed` ([550](../../../ports/runtime/campaign_battle.c#L550)); `const MapScript *s` ([553](../../../ports/runtime/campaign_battle.c#L553)); `CampaignUnitHistory *history` ([555](../../../ports/runtime/campaign_battle.c#L555)); `MapUnit *unit` ([557](../../../ports/runtime/campaign_battle.c#L557)); `unsigned waited` ([558](../../../ports/runtime/campaign_battle.c#L558)); `MapUnit *saved_actor` ([561](../../../ports/runtime/campaign_battle.c#L561)); `const MapScript *current_script` ([577](../../../ports/runtime/campaign_battle.c#L577)); `int consumed` ([583](../../../ports/runtime/campaign_battle.c#L583)); `const EventScriptCommand *next` ([601](../../../ports/runtime/campaign_battle.c#L601))
- `port_campaign_draw_upper` ([628–655](../../../ports/runtime/campaign_battle.c#L628-L655)): `u32 frames` ([634](../../../ports/runtime/campaign_battle.c#L634)); `char text[24]` ([638](../../../ports/runtime/campaign_battle.c#L638)); `unsigned seconds` ([639](../../../ports/runtime/campaign_battle.c#L639)); `unsigned satellite` ([640](../../../ports/runtime/campaign_battle.c#L640)); `unsigned top` ([641](../../../ports/runtime/campaign_battle.c#L641)); `u32 color` ([649](../../../ports/runtime/campaign_battle.c#L649))
- `port_campaign_return` ([656–678](../../../ports/runtime/campaign_battle.c#L656-L678)): `PortLinkedCampaign completed_mission` ([664](../../../ports/runtime/campaign_battle.c#L664)); `unsigned won` ([665](../../../ports/runtime/campaign_battle.c#L665)); `unsigned won` ([673](../../../ports/runtime/campaign_battle.c#L673))
- `port_campaign_leave` ([680–688](../../../ports/runtime/campaign_battle.c#L680-L688)): `int return_to_mission_map` ([681](../../../ports/runtime/campaign_battle.c#L681))
- `port_campaign_apply_setup` ([716–732](../../../ports/runtime/campaign_battle.c#L716-L732)): `unsigned front` ([718](../../../ports/runtime/campaign_battle.c#L718)); `unsigned fronts` ([719](../../../ports/runtime/campaign_battle.c#L719)); `unsigned first` ([723](../../../ports/runtime/campaign_battle.c#L723)); `unsigned second` ([724](../../../ports/runtime/campaign_battle.c#L724))
- `port_campaign_deploy` ([734–746](../../../ports/runtime/campaign_battle.c#L734-L746)): `unsigned front` ([737](../../../ports/runtime/campaign_battle.c#L737)); `unsigned fronts` ([738](../../../ports/runtime/campaign_battle.c#L738))
