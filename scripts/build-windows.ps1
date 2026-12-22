$ErrorActionPreference = "Stop"
$root = (Resolve-Path (Join-Path $PSScriptRoot "..")).Path
Set-Location $root
if (-not (Test-Path "third_party\pdfium\include\public\fpdfview.h")) { & ./scripts/setup-deps.ps1 }
cmake --preset vs2022-x64-release
if ($LASTEXITCODE -ne 0) { throw "CMake configure failed" }
cmake --build build --config Release --parallel
if ($LASTEXITCODE -ne 0) { throw "LeafPDF build failed" }
if (-not (Test-Path "build\Release\LeafPDF.exe")) { throw "LeafPDF.exe missing after build" }
Write-Host "Build succeeded: $root\build\Release\LeafPDF.exe"
