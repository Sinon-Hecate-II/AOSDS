## Advanced Orbital Strike DS V2.79 — Custom maps in Versus

- Expose the three local Design Room slots in both Versus selectors; use original map IDs, category artwork, names, terrain preview and property counts. DS Battle admits only two-player custom maps.
- Load saved terrain and pre-placed units into normal or linked battles through the existing CO and rules setup; keep the editor Test Battle separate.
- Preserve independent native Normal Battle snapshots and retail suspend map records 10/11. Custom DS Battle retail suspends currently require the primary front to be active; secondary-front imports are guarded.
- Add regression checks for native and retail Design Room slots, both layouts, normal and linked launches, and suspend restoration after editing or removing the original slot.

## Advanced Orbital Strike DS V2.78 — Design Room entry and minimap

- Start Map Edit with a fresh 30x20 map from the original random generator; leave saved slots untouched until explicitly loaded.
- Hide native-only success/status banners over the map canvas; retain error messages and original file dialogs.
- Animate live upper-screen unit dots with the original 64-frame preview cycle (terrain on frames 0/1, dots on frame 22).

## Advanced Orbital Strike DS V2.77 — War Room D-pad controls

- Replace the single-screen skills/EXP arrows with the original directional D-pad sprites, fitted to the existing 16-pixel controls.
- Preserve the unscaled EXP strip, touch regions and dual-screen layout.

## Advanced Orbital Strike DS V2.76 — War Room selector polish

- Inset the horizontal property icons and counts inside the single-screen frame.
- Expand the ruleset frame to show the original 128x16 skills/EXP artwork without scaling; align touch arrows with the new layout.
- Retain the dual-screen selector and records overlay.

## Advanced Orbital Strike DS V2.75 — Single-screen War Room selector

- Share the existing single-screen Versus map list, title and minimap renderer with War Room.
- Show map property counts and the original category and ruleset strips; use R or the record hint to toggle a translucent top-three record panel over the map.
- Keep separate War Room cursor, rule tables, map locks and original dual-screen controls; prevent screen swapping in the combined selector.

## Advanced Orbital Strike DS V2.74 — Campaign dialogue skip

- Use Start to skip eligible mission briefings and battlefield dialogue in Normal and Hard Campaign.
- Respect protected text, final-mission choices and the original conditional event commands; retain Terms and deployment.
- Add ROM-free dialogue-skip policy regression checks.

## Advanced Orbital Strike DS V2.73 — Single-screen linked modes

- Enable linked War Room and Campaign launch in single-screen mode with retail AI integration.
- Share active-front display handoff and read-only previews across linked modes, including deployment.
- Add linked display policy and mode-specific launch regression checks.

## Advanced Orbital Strike DS V2.72 — Single-screen DS Battle

- Enable linked Versus DS Battles in single-screen mode, with a read-only upper preview and automatic active-front handoff.
- Share DS Battle rule controls across display modes.

## Advanced Orbital Strike DS V2.71 — Shared Versus CO selector

- Use the retail-style CO selector and Force Rank set controls in both display modes.
- Keep the combined single-screen map selector on the lower view; restore screen swapping after leaving it.

## Advanced Orbital Strike DS V2.70 — Single-screen map selector polish

- Use the original Select Map lettering without decorative end sprites.
- Fit the property icons and counts inside their panel; preserve the red and blue list borders and improve the draggable scrollbar.

## Advanced Orbital Strike DS V2.69 — Single-screen Versus map selection

- Rework the single-screen map selector using original map artwork, property counts and a five-row scrolling list; retain the dual-screen layout.
- Add category arrows and a draggable map scrollbar, with the original preview available through screen swapping.

## Advanced Orbital Strike DS V2.68 — Native game icon

- Embed the custom AOSDS icon in the Windows game executable.

## Advanced Orbital Strike DS V2.67 — GitHub release updates

- Default to the official GitHub release feed and derive the stable update tag from the launcher checkpoint.
- Keep the launcher and game together in the verified update ZIP; retain local saves, settings and data.
- Remap native release source paths and add a privacy scan for the release binaries and embedded setup worker.

