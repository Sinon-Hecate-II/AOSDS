# `ports/runtime/campaign_experience.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/campaign_experience.c) · 158 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `void port_campaign_experience_reset(void)` | [35–38](../../../ports/runtime/campaign_experience.c#L35-L38) | — |
| `int BattleScore_Speed(int player)` | [42–54](../../../ports/runtime/campaign_experience.c#L42-L54) | `Player1Team_HasPlayerInGame`, `Player_IsInGame` |
| `int ProfileHeaders_UpdateBest(int profile, int score)` | [58–68](../../../ports/runtime/campaign_experience.c#L58-L68) | `port_campaign_progress_checkpoint_best`, `port_battle_campaign_checkpoint`, `port_battle_campaign_retail_checkpoint` |
| `void port_campaign_experience_prepare(void)` | [70–91](../../../ports/runtime/campaign_experience.c#L70-L91) | `port_campaign_map`, `BattleScore_Compute`, `BattleResults_AwardExperience` |
| `int port_campaign_experience_commit(unsigned won)` | [93–136](../../../ports/runtime/campaign_experience.c#L93-L136) | `port_campaign_experience_prepare`, `memcpy`, `PlayRecords_AddCoins`, `port_campaign_progress_finish`, `port_battle_campaign_checkpoint` |
| `void port_campaign_experience_draw(u32 *pixels, int upper)` | [138–158](../../../ports/runtime/campaign_experience.c#L138-L158) | `port_ui_text`, `ExperienceToRank`, `snprintf`, `Text_Get` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static CampaignExperience experience` | [33](../../../ports/runtime/campaign_experience.c#L33) | `static CampaignExperience experience;` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `BattleScore_Speed` ([42–54](../../../ports/runtime/campaign_experience.c#L42-L54)): `const MapHeader *header` ([47](../../../ports/runtime/campaign_experience.c#L47)); `unsigned offset` ([48](../../../ports/runtime/campaign_experience.c#L48)); `int par` ([49](../../../ports/runtime/campaign_experience.c#L49)); `int day` ([50](../../../ports/runtime/campaign_experience.c#L50))
- `ProfileHeaders_UpdateBest` ([58–68](../../../ports/runtime/campaign_experience.c#L58-L68)): `unsigned previous` ([61](../../../ports/runtime/campaign_experience.c#L61))
- `port_campaign_experience_prepare` ([70–91](../../../ports/runtime/campaign_experience.c#L70-L91)): `unsigned old_rank_total` ([77](../../../ports/runtime/campaign_experience.c#L77))
- `port_campaign_experience_commit` ([93–136](../../../ports/runtime/campaign_experience.c#L93-L136)): `unsigned mission` ([97](../../../ports/runtime/campaign_experience.c#L97)); `u8 previous_scores[CO_COUNT]` ([98](../../../ports/runtime/campaign_experience.c#L98)); `unsigned cos[]` ([103](../../../ports/runtime/campaign_experience.c#L103)); `unsigned co` ([105](../../../ports/runtime/campaign_experience.c#L105)); `u32 *rank_counter` ([111](../../../ports/runtime/campaign_experience.c#L111)); `unsigned previous_rank_count` ([118](../../../ports/runtime/campaign_experience.c#L118)); `unsigned balance` ([121](../../../ports/runtime/campaign_experience.c#L121))
- `port_campaign_experience_draw` ([138–158](../../../ports/runtime/campaign_experience.c#L138-L158)): `unsigned count` ([146](../../../ports/runtime/campaign_experience.c#L146)); `char line[72]` ([149](../../../ports/runtime/campaign_experience.c#L149)); `int difference` ([150](../../../ports/runtime/campaign_experience.c#L150)); `int old_rank` ([151](../../../ports/runtime/campaign_experience.c#L151)); `int rank` ([152](../../../ports/runtime/campaign_experience.c#L152))
