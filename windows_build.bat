@echo off
REM Windows build script for OS Security Framework
REM Note: Requires MinGW or similar GCC compiler for Windows

echo Building OS Security Framework for Windows...

REM Check if gcc is available
where gcc >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo ERROR: GCC compiler not found!
    echo Please install MinGW or add GCC to your PATH
    pause
    exit /b 1
)

REM Compile with Windows-compatible flags
REM Note: Using Windows threading APIs directly (no pthread needed)
gcc -Wall -Wextra -std=c11 -g -D_WIN32 main.c os_security_framework.c -o os_security_framework.exe

if %ERRORLEVEL% EQU 0 (
    echo.
    echo Build successful! Run: os_security_framework.exe
) else (
    echo.
    echo Build failed! Check for compilation errors.
)

pause