## Advanced Orbital Strike DS V2.65 — Documentation cleanup

- Reorganise contributor, player and build guides around the current implementation.

## Port Continue V2.63 — ROM-free build hotfix

- Move the Versus CO order into first-run ROM data to fix missing `gCoPickOrder.inc.c` during source builds.
- Use the v15 local asset cache; reselect your ROM once. Previous caches and saves are retained.

## Port Continue V2.62 — Scrollable launcher changelog

- Show the full recorded changelog in a read-only, word-wrapped scrollable panel.
- Support mouse wheel, scrollbar, keyboard navigation and copy; reopen at the latest entry.
- Embed release history from CHANGELOG.md and check generated content in contributor validation.

## Port Continue V2.61 — Launcher home cleanup

- Remove the static Latest News illustration and welcome panel.
- Move Quick Actions into the freed space; retain the GitHub link, game information, updates and full-width setup progress.
- No game, save or input changes.

## Port Continue V2.60 — Configurable controls

- Add keyboard and controller bindings, defaults and controller on/off in launcher Options.
- Use the SDL2 mapped controller API with hotplug, digital stick/trigger inputs and configurable screen swap.
- Preserve default keyboard controls, pointer handling, DS input bits and save formats.

## Port Continue V2.59 — Campaign mission audit

- Check all 28 campaign maps in both difficulties, including linked-map setup, opening scripts and power/timer state.
- Restore scripted objective regression coverage after the CO selector redesign.
- Compare Mission 2 with melonDS.

## Port Continue V2.58 — Campaign tutorial power meters

- Hide disabled power meters on both battle HUDs, preserving portraits and funds.
- Verify the original Normal Campaign day-one script gates for missions 1–5.
- Add a focused Campaign power-meter regression.

## Port Continue V2.57 — AI agent guidance

- Added AGENTS.md with repository-specific development, retail verification and save safety instructions.
- Linked agent guidance from contributor entry points and included it in documentation checks.
- No gameplay changes.

## Port Continue V2.56 — Contributor walkthroughs

- Added detailed menu, campaign, skill and save code walkthroughs and a test-selection guide.
- Added ROM-free GitHub contributor checks and checkpoint/changelog consistency validation.
- Fixed stale launcher checkpoint assertions; no gameplay changes.

## Port Continue V2.55 — Contributor documentation

- Added GitHub-ready mode guides, state/variable explanations and annotated source blocks for every main-menu branch.
- Added function and state references for contributors.

## Port Continue V2.54 — Single-screen main menu

- Single screen: reuse the retail-style dual-mode lower menu, including animated cursor, Turn/Back buttons and page transitions.
- Help and medals remain on the upper screen, available with Tab.

## Port Continue V2.53 — Single-screen title prompt

- Single screen: original Touch to Start artwork replaces the keyboard/mouse text prompt.
- Existing Z, Enter and click controls and dual-screen title behaviour remain unchanged.

## Port Continue V2.52 — Single-screen swap and intro

- Single screen: Tab toggles between bottom and top displays; bottom remains default.
- Single screen: original startup sequence and reframed flying logo/white flash.
- Top view ignores touch gestures; dual-screen rendering remains unchanged.

## Port Continue V2.51 — Launcher Mods tab

- Launcher: Mods sidebar tab with a development notice; no mod loading enabled.

## Port Continue V2.50 — Campaign skill-slot graphics

- Campaign: original 2×2 empty slot and blank tiles, equipped skill sprites and retail rank digit spacing.
- Campaign: rank remains visible when Force Rank is locked; unavailable slots and empty partners stay blank.

## Port Continue V2.49 — Campaign CO selectors

- Hard Campaign: HQ-centred minimap and original CO name/marker graphics.
- Campaign: cursor movement/blink and R-button CO information pages.
- Normal Campaign: original 4×5 roster, mission restrictions and locked CO cells.
- Added focused native selector captures and regression checks.

## Port Continue V2.48 — Hard Campaign CO selector (first pass)

