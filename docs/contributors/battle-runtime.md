# Shared battlefield, CPU and results

[Contributor guide index](README.md)

The frontend chooses a map, commanders and rules; `battle_main.c` consumes launch actions and starts the native battle runtime. `battle_state.c` handles common state; `battle_actions.c` and `movement_state.c` handle legal actions/movement, `production.c` handles builds, `turn_state.c` handles turn transitions, `battle_menu.c` handles interaction, `map_view.c` and `top_screen.c` render views. CO/skill/power logic and CPU turn integration must preserve reconstructed data layouts. `two_front.c` and `cross_front.c` coordinate linked fronts. `frontend_results.inc.c` handles match results presentation, score/quotes and Survival/War Room variants; actual save record updates are separate.

When changing an action, trace input → battle menu → action legality → mutation → animation/reaction → end-of-action/turn state. Avoid putting combat rules inside draw functions. Keep coordinate conversion separate from logical tile indexes. Preserve player/front identity across snapshots, weather, CO changes and tag strikes. `AWDS_RETAIL_AI_INTEGRATION` selects original AI integration: consult staged source closure and audit notes, do not assume all native fallbacks are equivalent. The Versus battlefield is intentionally a stable baseline; changes require focused regression evidence.

| Identifier | Meaning |
|---|---|
| `two_front_views`, `rendered_front` | Host rendering front state. |
| `battle_wipe_close`, `battle_wipe_open`, `pending_versus_launch` | Transition counters and deferred launch. |
| `selected_map`, `design_game`, `war_game`, `survival_game`, `campaign_game` | Host launch map and active mode flags. |
| `gKeypad->held/pressed/repeat` | Current buttons, edge presses and repeat events; choose appropriate one for each action. |

Test human vs CPU, movement, production, capture, cargo, damage, fog/weather, CO powers, cross-front state, suspend, results and return. See [verification gaps](verification.md) for reported regressions; re-run relevant checks.

## Source files and line references

- [`ports/runtime/battle_state.c`](../../ports/runtime/battle_state.c) — [function/state reference](source/ports__runtime__battle_state.c.md)
- [`ports/runtime/battle_actions.c`](../../ports/runtime/battle_actions.c) — [function/state reference](source/ports__runtime__battle_actions.c.md)
- [`ports/runtime/battle_menu.c`](../../ports/runtime/battle_menu.c) — [function/state reference](source/ports__runtime__battle_menu.c.md)
- [`ports/runtime/movement_state.c`](../../ports/runtime/movement_state.c) — [function/state reference](source/ports__runtime__movement_state.c.md)
- [`ports/runtime/turn_state.c`](../../ports/runtime/turn_state.c) — [function/state reference](source/ports__runtime__turn_state.c.md)
- [`ports/runtime/production.c`](../../ports/runtime/production.c) — [function/state reference](source/ports__runtime__production.c.md)
- [`ports/runtime/co_state.c`](../../ports/runtime/co_state.c) — [function/state reference](source/ports__runtime__co_state.c.md)
- [`ports/runtime/power_state.c`](../../ports/runtime/power_state.c) — [function/state reference](source/ports__runtime__power_state.c.md)
- [`ports/runtime/cpu_turn.inc.c`](../../ports/runtime/cpu_turn.inc.c) — [function/state reference](source/ports__runtime__cpu_turn.inc.c.md)
- [`ports/runtime/cpu_policy.c`](../../ports/runtime/cpu_policy.c) — [function/state reference](source/ports__runtime__cpu_policy.c.md)
- [`ports/runtime/two_front.c`](../../ports/runtime/two_front.c) — [function/state reference](source/ports__runtime__two_front.c.md)
- [`ports/runtime/cross_front.c`](../../ports/runtime/cross_front.c) — [function/state reference](source/ports__runtime__cross_front.c.md)
- [`ports/runtime/map_view.c`](../../ports/runtime/map_view.c) — [function/state reference](source/ports__runtime__map_view.c.md)
- [`ports/runtime/top_screen.c`](../../ports/runtime/top_screen.c) — [function/state reference](source/ports__runtime__top_screen.c.md)
- [`ports/runtime/frontend_results.inc.c`](../../ports/runtime/frontend_results.inc.c) — [function/state reference](source/ports__runtime__frontend_results.inc.c.md)

## Tests and fixtures

These are validation entry points, not recorded test results. Some standalone sources need explicit compilation or inclusion in a test target; check CMake first.

- [`ports/tests/battle_menu_checks.c`](../../ports/tests/battle_menu_checks.c)
- [`ports/tests/retail_ai_checks.c`](../../ports/tests/retail_ai_checks.c)
- [`ports/tests/two_front_turns_checks.inc.c`](../../ports/tests/two_front_turns_checks.inc.c)
- [`ports/tests/weather_checks.c`](../../ports/tests/weather_checks.c)
- [`ports/tests/fuel_checks.c`](../../ports/tests/fuel_checks.c)
- [`ports/tests/match_checks.c`](../../ports/tests/match_checks.c)

## Battlefield presentation invariants

Faction HQ tiles follow `Weather_LoadTileGraphics` and `Palette_GetArmyBlock`: four 256-byte blocks at `0x4c00` through `0x4f00`; index `(Player_GetArmyStyle(player)-1)*2 + ((player-1)&1)`. Army style and colour are independent. Validate both flat and tilted cameras when changing styles or fronts (`native_hq_army_styles`).

Birds/clouds are cosmetic and must not advance gameplay RNG. Use battlefield-specific sprite data rather than campaign crossing sprites. The original `gWeatherCloudSpeeds` signed 8.8 pairs are (48,-80), (96,-32), (64,-112), (128,-32). The scrolling cloud layer uses A5I3 texture `/bmap/02b`, palette `/bmap/02c`, polygon alpha 8 and the camera-relative plane at Z=0x300; exact DS blending/depth still require matched comparisons. Test `native_battlefield_ambient` for render purity, weather/tileset gating and motion.
