# `ports/runtime/power_state.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/power_state.c) · 218 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `void port_power_reset(void)` | [32–36](../../../ports/runtime/power_state.c#L32-L36) | `port_power_present_reset` |
| `void CoNoPower(void)` | [37](../../../ports/runtime/power_state.c#L37) | — |
| `void HachiFlash(void)` | [38](../../../ports/runtime/power_state.c#L38) | `port_unit_audio_effect` |
| `void SonjaFlash(void)` | [39](../../../ports/runtime/power_state.c#L39) | — |
| `void WarBonds(void)` | [40](../../../ports/runtime/power_state.c#L40) | — |
| `static void global_damage(int damage,int heal,int halve)` | [54–69](../../../ports/runtime/power_state.c#L54-L69) | `power_field_add`, `Unit_DamageAtTile` |
| `void BlackWave(void)` | [71](../../../ports/runtime/power_state.c#L71) | `global_damage` |
| `void BlackStorm(void)` | [72](../../../ports/runtime/power_state.c#L72) | `global_damage` |
| `void Blizzard(void)` | [74](../../../ports/runtime/power_state.c#L74) | `port_weather_power` |
| `void WinterFury(void)` | [75](../../../ports/runtime/power_state.c#L75) | `global_damage`, `port_weather_power` |
| `void Tsunami(void)` | [76](../../../ports/runtime/power_state.c#L76) | `global_damage` |
| `void Typhoon(void)` | [77](../../../ports/runtime/power_state.c#L77) | `global_damage`, `port_weather_power` |
| `void GoldRush(void)` | [78](../../../ports/runtime/power_state.c#L78) | — |
| `int port_power_supported(unsigned co,unsigned power)` | [80–85](../../../ports/runtime/power_state.c#L80-L85) | — |
| `int port_power_can_activate(unsigned power)` | [86–90](../../../ports/runtime/power_state.c#L86-L90) | `port_match_finished`, `port_cutscene_active`, `port_power_present_active`, `port_battle_selection_active`, `port_power_supported`, `CanUseCoPowerStrict`, `CanUseSuperPower` |
| `int port_power_can_tag(void)` | [91–94](../../../ports/runtime/power_state.c#L91-L94) | `port_power_can_activate`, `CanUseSuperPower`, `port_power_supported` |
| `int port_power_activate(unsigned power)` | [95–116](../../../ports/runtime/power_state.c#L95-L116) | `port_power_can_tag`, `port_power_can_activate`, `CountPowerUse`, `SpendPowerCharge`, `power_field_begin`, `activate`, `calcBonus`, `affectsUnit`, `unitBonus`, `power_field_add`, `power_field_end`, `port_co_refresh`, `Map_RebuildUnitTiles`, `port_power_present_start`, `port_unit_audio_effect`, `PortTask_IsHalted` |
| `static void add_charge(unsigned player,unsigned slot,unsigned amount)` | [117–123](../../../ports/runtime/power_state.c#L117-L123) | `CheckSkillsEquipped`, `SuperPowerCost`, `CanUseSuperPower`, `CanUseCoPowerStrict`, `port_unit_audio_effect` |
| `void port_power_charge_battle(MapUnit *a,MapUnit *b,Combatant *ca,Combatant *cb)` | [124–130](../../../ports/runtime/power_state.c#L124-L130) | `add_charge` |
| `void port_power_refresh_units(void)` | [131–136](../../../ports/runtime/power_state.c#L131-L136) | `Player_RefreshUnits` |
| `void port_power_start_turn(void)` | [137](../../../ports/runtime/power_state.c#L137) | `Player_EndPower` |
| `static u32 colour(const u8 *p,unsigned n)` | [140](../../../ports/runtime/power_state.c#L140) | — |
| `static void piece(u32 *pixels,const u8 *tiles,unsigned size,const u8 *pal,const u8 *oam,unsigned base,int x,int y)` | [141–154](../../../ports/runtime/power_state.c#L141-L154) | `colour` |
| `static void draw_power_panel(u32 *pixels,unsigned player,int x,int y,int funds,int right)` | [157–184](../../../ports/runtime/power_state.c#L157-L184) | `memcpy`, `piece`, `bottom_funds`, `CanUseCoPowerStrict`, `MainLoop_GetFrameCount`, `PowerStarCharge` |
| `void port_power_draw_banner(u32 *pixels,unsigned player,int x,int y)` | [185–187](../../../ports/runtime/power_state.c#L185-L187) | `draw_power_panel` |
| `void port_power_draw_hud(u32 *pixels)` | [192–205](../../../ports/runtime/power_state.c#L192-L205) | `SidePanel_SlideRight`, `SidePanel_SlideLeft`, `draw_power_panel` |
| `static void bottom_funds(u32 *pixels,unsigned player,int x,int y,int right)` | [210–218](../../../ports/runtime/power_state.c#L210-L218) | `memcpy`, `piece`, `port_ui_text` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `extern s8 Ov000_gUrbanTerrain[32]` | [19](../../../ports/runtime/power_state.c#L19) | `extern s8 Ov000_gUrbanTerrain[32];` |
| `s8 Ov000_gUrbanTerrain[]` | [21](../../../ports/runtime/power_state.c#L21) | `s8 Ov000_gUrbanTerrain[]={` |
| `extern s8 Ov000_gGroundDeployTerrain[32]` | [26](../../../ports/runtime/power_state.c#L26) | `extern s8 Ov000_gGroundDeployTerrain[32];` |
| `s8 Ov000_gGroundDeployTerrain[]` | [28](../../../ports/runtime/power_state.c#L28) | `s8 Ov000_gGroundDeployTerrain[]={` |
| `extern u8 port_co_faces[CO_COUNT-1][256]` | [139](../../../ports/runtime/power_state.c#L139) | `extern u8 port_co_faces[CO_COUNT-1][256],port_co_palettes[CO_COUNT][32];` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `global_damage` ([54–69](../../../ports/runtime/power_state.c#L54-L69)): `unsigned p` ([55](../../../ports/runtime/power_state.c#L55)); `MapUnit *u` ([57](../../../ports/runtime/power_state.c#L57))
- `GoldRush` ([78](../../../ports/runtime/power_state.c#L78)): `Player *p` ([78](../../../ports/runtime/power_state.c#L78))
- `port_power_supported` ([80–85](../../../ports/runtime/power_state.c#L80-L85)): `CoPowerFunc f` ([81](../../../ports/runtime/power_state.c#L81))
- `port_power_can_activate` ([86–90](../../../ports/runtime/power_state.c#L86-L90)): `unsigned p` ([87](../../../ports/runtime/power_state.c#L87))
- `port_power_can_tag` ([91–94](../../../ports/runtime/power_state.c#L91-L94)): `unsigned player` ([92](../../../ports/runtime/power_state.c#L92)); `Player *p` ([92](../../../ports/runtime/power_state.c#L92))
- `port_power_activate` ([95–116](../../../ports/runtime/power_state.c#L95-L116)): `unsigned player` ([96](../../../ports/runtime/power_state.c#L96)); `Player *p` ([96](../../../ports/runtime/power_state.c#L96)); `CoPowerBlock *block` ([96](../../../ports/runtime/power_state.c#L96)); `MapUnit *unit` ([105](../../../ports/runtime/power_state.c#L105)); `u32 *count` ([113](../../../ports/runtime/power_state.c#L113))
- `add_charge` ([117–123](../../../ports/runtime/power_state.c#L117-L123)): `Player *p` ([118](../../../ports/runtime/power_state.c#L118)); `PlayerCo *co` ([118](../../../ports/runtime/power_state.c#L118)); `unsigned limit` ([118](../../../ports/runtime/power_state.c#L118)); `unsigned ready` ([122](../../../ports/runtime/power_state.c#L122))
- `port_power_charge_battle` ([124–130](../../../ports/runtime/power_state.c#L124-L130)): `unsigned pa` ([125](../../../ports/runtime/power_state.c#L125)); `unsigned la` ([126](../../../ports/runtime/power_state.c#L126)); `unsigned lb` ([127](../../../ports/runtime/power_state.c#L127))
- `port_power_refresh_units` ([131–136](../../../ports/runtime/power_state.c#L131-L136)): `unsigned i` ([132](../../../ports/runtime/power_state.c#L132)); `u8 paralysed[51]` ([132](../../../ports/runtime/power_state.c#L132))
- `colour` ([140](../../../ports/runtime/power_state.c#L140)): `unsigned c` ([140](../../../ports/runtime/power_state.c#L140))
- `piece` ([141–154](../../../ports/runtime/power_state.c#L141-L154)): `static const u8 widths[3][4]` ([142](../../../ports/runtime/power_state.c#L142)); `unsigned i` ([143](../../../ports/runtime/power_state.c#L143)); `unsigned a` ([144](../../../ports/runtime/power_state.c#L144)); `int ox` ([144](../../../ports/runtime/power_state.c#L144)); `unsigned sx` ([149](../../../ports/runtime/power_state.c#L149)); `int px` ([149](../../../ports/runtime/power_state.c#L149))
- `draw_power_panel` ([157–184](../../../ports/runtime/power_state.c#L157-L184)): `const u8 *frame` ([158](../../../ports/runtime/power_state.c#L158)); `const u8 *portrait` ([159](../../../ports/runtime/power_state.c#L159)); `const int portrait_x` ([160](../../../ports/runtime/power_state.c#L160)); `unsigned slot` ([161](../../../ports/runtime/power_state.c#L161)); `u8 pal[32]` ([161](../../../ports/runtime/power_state.c#L161)); `Player *p` ([161](../../../ports/runtime/power_state.c#L161)); `PlayerCo *c` ([165](../../../ports/runtime/power_state.c#L165)); `const u8 *cycle` ([170](../../../ports/runtime/power_state.c#L170)); `PlayerCo *c` ([171](../../../ports/runtime/power_state.c#L171)); `unsigned co` ([171](../../../ports/runtime/power_state.c#L171)); `int yy` ([171](../../../ports/runtime/power_state.c#L171)); `unsigned fill` ([180](../../../ports/runtime/power_state.c#L180)); `int bob` ([180](../../../ports/runtime/power_state.c#L180))
- `port_power_draw_hud` ([192–205](../../../ports/runtime/power_state.c#L192-L205)): `Unk_02080440_48 *state` ([193](../../../ports/runtime/power_state.c#L193)); `const int cursor_x` ([194](../../../ports/runtime/power_state.c#L194)); `const int cursor_y` ([195](../../../ports/runtime/power_state.c#L195)); `const int move_right` ([199](../../../ports/runtime/power_state.c#L199)); `const int panel_x` ([203](../../../ports/runtime/power_state.c#L203))
- `bottom_funds` ([210–218](../../../ports/runtime/power_state.c#L210-L218)): `const int amount_x` ([211](../../../ports/runtime/power_state.c#L211)); `Player *p` ([212](../../../ports/runtime/power_state.c#L212)); `u8 pal[32]` ([212](../../../ports/runtime/power_state.c#L212)); `const u8 digit[]` ([212](../../../ports/runtime/power_state.c#L212)); `unsigned army` ([213](../../../ports/runtime/power_state.c#L213)); `unsigned value` ([217](../../../ports/runtime/power_state.c#L217)); `int px` ([217](../../../ports/runtime/power_state.c#L217))
