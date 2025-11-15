@echo off
REM Build script for Paw Paradise Backend on Windows
REM This script compiles all C files using GCC

setlocal enabledelayedexpansion

echo.
echo ========================================
echo   PAW PARADISE BACKEND - BUILD SCRIPT
echo ========================================
echo.

REM Check if gcc is available
gcc --version >nul 2>&1
if errorlevel 1 (
    echo ERROR: GCC compiler not found!
    echo Please install MinGW or ensure GCC is in PATH
    echo.
    echo Download MinGW from: https://www.mingw-w64.org/
    pause
    exit /b 1
)

echo [*] Cleaning previous builds...
if exist paw_paradise.exe del paw_paradise.exe
if exist *.o del *.o

echo [*] Compiling source files...
echo.

set CFLAGS=-Wall -Wextra -std=c99 -g
set SOURCES=main.c data_structures.c pet_manager.c user_manager.c application_manager.c utils.c

echo Compiling with flags: %CFLAGS%
echo.

gcc %CFLAGS% -c data_structures.c -o data_structures.o
if errorlevel 1 (
    echo ERROR: Failed to compile data_structures.c
    pause
    exit /b 1
)
echo [+] Compiled data_structures.c

gcc %CFLAGS% -c pet_manager.c -o pet_manager.o
if errorlevel 1 (
    echo ERROR: Failed to compile pet_manager.c
    pause
    exit /b 1
)
echo [+] Compiled pet_manager.c

gcc %CFLAGS% -c user_manager.c -o user_manager.o
if errorlevel 1 (
    echo ERROR: Failed to compile user_manager.c
    pause
    exit /b 1
)
echo [+] Compiled user_manager.c

gcc %CFLAGS% -c application_manager.c -o application_manager.o
if errorlevel 1 (
    echo ERROR: Failed to compile application_manager.c
    pause
    exit /b 1
)
echo [+] Compiled application_manager.c

gcc %CFLAGS% -c utils.c -o utils.o
if errorlevel 1 (
    echo ERROR: Failed to compile utils.c
    pause
    exit /b 1
)
echo [+] Compiled utils.c

gcc %CFLAGS% -c main.c -o main.o
if errorlevel 1 (
    echo ERROR: Failed to compile main.c
    pause
    exit /b 1
)
echo [+] Compiled main.c

echo.
echo [*] Linking object files...
gcc %CFLAGS% -o paw_paradise.exe data_structures.o pet_manager.o user_manager.o application_manager.o utils.o main.o -lm

if errorlevel 1 (
    echo ERROR: Linking failed!
    pause
    exit /b 1
)

echo.
echo ========================================
echo [SUCCESS] Build completed!
echo Executable: paw_paradise.exe
echo ========================================
echo.

echo [?] Run the program now? (Y/N)
set /p choice=
if /i "%choice%"=="Y" (
    cls
    paw_paradise.exe
) else (
    echo To run the program, execute: paw_paradise.exe
)

pause
