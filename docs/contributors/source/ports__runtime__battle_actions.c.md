# `ports/runtime/battle_actions.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/battle_actions.c) · 644 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `int port_battle_range_preview_active(void)` | [41–45](../../../ports/runtime/battle_actions.c#L41-L45) | `port_two_front_current` |
| `int port_battle_drop_only(void)` | [48–52](../../../ports/runtime/battle_actions.c#L48-L52) | `port_free_transport_enabled` |
| `unsigned port_battle_route(unsigned x,unsigned y,const unsigned **xs,const unsigned **ys)` | [67–88](../../../ports/runtime/battle_actions.c#L67-L88) | — |
| `int port_battle_path_clear(unsigned x,unsigned y)` | [89–94](../../../ports/runtime/battle_actions.c#L89-L94) | `port_battle_route` |
| `int port_battle_motion_active(void)` | [95](../../../ports/runtime/battle_actions.c#L95) | — |
| `int port_battle_forced_wait(void)` | [96](../../../ports/runtime/battle_actions.c#L96) | — |
| `int port_battle_motion_direction(unsigned slot)` | [97–102](../../../ports/runtime/battle_actions.c#L97-L102) | — |
| `unsigned port_battle_motion_clock(void)` | [103](../../../ports/runtime/battle_actions.c#L103) | — |
| `int port_battle_motion_facing(unsigned slot)` | [104–109](../../../ports/runtime/battle_actions.c#L104-L109) | — |
| `int port_battle_motion_position(unsigned slot,float *x,float *y)` | [110–119](../../../ports/runtime/battle_actions.c#L110-L119) | — |
| `int port_battle_queue_action(int attack)` | [120–143](../../../ports/runtime/battle_actions.c#L120-L143) | `port_battle_drop_only`, `port_battle_confirm_attack`, `port_battle_confirm_wait`, `port_battle_route`, `memcpy`, `UnitPath_StopAtEnemy`, `port_menu_close`, `port_unit_show_step`, `port_unit_audio_move` |
| `int port_battle_play_recorded(unsigned slot,const unsigned *xs,const unsigned *ys, unsigned count,PortRecordedMoveDone done,void *context)` | [146–183](../../../ports/runtime/battle_actions.c#L146-L183) | `port_cutscene_active`, `port_power_present_active`, `port_unit_show_step`, `abs`, `memcpy`, `UnitPath_StopAtEnemy`, `done`, `port_unit_audio_move` |
| `static void preview_start(void)` | [184–190](../../../ports/runtime/battle_actions.c#L184-L190) | `port_battle_queue_action` |
| `static void menu_after_move(int attack)` | [191–197](../../../ports/runtime/battle_actions.c#L191-L197) | `preview_start`, `port_menu_open_attack`, `port_menu_open_destination` |
| `void port_battle_preview_cancel(void)` | [198–203](../../../ports/runtime/battle_actions.c#L198-L203) | `port_unit_audio_stop`, `Map_RebuildUnitTiles` |
| `int port_battle_preview_active(void)` | [204](../../../ports/runtime/battle_actions.c#L204) | — |
| `static int can_target_unit(unsigned slot, unsigned from_x, unsigned from_y)` | [207–211](../../../ports/runtime/battle_actions.c#L207-L211) | `UnitSlot_IsVisible`, `port_combat_can_attack_from` |
| `static int destination_target(unsigned *target)` | [213–228](../../../ports/runtime/battle_actions.c#L213-L228) | `port_battle_drop_only`, `MAP_TILE_INDEX`, `can_target_unit` |
| `static int destination_object(unsigned *target_x, unsigned *target_y)` | [229–244](../../../ports/runtime/battle_actions.c#L229-L244) | `port_battle_drop_only`, `MapObject_GetTargetTile`, `port_campaign_object_target`, `port_campaign_find_pipe_target` |
| `int port_battle_destination_can_fire(void)` | [246–250](../../../ports/runtime/battle_actions.c#L246-L250) | `destination_target`, `destination_object` |
| `int port_battle_destination_fire_blocked(void)` | [251–255](../../../ports/runtime/battle_actions.c#L251-L255) | `port_battle_drop_only`, `port_battle_destination_can_fire` |
| `int port_battle_targeting_active(void)` | [256–259](../../../ports/runtime/battle_actions.c#L256-L259) | — |
| `static int fire_target_at(unsigned x, unsigned y)` | [261–271](../../../ports/runtime/battle_actions.c#L261-L271) | `MAP_TILE_INDEX`, `can_target_unit`, `port_campaign_object_target` |
| `static void cycle_fire_target(unsigned repeat)` | [275–294](../../../ports/runtime/battle_actions.c#L275-L294) | `fire_target_at`, `port_unit_audio_effect` |
| `void port_battle_target_fire(void)` | [296–308](../../../ports/runtime/battle_actions.c#L296-L308) | `destination_target`, `preview_start`, `destination_object` |
| `void port_battle_no_co_init(void)` | [319–341](../../../ports/runtime/battle_actions.c#L319-L341) | `PortRetailAi_CaptureViewReset`, `PortRetailAi_LiveMapReset`, `port_cpu_reset_profile`, `port_power_reset`, `port_cutscene_reset`, `port_movement_prepare`, `port_weather_reset`, `Map_RebuildUnitTiles` |
| `int port_battle_select(unsigned x,unsigned y)` | [342–361](../../../ports/runtime/battle_actions.c#L342-L361) | `port_two_front_active`, `port_two_front_can_act`, `port_match_finished`, `port_power_present_active`, `PortRetailAi_CaptureViewPending`, `free_transport_for`, `Transport_CanUnloadCargo`, `RangeMap_SetBuffer`, `RangeMap_Fill`, `RangeMap_FillUnitMoves`, `MainLoop_GetFrameCount`, `port_campaign_selected` |
| `int port_battle_move(unsigned x,unsigned y)` | [362–375](../../../ports/runtime/battle_actions.c#L362-L375) | `port_battle_drop_only`, `port_battle_path_clear`, `ActingUnit_CanMoveTo`, `ActingUnit_CommitMove`, `Unit_SubtractMoveFuel`, `port_battle_cancel`, `Map_RebuildUnitTiles` |
| `void port_battle_cancel(void)` | [376](../../../ports/runtime/battle_actions.c#L376) | `port_cutscene_active`, `port_unit_audio_stop` |
| `void port_battle_choose_action(int fire)` | [377](../../../ports/runtime/battle_actions.c#L377) | `port_battle_drop_only` |
| `int port_battle_confirm_wait(void)` | [378–384](../../../ports/runtime/battle_actions.c#L378-L384) | `port_battle_drop_only`, `port_battle_move`, `port_battle_cancel` |
| `static int attack_origin(unsigned target,unsigned *x,unsigned *y)` | [386–396](../../../ports/runtime/battle_actions.c#L386-L396) | `port_combat_can_attack_from` |
| `int port_battle_forecast(PortCombatForecast *out)` | [397–405](../../../ports/runtime/battle_actions.c#L397-L405) | `port_battle_drop_only`, `port_cutscene_active`, `UnitSlot_IsVisible`, `fire_target_at`, `attack_origin`, `port_combat_forecast_from` |
| `int port_battle_confirm_attack(void)` | [406–412](../../../ports/runtime/battle_actions.c#L406-L412) | `port_battle_drop_only`, `port_combat_attack_from`, `port_battle_cancel` |
| `int port_battle_move_selection_active(void)` | [413](../../../ports/runtime/battle_actions.c#L413) | — |
| `int port_battle_selection_active(void)` | [414](../../../ports/runtime/battle_actions.c#L414) | — |
| `unsigned port_battle_selected_unit_slot(void)` | [416–423](../../../ports/runtime/battle_actions.c#L416-L423) | — |
| `static int show_unit_range(RangePreview mode)` | [425–484](../../../ports/runtime/battle_actions.c#L425-L484) | `Unit_CanAttackDirect`, `Unit_CanAttackIndirect`, `RangeMap_MarkDirectAttackRange`, `RangeMap_MarkAttackRange`, `MAP_TILE_INDEX`, `MAP_UNIT_OWNER`, `port_battle_range_preview_active`, `port_unit_audio_effect`, `RangeMap_SetBuffer`, `RangeMap_FillUnitMoves`, `RangeMap_Fill`, `port_two_front_current` |
| `static void battle_confirm_tile(void)` | [486–534](../../../ports/runtime/battle_actions.c#L486-L534) | `port_battle_drop_only`, `port_menu_open_destination`, `fire_target_at`, `ActingUnit_CommitMove`, `Unit_SubtractMoveFuel`, `Map_RebuildUnitTiles`, `port_campaign_object_attack`, `port_battle_cancel`, `port_battle_support_available`, `menu_after_move`, `attack_origin`, `port_battle_queue_action`, `port_combat_attack_from`, `ActingUnit_CanMoveTo`, `show_unit_range`, `port_battle_select`, `port_production_open`, `port_menu_open_factory` |
| `void port_battle_pointer(const PortPointerEvent *event)` | [536–583](../../../ports/runtime/battle_actions.c#L536-L583) | `port_camera_pointer_blocked`, `port_cutscene_active`, `PortRetailAi_CaptureViewPending`, `port_two_front_active`, `port_two_front_can_act`, `port_menu_active`, `port_menu_pointer_row`, `port_camera_screen_tile`, `port_menu_choose_row`, `port_battle_targeting_active`, `fire_target_at`, `port_unit_audio_effect`, `port_campaign_setup_active`, `port_war_setup_active`, `port_menu_open_battle`, `repair_confirm`, `drop_confirm`, `port_menu_field_input` |
| `static void battle_input(unsigned held,int passive)` | [585–629](../../../ports/runtime/battle_actions.c#L585-L629) | `port_input_update`, `port_two_front_active`, `port_two_front_can_act`, `PortRetailAi_CaptureViewPending`, `port_unit_audio_map_step`, `port_menu_close`, `port_battle_preview_cancel`, `port_battle_motion_position`, `port_camera_ai_follow_pixel`, `port_unit_audio_stop`, `done`, `port_menu_open_attack`, `port_menu_open_destination`, `port_battle_confirm_attack`, `port_battle_confirm_wait`, `port_cutscene_active`, `port_cutscene_input`, `port_menu_active` |
| `void port_battle_input(unsigned held)` | [631](../../../ports/runtime/battle_actions.c#L631) | `battle_input` |
| `void port_battle_input_ai(unsigned held)` | [632](../../../ports/runtime/battle_actions.c#L632) | `battle_input` |
| `int port_battle_selected_pose(unsigned slot,unsigned *direction,unsigned *clock)` | [640–644](../../../ports/runtime/battle_actions.c#L640-L644) | `MainLoop_GetFrameCount` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static Unk_02080440_50 hooks` | [30](../../../ports/runtime/battle_actions.c#L30) | `static Unk_02080440_50 hooks;` |
| `static int selected` | [31](../../../ports/runtime/battle_actions.c#L31) | `static int selected;` |
| `static RangePreview range_preview` | [38](../../../ports/runtime/battle_actions.c#L38) | `static RangePreview range_preview;` |
| `static unsigned range_preview_front` | [39](../../../ports/runtime/battle_actions.c#L39) | `static unsigned range_preview_front;` |
| `static unsigned selected_frame` | [53](../../../ports/runtime/battle_actions.c#L53) | `static unsigned selected_frame;` |
| `static int fire_mode` | [55](../../../ports/runtime/battle_actions.c#L55) | `static int fire_mode,pending_move;` |
| `static unsigned pending_x` | [56](../../../ports/runtime/battle_actions.c#L56) | `static unsigned pending_x,pending_y,pending_target;` |
| `static unsigned route_x[PORT_ROUTE_CAPACITY]` | [57](../../../ports/runtime/battle_actions.c#L57) | `static unsigned route_x[PORT_ROUTE_CAPACITY],route_y[PORT_ROUTE_CAPACITY];` |
| `static unsigned motion_x[PORT_ROUTE_CAPACITY]` | [58](../../../ports/runtime/battle_actions.c#L58) | `static unsigned motion_x[PORT_ROUTE_CAPACITY],motion_y[PORT_ROUTE_CAPACITY],motion_count,motion_tick,motion_slot;` |
| `static int motion` | [59](../../../ports/runtime/battle_actions.c#L59) | `static int motion,queued_attack,preview,reveal_destination_menu,motion_blocked;` |
| `static PortRecordedMoveDone recorded_move_done` | [60](../../../ports/runtime/battle_actions.c#L60) | `static PortRecordedMoveDone recorded_move_done;` |
| `static void *recorded_move_context` | [61](../../../ports/runtime/battle_actions.c#L61) | `static void *recorded_move_context;` |
| `static unsigned motion_frames_per_tile` | [66](../../../ports/runtime/battle_actions.c#L66) | `static unsigned motion_frames_per_tile=PLAYER_MOVE_FRAMES_PER_TILE;` |
| `unsigned count` | [147](../../../ports/runtime/battle_actions.c#L147) | `unsigned count,PortRecordedMoveDone done,void *context){` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `port_battle_route` ([67–88](../../../ports/runtime/battle_actions.c#L67-L88)): `unsigned count` ([68](../../../ports/runtime/battle_actions.c#L68)); `static const int dx[]` ([69](../../../ports/runtime/battle_actions.c#L69)); `int best` ([73](../../../ports/runtime/battle_actions.c#L73)); `unsigned bx` ([73](../../../ports/runtime/battle_actions.c#L73)); `int nx` ([77](../../../ports/runtime/battle_actions.c#L77)); `unsigned t` ([86](../../../ports/runtime/battle_actions.c#L86))
- `port_battle_path_clear` ([89–94](../../../ports/runtime/battle_actions.c#L89-L94)): `const unsigned *xs` ([90](../../../ports/runtime/battle_actions.c#L90)); `unsigned i` ([90](../../../ports/runtime/battle_actions.c#L90)); `unsigned slot` ([92](../../../ports/runtime/battle_actions.c#L92))
- `port_battle_motion_direction` ([97–102](../../../ports/runtime/battle_actions.c#L97-L102)): `unsigned segment` ([98](../../../ports/runtime/battle_actions.c#L98))
- `port_battle_motion_facing` ([104–109](../../../ports/runtime/battle_actions.c#L104-L109)): `unsigned segment` ([105](../../../ports/runtime/battle_actions.c#L105))
- `port_battle_motion_position` ([110–119](../../../ports/runtime/battle_actions.c#L110-L119)): `unsigned segment` ([111](../../../ports/runtime/battle_actions.c#L111)); `float phase` ([111](../../../ports/runtime/battle_actions.c#L111))
- `port_battle_queue_action` ([120–143](../../../ports/runtime/battle_actions.c#L120-L143)): `const unsigned *xs` ([121](../../../ports/runtime/battle_actions.c#L121)); `unsigned x` ([121](../../../ports/runtime/battle_actions.c#L121)); `s8 steps[PORT_ROUTE_CAPACITY+1]` ([129](../../../ports/runtime/battle_actions.c#L129)); `unsigned i` ([129](../../../ports/runtime/battle_actions.c#L129)); `unsigned step` ([142](../../../ports/runtime/battle_actions.c#L142))
- `port_battle_play_recorded` ([146–183](../../../ports/runtime/battle_actions.c#L146-L183)): `s8 steps[PORT_ROUTE_CAPACITY+1]` ([148](../../../ports/runtime/battle_actions.c#L148)); `MapUnit *unit` ([148](../../../ports/runtime/battle_actions.c#L148)); `unsigned i` ([148](../../../ports/runtime/battle_actions.c#L148)); `unsigned step` ([152](../../../ports/runtime/battle_actions.c#L152)); `int dx` ([160](../../../ports/runtime/battle_actions.c#L160)); `int blocked` ([178](../../../ports/runtime/battle_actions.c#L178))
- `destination_target` ([213–228](../../../ports/runtime/battle_actions.c#L213-L228)): `unsigned slot` ([214](../../../ports/runtime/battle_actions.c#L214)); `const MapUnit *unit` ([218](../../../ports/runtime/battle_actions.c#L218))
- `destination_object` ([229–244](../../../ports/runtime/battle_actions.c#L229-L244)): `MapUnit *unit` ([232](../../../ports/runtime/battle_actions.c#L232)); `unsigned from_x` ([233](../../../ports/runtime/battle_actions.c#L233)); `unsigned from_y` ([234](../../../ports/runtime/battle_actions.c#L234)); `s16 target[2]` ([236](../../../ports/runtime/battle_actions.c#L236))
- `port_battle_destination_can_fire` ([246–250](../../../ports/runtime/battle_actions.c#L246-L250)): `unsigned x` ([248](../../../ports/runtime/battle_actions.c#L248))
- `port_battle_destination_fire_blocked` ([251–255](../../../ports/runtime/battle_actions.c#L251-L255)): `MapUnit *unit` ([252](../../../ports/runtime/battle_actions.c#L252))
- `fire_target_at` ([261–271](../../../ports/runtime/battle_actions.c#L261-L271)): `const MapUnit *unit` ([265](../../../ports/runtime/battle_actions.c#L265)); `unsigned from_x` ([266](../../../ports/runtime/battle_actions.c#L266)); `unsigned from_y` ([267](../../../ports/runtime/battle_actions.c#L267)); `unsigned slot` ([268](../../../ports/runtime/battle_actions.c#L268))
- `cycle_fire_target` ([275–294](../../../ports/runtime/battle_actions.c#L275-L294)): `int direction` ([277](../../../ports/runtime/battle_actions.c#L277)); `int width` ([282](../../../ports/runtime/battle_actions.c#L282)); `int count` ([283](../../../ports/runtime/battle_actions.c#L283)); `int current` ([284](../../../ports/runtime/battle_actions.c#L284)); `int tile` ([286](../../../ports/runtime/battle_actions.c#L286)); `unsigned x` ([287](../../../ports/runtime/battle_actions.c#L287))
- `port_battle_target_fire` ([296–308](../../../ports/runtime/battle_actions.c#L296-L308)): `unsigned target` ([297](../../../ports/runtime/battle_actions.c#L297)); `unsigned x` ([300](../../../ports/runtime/battle_actions.c#L300))
- `port_battle_no_co_init` ([319–341](../../../ports/runtime/battle_actions.c#L319-L341)): `unsigned p` ([325](../../../ports/runtime/battle_actions.c#L325))
- `port_battle_select` ([342–361](../../../ports/runtime/battle_actions.c#L342-L361)): `unsigned slot` ([345](../../../ports/runtime/battle_actions.c#L345)); `MapUnit *unit` ([349](../../../ports/runtime/battle_actions.c#L349)); `int drop_only` ([350](../../../ports/runtime/battle_actions.c#L350))
- `port_battle_move` ([362–375](../../../ports/runtime/battle_actions.c#L362-L375)): `int cost` ([363](../../../ports/runtime/battle_actions.c#L363)); `MapUnit *unit` ([364](../../../ports/runtime/battle_actions.c#L364))
- `port_battle_confirm_wait` ([378–384](../../../ports/runtime/battle_actions.c#L378-L384)): `int result` ([381](../../../ports/runtime/battle_actions.c#L381))
- `attack_origin` ([386–396](../../../ports/runtime/battle_actions.c#L386-L396)): `unsigned cx` ([387](../../../ports/runtime/battle_actions.c#L387)); `int best` ([387](../../../ports/runtime/battle_actions.c#L387)); `int cost` ([392](../../../ports/runtime/battle_actions.c#L392))
- `port_battle_forecast` ([397–405](../../../ports/runtime/battle_actions.c#L397-L405)): `unsigned target` ([398](../../../ports/runtime/battle_actions.c#L398))
- `port_battle_confirm_attack` ([406–412](../../../ports/runtime/battle_actions.c#L406-L412)): `int result` ([407](../../../ports/runtime/battle_actions.c#L407))
- `port_battle_selected_unit_slot` ([416–423](../../../ports/runtime/battle_actions.c#L416-L423)): `unsigned slot` ([419](../../../ports/runtime/battle_actions.c#L419)); `unsigned type` ([421](../../../ports/runtime/battle_actions.c#L421))
- `show_unit_range` ([425–484](../../../ports/runtime/battle_actions.c#L425-L484)): `int x` ([432](../../../ports/runtime/battle_actions.c#L432)); `unsigned slot` ([435](../../../ports/runtime/battle_actions.c#L435)); `MapUnit *unit` ([437](../../../ports/runtime/battle_actions.c#L437)); `unsigned owner` ([440](../../../ports/runtime/battle_actions.c#L440)); `int direct` ([449](../../../ports/runtime/battle_actions.c#L449)); `int indirect` ([450](../../../ports/runtime/battle_actions.c#L450)); `unsigned saved_owner` ([459](../../../ports/runtime/battle_actions.c#L459))
- `battle_confirm_tile` ([486–534](../../../ports/runtime/battle_actions.c#L486-L534)): `unsigned x` ([489](../../../ports/runtime/battle_actions.c#L489)); `unsigned target` ([490](../../../ports/runtime/battle_actions.c#L490)); `MapUnit *unit` ([491](../../../ports/runtime/battle_actions.c#L491)); `unsigned from_x` ([492](../../../ports/runtime/battle_actions.c#L492)); `unsigned from_y` ([493](../../../ports/runtime/battle_actions.c#L493)); `int cost` ([505](../../../ports/runtime/battle_actions.c#L505)); `unsigned from_x` ([514](../../../ports/runtime/battle_actions.c#L514)); `int old_move` ([514](../../../ports/runtime/battle_actions.c#L514)); `unsigned from_x` ([523](../../../ports/runtime/battle_actions.c#L523)); `unsigned from_y` ([524](../../../ports/runtime/battle_actions.c#L524))
- `port_battle_pointer` ([536–583](../../../ports/runtime/battle_actions.c#L536-L583)): `static int tracking` ([538](../../../ports/runtime/battle_actions.c#L538)); `extern s16 gEventScriptOwnsInput` ([539](../../../ports/runtime/battle_actions.c#L539)); `int in_menu` ([548](../../../ports/runtime/battle_actions.c#L548)); `int x` ([549](../../../ports/runtime/battle_actions.c#L549)); `int tap` ([564](../../../ports/runtime/battle_actions.c#L564))
- `battle_input` ([585–629](../../../ports/runtime/battle_actions.c#L585-L629)): `unsigned segment` ([590](../../../ports/runtime/battle_actions.c#L590)); `float x` ([593](../../../ports/runtime/battle_actions.c#L593)); `int blocked` ([597](../../../ports/runtime/battle_actions.c#L597)); `PortRecordedMoveDone done` ([599](../../../ports/runtime/battle_actions.c#L599)); `void *context` ([599](../../../ports/runtime/battle_actions.c#L599)); `unsigned x` ([600](../../../ports/runtime/battle_actions.c#L600)); `int menu` ([606](../../../ports/runtime/battle_actions.c#L606)); `int old_x` ([613](../../../ports/runtime/battle_actions.c#L613))
- `port_battle_selected_pose` ([640–644](../../../ports/runtime/battle_actions.c#L640-L644)): `unsigned owner` ([642](../../../ports/runtime/battle_actions.c#L642))
