param(
    [ValidateSet("app", "tests")]
    [string]$Target = "app",
    [ValidateSet("Debug", "Release")]
    [string]$Config = "Debug"
)

$ErrorActionPreference = "Stop"
$ProjectRoot = Split-Path -Parent $PSScriptRoot
$BuildDir = Join-Path $ProjectRoot "build\vs\$Config"

$QtBinDir = "C:\Qt\6.11.2\msvc2022_64\bin"
if ((Test-Path $QtBinDir) -and ($env:PATH -notlike "*$QtBinDir*")) {
    $env:PATH = "$QtBinDir;$env:PATH"
}

$ExeMap = @{
    "app"   = "App.exe"
    "tests" = "Tests.exe"
}

$ExePath = Join-Path $BuildDir $ExeMap[$Target]
if (-not (Test-Path $ExePath)) {
    throw "Executable not found: $ExePath. Run .\scripts\build.ps1 -Config $Config first."
}

& $ExePath
exit $LASTEXITCODE
