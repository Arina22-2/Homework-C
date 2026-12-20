@echo off
setlocal
cd /d "%~dp0"
where cl >nul 2>nul
if errorlevel 1 (
    echo Run this script from the Visual Studio Developer Command Prompt.
    exit /b 1
)
cl /nologo /TC /utf-8 /W4 main.c /Fe:coursework.exe
exit /b %errorlevel%
