# Repository and release contents

## Source repository

Use a fresh source-only checkout. Include the native and reconstructed code, build configuration, extraction tools, metadata, current documentation and component notices. Keep ROMs (including rebuilt images), extracted game content, rendered media, personal saves, private logs, credentials, build outputs and local dependency binaries out of Git. Inspect the staged tree and history before pushing; `.gitignore` alone is not a content check. Keep private reference materials outside the public archive.

## Binary package

Build the launcher, game and embedded setup worker from a clean checkout. Include the runtime DLLs, project credits and actual dependency notices. Test the packaged files on clean Windows. The player's ROM and local asset cache are never release assets. See [release guide](release-guide.md) for the commands and [dependency inventory](release-licensing.md) for the component list.

Maintain current subsystem documentation, record releases in [CHANGELOG.md](../CHANGELOG.md), and keep historical verification evidence and dependency fingerprints privately.
