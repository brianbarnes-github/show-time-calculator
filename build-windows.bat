@echo off
REM Windows Build Script for Show Time Calculator
REM Requires: MinGW-w64 or MSYS2 with g++

echo ========================================
echo Show Time Calculator - Windows Build
echo ========================================
echo.

REM Check for g++
where g++ >nul 2>&1
if %ERRORLEVEL% NEQ 0 (
    echo ERROR: g++ not found in PATH
    echo.
    echo Please install one of the following:
    echo   1. MSYS2 from https://www.msys2.org/
    echo   2. MinGW-w64 from https://www.mingw-w64.org/
    echo.
    echo After installation, add the bin directory to PATH and run this script again.
    pause
    exit /b 1
)

echo Found g++ compiler
g++ --version | findstr "g++"
echo.

REM Create build directories
if not exist build\obj\domain mkdir build\obj\domain
if not exist build\obj\services mkdir build\obj\services
if not exist build\obj\infrastructure mkdir build\obj\infrastructure
if not exist build\obj\ui mkdir build\obj\ui
if not exist build\bin mkdir build\bin

echo Building source files...
echo.

REM Compile flags
set CXXFLAGS=-std=c++17 -Wall -Wextra -Wpedantic -I./include
set LDFLAGS=-static -static-libgcc -static-libstdc++ -lstdc++fs -lwinpthread

REM Compile domain
echo [1/8] Compiling Duration.cpp...
g++ %CXXFLAGS% -c src/domain/Duration.cpp -o build/obj/domain/Duration.o
if %ERRORLEVEL% NEQ 0 goto :error

echo [2/8] Compiling AbcSong.cpp...
g++ %CXXFLAGS% -c src/domain/AbcSong.cpp -o build/obj/domain/AbcSong.o
if %ERRORLEVEL% NEQ 0 goto :error

REM Compile services
echo [3/8] Compiling AbcParser.cpp...
g++ %CXXFLAGS% -c src/services/AbcParser.cpp -o build/obj/services/AbcParser.o
if %ERRORLEVEL% NEQ 0 goto :error

echo [4/8] Compiling DurationCalculator.cpp...
g++ %CXXFLAGS% -c src/services/DurationCalculator.cpp -o build/obj/services/DurationCalculator.o
if %ERRORLEVEL% NEQ 0 goto :error

echo [5/8] Compiling ShowTimeCalculator.cpp...
g++ %CXXFLAGS% -c src/services/ShowTimeCalculator.cpp -o build/obj/services/ShowTimeCalculator.o
if %ERRORLEVEL% NEQ 0 goto :error

REM Compile infrastructure
echo [6/8] Compiling FileAbcRepository.cpp...
g++ %CXXFLAGS% -c src/infrastructure/FileAbcRepository.cpp -o build/obj/infrastructure/FileAbcRepository.o
if %ERRORLEVEL% NEQ 0 goto :error

REM Compile UI
echo [7/8] Compiling ConsoleUI.cpp...
g++ %CXXFLAGS% -c src/ui/ConsoleUI.cpp -o build/obj/ui/ConsoleUI.o
if %ERRORLEVEL% NEQ 0 goto :error

REM Compile main
echo [8/8] Compiling main.cpp...
g++ %CXXFLAGS% -c src/main.cpp -o build/obj/main.o
if %ERRORLEVEL% NEQ 0 goto :error

REM Link
echo.
echo Linking executable...
g++ build/obj/domain/Duration.o build/obj/domain/AbcSong.o build/obj/services/AbcParser.o build/obj/services/DurationCalculator.o build/obj/services/ShowTimeCalculator.o build/obj/infrastructure/FileAbcRepository.o build/obj/ui/ConsoleUI.o build/obj/main.o -o build/bin/show-time-calculator.exe %LDFLAGS%
if %ERRORLEVEL% NEQ 0 goto :error

echo.
echo ========================================
echo BUILD SUCCESSFUL!
echo ========================================
echo.
echo Executable: build\bin\show-time-calculator.exe
echo.
echo Test it with:
echo   build\bin\show-time-calculator.exe --help
echo   build\bin\show-time-calculator.exe .\abc-files
echo.
pause
exit /b 0

:error
echo.
echo ========================================
echo BUILD FAILED!
echo ========================================
echo.
echo Check the error messages above.
pause
exit /b 1
