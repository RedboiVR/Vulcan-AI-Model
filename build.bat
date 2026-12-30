rem Vulcan AI Build Model

@echo off
echo building...

gcc -std=c17 -Wall -Wextra -pedantic src/vulcan_matmul_test.c src/Vulcan.c src/VTA.c -o Vulcan.exe

if errorlevel 1 (
    echo.
    echo build failed!
    exit /b 1
)

echo.
echo build success!
pause