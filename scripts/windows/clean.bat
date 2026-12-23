@echo off
setlocal enabledelayedexpansion
rem Deletes the build\ folder in this repository (CMake output and the vcpkg install tree).
rem Usage: scripts\windows\clean.bat [--vcpkg-cache]
rem   --vcpkg-cache  also deletes vcpkg's binary package cache (%LOCALAPPDATA%\vcpkg\archives).
rem NOTE: untested.
call "%~dp0common.bat" || exit /b 1

rem The only things this script may delete.
set "BUILD_DIR=%ROOT%\build"
set "CACHE_DIR=%LOCALAPPDATA%\vcpkg\archives"

if exist "%BUILD_DIR%\" (
	echo Deleting %BUILD_DIR%
	rmdir /s /q "%BUILD_DIR%"
) else (
	echo Nothing to delete: %BUILD_DIR% does not exist.
)

if /i "%~1"=="--vcpkg-cache" (
	if exist "%CACHE_DIR%\" (
		set /p ANSWER=Delete the vcpkg binary cache %CACHE_DIR% ? [y/N] 
		if /i "!ANSWER!"=="y" (rmdir /s /q "%CACHE_DIR%" & echo Deleted %CACHE_DIR%) else (echo Kept %CACHE_DIR%)
	) else (
		echo No vcpkg binary cache at %CACHE_DIR%.
	)
)
exit /b 0
