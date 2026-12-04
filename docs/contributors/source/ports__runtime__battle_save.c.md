# `ports/runtime/battle_save.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/battle_save.c) · 540 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `void port_battle_campaign_checkpoint_reset(void)` | [65–69](../../../ports/runtime/battle_save.c#L65-L69) | — |
| `u32 port_battle_campaign_checkpoint(void)` | [71](../../../ports/runtime/battle_save.c#L71) | — |
| `int port_battle_campaign_retail_checkpoint(void)` | [72](../../../ports/runtime/battle_save.c#L72) | — |
| `static const char *save_path_for(int campaign,unsigned profile)` | [77–90](../../../ports/runtime/battle_save.c#L77-L90) | `getenv`, `snprintf` |
| `const char *port_battle_save_message(void)` | [91](../../../ports/runtime/battle_save.c#L91) | — |
| `int port_battle_save_clear_war(void)` | [94–98](../../../ports/runtime/battle_save.c#L94-L98) | `port_retail_save_enabled`, `save_path_for`, `remove` |
| `static u32 checksum(const NativeBattleSave *s)` | [99–103](../../../ports/runtime/battle_save.c#L99-L103) | `offsetof` |
| `static unsigned suspend_game_mode(int mode)` | [104](../../../ports/runtime/battle_save.c#L104) | — |
| `static int valid_map(const NativeBattleSave *s,int retail,int human_turn,int hard)` | [105–129](../../../ports/runtime/battle_save.c#L105-L129) | `port_battle_map_players`, `port_campaign_map`, `MAP_TILE_OWNER` |
| `static int valid(const NativeBattleSave *s)` | [130–139](../../../ports/runtime/battle_save.c#L130-L139) | `memcmp`, `checksum`, `port_battle_campaign_second_map`, `valid_map` |
| `static int read_save(NativeBattleSave *s,const char *filename)` | [140–146](../../../ports/runtime/battle_save.c#L140-L146) | `fopen`, `memset`, `fread`, `fgetc`, `ferror`, `fclose`, `valid` |
| `static unsigned read_retail_battle(int campaign,unsigned profile,int validate_only)` | [149–157](../../../ports/runtime/battle_save.c#L149-L157) | `port_retail_battle_read_profile`, `suspend_game_mode`, `restore_retail_battle` |
| `static int use_imported_battle(const char *filename)` | [159–167](../../../ports/runtime/battle_save.c#L159-L167) | `port_retail_save_enabled`, `getenv`, `strcmp`, `fopen`, `fclose` |
| `void port_battle_save_select(int campaign)` | [170](../../../ports/runtime/battle_save.c#L170) | — |
| `static unsigned native_save_map(const char *filename,int mode)` | [172–178](../../../ports/runtime/battle_save.c#L172-L178) | `malloc`, `read_save`, `suspend_game_mode`, `free` |
| `unsigned port_battle_save_map_for_profile(int campaign,unsigned profile)` | [180–185](../../../ports/runtime/battle_save.c#L180-L185) | `save_path_for`, `use_imported_battle`, `read_retail_battle`, `native_save_map` |
| `unsigned port_battle_save_map_for(int campaign)` | [187–190](../../../ports/runtime/battle_save.c#L187-L190) | `port_battle_save_map_for_profile`, `port_campaign_active_profile` |
| `unsigned port_battle_save_map(void)` | [192–198](../../../ports/runtime/battle_save.c#L192-L198) | `port_campaign_active_profile`, `save_path_for`, `use_imported_battle`, `read_retail_battle`, `native_save_map` |
| `static Unk_02080440_1c4 retail_map_rules(const BattleSaveMap *map)` | [200–206](../../../ports/runtime/battle_save.c#L200-L206) | `memcpy` |
| `static int store_retail_map(BattleSaveMap *map)` | [208–242](../../../ports/runtime/battle_save.c#L208-L242) | `Map_LoadData`, `func_020c3e5c`, `TileHp_Pack`, `BattleSave_StoreMap`, `memchr` |
| `static int write_retail_battle(void)` | [244–303](../../../ports/runtime/battle_save.c#L244-L303) | `store_retail_map`, `retail_map_rules`, `port_campaign_satellite_missiles_left`, `port_campaign_satellite_charge_frames`, `memcpy`, `restore_retail_battle`, `port_survival_save_battle`, `port_retail_battle_write` |
| `int port_battle_save_write(void)` | [305–359](../../../ports/runtime/battle_save.c#L305-L359) | `port_battle_is_design`, `port_retail_save_enabled`, `port_campaign_busy`, `port_battle_selection_active`, `port_battle_motion_active`, `port_cutscene_active`, `port_power_present_active`, `port_match_finished`, `write_retail_battle`, `save_path_for`, `port_campaign_active_profile`, `calloc`, `memcpy`, `checksum`, `port_campaign_progress_checkpoint_best`, `port_campaign_satellite_charge_frames`, `port_campaign_satellite_missiles_left`, `valid` |
| `int port_battle_save_load(void)` | [360–389](../../../ports/runtime/battle_save.c#L360-L389) | `port_campaign_active_profile`, `save_path_for`, `use_imported_battle`, `read_retail_battle`, `malloc`, `read_save`, `suspend_game_mode`, `port_battle_prepare`, `port_battle_no_co_init`, `memcpy`, `port_weather_restore_versus`, `port_campaign_map`, `port_campaign_satellite_restore`, `Map_RebuildUnitTiles`, `port_cutscene_enable`, `port_war_setup_active`, `port_match_start`, `free` |
| `static int validate_retail_map(const BattleSaveMap *m,int human_turn,int hard)` | [394–432](../../../ports/runtime/battle_save.c#L394-L432) | `calloc`, `retail_map_rules`, `memcpy`, `valid_map`, `free` |
| `static int apply_retail_map(const BattleSaveMap *map)` | [434–458](../../../ports/runtime/battle_save.c#L434-L458) | `BattleSave_LoadMap`, `func_020c4448`, `Map_CountPlayerProperties`, `retail_map_rules`, `MAP_TILE_OWNER`, `MAP_TILE_TERRAIN`, `port_weather_restore_versus`, `Map_RebuildUnitTiles` |
| `static int restore_retail_battle(const BattleSaveRecord *record,int validate_only,int hard)` | [460–531](../../../ports/runtime/battle_save.c#L460-L531) | `port_campaign_map`, `port_battle_campaign_second_map`, `port_battle_map_supported`, `port_war_second_map`, `validate_retail_map`, `port_battle_versus_ds_map`, `memcpy`, `port_battle_prepare_hard_campaign`, `port_battle_prepare_two_maps`, `port_battle_prepare`, `port_battle_no_co_init`, `apply_retail_map`, `port_two_front_restore`, `port_campaign_satellite_restore`, `port_cutscene_enable`, `port_battle_campaign_checkpoint_reset`, `port_campaign_setup_active`, `port_war_setup_active` |
| `int port_battle_save_import_retail(const BattleSaveRecord *record)` | [533–540](../../../ports/runtime/battle_save.c#L533-L540) | `port_retail_save_enabled`, `restore_retail_battle`, `port_battle_save_write` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static const u8 magic[8]` | [59](../../../ports/runtime/battle_save.c#L59) | `static const u8 magic[8]={'A','W','D','S','N','B',0,1};` |
| `static const char *message` | [60](../../../ports/runtime/battle_save.c#L60) | `static const char *message="";` |
| `static u32 campaign_save_checkpoint` | [62](../../../ports/runtime/battle_save.c#L62) | `static u32 campaign_save_checkpoint;` |
| `static int campaign_retail_checkpoint` | [63](../../../ports/runtime/battle_save.c#L63) | `static int campaign_retail_checkpoint;` |
| `extern u32 gRngState` | [73](../../../ports/runtime/battle_save.c#L73) | `extern u32 gRngState;` |
| `extern BattleSaveSkillSet data_022a72c8[ARMY_SLOT_COUNT][PLAYER_CO_COUNT]` | [74](../../../ports/runtime/battle_save.c#L74) | `extern BattleSaveSkillSet data_022a72c8[ARMY_SLOT_COUNT][PLAYER_CO_COUNT];` |
| `extern u8 gGameFlagsLow[4]` | [75](../../../ports/runtime/battle_save.c#L75) | `extern u8 gGameFlagsLow[4];` |
| `static int continue_campaign` | [169](../../../ports/runtime/battle_save.c#L169) | `static int continue_campaign;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `save_path_for` ([77–90](../../../ports/runtime/battle_save.c#L77-L90)): `const char *base` ([79](../../../ports/runtime/battle_save.c#L79)); `static char war_filename[1024]` ([82](../../../ports/runtime/battle_save.c#L82)); `int length` ([83](../../../ports/runtime/battle_save.c#L83)); `static char filename[1024]` ([87](../../../ports/runtime/battle_save.c#L87)); `int length` ([88](../../../ports/runtime/battle_save.c#L88))
- `port_battle_save_clear_war` ([94–98](../../../ports/runtime/battle_save.c#L94-L98)): `const char *filename` ([96](../../../ports/runtime/battle_save.c#L96))
- `checksum` ([99–103](../../../ports/runtime/battle_save.c#L99-L103)): `const u8 *p` ([100](../../../ports/runtime/battle_save.c#L100)); `size_t i` ([100](../../../ports/runtime/battle_save.c#L100)); `u32 crc` ([100](../../../ports/runtime/battle_save.c#L100)); `unsigned bit` ([101](../../../ports/runtime/battle_save.c#L101)); `u8 b` ([101](../../../ports/runtime/battle_save.c#L101))
- `valid_map` ([105–129](../../../ports/runtime/battle_save.c#L105-L129)): `unsigned i` ([106](../../../ports/runtime/battle_save.c#L106)); `const unsigned count` ([106](../../../ports/runtime/battle_save.c#L106)); `unsigned kind` ([114](../../../ports/runtime/battle_save.c#L114)); `const MapUnit *u` ([123](../../../ports/runtime/battle_save.c#L123))
- `valid` ([130–139](../../../ports/runtime/battle_save.c#L130-L139)): `int known_format` ([132](../../../ports/runtime/battle_save.c#L132))
- `read_save` ([140–146](../../../ports/runtime/battle_save.c#L140-L146)): `FILE *f` ([141](../../../ports/runtime/battle_save.c#L141)); `size_t n` ([141](../../../ports/runtime/battle_save.c#L141)); `int extra` ([141](../../../ports/runtime/battle_save.c#L141))
- `read_retail_battle` ([149–157](../../../ports/runtime/battle_save.c#L149-L157)): `BattleSaveRecord record` ([151](../../../ports/runtime/battle_save.c#L151)); `int hard` ([152](../../../ports/runtime/battle_save.c#L152))
- `use_imported_battle` ([159–167](../../../ports/runtime/battle_save.c#L159-L167)): `const char *format` ([162](../../../ports/runtime/battle_save.c#L162)); `FILE *file` ([164](../../../ports/runtime/battle_save.c#L164))
- `native_save_map` ([172–178](../../../ports/runtime/battle_save.c#L172-L178)): `NativeBattleSave *s` ([174](../../../ports/runtime/battle_save.c#L174)); `unsigned id` ([175](../../../ports/runtime/battle_save.c#L175))
- `port_battle_save_map_for_profile` ([180–185](../../../ports/runtime/battle_save.c#L180-L185)): `const char *filename` ([182](../../../ports/runtime/battle_save.c#L182))
- `port_battle_save_map` ([192–198](../../../ports/runtime/battle_save.c#L192-L198)): `unsigned profile` ([194](../../../ports/runtime/battle_save.c#L194)); `const char *filename` ([195](../../../ports/runtime/battle_save.c#L195))
- `retail_map_rules` ([200–206](../../../ports/runtime/battle_save.c#L200-L206)): `Unk_02080440_1c4 rules` ([202](../../../ports/runtime/battle_save.c#L202))
- `store_retail_map` ([208–242](../../../ports/runtime/battle_save.c#L208-L242)): `unsigned count` ([220](../../../ports/runtime/battle_save.c#L220)); `unsigned changed` ([222](../../../ports/runtime/battle_save.c#L222)); `u8 packed_hp[sizeof(MAP_STATE->tileHp)+1]` ([230](../../../ports/runtime/battle_save.c#L230))
- `write_retail_battle` ([244–303](../../../ports/runtime/battle_save.c#L244-L303)): `BattleSaveRecord record` ([246](../../../ports/runtime/battle_save.c#L246)); `const int campaign` ([247](../../../ports/runtime/battle_save.c#L247)); `const int war` ([248](../../../ports/runtime/battle_save.c#L248)); `const int survival` ([249](../../../ports/runtime/battle_save.c#L249)); `unsigned fronts` ([254](../../../ports/runtime/battle_save.c#L254)); `int stored` ([258](../../../ports/runtime/battle_save.c#L258)); `extern Unk_021694c0 *data_021694c0` ([264](../../../ports/runtime/battle_save.c#L264)); `Unk_021694c0 scene` ([265](../../../ports/runtime/battle_save.c#L265)); `extern int port_direct_data_02169ba4[8][5]` ([268](../../../ports/runtime/battle_save.c#L268)); `static const int scene_kinds[][5]` ([271](../../../ports/runtime/battle_save.c#L271)); `int ok` ([300](../../../ports/runtime/battle_save.c#L300))
- `port_battle_save_write` ([305–359](../../../ports/runtime/battle_save.c#L305-L359)): `NativeBattleSave *s` ([306](../../../ports/runtime/battle_save.c#L306)); `FILE *f` ([306](../../../ports/runtime/battle_save.c#L306)); `char temp[1100]` ([306](../../../ports/runtime/battle_save.c#L306)); `int ok` ([306](../../../ports/runtime/battle_save.c#L306)); `const char *filename` ([318](../../../ports/runtime/battle_save.c#L318)); `u32 checkpoint` ([345](../../../ports/runtime/battle_save.c#L345))
- `port_battle_save_load` ([360–389](../../../ports/runtime/battle_save.c#L360-L389)): `unsigned profile` ([361](../../../ports/runtime/battle_save.c#L361)); `const char *filename` ([362](../../../ports/runtime/battle_save.c#L362)); `NativeBattleSave *s` ([364](../../../ports/runtime/battle_save.c#L364)); `int ok` ([364](../../../ports/runtime/battle_save.c#L364))
- `validate_retail_map` ([394–432](../../../ports/runtime/battle_save.c#L394-L432)): `NativeBattleSave *s` ([396](../../../ports/runtime/battle_save.c#L396)); `int valid` ([406](../../../ports/runtime/battle_save.c#L406)); `Unk_02080440_1c4 rules` ([410](../../../ports/runtime/battle_save.c#L410)); `unsigned width` ([411](../../../ports/runtime/battle_save.c#L411)); `unsigned i` ([412](../../../ports/runtime/battle_save.c#L412)); `const BattleSaveTile *tile` ([414](../../../ports/runtime/battle_save.c#L414)); `unsigned hp` ([418](../../../ports/runtime/battle_save.c#L418)); `unsigned value` ([420](../../../ports/runtime/battle_save.c#L420)); `int object_end` ([424](../../../ports/runtime/battle_save.c#L424)); `const MapObject *object` ([426](../../../ports/runtime/battle_save.c#L426))
- `apply_retail_map` ([434–458](../../../ports/runtime/battle_save.c#L434-L458)): `extern s8 Ov000_gUrbanTerrain[]` ([439](../../../ports/runtime/battle_save.c#L439)); `Unk_02080440_1c4 rules` ([440](../../../ports/runtime/battle_save.c#L440)); `unsigned count` ([441](../../../ports/runtime/battle_save.c#L441)); `unsigned tile` ([444](../../../ports/runtime/battle_save.c#L444))
- `restore_retail_battle` ([460–531](../../../ports/runtime/battle_save.c#L460-L531)): `const BattleSaveMap *primary` ([462](../../../ports/runtime/battle_save.c#L462)); `unsigned main_id` ([463](../../../ports/runtime/battle_save.c#L463)); `int campaign` ([464](../../../ports/runtime/battle_save.c#L464)); `int two` ([465](../../../ports/runtime/battle_save.c#L465)); `int war` ([466](../../../ports/runtime/battle_save.c#L466)); `int survival` ([467](../../../ports/runtime/battle_save.c#L467)); `Unk_021694c0 scene` ([487](../../../ports/runtime/battle_save.c#L487)); `int prepared` ([496](../../../ports/runtime/battle_save.c#L496)); `extern Unk_021694c0 *data_021694c0` ([520](../../../ports/runtime/battle_save.c#L520))
