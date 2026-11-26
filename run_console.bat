@echo off
if not exist build\fitlife_console.exe call build.bat
if errorlevel 1 exit /b 1
build\fitlife_console.exe
