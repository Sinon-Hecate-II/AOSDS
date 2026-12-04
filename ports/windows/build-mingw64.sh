#!/usr/bin/env bash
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
if [[ ! -f extracted/AWRE/data/main/gCoTable.inc.c || ! -f build/native-audio-driver/awds.bin ]]; then
    printf '%s\n' 'Run python ports/tools/setup_native_assets.py "/path/to/your/AWRE.nds" first. See docs/setup.md.' >&2
    exit 1
fi
cmake -S . -B build/mingw64 -G Ninja \
    -DCMAKE_C_COMPILER=gcc -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_C_FLAGS="-mno-ms-bitfields" \
    -DAWDS_RETAIL_AI_INTEGRATION="$retail_ai" \
    -DAWDS_BUILD_SDL=OFF -DAWDS_BUILD_BATTLE=ON -DAWDS_EXTENDED_CHECKS=OFF
cmake --build build/mingw64 --target awds_battle_live awds_battle_menu_checks
cp "${MINGW_PREFIX:-/mingw64}/bin/SDL2.dll" build/mingw64/
ctest --test-dir build/mingw64 -R '^native_(battle_menu|display_default|co_music|audio)_integration$' --output-on-failure
printf '%s\n' 'Build complete. Open build/mingw64/awds_launcher.exe or run awds_battle_live.exe directly.'
