@echo off
chcp 65001 >nul
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0builder\build_game.ps1"
set RC=%ERRORLEVEL%
pause
exit /b %RC%
