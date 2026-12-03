@echo off
rem Requires nasm and 64-bit gcc (MinGW-w64) in PATH
nasm -f win64 src\acceleration.asm -o acceleration.obj || exit /b 1
gcc -O2 -Wall -Wextra -std=c11 src\main.c acceleration.obj -o accel.exe || exit /b 1
gcc -O2 -Wall -Wextra -std=c11 src\benchmark.c acceleration.obj -o benchmark.exe || exit /b 1
echo Build successful. Run accel.exe or benchmark.exe
