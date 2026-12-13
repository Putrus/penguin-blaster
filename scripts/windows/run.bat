@echo off
setlocal

if "%~1"=="" (
   echo Usage: run.bat [debug^|release]
   exit /b 1
)

set CONFIGURATION=%1

if /i "%CONFIGURATION%"=="debug" (
   set CONFIG_DIR=Debug
) else if /i "%CONFIGURATION%"=="release" (
   set CONFIG_DIR=Release
) else (
   echo Invalid configuration: %CONFIGURATION%
   echo Valid options: debug, release
   exit /b 1
)

set EXE_DIR=build\windows-msvc\%CONFIG_DIR%

if not exist "%EXE_DIR%\penguin-blaster.exe" (
   echo Error: %EXE_DIR%\penguin-blaster.exe does not exist!
   echo Please build the project first: scripts\windows\build.bat %CONFIGURATION%
   exit /b 1
)

cd /d "%EXE_DIR%" || (
   echo Failed to change directory to %EXE_DIR%
   exit /b 1
)

penguin-blaster.exe
