# Campaign verification matrix

This matrix records existing verification evidence for the 25 story missions and three optional lab maps. Native opening fixtures check map identity/dimensions, deployment, Day 1/current player, unfinished match state, power visibility and time limit. Objective fixtures exercise scripted events and arranged victories. A pass does not establish full retail parity or a natural playthrough. Re-run against the current build after relevant changes.

## Mission coverage

| Mission | Name | Normal opening | Hard opening | Secondary map ID | Normal objective regression | Direct retail opening capture |
|---|---|---|---|---|---|---|
| 1 | Jake's Trial | Pass | Pass | — | `early-battles` | Captured |
| 2 | The New Black | Pass | Pass | — | `early-battles` | Captured |
| 3 | Max Attacks | Pass | Pass | — | `early-battles` | Not captured |
| 4 | Reclaim the Skies | Pass | Pass | — | `early-battles` | Not captured |
| 5 | Neverending War | Pass | Pass | — | `early-battles` | Not captured |
| 6 | The Ocean Blue | Pass | Pass | — | `early-battles` | Not captured |
| 7 | Fog Rolls In | Pass | Pass | — | `early-battles` | Not captured |
| 8 | Tag Battle | Pass | Pass | — | `early-battles` | Not captured |
| 9 | Victory or Death! | Pass | Pass | 0xfc | `mission9` | Not captured |
| 10 | Black Boats Ahoy! | Pass | Pass | — | `early-battles` | Not captured |
| 11 | Lightning Strikes | Pass | Pass | 0xfd | `after-10` | Not captured |
| 12 | Frozen Fortress | Pass | Pass | — | `after-10` | Not captured |
| 13 | Verdant Hills | Pass | Pass | — | `after-12` | Not captured |
| 14 | Snow Hunters | Pass | Pass | — | `after-12` | Not captured |
| 15 | Omens and Signs | Pass | Pass | 0xfe | `after-12` | Not captured |
| 16 | Into the Woods | Pass | Pass | — | `after-15` | Not captured |
| 17 | Muck Amok! | Pass | Pass | — | `after-15` | Not captured |
| 18 | Healing Touch | Pass | Pass | — | `after-15` | Not captured |
| 19 | Crystal Calamity | Pass | Pass | — | `after-15` | Not captured |
| 20 | Dark Ambition | Pass | Pass | — | `finale` | Not captured |
| 21 | Pincer Strike | Pass | Pass | — | `finale` | Not captured |
| 22 | Ring of Fire | Pass | Pass | 0xff | `finale` | Not captured |
| 23 | Surrounded! | Pass | Pass | — | `finale` | Not captured |
| 24 | For the Future! | Pass | Pass | — | `finale` | Not captured |
| 25 | Means to an End | Pass | Pass | 0x100 | `finale` | Not captured |
| Lab 1 | The Long March | Pass | Pass | — | `labs` | Not captured |
| Lab 2 | Lash's Test | Pass | Pass | — | `labs` | Not captured |
| Lab 3 | Spiral Garden | Pass | Pass | — | `labs` | Not captured |

## Evidence scope and remaining checks

- The opening fixtures cover both difficulties (56 cases). Normal objective fixtures exercise tutorial restrictions, APC unload/HQ capture, timer, scripted defeat, linked-front merge, cannons, Oozium, crystal healing, satellite, Grand Bolt, lab objectives and ending presentation. Hard objective parity, full natural progression and linked-front gameplay remain to be verified directly.
- Direct retail opening captures exist for Normal missions 1 and 2. Mission 2 agrees on 4,000 funds, five allied units, three enemies and hidden power stars. Camera/cursor, animation and profile unlocks differ; this is not a pixel-perfect comparison. The retail terrain-cost Oozium row is gated by GameFlag 59. Other missions need direct retail comparisons. The finale passed standalone, but a complete final CTest invocation was not recorded.
- For Normal missions 1–4 the original scripts clear `MAP_STATE->unk_5c` via `func_02019b94`; Normal 5 and Hard 1 retain the meter. Draw portraits and funds independently of this flag. See [Campaign implementation](contributors/campaign.md). Secondary-map visibility needs separate verification.

## Reproduce

Use the locally prepared assets and retail AI configuration in [setup](setup.md). Substitute your configured build directory:

```sh
cmake --build build/release --target awds_battle_menu_checks awds_battle_live --parallel
ctest --test-dir build/release -R '^native_campaign_(opening_|audit_)' -j4 --output-on-failure
ctest --test-dir build/release -R '^native_campaign_(finale|after_omens|labs|power_meter)$' --output-on-failure
```

Use disposable save copies and match mission, difficulty, profile unlocks, camera, cursor and animation phase in melonDS. Keep captures and personal data local. Follow the [verification workflow](contributors/verification.md).
