@echo off
rem Windows only: configures the Visual Studio preset and opens the solution in Visual Studio.
rem Usage: scripts\windows\vs.bat [preset]     (default: windows-vs)
rem You can also just open the ember folder in Visual Studio (File > Open > Folder).
rem NOTE: untested.
call "%~dp0common.bat" || exit /b 1

set "PRESET=%~1"
if "%PRESET%"=="" set "PRESET=%DEFAULT_PRESET%"

call "%~dp0configure.bat" %PRESET% || exit /b 1
if not exist "%ROOT%\build\%PRESET%\ember.sln" (echo error: build\%PRESET%\ember.sln was not found. Use a Visual Studio preset such as windows-vs & exit /b 1)
start "" "%ROOT%\build\%PRESET%\ember.sln"
exit /b 0
