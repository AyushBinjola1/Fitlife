@echo off
if not exist build\fitlife_server.exe call build.bat
if errorlevel 1 exit /b 1
echo Opening FitLife at http://127.0.0.1:8080
start "" http://127.0.0.1:8080
build\fitlife_server.exe
