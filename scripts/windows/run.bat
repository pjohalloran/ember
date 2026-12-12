@echo off
rem Builds, then launches the ember-test demo.
rem Usage: scripts\windows\run.bat [preset] [debug|release]
rem NOTE: untested.
call "%~dp0build.bat" %1 %2 || exit /b 1

set "PRESET=%~1"
if "%PRESET%"=="" set "PRESET=windows-vs"
set "CONFIG=Debug"
if /i "%~2"=="release" set "CONFIG=Release"

if not exist "%ROOT%\build\%PRESET%\bin\%CONFIG%\ember-test.exe" (echo error: ember-test.exe was not found after the build & exit /b 1)

rem Run from the build folder so the log files land there, not in the source tree.
cd /d "%ROOT%\build\%PRESET%" && "bin\%CONFIG%\ember-test.exe"
