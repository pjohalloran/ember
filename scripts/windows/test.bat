@echo off
rem Builds, then runs the unit tests with ctest.
rem Usage: scripts\windows\test.bat [preset] [debug|release]
rem NOTE: untested.
call "%~dp0build.bat" %1 %2 || exit /b 1

set "PRESET=%~1"
if "%PRESET%"=="" set "PRESET=%DEFAULT_PRESET%"
set "CONFIG=debug"
if /i "%~2"=="release" set "CONFIG=release"

ctest --preset %PRESET%-%CONFIG% || (echo error: tests failed & exit /b 1)
exit /b 0
