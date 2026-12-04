# `ports/runtime/campaign_skills.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/campaign_skills.c) · 142 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `unsigned port_campaign_skill_rank(unsigned co)` | [28–34](../../../ports/runtime/campaign_skills.c#L28-L34) | `GameFlag_IsSet`, `Co_GetRank` |
| `unsigned port_campaign_skill_slots(unsigned rank)` | [36–39](../../../ports/runtime/campaign_skills.c#L36-L39) | — |
| `void port_campaign_skill_columns(ForceRankScreen *picker)` | [41–46](../../../ports/runtime/campaign_skills.c#L41-L46) | `ForceRankScreen_FillColumns` |
| `void port_skill_read_for(unsigned co,unsigned set,u8 skills[FORCE_RANK_SLOT_COUNT])` | [48–76](../../../ports/runtime/campaign_skills.c#L48-L76) | `port_campaign_skill_rank`, `memset`, `port_campaign_skill_columns`, `memchr`, `port_campaign_skill_slots` |
| `int port_skill_write_for(unsigned co,unsigned set,const u8 skills[FORCE_RANK_SLOT_COUNT])` | [78–92](../../../ports/runtime/campaign_skills.c#L78-L92) | `port_campaign_progress_save_skills`, `port_war_progress_save_skills`, `port_versus_progress_save_skills` |
| `static void apply_skills(unsigned player,unsigned row,unsigned saved_set,int allow_cpu)` | [94–110](../../../ports/runtime/campaign_skills.c#L94-L110) | `port_skill_read_for` |
| `void port_campaign_skill_read(unsigned co,u8 skills[FORCE_RANK_SLOT_COUNT])` | [113–116](../../../ports/runtime/campaign_skills.c#L113-L116) | `port_skill_read_for` |
| `int port_campaign_skill_write(unsigned co,const u8 skills[FORCE_RANK_SLOT_COUNT])` | [118–121](../../../ports/runtime/campaign_skills.c#L118-L121) | `port_skill_write_for` |
| `void port_campaign_skill_apply(unsigned player,unsigned row)` | [123–126](../../../ports/runtime/campaign_skills.c#L123-L126) | `apply_skills` |
| `unsigned port_versus_skill_set(unsigned co,unsigned player)` | [128–133](../../../ports/runtime/campaign_skills.c#L128-L133) | — |
| `void port_versus_skill_apply(unsigned player,unsigned row)` | [135–140](../../../ports/runtime/campaign_skills.c#L135-L140) | `apply_skills`, `port_versus_skill_set` |
| `void port_war_skill_apply(unsigned player,unsigned row)` | [142](../../../ports/runtime/campaign_skills.c#L142) | `apply_skills` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `extern ForceRankInfo Ov000_gForceRankTable[128]` | [16](../../../ports/runtime/campaign_skills.c#L16) | `extern ForceRankInfo Ov000_gForceRankTable[128];` |
| `ForceRankInfo Ov000_gForceRankTable[SKILL_ID_COUNT]` | [18](../../../ports/runtime/campaign_skills.c#L18) | `ForceRankInfo Ov000_gForceRankTable[SKILL_ID_COUNT] = {` |
| `ForceRankScreen *gForceRankScreen` | [23](../../../ports/runtime/campaign_skills.c#L23) | `ForceRankScreen *gForceRankScreen;` |
| `extern BattleSaveSkillSet data_022a72c8[ARMY_SLOT_COUNT][PLAYER_CO_COUNT]` | [26](../../../ports/runtime/campaign_skills.c#L26) | `extern BattleSaveSkillSet data_022a72c8[ARMY_SLOT_COUNT][PLAYER_CO_COUNT];` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `port_skill_read_for` ([48–76](../../../ports/runtime/campaign_skills.c#L48-L76)): `unsigned rank` ([50](../../../ports/runtime/campaign_skills.c#L50)); `ForceRankScreen picker` ([56](../../../ports/runtime/campaign_skills.c#L56)); `const u8 *saved` ([58](../../../ports/runtime/campaign_skills.c#L58)); `unsigned count` ([60](../../../ports/runtime/campaign_skills.c#L60)); `unsigned skill` ([62](../../../ports/runtime/campaign_skills.c#L62)); `unsigned col` ([66](../../../ports/runtime/campaign_skills.c#L66)); `const ForceRankColumn *column` ([68](../../../ports/runtime/campaign_skills.c#L68))
- `port_skill_write_for` ([78–92](../../../ports/runtime/campaign_skills.c#L78-L92)): `ForceRankSet compact` ([80](../../../ports/runtime/campaign_skills.c#L80)); `unsigned count` ([81](../../../ports/runtime/campaign_skills.c#L81)); `u8 v` ([89](../../../ports/runtime/campaign_skills.c#L89))
- `apply_skills` ([94–110](../../../ports/runtime/campaign_skills.c#L94-L110)): `const Player *slot` ([96](../../../ports/runtime/campaign_skills.c#L96)); `unsigned co` ([101](../../../ports/runtime/campaign_skills.c#L101)); `unsigned set` ([103](../../../ports/runtime/campaign_skills.c#L103)); `ForceRankSet skills` ([104](../../../ports/runtime/campaign_skills.c#L104)); `unsigned bit` ([107](../../../ports/runtime/campaign_skills.c#L107))
- `port_versus_skill_apply` ([135–140](../../../ports/runtime/campaign_skills.c#L135-L140)): `const Player *slot` ([137](../../../ports/runtime/campaign_skills.c#L137)); `unsigned co` ([138](../../../ports/runtime/campaign_skills.c#L138))
