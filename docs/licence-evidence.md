# Collecting release dependency notices

Collect evidence for the actual Windows candidate from MINGW64 in the repository root, using the same Python that built the worker.

```bash
python ports/tools/collect_release_licences.py --build build/release --out release-evidence
python -c "import shutil; shutil.make_archive('release-evidence', 'zip', 'release-evidence')"
```

For a custom MSYS2
installation supply `--msys-root C:/path/to/msys64`. For a nonstandard worker
location use `--worker build/launcher-worker`. If you have a final staged
release directory add `--stage build/dist/AOSDS-Windows-x64`.
The output must not already exist. The script reads the executables and
PyInstaller TOCs, hashes input files, inspects PE imports, associates source
files with the local Pacman package database, and copies installed package
notices. It also flags unresolved observations. It does not execute the packaged programs or download source.

Keep this evidence private until reviewed; do not push it to GitHub. It may
contain package/file labels and copyrighted notices. Review entries for
missing notices, static dependencies, generated modules and any local paths.
The scanner does not infer that an unlisted dependency is absent.

Compare the collected notices and dependency inventory with the final package. Retain the original notices and applicable source materials. See [dependency inventory](release-licensing.md) and [release guide](release-guide.md).
