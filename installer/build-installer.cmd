@echo off
rem Builds SD1.exe and the installer (see build-installer.ps1).
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0build-installer.ps1"
pause
