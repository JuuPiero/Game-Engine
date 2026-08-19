@echo off
setlocal

set BUILD_DIR=build

where ninja >nul 2>nul
if %ERRORLEVEL%==0 (
    set GENERATOR=Ninja
) else (
    set GENERATOR=MinGW Makefiles
)

echo Configuring (%GENERATOR%)...
cmake -S . -B "%BUILD_DIR%" -G "%GENERATOR%" >nul 2>nul
if errorlevel 1 (
    echo Build cache in "%BUILD_DIR%" looks stale or incompatible, recreating it...
    rmdir /s /q "%BUILD_DIR%" 2>nul
    cmake -S . -B "%BUILD_DIR%" -G "%GENERATOR%"
    if errorlevel 1 goto :error
)

echo.
echo Building...
cmake --build "%BUILD_DIR%"
if errorlevel 1 goto :error

echo.
echo Build succeeded: %BUILD_DIR%\Editor\Editor.exe
exit /b 0

:error
echo.
echo Build failed. Make sure CMake and a MinGW-w64 toolchain (gcc/g++, plus Ninja or mingw32-make) are on PATH.
exit /b 1
