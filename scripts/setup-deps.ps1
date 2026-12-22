$ErrorActionPreference = "Stop"
$root = (Resolve-Path (Join-Path $PSScriptRoot "..")).Path
$third = Join-Path $root "third_party"
New-Item -ItemType Directory -Force -Path $third | Out-Null
$vcpkg = Join-Path $third "vcpkg"
if (-not (Test-Path (Join-Path $vcpkg "scripts\buildsystems\vcpkg.cmake"))) {
  if (Test-Path $vcpkg) { Remove-Item $vcpkg -Recurse -Force }
  git clone https://github.com/microsoft/vcpkg.git $vcpkg
}
& (Join-Path $vcpkg "bootstrap-vcpkg.bat") -disableMetrics
if ($LASTEXITCODE -ne 0) { throw "vcpkg bootstrap failed" }
& (Join-Path $vcpkg "vcpkg.exe") install --triplet x64-windows-static-md --x-manifest-root="$root"
if ($LASTEXITCODE -ne 0) { throw "qpdf dependencies install failed" }
$id = "bblanchon.pdfium.win32"
$index = Invoke-RestMethod "https://api.nuget.org/v3-flatcontainer/$id/index.json"
$versions = @($index.versions | Where-Object { $_ -notmatch '-' })
if (!$versions.Count) { throw "No stable PDFium package found" }
$version = $versions[-1]
$url = "https://api.nuget.org/v3-flatcontainer/$id/$version/$id.$version.nupkg"
$nupkg = Join-Path $third "pdfium.nupkg"
Invoke-WebRequest -Uri $url -OutFile $nupkg
$tmp = Join-Path $third "pdfium-package"
if (Test-Path $tmp) { Remove-Item $tmp -Recurse -Force }
Expand-Archive $nupkg $tmp -Force
$header = Get-ChildItem $tmp -Recurse -Filter fpdfview.h | Select-Object -First 1
$lib = Get-ChildItem $tmp -Recurse -Include "pdfium.dll.lib","pdfium.lib" -File | Select-Object -First 1
$dll = Get-ChildItem $tmp -Recurse -Filter pdfium.dll -File | Where-Object { $_.FullName -match "x64" } | Select-Object -First 1
if (!$header -or !$lib -or !$dll) { throw "PDFium package missing x64 headers/import library/DLL" }
$dest = Join-Path $third "pdfium"
New-Item -ItemType Directory -Force -Path (Join-Path $dest "include\public"),(Join-Path $dest "lib"),(Join-Path $dest "bin") | Out-Null
$includeRoot = Split-Path $header.FullName -Parent
Get-ChildItem $includeRoot -File -Filter "*.h" -Recurse | ForEach-Object {
  $relative = $_.FullName.Substring($includeRoot.Length).TrimStart('\')
  $target = Join-Path (Join-Path $dest "include\public") $relative
  New-Item -ItemType Directory -Force -Path (Split-Path $target -Parent) | Out-Null
  Copy-Item $_.FullName $target -Force
}
Copy-Item $lib.FullName (Join-Path $dest "lib\pdfium.lib") -Force
Copy-Item $dll.FullName (Join-Path $dest "bin\pdfium.dll") -Force
Remove-Item $nupkg -Force
Remove-Item $tmp -Recurse -Force
