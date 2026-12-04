# Detailed implementation walkthroughs

[Contributor index](../README.md)

These manually written traces complement the lexical source index. They explain statement order, local variables, return values and state boundaries in high-risk shared code. Source links refer to the repository; verify them against the current implementation.

| Walkthrough | Scope |
|---|---|
| [Main-menu dispatch](menu-dispatch.md) | Button → page → screen → host launch; rendering and input. |
| [Campaign deployment](campaign-selection.md) | Profiles, normal/hard roster, list indices, cancellation. |
| [Skills and handoff](skills-and-handoff.md) | Four sets, slot editing, persistent selection and battle bits. |
| [Save boundaries](save-boundaries.md) | Retail validation, Continue namespaces and narrow updates. |

These are not exhaustive annotations of every reconstructed routine; use [source references](../source/README.md) for other definitions. Add new walkthroughs when a subsystem needs deeper semantic documentation.
