# Save compatibility: validation, namespaces and non-destructive updates

[Contributor index](../README.md) · [Walkthrough index](README.md)

Companion to [Saves](../saves.md). Use a disposable copy and separate working directory for any save test.

## Reading an imported retail image

[`port_retail_save_read`](../../../ports/runtime/retail_save.c#L547-L578) opens the path read-only and allocates `SAVE_SLOT_COUNT` buffers. `table`, `counters`, and `buffer` snapshot original globals so validation can temporarily use the original save routines without permanently disturbing live state. `out` is cleared before parsing; use its contents only if the function returns success.

`read_retail_slots` validates the backup format; the loop calls `Save_CheckBuffer()` for each physical slot (zero indicates valid) and records its ID, part and counter. `newest` checks for a complete version-29 progress record. `first` locates the marked first part. `assemble` checks the progress record's parts; a missing/invalid mandatory record aborts. The slot-ID cross-check rejects damaged referenced slots. Optional battle records (IDs 1–6), design records (starting at 7) and suspend maps (10–11) get separate masks when valid. Optional records do not automatically invalidate good global progress. Finally the `done` block restores globals and frees resources on both success and failure. Preserve this shared cleanup path when adding validation.

## Continue is a namespace, not just a map number

[`port_battle_save_select`](../../../ports/runtime/battle_save.c#L170-L170) records `continue_campaign` (historical name; mode selector, not only a Boolean). [`port_battle_save_map_for_profile`](../../../ports/runtime/battle_save.c#L180-L185) resolves the filename using mode and profile, then uses retail reader for Survival or imported battles; otherwise it asks `native_save_map` to validate the native save. [`native_save_map`](../../../ports/runtime/battle_save.c#L172-L178) returns a map only when the saved mode matches the requested suspend mode. Zero is no valid resumable battle. [`port_battle_save_map_for`](../../../ports/runtime/battle_save.c#L187-L190) defaults to the active profile. A menu must select the same namespace it validated before requesting Continue.

## A narrow persistent update

[`port_versus_progress_save_set_indices`](../../../ports/runtime/retail_save.c#L1157-L1183) opens global progress and returns zero if unavailable. `changed` tracks whether a rewrite is required. For a fresh native seed only, it copies the current play records and flags to avoid losing unlocks; non-ENOENT errors fail instead of silently creating a blank seed. It loops over real COs starting at 1 and copies only `forceRankSetByPlayer` fields that differ. The final expression succeeds without rewriting if unchanged; otherwise it chooses the retail or native writer. It frees the allocated image before returning. This path deliberately does not replace campaign profiles, design records or actual equipped skill lists.

## Checklist for a new save feature

- Identify the owned record/fields and namespace before changing anything.
- Validate input and preserve unrelated data, counters, masks and original unknown fields.
- Exercise absent file, malformed file, valid existing save, unchanged update, write failure, reload and retail reopening.
- Keep success/failure return conventions explicit; `Save_CheckBuffer()` differs from many native Boolean APIs.
- Compare untouched records and logical state, not raw file equality after an intentional record rewrite. Hash the original private fixture separately and verify it never changed.