- Hard Campaign: original fixed four-column, seven-row roster and deployment overview.
- Hard Campaign: preview, duplicate swap, cancellation, Start confirmation and skill-editor access.
- Restore full CO portraits, rank/skill strips and extracted selector artwork.

## Port Continue V2.47

- Versus: equip selected Force Rank sets for CPU and human COs.
- Save: persist selected set indexes at battle launch without changing unrelated progress.
- DS Battle: retain first-front skill bits when initializing the second front.
- Force Rank: original selected-slot sprite and 16-colour animation cycle.

## Port Continue V2.46

- Versus: original Force Rank editor artwork, full CO portrait, rank and skill-slot display, wallpaper cycle, equipped-skill descriptions.
- Force Rank: retail-positioned slot controls, navigation and clear feedback, compact sorted skill persistence and invalid-ID filtering.
- Tested all four sets, rank limits, removal and replacement, touch, and reload on an isolated retail-format save.

## Port Continue V2.45

- Versus: retail-style CO selection, original default pairs and CPU labels.
- Versus: four Force Rank previews, L/R set selection and X skill editing.
- Versus: retail CO roster order, unlock filtering and directional/touch selection.

## Port Continue V2.44

- Campaign: source-derived total-rank title, panel and stamp transitions.
- Campaign: original rank jingle and stable CO reward ordering.
- Campaign: native-format reward transaction and retail no-op replay protection.

## Port Continue V2.43

- Campaign: Hard Clear banner offset and difficulty-specific recap verification.
- Campaign: best average and clear counter persistence.
- Campaign: post-credits total rank, CO awards and menu return.

## Development checkpoint — V2.42 illustrated campaign ending

- Restore five illustrated ending scenes, 61 original dialogue entries and speaker portraits, before the mission recap.
- Use ROM-cache text and artwork; preserve Ending save and staff credits flow.

## Port Continue V2.41

- Campaign: mission recap from retail save records before staff credits.
- Campaign: original mission title, day count, score and rank sprites; scrolling map preview.
- Recap camera and panel timing from retail; monochrome map effect is approximate.

## Port Continue V2.40

- Campaign: original Campaign Clear banner and opening illustration.
- Campaign: retail Ending profile routes into the ending instead of the mission map.
- Credits: rotate whole text line about its centre, rather than isolated glyphs.

## Development checkpoint — V2.39 Campaign ending (initial retail reconstruction)

- Campaign: staggered credit line rotation and dual-screen scrolling using the 28 original pages.
- Campaign: reveal original backgrounds and display the end card on the main screen.
- Campaign: enforce retail flag 57 skip gate and persist credits completion.

## Development checkpoint — V2.38 Versus result sequence

- Versus: show winning CO quotes before WIN/LOSE and statistics.
- Versus: use retail quote panel geometry, retail CO wallpaper crop and continuous dual-screen result wallpaper.
- Results: restore missing property icons in the shared stats renderer.
- Versus: skip victory quotes when all human players lose to CPU.

## Development checkpoint — V2.37 Unit deletion and cloud shadows

- Battle: original hammer cursor, destruction task and repeated deletion.
- Battle: hide Delete help during targeting; cancel on invalid target.
- Battlefield: correct DS translucent cloud blend at original alpha.

## Development checkpoint — V2.36 Optional free transport

- Launcher: AWBW-style free transport option, disabled by default.
- Battle: stationary drops preserve carrier actions; acted carriers can unload without moving or attacking again.
- Existing boarding restrictions, cargo readiness, retail save layout and CPU AI preserved.

## Development checkpoint — V2.35.1 Launcher version

- Launcher: show the current development version in Home, sidebar and About, sharing the changelog version constant.
- No gameplay, frame pacing, audio, asset cache or save format changes.

## Development checkpoint — V2.35 Sound Room and Survival navigation

- Sound Room: audit all 67 original portrait assignments; restore retail group IDs and RNG selection (including Yellow Comet / Green Earth).
- Sound Room: no intentionally blank portrait entries in the retail catalogue; test fixed and random portraits, idle stability and playback.
- Survival: Next Mission advances with A, B, Start or touch; Exit Map returns to the Battle Menu with Survival selected.
- Survival: retain the existing retail checkpoint on exit without saving.

