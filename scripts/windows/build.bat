@echo off

if "%~1"=="" (
   echo Usage: build.bat ^[debug^|release^]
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

if not exist vcpkg\scripts\buildsystems\vcpkg.cmake (
   git submodule update --init --recursive
)

cmake --preset=%PRESET%
if %ERRORLEVEL% NEQ 0 (
   echo CMake configuration failed!
   exit /b %ERRORLEVEL%
)

cmake --build --preset=%PRESET%-%CONFIGURATION%
if %ERRORLEVEL% NEQ 0 (
   echo CMake build failed!
   exit /b %ERRORLEVEL%
)

set DATA_DESTINATION=build\%PRESET%\%CONFIGURATION%\data

rmdir /s /q %DATA_DESTINATION%
xcopy /E /I /Y data %DATA_DESTINATION%