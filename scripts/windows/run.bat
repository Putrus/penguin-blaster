@echo off
REM Usage: build.bat debug OR build.bat release

IF "%1"=="" (
   echo Usage: build.bat [debug|release]
   exit /b 1
)

set CONFIGURATION=%1
set PRESET=msvc-x64
set CONFIGURATION_UPPER=Debug

if "%CONFIGURATION%"=="debug" (
   set CONFIGURATION_UPPER=Debug
) else if "%CONFIGURATION%"=="release" (
   set CONFIGURATION_UPPER=Release
) else (
   echo Invalid configuration: %CONFIGURATION%
   exit /b 1
)

SET EXE_DIR=build\%PRESET%\%CONFIGURATION%\

IF NOT EXIST "%EXE_DIR%" (
   echo Directory %EXE_DIR% does not exist!
   exit /b 1
)

cd /d "%EXE_DIR%" || (
   echo Failed to change directory to %EXE_DIR%
   exit /b 1
)

penguin-blaster.exe