param(
    [ValidateSet("Debug", "Release")]
    [string]$Config = "Debug",
    [switch]$Clean,
    [switch]$RunTests,
    [switch]$Console,
    [switch]$DeployQt
)

$ErrorActionPreference = "Stop"
$ProjectRoot = Split-Path -Parent $PSScriptRoot
$BuildDir = Join-Path $ProjectRoot "build\vs"

$VsCmakeCandidates = @(
    "C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin",
    "C:\Program Files\Microsoft Visual Studio\18\Professional\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin",
    "C:\Program Files\Microsoft Visual Studio\18\Enterprise\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin",
    "C:\Program Files\CMake\bin"
)

$CmakeExe = (Get-Command cmake -ErrorAction SilentlyContinue).Source
foreach ($dir in $VsCmakeCandidates) {
    $candidate = Join-Path $dir "cmake.exe"
    if (Test-Path $candidate) {
        $CmakeExe = $candidate
        if ($env:PATH -notlike "*$dir*") {
            $env:PATH = "$dir;$env:PATH"
        }
        break
    }
}
if (-not $CmakeExe) {
    throw "cmake.exe not found. Please install Visual Studio C++ CMake tools or add CMake to PATH."
}

$CtestExe = Join-Path (Split-Path -Parent $CmakeExe) "ctest.exe"

$QtPrefix = $env:QT_PREFIX_PATH
if (-not $QtPrefix -and (Test-Path "C:\Qt\6.11.2\msvc2022_64")) {
    $QtPrefix = "C:\Qt\6.11.2\msvc2022_64"
}

if ($Clean -and (Test-Path $BuildDir)) {
    Remove-Item -Recurse -Force $BuildDir
}

$cmakeArgs = @(
    "-S", $ProjectRoot,
    "-B", $BuildDir,
    "-G", "Visual Studio 18 2026",
    "-A", "x64"
)

if ($Console) {
    $cmakeArgs += "-DUSE_CONSOLE=ON"
} else {
    $cmakeArgs += "-DUSE_CONSOLE=OFF"
    if ($QtPrefix) {
        $cmakeArgs += "-DCMAKE_PREFIX_PATH=$QtPrefix"
    }
}

Write-Host "Configuring CTDL (Visual Studio 2026 x64)..." -ForegroundColor Cyan
& $CmakeExe @cmakeArgs
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

Write-Host "Building ($Config)..." -ForegroundColor Cyan
& $CmakeExe --build $BuildDir --config $Config --parallel
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

if ($DeployQt -and (-not $Console) -and $QtPrefix) {
    $windeployqt = Join-Path $QtPrefix "bin\windeployqt.exe"
    $appExe = Join-Path $BuildDir "$Config\App.exe"
    if ((Test-Path $windeployqt) -and (Test-Path $appExe)) {
        Write-Host "Deploying Qt runtime DLLs ($Config)..." -ForegroundColor Cyan
        & $windeployqt --no-translations $appExe
        if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    }
}

if ($RunTests) {
    Write-Host "Running Tests ($Config)..." -ForegroundColor Cyan
    & $CtestExe --test-dir $BuildDir -C $Config --output-on-failure
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
}

Write-Host "Build completed: $BuildDir\$Config" -ForegroundColor Green