## Development checkpoint — V2.34 Title attract loop

- Title: restore the retail 688-frame scene timeout and 64-frame black fade on both screens.
- Title: stop title music and restart the complete intro; preserve existing progress.
- Title: keep confirm/touch usable before timeout and reset the timer when returning from menus.

## Development checkpoint — V2.33 Design Room CO editor

- CO editor: original nameplates, army icons and separate lower-screen outfit graphics.
- CO editor: retail grid fallback, palette controls, portrait slide and menu sound cues.
- CO editor: save-on-exit confirmation; Yes commits appearance fields only, No retains session changes.
- Bidirectional retail save tests with melonDS; original save untouched. Prompt presentation and transition timing remain approximate.

## Development checkpoint — V2.32 Sound Room

- Sound Room: original playback controls, title panel, page digits and touch confirmation.
- Sound Room: 32-frame music fades, CO portrait transitions and remembered page row.
- Sound Room: live SDAT channel gain meter and speaker scaling (meter calibration pending).
- Sound Room: retail purchase guard and read-only save regression.

## Development checkpoint — V2.31 Gallery

- Gallery: all 41 overlay 5 artwork pages, original digits and controls.
- Gallery: page fades, wrapping navigation and Info panning.
- Gallery: retail purchase flag and locked/unlocked rank illustrations; read-only progress.
- Linux incremental build, same-save Gallery replay, Combat checkpoint and launcher checks passed. Windows and exact fade/audio parity remain unverified.

## Development checkpoint — V2.30 Combat retail saves

- Combat: native retail stage checkpoint and Continue, retaining defeated roster slots.
- Combat: stage progression and final clear flag; preserve unrelated save records.
- Native-exported checkpoint opened in melonDS; natural clear and reverse direction still unverified.

## Development checkpoint — V2.29 Combat HUD

- Combat: retail four-level power stars, full-charge bounce and active POWER label.
- Combat: animated upper-screen reserve cursor and two-column D-pad selection.
- Combat: original lower-screen power-ready button; remove extra HQ marker.
- Linux build, gauge/selection tests and same-save frontend replay passed. Full-charge and active-power melonDS captures and Windows build remain pending.

## Development checkpoint — V2.28 Combat pickups and Hawke

- Combat: add five pickup effects, original item textures, pickup sound and enemy-removal drop counter.
- Combat: initial Hawke scatter-strike logic, nonlethal area damage and temporary strike markers.
- Combat: preserve the full protection and slowdown timers; retain v14 cache and existing saves.
- Linux tests and same-save native replay passed. Retail pickup/power capture, exact Hawke timing and Windows launcher verification remain pending.

## Development checkpoint — V2.27 Combat AI and powers

- Add Combat-specific pursuit, scattered aiming and terrain checks.
- Add six CO gameplay effects, charge limits and durations from the retail power tables; extract the power table and aim modes from the ROM during setup.
- Add overlay-3 RNG, blocked retry and preset aiming; gate Hawke’s power task.

## Development checkpoint — V2.26 intro, Dual Strike and Combat

- Retain the intro clock across the title flight and delayed title music cue, including multi-tick and zero-tick draws.
- Restore three Dual Strike spark waves, retail lightning and white-fade durations, and lower-screen battlefield dimming. CO sprite positions unchanged.
- Resume standalone Combat: cap active enemy units using the retail preset and track defeated roster cells by spawn record, not reusable unit slot.
- Linux incremental build and focused tests pass; exact intro audio synchronisation, full Dual Strike fidelity and later Combat stage validation remain outstanding.

## Development checkpoint — V2.25 intro timing and Dual Strike

- Pace music-backed startup scenes with a monotonic 60 Hz clock and preload intro assets. Preserve song 41 through the unskipped title flight and 90-frame title music delay.
- Keep the original tag backdrop visible during the CO slide-in; restrict thunder overlays to the lower screen and restore retail gauge sound IDs. CO coordinates unchanged.
- Add timing/continuity regression tests and Jake/Rachel native renderer capture fixture. Actual melonDS phase comparisons; exact audible sync, sparks and end-to-end animation parity remain unverified. Combat unchanged.

