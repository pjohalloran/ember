@echo off
rem Shared helpers for the scripts in this folder. Call it, do not run it by hand.
rem Sets: ROOT (repository root, no trailing slash) and DEFAULT_PRESET.
rem NOTE: these .bat files are untested.

set "ROOT=%~dp0..\.."
pushd "%ROOT%" || exit /b 1
set "ROOT=%CD%"
popd
cd /d "%ROOT%" || exit /b 1

set "DEFAULT_PRESET=windows-vs"

rem vcpkg: use VCPKG_ROOT if set, else %USERPROFILE%\vcpkg when it exists.
if "%VCPKG_ROOT%"=="" if exist "%USERPROFILE%\vcpkg\" set "VCPKG_ROOT=%USERPROFILE%\vcpkg"
exit /b 0
