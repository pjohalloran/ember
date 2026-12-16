@echo off
rem Checks the build tools and installs vcpkg (to %USERPROFILE%\vcpkg) if it is missing.
rem Usage: scripts\windows\setup.bat
rem NOTE: untested.
call "%~dp0common.bat" || exit /b 1

where git >nul 2>nul || (echo error: git is not installed. Install Git for Windows. & exit /b 1)
if not defined VSDIR (echo error: Visual Studio 2022 with the "Desktop development with C++" workload was not found. Install it from https://visualstudio.microsoft.com/ & exit /b 1)
echo Found Visual Studio at %VSDIR%
where cmake >nul 2>nul || (echo error: cmake was not found. Tick "C++ CMake tools for Windows" in the Visual Studio installer, or install it from https://cmake.org & exit /b 1)
echo note: vcpkg needs the "English language pack" component of Visual Studio. If a vcpkg build fails with a message about it, add it in the Visual Studio installer ^(Language packs tab^).

set "VCPKG_DIR=%VCPKG_ROOT%"
if "%VCPKG_DIR%"=="" set "VCPKG_DIR=%USERPROFILE%\vcpkg"

if not exist "%VCPKG_DIR%\" (
	echo Cloning vcpkg to %VCPKG_DIR% ^(a full clone, vcpkg needs the history^)...
	git clone https://github.com/microsoft/vcpkg.git "%VCPKG_DIR%" || (echo error: could not clone vcpkg & exit /b 1)
)
if not exist "%VCPKG_DIR%\vcpkg.exe" (
	call "%VCPKG_DIR%\bootstrap-vcpkg.bat" -disableMetrics || (echo error: vcpkg bootstrap failed & exit /b 1)
)

echo.
echo Setup done. Set VCPKG_ROOT for new terminals with:
echo     setx VCPKG_ROOT "%VCPKG_DIR%"
exit /b 0