## Development checkpoint — V2.24 Combat arena

- Add a dedicated first-stage real-time arena: retail map and roster, movement, collision, basic weapons and AI, property claims, repairs, reserve deployment, timer and outcome handling.
- Extract overlay 3 preset, spawn and movement tables at launcher setup into cache v13; preserve earlier caches and saves. No ROM-derived build inputs.
- Verify native setup and arena checks, actual native frontend replay and deployment/live screenshots against melonDS 1.1.

## Development checkpoint — V2.23 Combat setup retail comparison

- Use actual melonDS 1.1 retail captures (Normal difficulty, Andy, one Mech) to correct Combat setup rendering and touch controls.
- Restore original CO name sprites, power icon, shop unit artwork, star ratings and Next/Start/Delete controls from launcher-extracted resources. Correct preview difficulty names.
- Add same-save native comparison replay and touch purchase/refund checks; preserve original progress and the ROM-free build.

## Development checkpoint — V2.22 standalone Combat setup

- Route Combat New Game and Manual to a dedicated native setup adapter; retain retail difficulty and CO unlock flags, prices, roster limits and refund rules.
- Decode original Combat maps and display a read-only first-stage preview.
- Add Combat setup checks and a native menu replay.

## Development checkpoint — V2.21 Survival events and course summary

- Bind the original day-one introduction and Intel scripts for all 33 Survival maps to the existing native event interpreter, with no Campaign scoring or time-budget changes. Suspended battles restore Intel without replaying the introduction.
- Present a terminal run summary using ROM-derived rank art, original budget labels and committed CO experience changes; no duplicate reward publication. Layout and animation are not yet retail-exact.
- Use v12 first-run cache with validated extended event data. No ROM-derived compile-time files. Preserve all earlier caches and saves.
- Verify all 66 course-map deployments, all 33 hints, six retail-format suspend round trips, and a naturally resolved Turn Basic map-one CPU self-play win. Full natural courses and new melonDS suspend combinations remain outstanding.
- Correct two pre-existing Campaign regression fixtures that bypassed the Continue handler without selecting the Campaign save slot.

## Development hotfix — V2.20.1 clean release build

- Move the six Survival map lists and budget table out of native compile-time extracted includes into checksummed first-run `survival.bin` data.
- Use cache v11 to preserve previous caches and saves; update launcher readiness, worker, game path and developer asset preparation together.

## Development checkpoint — V2.20 SDAT-only audio and Survival results

- Consolidate real-time SDAT playback as the sole runtime audio system.
- Separate sequence and game-level gain; verify the ARM9 128-entry player-volume formula. Enforce original SDAT player-group limits and priority ordering, including special native effect handles.
- Restore the Survival map result panel from original window, text and number resources; acknowledge directly rather than entering Versus statistics. Preview the original budget deduction without writing the result twice.
- Verify 66 course-map deployments, all 33 unique maps, CO carryover, and exact completion experience in disposable fixtures. Full natural courses, original run-summary/story presentation and wider retail suspend interoperability remain outstanding.
- Linux driver, setup, game smoke and Survival regressions passed. Windows and exact retail waveform parity remain unverified.

## Development checkpoint — V2.19 real-time audio default

- Make real-time SDAT playback standard.
- Prepare sound data directly from the ROM during launcher setup.
- Extract the original ARM9 volume lookup table, validate AWD4 input, and add catalogue, runtime-control and installer regressions.
- Linux release worker and playback verified; Windows launcher/frozen worker and exact retail sound parity remain outstanding.

## Development checkpoint — V2.18 experimental real-time audio

- Introduce the KH Days-derived DS hardware mixer and sequence backend with original sound data, stereo playback and staff stream.
- Add sound catalogue, overlap and loop checks and a melonDS Andy theme replay.

## Development checkpoint — V2.17 Survival retail suspend and Continue visuals

