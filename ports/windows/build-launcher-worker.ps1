# Build the self-contained real-time SDAT preparation worker. No audio renderer.
param([string]$OutputDirectory = "build/launcher-worker-sdat")
$ErrorActionPreference = "Stop"
$source = (Resolve-Path (Join-Path $PSScriptRoot "../..")).Path
Push-Location $source
try {
    $arguments = @(
        "-m", "PyInstaller", "--onefile", "--console", "--noconfirm",
        "--name", "awds_prepare_assets", "--distpath", "$OutputDirectory",
        "--workpath", (Join-Path $OutputDirectory "work"), "--specpath", "$OutputDirectory",
        "--paths", "$source/tools", "--paths", "$source/ports/tools",
        "--paths", "$source/ports/audio_driver",
        "--add-data", "$source/config/AWRE/rom.sha1:config/AWRE",
        "--add-data", "$source/config/AWRE/arm9/overlays/ov000/symbols.txt:config/AWRE/arm9/overlays/ov000",
        "--add-data", "$source/ports/runtime/campaign_event_symbols.inc:ports/runtime",
        "--add-data", "$source/ports/runtime/presentation_layout.inc:ports/runtime",
        "--add-data", "$source/ports/runtime/co_data_layout.inc:ports/runtime",
        "--add-data", "$source/ports/runtime/co_graphics_layout.txt:ports/runtime",
        "--add-data", "$source/ports/runtime/startup_layout.inc:ports/runtime",
        "--add-data", "$source/ports/runtime/field_art_layout.inc:ports/runtime",
        "--add-data", "$source/ports/runtime/cpu_data_layout.inc:ports/runtime",
        "--add-data", "$source/ports/runtime/tilefx_data_layout.txt:ports/runtime",
        "--add-data", "$source/ports/runtime/capture_data_layout.txt:ports/runtime",
        "--add-data", "$source/ports/runtime/objectfx_data_layout.txt:ports/runtime",
        "--add-data", "$source/ports/runtime/blastfx_data_layout.txt:ports/runtime",
        "--add-data", "$source/config/AWRE/data_inc.txt:config/AWRE"
    )
    $arguments += "ports/tools/prepare_release_assets.py"
    & python @arguments
    if ($LASTEXITCODE -ne 0) { throw "Could not build the launcher worker." }
} finally {
    Pop-Location
}
