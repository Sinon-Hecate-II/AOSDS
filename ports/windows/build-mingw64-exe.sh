#!/usr/bin/env bash
# Build only the playable executable; do not build or run test targets.
set -euo pipefail
repo_root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/../.." && pwd)"
cd "$repo_root"
retail_ai=ON
if [[ "${1:-}" == "--legacy-cpu" ]]; then
    retail_ai=OFF
elif [[ $# -gt 0 ]]; then
    printf '%s\n' "Usage: $0 [--legacy-cpu]" >&2
    exit 2
fi
cmake -S . -B build/mingw64 -G Ninja \
    -DCMAKE_C_COMPILER=gcc -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_C_FLAGS="-mno-ms-bitfields" \
    -DAWDS_RETAIL_AI_INTEGRATION="$retail_ai" \
    -DAWDS_BUILD_SDL=OFF -DAWDS_BUILD_BATTLE=ON -DAWDS_EXTENDED_CHECKS=OFF
cmake --build build/mingw64 --target awds_battle_live
cp "${MINGW_PREFIX:-/mingw64}/bin/SDL2.dll" build/mingw64/
printf '%s\n' 'EXE-only build complete. Open build/mingw64/awds_launcher.exe or run awds_battle_live.exe directly.'
