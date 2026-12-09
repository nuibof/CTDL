$ErrorActionPreference = "Stop"
$ProjectRoot = Split-Path -Parent $PSScriptRoot
$CoreDirs = @(
    (Join-Path $ProjectRoot "include\core"),
    (Join-Path $ProjectRoot "src\core")
)

$ForbiddenPatterns = @(
    '#\s*include\s*<\s*(vector|list|forward_list|deque|stack|queue|map|set|unordered_map|unordered_set|Qt[A-Za-z0-9_]*|Q[A-Z][A-Z0-9a-z_]*)\s*>',
    '\bstd::(vector|list|forward_list|deque|stack|queue|priority_queue|map|set|unordered_map|unordered_set|sort|find)\b'
)

$Violations = @()
foreach ($dir in $CoreDirs) {
    if (-not (Test-Path $dir)) { continue }
    $files = Get-ChildItem -Path $dir -Recurse -Include *.h,*.hpp,*.cpp
    foreach ($file in $files) {
        $lines = Get-Content -Path $file.FullName
        for ($i = 0; $i -lt $lines.Count; $i++) {
            $line = $lines[$i]
            foreach ($pattern in $ForbiddenPatterns) {
                if ($line -match $pattern) {
                    $Violations += "$($file.FullName):$($i + 1): $line"
                }
            }
        }
    }
}

if ($Violations.Count -gt 0) {
    Write-Host "STL/GUI rule violations detected in Core:" -ForegroundColor Red
    $Violations | ForEach-Object { Write-Host "  $_" -ForegroundColor Yellow }
    exit 1
}

Write-Host "Core check passed: 0 forbidden STL/GUI usages found." -ForegroundColor Green
