# Developer and contributor documentation

This is the starting point for contributors to Advanced Orbital Strike DS. The guides distinguish native adapters from reconstructed retail code, explain state variables and trace control flow. Read the source alongside the guides; record release changes only in the changelog.

## Start here

1. Read [architecture](architecture.md), [build/setup](../setup.md), [CONTRIBUTING](../../CONTRIBUTING.md) and [publication rules](../publication.md).
2. Choose the mode or subsystem you want to work on.
3. Open its source links and the generated function/state reference. These point to actual line ranges in this snapshot.
4. Read [verification workflow](verification.md) before submitting changes.

## Main menu and mode guides

| Menu path | Guide |
|---|---|
| Title / Battle Menu / System Menu | [Main menu](main-menu.md) |
| Battle Menu → Campaign | [Normal & Hard Campaign](campaign.md) |
| Battle Menu → War Room | [War Room](war-room.md) |
| Battle Menu → Versus | [Normal & DS Battle](versus.md) |
| Battle Menu → Survival | [Survival](survival.md) |
| Battle Menu → Combat | [Combat](combat.md) |
| System Menu → Battle Maps | [Shop](shop.md) |
| System Menu → History | [History and medals](history.md) |
| System Menu → Wireless | [Wireless status](wireless.md) |
| System Menu → Sound Room | [Sound Room](sound-room.md) |
| System Menu → Gallery | [Gallery](gallery.md) |
| System Menu → Design Room → CO | [CO colour editor](design-co.md) |
| System Menu → Design Room → Map | [Map editor](design-map.md) |
| System Menu → Design Room → Display | [Display and wallpaper](design-display.md) |

## Shared systems

- [Architecture and runtime lifecycle](architecture.md)
- [Shared CO skills and information](force-rank.md)
- [Display, intro and input](display-input.md)
- [Shared battlefield, CPU and results](battle-runtime.md)
- [Retail and native saves](saves.md)
- [ROM assets, rendering and SDAT audio](assets-audio.md)
- [Windows launcher and Mods placeholder](launcher.md)
- [Verification workflow](verification.md)
- [Generated source reference index](source/README.md)

## Detailed walkthroughs and test selection

- [Statement-by-statement walkthroughs](walkthroughs/README.md) for the menu dispatcher, campaign selector, skills and saves.
- [Test selection and GitHub checks](test-selection.md) for CMake registration, asset requirements and local fixtures.

## Understanding the references

The per-mode guides are human-readable descriptions of the main functions, fields and code blocks. The generated source reference lists C definitions, file-scope declarations and selected local declarations with links into the source; it is lexical, not a compiler AST or formal proof of behaviour. Preprocessor branches and unusually formatted declarations may require manual inspection. It does not pretend that every original unknown variable or every line in the decompilation has a known meaning. When investigating a symbol, read the code, associated headers and original call sites before changing it.

To regenerate line references after source edits, run `python3 ports/tools/generate_contributor_reference.py` from the repository root. The reference must be regenerated after source changes.

- [Keyboard and controller bindings](input-bindings.md) — Capture UI, mapping, controller adapter, persistence and tests.
