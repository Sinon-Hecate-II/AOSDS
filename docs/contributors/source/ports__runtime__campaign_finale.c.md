# `ports/runtime/campaign_finale.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/campaign_finale.c) · 155 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `void port_campaign_finale_reset(void)` | [21–27](../../../ports/runtime/campaign_finale.c#L21-L27) | `PortVolcano_Reset` |
| `void port_campaign_choice_enable(void)` | [29](../../../ports/runtime/campaign_finale.c#L29) | — |
| `void port_campaign_choice_disable(void)` | [30](../../../ports/runtime/campaign_finale.c#L30) | — |
| `int port_campaign_choice_first(void)` | [31](../../../ports/runtime/campaign_finale.c#L31) | — |
| `int port_campaign_finale_choice(unsigned pressed)` | [33–39](../../../ports/runtime/campaign_finale.c#L33-L39) | — |
| `static void stop_volcanoes(Unk_02080440_48 *map)` | [41–46](../../../ports/runtime/campaign_finale.c#L41-L46) | `MapObject_ClearVariant` |
| `void MapObjects_ClearKind2Variants(void)` | [48](../../../ports/runtime/campaign_finale.c#L48) | `stop_volcanoes` |
| `void OtherMapObjects_ClearKind2Variants(void)` | [49–52](../../../ports/runtime/campaign_finale.c#L49-L52) | `stop_volcanoes` |
| `void port_campaign_event_push(void)` | [55](../../../ports/runtime/campaign_finale.c#L55) | — |
| `void port_campaign_event_pop(void)` | [56](../../../ports/runtime/campaign_finale.c#L56) | — |
| `void port_campaign_rain_sound(void)` | [58](../../../ports/runtime/campaign_finale.c#L58) | `port_audio_sub` |
| `void port_campaign_rain_sound_stop(void)` | [59](../../../ports/runtime/campaign_finale.c#L59) | `port_audio_sub_stop` |
| `void port_campaign_bolt_discharge(void)` | [60–64](../../../ports/runtime/campaign_finale.c#L60-L64) | `port_audio_sub_stop`, `port_unit_audio_effect` |
| `void port_campaign_bolt_break(void)` | [65](../../../ports/runtime/campaign_finale.c#L65) | `port_unit_audio_effect` |
| `void port_campaign_bolt_flash_sound(void)` | [66](../../../ports/runtime/campaign_finale.c#L66) | `port_unit_audio_effect` |
| `static void bolt_flash(int in, int out)` | [68–76](../../../ports/runtime/campaign_finale.c#L68-L76) | `PortRetailAi_CaptureViewInit`, `PortTile_Flash` |
| `void port_campaign_bolt_long_flash(void)` | [78](../../../ports/runtime/campaign_finale.c#L78) | `bolt_flash` |
| `void port_campaign_bolt_final_flash(void)` | [79](../../../ports/runtime/campaign_finale.c#L79) | `bolt_flash` |
| `void port_campaign_bolt_short_flash(void)` | [80](../../../ports/runtime/campaign_finale.c#L80) | `bolt_flash` |
| `void port_campaign_bolt_stop_shake(void)` | [82–87](../../../ports/runtime/campaign_finale.c#L82-L87) | `PortTile_StopShake` |
| `static void bolt_shake(int table, int frames)` | [89–97](../../../ports/runtime/campaign_finale.c#L89-L97) | `PortRetailAi_CaptureViewInit`, `PortTile_Shake` |
| `void port_campaign_bolt_charge(void)` | [99–103](../../../ports/runtime/campaign_finale.c#L99-L103) | `port_audio_sub`, `bolt_shake` |
| `void port_campaign_bolt_impact(void)` | [105–109](../../../ports/runtime/campaign_finale.c#L105-L109) | `port_campaign_bolt_stop_shake`, `bolt_shake` |
| `void port_campaign_volcano_preview(void)` | [115–120](../../../ports/runtime/campaign_finale.c#L115-L120) | `PortVolcano_Start` |
| `void port_campaign_volcano_preview_other(void)` | [122–127](../../../ports/runtime/campaign_finale.c#L122-L127) | `PortVolcano_Start` |
| `int port_campaign_finale_effect_busy(void)` | [129–136](../../../ports/runtime/campaign_finale.c#L129-L136) | `PortTile_FlashOrTimedShakePending`, `PortVolcano_Pending` |
| `static void remove_oozium_spawn_occupant(unsigned x, unsigned y)` | [138–142](../../../ports/runtime/campaign_finale.c#L138-L142) | `MAP_TILE_INDEX`, `PortNative_UnitDestroyed` |
| `void Ov001_StartUnitTaskAt3_10(void)` | [144](../../../ports/runtime/campaign_finale.c#L144) | `remove_oozium_spawn_occupant` |
| `void Ov001_StartUnitTaskAt9_12(void)` | [145](../../../ports/runtime/campaign_finale.c#L145) | `remove_oozium_spawn_occupant` |
| `void Ov001_StartUnitTaskAt15_10(void)` | [146](../../../ports/runtime/campaign_finale.c#L146) | `remove_oozium_spawn_occupant` |
| `static void spawn_oozium(unsigned x, unsigned y)` | [148–151](../../../ports/runtime/campaign_finale.c#L148-L151) | `Unit_Create`, `Map_RebuildUnitTiles` |
| `void Ov001_SpawnOoziumAt3_10(void)` | [153](../../../ports/runtime/campaign_finale.c#L153) | `spawn_oozium` |
| `void Ov001_SpawnOoziumAt9_12(void)` | [154](../../../ports/runtime/campaign_finale.c#L154) | `spawn_oozium` |
| `void Ov001_SpawnOoziumAt15_10(void)` | [155](../../../ports/runtime/campaign_finale.c#L155) | `spawn_oozium` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static int choice_enabled` | [18](../../../ports/runtime/campaign_finale.c#L18) | `static int choice_enabled;` |
| `static u16 choice_answer` | [19](../../../ports/runtime/campaign_finale.c#L19) | `static u16 choice_answer;` |
| `extern TilePointU16 *data_02167e98[]` | [112](../../../ports/runtime/campaign_finale.c#L112) | `extern TilePointU16 *data_02167e98[];` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `remove_oozium_spawn_occupant` ([138–142](../../../ports/runtime/campaign_finale.c#L138-L142)): `unsigned slot` ([140](../../../ports/runtime/campaign_finale.c#L140))
