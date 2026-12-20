# Run this script once in an Administrator PowerShell window to install the C++20 toolchain.
# Installs: CMake, Ninja, Visual Studio 2022 Build Tools (Desktop development with C++).

$ErrorActionPreference = 'Stop'

$isAdmin = ([Security.Principal.WindowsPrincipal] [Security.Principal.WindowsIdentity]::GetCurrent()).IsInRole(
    [Security.Principal.WindowsBuiltInRole]::Administrator
)
if (-not $isAdmin) {
    Write-Host "Re-launching with Administrator privileges (UAC)..." -ForegroundColor Yellow
    Start-Process powershell -Verb RunAs -ArgumentList "-NoProfile -ExecutionPolicy Bypass -File `"$PSCommandPath`""
    exit 0
}

Write-Host "[1/3] Installing Ninja..." -ForegroundColor Cyan
winget install --id Ninja-build.Ninja --exact --silent --accept-package-agreements --accept-source-agreements

Write-Host "[2/3] Installing CMake..." -ForegroundColor Cyan
winget install --id Kitware.CMake --exact --silent --accept-package-agreements --accept-source-agreements

Write-Host "[3/3] Installing Visual Studio 2022 Build Tools (Desktop C++ workload)..." -ForegroundColor Cyan
winget install --id Microsoft.VisualStudio.2022.BuildTools --exact --accept-package-agreements --accept-source-agreements --override "--wait --passive --add Microsoft.VisualStudio.Workload.VCTools --includeRecommended"

Write-Host "`nToolchain installation finished. Open a new terminal and run: uv run python tools/build.py check" -ForegroundColor Green
