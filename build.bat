@echo off
setlocal
if not exist build mkdir build
echo Building FitLife console mode...
g++ -std=c++11 -Wall -Wextra -Ibackend\include backend\src\FitLife.cpp backend\src\ConsoleMain.cpp -o build\fitlife_console.exe
if errorlevel 1 goto :error
echo Building FitLife web mode...
g++ -std=c++11 -Wall -Wextra -Ibackend\include backend\src\FitLife.cpp backend\src\Server.cpp -lws2_32 -o build\fitlife_server.exe
if errorlevel 1 goto :error
echo.
echo Build successful. Executables are in the build folder.
exit /b 0
:error
echo.
echo Build failed. Check the compiler messages above.
exit /b 1
