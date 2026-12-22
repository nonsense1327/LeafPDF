@echo off
setlocal
cd /d "%~dp0"
where git >nul 2>nul
if errorlevel 1 (
  echo Git for Windows is required for the first dependency setup.
  echo Install Git, then run this file again.
  pause
  exit /b 1
)
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0scripts\setup-deps.ps1"
if errorlevel 1 (
  echo Dependency setup failed. See the error above.
  pause
  exit /b 1
)
where devenv >nul 2>nul
if errorlevel 1 (
  echo Dependencies are ready. Open this folder in Visual Studio 2022 using File ^> Open ^> Folder.
  pause
  exit /b 0
)
start "" devenv "%~dp0"
