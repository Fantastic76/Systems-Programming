# Builds SD1.exe (Release | x64) with Visual Studio's MSBuild and then the installer with Inno Setup.
# Run from any folder:  powershell -NoProfile -ExecutionPolicy Bypass -File installer\build-installer.ps1
# (or double-click build-installer.cmd)
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot

# 1. Visual Studio / MSBuild
$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
if (-not (Test-Path $vswhere)) { throw 'Visual Studio 2022 or newer was not found (vswhere.exe is missing).' }
$msbuild = & $vswhere -latest -products * -requires Microsoft.Component.MSBuild -find 'MSBuild\**\Bin\MSBuild.exe' | Select-Object -First 1
if (-not $msbuild) { throw 'MSBuild was not found. Install the "Desktop development with C++" workload.' }

Write-Host "Building SD1 (Release | x64) with $msbuild"
& $msbuild (Join-Path $root 'SD1.sln') /m /nologo /v:minimal /p:Configuration=Release /p:Platform=x64
if ($LASTEXITCODE -ne 0) { throw "The build failed (exit code $LASTEXITCODE)." }

# 2. Inno Setup
$candidates = @(
    (Join-Path ${env:ProgramFiles(x86)} 'Inno Setup 6\ISCC.exe'),
    (Join-Path $env:ProgramFiles 'Inno Setup 6\ISCC.exe'),
    (Join-Path $env:ProgramFiles 'Inno Setup 7\ISCC.exe'),
    (Join-Path ${env:ProgramFiles(x86)} 'Inno Setup 7\ISCC.exe'),
    (Join-Path $env:LOCALAPPDATA 'Programs\Inno Setup 6\ISCC.exe'),
    (Join-Path $env:LOCALAPPDATA 'Programs\Inno Setup 7\ISCC.exe')
)
$iscc = $candidates | Where-Object { Test-Path $_ } | Select-Object -First 1
if (-not $iscc) { throw 'Inno Setup was not found. Install it from https://jrsoftware.org/isdl.php and run this script again.' }

Write-Host "Building the installer with $iscc"
& $iscc (Join-Path $PSScriptRoot 'SD1Setup.iss')
if ($LASTEXITCODE -ne 0) { throw "Inno Setup failed (exit code $LASTEXITCODE)." }

Write-Host ''
Write-Host ('Done: ' + (Join-Path $PSScriptRoot 'Output\SD1_Setup_1.0.exe'))
