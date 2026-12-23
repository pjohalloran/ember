@echo off
rem Runs the CMake configure step (this also installs the vcpkg packages).
rem Usage: scripts\windows\configure.bat [preset]     (default: windows-vs)
rem NOTE: untested.
call "%~dp0common.bat" || exit /b 1

set "PRESET=%~1"
if "%PRESET%"=="" set "PRESET=%DEFAULT_PRESET%"

where cmake >nul 2>nul || (echo error: cmake is not installed. Run scripts\windows\setup.bat & exit /b 1)
if "%VCPKG_ROOT%"=="" (echo error: VCPKG_ROOT is not set. Run scripts\windows\setup.bat & exit /b 1)

cmake --preset %PRESET% || (echo error: configure failed for preset '%PRESET%' & exit /b 1)
exit /b 0
