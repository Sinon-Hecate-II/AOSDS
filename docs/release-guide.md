# Maintainer release guide

This guide covers preparing the source repository, building the Windows candidate, testing the package and creating a GitHub release.

## 1. Prepare the source repository

Use a fresh source-only checkout, not your working folder containing ROMs or generated data. The root `README.md`, `LICENSE`, `NOTICE.md`, `CONTRIBUTING.md` and `CHANGELOG.md` are intended for the GitHub front page and contributor workflow. Keep the project licence and component notices with the source.

Use the [AOSDS repository](https://github.com/Sinon-Hecate-II/AOSDS). For an initial publication, start fresh history; do not import private history that may contain retail assets. Before committing, verify the Git author name and email (`git var GIT_AUTHOR_IDENT` and `git var GIT_COMMITTER_IDENT`). Use your intended public identity and your GitHub-provided no-reply email if you want to keep your personal address private.

```sh
git init -b main
git add .
git diff --cached --stat
git diff --cached --name-only
git diff --cached --check
```

Review the staged files and their contents, not only their extensions. Confirm no ROM, extracted game data, rendered audio, build outputs, private saves, logs or local dependency binaries are staged. `.gitignore` does not replace inspection of the staged contents. When the review is satisfactory, commit and connect your empty repository:

```sh
git commit -m "Initial Advanced Orbital Strike DS source release"
git remote add origin YOUR_REPOSITORY_URL
git push -u origin main
```

Replace `YOUR_REPOSITORY_URL` with the actual GitHub URL. Suggested repository description: `Unofficial native Windows port of Advance Wars: Dual Strike, based on the decompilation. Requires your own matching ROM.` Suggested topics: `advance-wars`, `native-port`, `decompilation`, `sdl2`, `windows`.

## 2. Build a private Windows candidate

Follow [Windows setup](setup.md) to install the toolchain. Use a fresh source-only checkout. Run the packaging script from PowerShell with MINGW64 Python available on PATH. Supply a directory containing exact-build dependency notices and applicable source materials.

```powershell
$env:PATH = "C:\msys64\mingw64\bin;$env:PATH"
powershell -NoProfile -ExecutionPolicy Bypass -File ports/windows/build-public-release.ps1 -NoticesDirectory "C:\path\to\release-notices"
```

Adjust the MSYS2 path as needed (or pass `-MingwBin`). The script builds and checks the embedded worker, builds both game and launcher, collects DLL dependencies, includes notices and produces `build/dist/AOSDS-Windows-x64-CANDIDATE.zip`. It is for private testing until the release gates below pass. The updater defaults to the official repository and derives its release tag from the checkpoint. Override `-UpdateRepository` and `-ReleaseVersion` only for controlled test feeds or explicit tags; see [launcher updates](launcher-updates.md).

## 3. Verify the exact candidate

Release builds with MinGW GCC suppress debug information, remap source/build prefixes and strip debug sections. The packaging script scans the frozen setup worker (including decompressed Python modules) and final staged files for common absolute home paths and the actual source root. Review any findings before uploading. A clean scan is not a guarantee that every personal detail is absent: inspect resources, notices, strings, archive contents and compiler metadata. Prefer a fresh neutral checkout or a clean hosted CI runner; never ship build caches, `.pdb` files, local logs or credentials.

To repeat the scan on a local package before zipping:

```sh
python ports/tools/audit_release_privacy.py build/dist/AOSDS-Windows-x64 --path "$PWD"
python ports/tests/test_release_privacy.py
```

The frozen worker must also be audited before embedding (`--worker` on the standalone worker executable).

- [ ] Build and inspect the final embedded worker; check that it contains the current ROM extraction and SDAT preparation code.
- [ ] Test the exact candidate on Windows without MSYS2, Python or separate audio tools; test first-run setup, wrong-ROM rejection and cache reuse.
- [ ] Run `--check-data`; check music, loops, sound effects, Campaign, Versus, retail saves and display modes in the packaged build.
- [ ] Inspect the ZIP contents and runtime dependencies; check for private or retail data.
- [ ] Verify the launcher visually at 100%, 125%, and 150% Windows scaling, including first run, ready, busy, error, options, bindings, layout editing and changelog scrolling. Verify the embedded logo renders correctly offline, with its transparency and aspect ratio preserved.
- [ ] Verify the configured updater against two authorized test builds (daily cooldown, manual refresh, replacement of both executables, recovery, offline behaviour and preservation of saves/assets).
- [ ] Record the tested commit, build flags, tool versions and SHA-256 of the final ZIP. Keep private logs out of release assets.


## 4. Collect dependency notices

Collect the actual package versions, runtime dependencies and their notices. Retain the KH Days sound-core attribution and the project licence. See [dependency inventory](release-licensing.md) and [collection instructions](licence-evidence.md).

## 5. Prepare the GitHub release

Use a draft GitHub Release for the verified commit. Choose a release version/tag matching the compiled updater configuration before publishing. Mark a release candidate as a pre-release. Summarise the relevant entries from [CHANGELOG.md](../CHANGELOG.md), and verify all status statements and asset names against the final package.

Attach the verified Windows x64 ZIP, a SHA-256 checksum, exact dependency notices and applicable source materials. Keep the generated retail data out of all assets. GitHub generates source archives from the tag automatically; review that tag's tree as well.

To calculate a SHA-256 in PowerShell:

```powershell
Get-FileHash build/dist/AOSDS-Windows-x64-CANDIDATE.zip -Algorithm SHA256
```

For automatic updates, use the exact asset name `AOSDS-Windows-x64.zip` and a stable tag matching the compiled version; see [launcher updates](launcher-updates.md). Prereleases are ignored by the updater. Before publishing, replace candidate-only filenames if appropriate, calculate hashes after final packaging, and check all links and instructions against the actual release assets.
