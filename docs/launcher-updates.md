# Launcher self-updates

The updater is part of the existing embedded setup worker. There is no new
end-user program to install, no background service, and no change to the game,
ROM extraction format, audio renderer, or save format. The launcher and the
native game are updated together using a single Windows x64 release ZIP.

## Player behaviour

- When configured, the launcher automatically checks GitHub on startup if at
  least 24 hours have elapsed since its last attempt. While it remains open,
  a local five-minute timer checks whether the daily check is due. The timer
  does **not** send requests unless the 24-hour cooldown has elapsed.
- **Options → Check for updates** checks immediately, overriding the cooldown.
  Save/cancel any edited layout before checking. A manual check also resets the
  daily cooldown. No check runs during ROM setup or a launcher-started game.
- If a newer stable release is available, the launcher downloads and verifies
  its Windows x64 ZIP, then closes itself, installs the game and launcher files,
  and reopens the launcher. No update prompt is required. Launch/setup buttons
  are temporarily unavailable while checking/downloading. If offline or the
  release is unavailable, the check fails without modifying the installed game;
  the normal buttons become available again. Automatic failures are not retried
  until the next daily interval; manual refresh remains available.
- `awds-data-v15`, other generated assets, ROMs, retail/native saves, layout
  preferences and player progress are not part of the update allowlist. The
  updater replaces only the published launcher, game executable, root runtime
  DLLs, and release text/notices. Unlisted files (including obsolete DLLs) are
  retained. A future data-format change may require first-run ROM setup again;
  this feature does not perform data migrations.
- The updater never uploads ROMs, saves or assets. It makes HTTPS requests only
  to GitHub and its allowed release asset hosts. Normal gameplay and setup still
  work without Internet access after an unsuccessful check.

The local `awds-update.log` records errors, `.awds-update.ini` stores the last
check, and `.awds-launcher.lock` coordinates the launcher and updater. The
private `.awds-update` staging area is cleaned after normal success or handled
failure; the temporary worker removes itself indirectly when the restarted
launcher can delete it. A crash can leave staging/backups intentionally for
recovery. If interrupted, reopen the launcher; it will resume the staged update
before allowing play. Do not delete the staging folder while recovery is
pending. If recovery cannot finish, keep the log and backups, close all game
instances, and retry. The launcher does not auto-update if renamed, installed
without the embedded worker, or built without an update repository.

## Maintainer configuration

The default repository is [Sinon-Hecate-II/AOSDS](https://github.com/Sinon-Hecate-II/AOSDS). A fresh build enables updates and derives its installed tag from the visible checkpoint (`VMAJOR.MINOR` becomes `vMAJOR.MINOR.0`). `AWDS_UPDATE_REPO` and `AWDS_RELEASE_VERSION` can still override these defaults for a controlled test feed. An empty repository disables updates; an empty version follows the checkpoint. Clear stale CMake cache settings when moving to this configuration.

The feed is the public repository's latest stable release; drafts and prereleases are deliberately ignored. The public asset must be named exactly `AOSDS-Windows-x64.zip` and have the SHA-256 `digest` reported by GitHub's release API. Do not embed a personal access token or private repository credential.

For an existing MINGW64 build directory, reset the two cached updater settings:

```sh
cmake -S . -B build/release \
  -DAWDS_EMBED_AUDIO_WORKER=ON \
  -DAWDS_UPDATE_REPO=Sinon-Hecate-II/AOSDS \
  -DAWDS_RELEASE_VERSION=
cmake --build build/release --target awds_launcher awds_battle_live
```

Use the [release guide](release-guide.md) for the complete clean Windows packaging procedure. The script prints the derived release tag. After testing, rename the verified candidate ZIP to `AOSDS-Windows-x64.zip`, upload it to the release with the **same tag as the compiled `AWDS_RELEASE_VERSION`**, and mark it as the latest stable release. Increase the checkpoint for every new build; do not replace already-published binaries under the same tag. Tags use `vMAJOR.MINOR.PATCH`; the installed version can also have an `-rcN` suffix. Only a strictly higher stable tag can trigger installation.

The ZIP contains both executables at its root, `SDL2.dll`, any needed root DLLs,
`LICENSE`, `NOTICE.md`, `README.txt`, and `third-party-notices/`. Do not wrap
these in an extra folder or include game data, saves or other executable files.
Validate a candidate locally:

```sh
python ports/tools/launcher_update.py --validate-archive build/dist/AOSDS-Windows-x64-CANDIDATE.zip
python ports/tests/test_launcher_update.py -v
```

GitHub's SHA-256 is a transport/integrity check from the same trusted release
service, not an independent publisher signature. Protect the release repository
and its credentials (MFA, review, and immutable releases where available). A
compromised release account could publish malicious code. Do not grant the
updater administrative permissions; install to a normal writable folder.

## Verification and remaining gates

Offline tests cover version comparison, archive requirements, malicious path
rejection, digest mismatches, replacing both binaries, preserving assets/saves,
rollback and resuming a simulated interruption. The native daily-schedule test
covers the exact 24-hour boundary and manual bypass. The Windows C launcher,
frozen worker (including its TLS imports), Windows file-lock behaviour and live
GitHub downloads still need an end-to-end test with the actual release builds.

Before public activation, test two builds in a separate writable installation
and a controlled test release feed:

1. Build an older configured launcher, confirm its version, then publish an
   authorized newer test package to the controlled feed with the exact name.
2. Confirm a manual check updates both executables and reopens the launcher.
   Check versions, asset/cache hashes, saves and settings. Verify `--check-data`
   and audio/gameplay. Test offline behaviour and a repeated manual check.
3. Close/reopen the launcher twice within 24 hours; verify no automatic API
   request repeats. Test a manual refresh and an elapsed cooldown.
4. Test a locked game executable, failed download/hash, and interrupted apply
   in a disposable installation. Confirm recovery or rollback and preservation
   of saves. Verify cleanup of the staging worker after the next launch.
5. Re-run the frozen worker/dependency licence evidence audit for the exact
   build, including any additional TLS/runtime libraries pulled into the worker.

See [release guide](release-guide.md) for packaging and verification.