- Restore the scrolling Allied Nations wallpaper on Next Mission and the original two-cell ENEMY label on Survival records and Continue.
- Export retail single-front Survival scene mode 5; verify a melonDS-created suspend imports and a native-created day-two suspend restores the retail information screen.
- Default new Windows launcher settings to retail saves, preserving explicit existing choices. Native saves remain available for future mods.
- Add a scene-state regression check and retail replay scenarios. Other course/map interoperability, full-course natural victories, original story/results and Windows verification remain outstanding.

## Development checkpoint — V2.16 Survival persistence

- Commit Survival battle record 1 and original course progress independently of Versus and War Room. Support battle and between-map Continue, Basic and Champion results and reward publication.
- Verify both native save modes on disposable copies, including real CPU turns, map transitions and controlled completion/loss fixtures. Restore the supplied retail Time Survival checkpoint, confirmed in melonDS.

## Development checkpoint — V2.14 Survival session battles

- Enable experimental session-only Survival deployment on original maps, using original Money/Turn/Time budget and map-cost routines, shared battlefield and retail AI.
- Preserve previous run, flags and records; prevent Survival writes to Versus or War Room suspend slots. Restore original state on exit; no Survival record publication.
- Verify six course variants through day two, budget defeat, and controlled next-map transitions with CO pair and budget carryover. Capture retail Money Basic day one.

## Development checkpoint — V2.13 Survival menus and records

- Restore original Survival type menu, six course variants, budgets, unlocks, ranks and the 33 map previews with ROM-derived UI.
- Read existing course and map records without modifying saves. Verify fresh and populated profiles against melonDS.
- Add disposable-save regression checks and retail replays.

## Development checkpoint — V2.12 battlefield ambient animation

- Restore the original clear-weather bird and shadow graphics from `/bmap/0b3`, original four poses, animation durations and fixed-point flight speeds. Sample the visual clock without changing the battle RNG.
- Replace the former ground-projected cloud UV approximation with the original elevated camera-relative quad geometry and fractional scrolling. Preserve the existing approximate blend and scene gates.
- Add a repeatable melonDS idle replay and native ambient regression; three bird poses matched all 65 opaque RGB555 pixels.

## Development checkpoint — V2.11 faction HQ artwork

- Restore retail owner-specific HQ tile blocks in the shared map view, selecting the original block by army style and player-slot parity while preserving the existing army-colour palette. Covers the flat and tilted battlefield renderers and updates after CO selection.
- Verify all five army styles and compare Kindle on Spann Island in melonDS.

## Development checkpoint — V2.10 Pre-Survival

- Connect linked War Room maps to the existing two-front runtime and retail CPU planner; verify all four rulesets through day four and retail-format linked suspend/Continue.
- Implement the original 96-item Battle Maps catalogue, prerequisites, funds, purchase confirmation and saved unlocks.
- Implement Sound Room browsing and play/stop requests for all 67 retail tracks, and extend local audio preparation to cover the catalogue.
- Implement Design Room CO colour grid, eight colour variants, rank-10 picture switching and save persistence. Use original portrait tiles and colour selector artwork.
- Add retail replay scenarios, disposable-save checks and an X11 capture adapter.

## Development checkpoint — V2.9 War Room suspend

- Restore War Room-specific suspend and Continue in both save formats; use cartridge record 5 and a separate native `.war` file. Preserve Versus and Campaign saves.
- Support setup-phase saves, restore Setup/CO Info and horizontal save confirmation. Clear War Room suspend on completed results.
- Verify bidirectional melonDS/native resume, day-zero retail setup restore, resumed natural CPU defeat, and isolated save cleanup. Linked battles and exact visual parity remain outstanding.

## Development checkpoint — V2.8 War Room CPU battles

- Reuse the existing original CPU planner and battlefield; verify complete naturally resolved War Room matches (day-eight loss and day-fifteen self-play win), 265-point victory record persistence, all four rulesets and multi-army CPU turns.
- Correct War Room result scorecard routing without changing Versus field rendering or AI.
- Add disposable-save CPU replay wrapper, retail day-eight replay and verification notes. Retail result breakpoint, linked maps, suspend and exact visual parity remain outstanding.

