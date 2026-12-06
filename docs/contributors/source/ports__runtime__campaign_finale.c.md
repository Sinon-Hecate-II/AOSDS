# `ports/runtime/campaign_finale.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/campaign_finale.c) · 162 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `void port_campaign_finale_reset(void)` | [22–28](../../../ports/runtime/campaign_finale.c#L22-L28) | `PortVolcano_Reset` |
| `void port_campaign_choice_enable(void)` | [30–36](../../../ports/runtime/campaign_finale.c#L30-L36) | — |
| `void port_campaign_choice_disable(void)` | [37](../../../ports/runtime/campaign_finale.c#L37) | — |
| `int port_campaign_choice_first(void)` | [38](../../../ports/runtime/campaign_finale.c#L38) | — |
| `int port_campaign_finale_choice(unsigned pressed)` | [40–46](../../../ports/runtime/campaign_finale.c#L40-L46) | — |
| `static void stop_volcanoes(Unk_02080440_48 *map)` | [48–53](../../../ports/runtime/campaign_finale.c#L48-L53) | `MapObject_ClearVariant` |
| `void MapObjects_ClearKind2Variants(void)` | [55](../../../ports/runtime/campaign_finale.c#L55) | `stop_volcanoes` |
| `void OtherMapObjects_ClearKind2Variants(void)` | [56–59](../../../ports/runtime/campaign_finale.c#L56-L59) | `stop_volcanoes` |
| `void port_campaign_event_push(void)` | [62](../../../ports/runtime/campaign_finale.c#L62) | — |
| `void port_campaign_event_pop(void)` | [63](../../../ports/runtime/campaign_finale.c#L63) | — |
| `void port_campaign_rain_sound(void)` | [65](../../../ports/runtime/campaign_finale.c#L65) | `port_audio_sub` |
| `void port_campaign_rain_sound_stop(void)` | [66](../../../ports/runtime/campaign_finale.c#L66) | `port_audio_sub_stop` |
| `void port_campaign_bolt_discharge(void)` | [67–71](../../../ports/runtime/campaign_finale.c#L67-L71) | `port_audio_sub_stop`, `port_unit_audio_effect` |
| `void port_campaign_bolt_break(void)` | [72](../../../ports/runtime/campaign_finale.c#L72) | `port_unit_audio_effect` |
| `void port_campaign_bolt_flash_sound(void)` | [73](../../../ports/runtime/campaign_finale.c#L73) | `port_unit_audio_effect` |
| `static void bolt_flash(int in, int out)` | [75–83](../../../ports/runtime/campaign_finale.c#L75-L83) | `PortRetailAi_CaptureViewInit`, `PortTile_Flash` |
| `void port_campaign_bolt_long_flash(void)` | [85](../../../ports/runtime/campaign_finale.c#L85) | `bolt_flash` |
| `void port_campaign_bolt_final_flash(void)` | [86](../../../ports/runtime/campaign_finale.c#L86) | `bolt_flash` |
| `void port_campaign_bolt_short_flash(void)` | [87](../../../ports/runtime/campaign_finale.c#L87) | `bolt_flash` |
| `void port_campaign_bolt_stop_shake(void)` | [89–94](../../../ports/runtime/campaign_finale.c#L89-L94) | `PortTile_StopShake` |
| `static void bolt_shake(int table, int frames)` | [96–104](../../../ports/runtime/campaign_finale.c#L96-L104) | `PortRetailAi_CaptureViewInit`, `PortTile_Shake` |
| `void port_campaign_bolt_charge(void)` | [106–110](../../../ports/runtime/campaign_finale.c#L106-L110) | `port_audio_sub`, `bolt_shake` |
| `void port_campaign_bolt_impact(void)` | [112–116](../../../ports/runtime/campaign_finale.c#L112-L116) | `port_campaign_bolt_stop_shake`, `bolt_shake` |
| `void port_campaign_volcano_preview(void)` | [122–127](../../../ports/runtime/campaign_finale.c#L122-L127) | `PortVolcano_Start` |
| `void port_campaign_volcano_preview_other(void)` | [129–134](../../../ports/runtime/campaign_finale.c#L129-L134) | `PortVolcano_Start` |
| `int port_campaign_finale_effect_busy(void)` | [136–143](../../../ports/runtime/campaign_finale.c#L136-L143) | `PortTile_FlashOrTimedShakePending`, `PortVolcano_Pending` |
| `static void remove_oozium_spawn_occupant(unsigned x, unsigned y)` | [145–149](../../../ports/runtime/campaign_finale.c#L145-L149) | `MAP_TILE_INDEX`, `PortNative_UnitDestroyed` |
| `void Ov001_StartUnitTaskAt3_10(void)` | [151](../../../ports/runtime/campaign_finale.c#L151) | `remove_oozium_spawn_occupant` |
| `void Ov001_StartUnitTaskAt9_12(void)` | [152](../../../ports/runtime/campaign_finale.c#L152) | `remove_oozium_spawn_occupant` |
| `void Ov001_StartUnitTaskAt15_10(void)` | [153](../../../ports/runtime/campaign_finale.c#L153) | `remove_oozium_spawn_occupant` |
| `static void spawn_oozium(unsigned x, unsigned y)` | [155–158](../../../ports/runtime/campaign_finale.c#L155-L158) | `Unit_Create`, `Map_RebuildUnitTiles` |
| `void Ov001_SpawnOoziumAt3_10(void)` | [160](../../../ports/runtime/campaign_finale.c#L160) | `spawn_oozium` |
| `void Ov001_SpawnOoziumAt9_12(void)` | [161](../../../ports/runtime/campaign_finale.c#L161) | `spawn_oozium` |
| `void Ov001_SpawnOoziumAt15_10(void)` | [162](../../../ports/runtime/campaign_finale.c#L162) | `spawn_oozium` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static int choice_enabled` | [19](../../../ports/runtime/campaign_finale.c#L19) | `static int choice_enabled;` |
| `static u16 choice_answer` | [20](../../../ports/runtime/campaign_finale.c#L20) | `static u16 choice_answer;` |
| `extern TilePointU16 *data_02167e98[]` | [119](../../../ports/runtime/campaign_finale.c#L119) | `extern TilePointU16 *data_02167e98[];` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `remove_oozium_spawn_occupant` ([145–149](../../../ports/runtime/campaign_finale.c#L145-L149)): `unsigned slot` ([147](../../../ports/runtime/campaign_finale.c#L147))
