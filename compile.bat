@echo off
REM Compilation script for Half Adder Simulator and Binary Calculation System
echo ========================================================
echo Compiling Half Adder Simulator & Binary Calculation System
echo ========================================================

where gcc >nul 2>nul
if %ERRORLEVEL% EQU 0 (
    set GCC_CMD=gcc
) else (
    if exist "C:\Program Files\CodeBlocks\MinGW\bin\gcc.exe" (
        set GCC_CMD="C:\Program Files\CodeBlocks\MinGW\bin\gcc.exe"
    ) else (
        echo [ERROR] GCC compiler not found in PATH or CodeBlocks directory.
        pause
        exit /b 1
    )
)

echo Using compiler: %GCC_CMD%
%GCC_CMD% -Wall -Wextra -std=c99 half_adder_system.c -o half_adder_system.exe

if %ERRORLEVEL% EQU 0 (
    echo [SUCCESS] Compilation complete: half_adder_system.exe generated.
    echo Launching system...
    echo ========================================================
    half_adder_system.exe
) else (
    echo [ERROR] Compilation failed.
)
pause