## Development checkpoint — V2.7 War Room deployment

- Connect single-front War Room maps to dedicated pre-deployment, CO and tag selection, four rule tables, battle start and result scoring.
- Verify original Spann Island setup and day one with melonDS; native deployment replay covers all four rulesets and a synthetic 300-point win persisted to a disposable retail save.

## Development checkpoint — V2.6 War Room selector

- Verify populated History records against melonDS and add a disposable-retail-save replay.
- Implement dedicated War Room map and record selector with original artwork, map categories, unlock flags, record tables and navigation.
- Four targeted CTests and both populated-save replays passed on Linux. Retail deployment verified in melonDS; Windows not tested.

## Development checkpoint — V2.5 History

- Implement Other Modes → History using original ROM-derived panel, tab, medal and item artwork, actual play-record counters and original help IDs.
- Support All/Units/Foes/Items tabs, independent pages, selection, earned medals, rank summary and keyboard/touch navigation.
- Fresh melonDS X11 comparison; new native History replay and both Design Room CTests passed. Remaining work: rank animation, populated-retail comparison and other unimplemented modes.

## Development checkpoint — V2.4 Design Room popup clipping

- Preserve the original popup frame tile tables and allow retail text to reach the four-pixel right paper inset without changing touch or cursor bounds. Restores seven missing Help/Exit pixels.
- Fresh melonDS comparison: 2,918/2,918 opaque root-menu pixels match in RGB555; added pixel comparator and native replay assertions. Four editor replays and two focused CTests passed.

## Development checkpoint — V2.3 Design Room map editor parity

- Fresh melonDS touch replay and native screenshot comparisons; correct File, empty Load, Save, Help, Fill, Rachel confirmation and Name Entry introduction presentation.
- Retail-format B copies the cursor tile/unit; successful eyedropper selects its paint tool, empty unit copies retain the previous tool.
- Add ROM-backed menu regression replays and update the X11 screenshot helper.
- Launcher, save codec and release version unchanged.

## Development checkpoint — retail save import confirmation fix

- Distinguish new imports, existing destination saves, an already-active retail save and inaccessible paths. Show the exact source, destination and save format.
- Preserve the read-only validation and existing native/retail import paths; add regression coverage for the confirmation decisions.

## Development checkpoint — launcher setup progress fix

- Show preparation progress immediately at 0%, read UTF-8 worker log records using shared Win32 file access, and retain completed installation status.
- Report extraction milestones and completed audio clips; ignore stale, partial and malformed log records.
- Rebuild the launcher and embedded worker together. No gameplay or audio output format changes.

## Development checkpoint — launcher dashboard redesign (based on V15 / RC10)

- Introduce the blue dashboard with sidebar, wide hero banner, quick actions, game information and live setup status.
- Existing Win32 setup, game launch, display/save options and updater retained. No game code or ROM assets changed.

## V15 / RC10 — Native launcher interface

- New state-aware home screen with first-run setup, Play, and clear busy states.
- Separate Options and screen layout editor pages.
- Native Win32 controls, consistent styling, keyboard focus and work-area fitting; no browser runtime or added third-party UI library.
- RC9 updater schedule and installation code, existing ROM/audio extraction, save handling, and game source retained.
- Portable UI geometry and scaling tests added. Windows compile, rendering and end-to-end testing remain pending.

## V15 / RC9 — GitHub launcher updater candidate

- Adds a configurable daily GitHub stable-release check and manual refresh in Options.
- Verifies the release asset SHA-256, stages a complete Windows x64 package, updates both executables, and restarts the launcher with rollback/recovery support.
- Preserves generated assets, ROMs, saves and settings; no game/audio changes.

## V15 / RC8 — Windows native source release candidate

- Native Windows x64 game and launcher, with local first-run ROM extraction.
- Campaign, Versus, music and retail save import.
- Dual-screen and single-screen modes; audio enabled by default.
- Startup data validation with `--check-data`.
- Builds the game without the original ROM or generated game data.
