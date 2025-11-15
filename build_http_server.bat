@echo off
REM Windows HTTP Server Build Script
REM Builds the Paw Paradise HTTP Server for Windows on port 5500

setlocal enabledelayedexpansion

echo.
echo ========================================
echo   PAW PARADISE HTTP SERVER - WINDOWS
echo   Build Script for Port 5500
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
if exist http_server.exe del http_server.exe
if exist *.o del *.o

echo [*] Compiling source files for HTTP Server...
echo.

set CFLAGS=-Wall -Wextra -std=c99 -g -lws2_32
set SOURCES=http_server.c data_structures.c pet_manager.c user_manager.c application_manager.c utils.c parson.c

echo Compiling with flags: %CFLAGS%
echo.

REM Compile data structures
gcc %CFLAGS% -c data_structures.c -o data_structures.o
if errorlevel 1 (
    echo ERROR: Failed to compile data_structures.c
    pause
    exit /b 1
)
echo [+] Compiled data_structures.c

REM Compile pet manager
gcc %CFLAGS% -c pet_manager.c -o pet_manager.o
if errorlevel 1 (
    echo ERROR: Failed to compile pet_manager.c
    pause
    exit /b 1
)
echo [+] Compiled pet_manager.c

REM Compile user manager
gcc %CFLAGS% -c user_manager.c -o user_manager.o
if errorlevel 1 (
    echo ERROR: Failed to compile user_manager.c
    pause
    exit /b 1
)
echo [+] Compiled user_manager.c

REM Compile application manager
gcc %CFLAGS% -c application_manager.c -o application_manager.o
if errorlevel 1 (
    echo ERROR: Failed to compile application_manager.c
    pause
    exit /b 1
)
echo [+] Compiled application_manager.c

REM Compile utils
gcc %CFLAGS% -c utils.c -o utils.o
if errorlevel 1 (
    echo ERROR: Failed to compile utils.c
    pause
    exit /b 1
)
echo [+] Compiled utils.c

REM Compile parson (JSON helper)
gcc %CFLAGS% -c parson.c -o parson.o
if errorlevel 1 (
    echo ERROR: Failed to compile parson.c
    pause
    exit /b 1
)
echo [+] Compiled parson.c

REM Compile HTTP server
gcc %CFLAGS% -c http_server.c -o http_server.o
if errorlevel 1 (
    echo ERROR: Failed to compile http_server.c
    pause
    exit /b 1
)
echo [+] Compiled http_server.c

echo.
echo [*] Linking object files...
gcc %CFLAGS% -o http_server.exe data_structures.o pet_manager.o user_manager.o application_manager.o utils.o parson.o http_server.o -lws2_32 -lm

if errorlevel 1 (
    echo ERROR: Linking failed!
    pause
    exit /b 1
)

echo.
echo ========================================
echo [SUCCESS] Build completed!
echo Executable: http_server.exe
echo Port: 5500
echo ========================================
echo.

echo [?] Run the server now? (Y/N)
set /p choice=
if /i "%choice%"=="Y" (
    cls
    echo.
    echo Starting Paw Paradise HTTP Server...
    echo.
    http_server.exe
) else (
    echo.
    echo To run the server, execute: http_server.exe
    echo.
    echo The server will start on: http://localhost:5500
    echo.
    echo API Base URL: http://localhost:5500/api/
    echo.
)

pause
