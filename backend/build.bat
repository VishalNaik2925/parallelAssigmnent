@echo off
echo Building Parallel Prime Computer Backend for Windows...

if not exist build mkdir build

echo Compiling prime computation library...
gcc -fopenmp -Wall -Wextra -std=c99 -c src/prime_computer.c -o build/prime_computer.o
if errorlevel 1 (
    echo Error: Failed to compile prime_computer.c
    echo Make sure you have GCC with OpenMP support installed.
    pause
    exit /b 1
)

echo Compiling Windows HTTP server...
gcc -fopenmp -Wall -Wextra -std=c99 -I./include src/server_windows.c build/prime_computer.o -o build/server.exe -fopenmp -lm -lws2_32
if errorlevel 1 (
    echo Error: Failed to compile server
    echo Make sure you have the Windows SDK installed for winsock2.h
    pause
    exit /b 1
)

echo Build completed successfully!
echo Run 'server.exe' from the build directory to start the backend.
pause
