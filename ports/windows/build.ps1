param([string]$SDL2Dll = "")
$ErrorActionPreference = "Stop"
$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot "../..")).Path
Push-Location $repoRoot
try {
    if (!(Test-Path "extracted/AWRE/data/main/gCoTable.inc.c") -or !(Test-Path "build/native-audio-driver/awds.bin")) {
        throw "Run python ports/tools/setup_native_assets.py `"C:/path/to/your/AWRE.nds`" first. See docs/setup.md."
    }
    & cmake -S . -B build/windows -DAWDS_BUILD_SDL=OFF -DAWDS_BUILD_BATTLE=ON
    if ($LASTEXITCODE -ne 0) { throw "CMake configuration failed." }
    & cmake --build build/windows --config Release --target awds_battle_live awds_battle_checks awds_cutscene_checks awds_co_checks awds_menu_checks
    if ($LASTEXITCODE -ne 0) { throw "Native battle compilation failed." }
    & ctest --test-dir build/windows -C Release -R '^native_(battle|cutscene|co|menu)_integration$' --output-on-failure
    if ($LASTEXITCODE -ne 0) { throw "Native battle checks failed." }
    $executable = "build/windows/Release/awds_battle_live.exe"
    if (!(Test-Path $executable)) { $executable = "build/windows/awds_battle_live.exe" }
    if ($SDL2Dll) {
        Copy-Item (Resolve-Path $SDL2Dll).Path (Join-Path (Split-Path $executable) "SDL2.dll") -Force
    }
    $launcher = Join-Path (Split-Path $executable) "awds_launcher.exe"
    Write-Host "Built launcher: $launcher"
    Write-Host "Built game: $executable"
    Write-Host "Keep the matching SDL2.dll beside both executables."
    Write-Host "Z: select/confirm; X: cancel; arrows: cursor/menu; Enter: battle menu; Escape: quit."
    Write-Host "Native title/menu frontend; War Room, AI, powers, upkeep and victory flow remain incomplete."
} finally {
    Pop-Location
}
