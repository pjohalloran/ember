@echo off
rem Builds the engine, configuring first if the preset has not been configured yet.
rem Usage: scripts\windows\build.bat [preset] [debug|release]     (default: windows-vs Debug)
rem NOTE: untested.
call "%~dp0common.bat" || exit /b 1

set "PRESET=%~1"
if "%PRESET%"=="" set "PRESET=%DEFAULT_PRESET%"
call :config "%~2" || exit /b 1

if not exist "build\%PRESET%\CMakeCache.txt" (
	call "%~dp0configure.bat" %PRESET% || exit /b 1
)

cmake --build "build\%PRESET%" --config %CONFIG% || (echo error: build failed & exit /b 1)
exit /b 0

:config
set "CONFIG=Debug"
if /i "%~1"=="release" set "CONFIG=Release"
if /i "%~1"=="debug" set "CONFIG=Debug"
if not "%~1"=="" if /i not "%~1"=="debug" if /i not "%~1"=="release" (echo error: unknown configuration '%~1' ^(use debug or release^) & exit /b 1)
exit /b 0
