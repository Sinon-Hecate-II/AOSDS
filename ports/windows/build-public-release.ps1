# Build a standalone Windows x64 candidate from a fresh source-only checkout.
# No ROM is used. The launcher extracts the user's verified ROM on first run.
param(
    [Parameter(Mandatory = $true)][string]$NoticesDirectory,
    [string]$MingwBin = "C:/msys64/mingw64/bin",
    [string]$UpdateRepository = "Sinon-Hecate-II/AOSDS",
    [string]$ReleaseVersion = ""
)
$ErrorActionPreference = "Stop"
$root = (Resolve-Path (Join-Path $PSScriptRoot "../..")).Path
if (!$ReleaseVersion) {
    $checkpoint = Get-Content -LiteralPath (Join-Path $root "ports/windows/launcher_changelog.h") -Raw
    if ($checkpoint -notmatch '#define AWDS_CHECKPOINT_VERSION L"V([0-9]+)\.([0-9]+)"') { throw "Cannot derive release tag" }
    $ReleaseVersion = "v$($Matches[1]).$($Matches[2]).0"
}
$mingw = (Resolve-Path -LiteralPath $MingwBin).Path
$notices = (Resolve-Path -LiteralPath $NoticesDirectory).Path
$python = (Get-Command python.exe -ErrorAction Stop).Source
$cmake = Join-Path $mingw "cmake.exe"
$gcc = Join-Path $mingw "gcc.exe"
$ninja = Join-Path $mingw "ninja.exe"
$objdump = Join-Path $mingw "objdump.exe"
$sdl = Join-Path $mingw "SDL2.dll"
foreach ($path in @($cmake, $gcc, $ninja, $objdump, $sdl)) {
    if (!(Test-Path -LiteralPath $path -PathType Leaf)) { throw "Missing Windows build dependency: $path" }
}
function Invoke-Checked([string]$Program, [string[]]$Arguments) {
    & $Program @Arguments
    if ($LASTEXITCODE -ne 0) { throw "$Program failed with exit code $LASTEXITCODE" }
}
$oldPath = $env:PATH
$env:PATH = "$mingw;$oldPath"
Push-Location $root
try {
    # Avoid accidentally compiling or packaging material from a private checkout.
    foreach ($inputDir in @("extract", "extracted")) {
        $files = @(Get-ChildItem -LiteralPath $inputDir -Recurse -File -Force -ErrorAction SilentlyContinue |
            Where-Object { $_.Name -notin @(".gitkeep", "README.md") })
        if ($files.Count) { throw "Use a fresh source-only checkout: $inputDir contains local data." }
    }
    if (Test-Path "test-assets") { throw "Use a fresh checkout without test-assets." }
    if (Test-Path "build/native") { throw "Use a fresh checkout without build/native." }
    $noticeFiles = @(Get-ChildItem -LiteralPath $notices -File -Recurse -Force)
    if (!$noticeFiles.Count) { throw "Supply the notices, license texts and corresponding-source information for the exact dependencies." }
    if (@($noticeFiles | Where-Object { $_.Extension -notin @(".txt", ".md", ".html", ".htm", "") }).Count) {
        throw "NoticesDirectory must contain only text notices, license texts and source information."
    }
    $workerDir = "build/launcher-worker-sdat"
    & (Join-Path $PSScriptRoot "build-launcher-worker.ps1") -OutputDirectory $workerDir
    $worker = (Resolve-Path (Join-Path $workerDir "awds_prepare_assets.exe")).Path
    Invoke-Checked $python @("ports/tools/check_frozen_driver_worker.py", $worker)
    Invoke-Checked $python @("ports/tools/audit_release_privacy.py", "--worker", $worker, "--path", $root)
    $build = Join-Path $root "build/public-release"
    if (Test-Path $build) { Remove-Item -LiteralPath $build -Recurse -Force }
    Invoke-Checked $cmake @("-S", $root, "-B", $build, "-G", "Ninja",
        "-DCMAKE_C_COMPILER=$gcc", "-DCMAKE_MAKE_PROGRAM=$ninja", "-DPython3_EXECUTABLE=$python",
        "-DCMAKE_BUILD_TYPE=Release", "-DCMAKE_C_FLAGS=-mno-ms-bitfields", "-DCMAKE_EXE_LINKER_FLAGS=-static-libgcc",
        "-DAWDS_BUILD_SDL=OFF", "-DAWDS_BUILD_BATTLE=ON", "-DAWDS_BUILD_LAUNCHER=ON",
        "-DAWDS_RETAIL_AI_INTEGRATION=ON", "-DAWDS_BUILD_ROM_TESTS=OFF", "-DAWDS_EXTENDED_CHECKS=OFF",
        "-DAWDS_ENABLE_EXPERIMENTAL_AUDIO_DRIVER=ON", "-DAWDS_LAUNCHER_WORKER=$worker", "-DAWDS_UPDATE_REPO=$UpdateRepository", "-DAWDS_RELEASE_VERSION=$ReleaseVersion")
    Invoke-Checked $cmake @("--build", $build, "--target", "awds_battle_live", "awds_launcher")
    # The game help path may require the dynamically loaded SDL2 runtime.
    Copy-Item -LiteralPath $sdl -Destination $build
    Invoke-Checked (Join-Path $build "awds_battle_live.exe") @("--help")
    $dist = Join-Path $root "build/dist"
    $stage = Join-Path $dist "AOSDS-Windows-x64"
    if (Test-Path $stage) { Remove-Item -LiteralPath $stage -Recurse -Force }
    New-Item -ItemType Directory -Path $stage -Force | Out-Null
    foreach ($name in @("awds_launcher.exe", "awds_battle_live.exe")) {
        Copy-Item -LiteralPath (Join-Path $build $name) -Destination $stage
    }
    Copy-Item -LiteralPath $sdl -Destination $stage
    # SDL is loaded dynamically; inspect it too. Include required MinGW DLLs,
    # not Windows system DLLs. Abort on unresolved imports instead of shipping
    # an incomplete package.
    $queue = [System.Collections.Generic.Queue[string]]::new()
    foreach ($file in @(Get-ChildItem -LiteralPath $stage -File)) { $queue.Enqueue($file.FullName) }
    $seen = @{}
    while ($queue.Count) {
        $binary = $queue.Dequeue()
        $listing = & $objdump -p $binary
        if ($LASTEXITCODE -ne 0) { throw "Cannot inspect PE imports: $binary" }
        foreach ($line in $listing) {
            if ($line -notmatch 'DLL Name:\s*(\S+)') { continue }
            $dll = $Matches[1]
            if ($seen.ContainsKey($dll)) { continue }
            $seen[$dll] = $true
            if ($dll -match '^(api-ms-win-|ext-ms-win-)' -or
                (Test-Path -LiteralPath (Join-Path $env:SystemRoot "System32/$dll") -PathType Leaf)) { continue }
            $bundled = Join-Path $stage $dll
            if (!(Test-Path -LiteralPath $bundled -PathType Leaf)) {
                $dependency = Join-Path $mingw $dll
                if (!(Test-Path -LiteralPath $dependency -PathType Leaf)) { throw "Unresolved PE import: $dll" }
                Copy-Item -LiteralPath $dependency -Destination $stage
                $queue.Enqueue($bundled)
            }
        }
    }
    Copy-Item -LiteralPath "LICENSE", "NOTICE.md" -Destination $stage
    $noticeTarget = Join-Path $stage "third-party-notices"
    Copy-Item -LiteralPath $notices -Destination $noticeTarget -Recurse
    Copy-Item -LiteralPath (Join-Path $root "third_party/licences") -Destination (Join-Path $noticeTarget "standard-licences") -Recurse
    Copy-Item -LiteralPath (Join-Path $root "third_party/khdays-sound/LICENSE") -Destination (Join-Path $noticeTarget "KH-Days-sound-MIT.txt")
    @'
Advanced Orbital Strike DS - Windows x64 release candidate

Extract this ZIP to a writable directory and keep the EXEs and DLLs together.
Open awds_launcher.exe and select Launch. Choose your own exact AWRE US/Australia
cartridge backup. Setup extracts local game assets and real-time SDAT sound data; no development
tools or Internet connection should be required after installing this package.
The next launch reuses awds-data-v15. Audio starts unmuted; M toggles mute.
If setup fails, see awds-setup.log beside the launcher. Never redistribute the
ROM, local generated assets, saves, or setup logs.

PRIVATE TEST CANDIDATE.
Fresh Windows first-run, gameplay, audio and relaunch verification is required.
See the included third-party notices.
'@ | Set-Content -LiteralPath (Join-Path $stage "README.txt") -Encoding UTF8
    Invoke-Checked $python @("ports/tools/audit_release_privacy.py", $stage, "--path", $root)
    $zip = Join-Path $dist "AOSDS-Windows-x64-CANDIDATE.zip"
    Compress-Archive -Path (Join-Path $stage "*") -DestinationPath $zip -Force
    Invoke-Checked $python @("ports/tools/launcher_update.py", "--validate-archive", $zip)
    Write-Host "Built release candidate: $zip (GitHub tag: $ReleaseVersion)"
    Write-Host "Run clean Windows first-run and gameplay checks before publishing."
} finally {
    Pop-Location
    $env:PATH = $oldPath
}
