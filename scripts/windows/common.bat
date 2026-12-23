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

rem Visual Studio 2022 (with the C++ tools), found with vswhere. Sets VSDIR, empty when not found.
set "VSDIR="
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if exist "%VSWHERE%" for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -products * -version "[17.0,18.0)" -requires Microsoft.VisualStudio.Component.VC.CoreIde -property installationPath`) do set "VSDIR=%%i"

rem Plain terminals do not have the tools that come with Visual Studio on PATH: add its cmake
rem and clang-format when they are missing. (Only this terminal session is changed.)
where cmake >nul 2>nul || if defined VSDIR if exist "%VSDIR%\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe" set "PATH=%VSDIR%\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin;%PATH%"
where clang-format >nul 2>nul || if defined VSDIR if exist "%VSDIR%\VC\Tools\Llvm\bin\clang-format.exe" set "PATH=%VSDIR%\VC\Tools\Llvm\bin;%PATH%"
where clang-format >nul 2>nul || if defined VSDIR if exist "%VSDIR%\VC\Tools\Llvm\ARM64\bin\clang-format.exe" set "PATH=%VSDIR%\VC\Tools\Llvm\ARM64\bin;%PATH%"

rem vcpkg: use VCPKG_ROOT if set, else %USERPROFILE%\vcpkg when it exists.
if "%VCPKG_ROOT%"=="" if exist "%USERPROFILE%\vcpkg\" set "VCPKG_ROOT=%USERPROFILE%\vcpkg"
exit /b 0
