@echo off
setlocal

if "%~1"=="" (
   echo Usage: build.bat [debug^|release]
   exit /b 1
)

set CONFIGURATION=%1

if /i "%CONFIGURATION%"=="debug" (
   set PRESET_BUILD=windows-msvc-debug
) else if /i "%CONFIGURATION%"=="release" (
   set PRESET_BUILD=windows-msvc-release
) else (
   echo Invalid configuration: %CONFIGURATION%
   echo Valid options: debug, release
   exit /b 1
)

echo Building penguin-blaster (%CONFIGURATION%) with MSVC (Visual Studio)...

cmake --preset=windows-msvc
if %ERRORLEVEL% NEQ 0 (
   echo CMake configuration failed!
   exit /b %ERRORLEVEL%
)

cmake --build --preset=%PRESET_BUILD%
if %ERRORLEVEL% NEQ 0 (
   echo CMake build failed!
   exit /b %ERRORLEVEL%
)

echo Build finished successfully!
