@echo off
setlocal enabledelayedexpansion
rem Runs clang-format on the C/C++ files you changed (modified, staged or new).
rem Skips src\thirdparty\ and src\flextGL\ (generated), and never touches anything else.
rem Usage: scripts\windows\format.bat
rem NOTE: untested.
call "%~dp0common.bat" || exit /b 1

where clang-format >nul 2>nul || (echo error: clang-format is not installed. It comes with the Visual Studio C++ Clang tools or LLVM. & exit /b 1)

set COUNT=0
for /f "delims=" %%f in ('git diff --name-only --diff-filter=ACMR HEAD ^& git ls-files --others --exclude-standard') do (
	set "F=%%f"
	set "KEEP=1"
	if /i not "%%~xf"==".h" if /i not "%%~xf"==".hpp" if /i not "%%~xf"==".c" if /i not "%%~xf"==".cpp" set "KEEP=0"
	echo %%f | findstr /b /i /c:"src/thirdparty/" /c:"src/flextGL/" /c:"build/" >nul && set "KEEP=0"
	if not exist "%%f" set "KEEP=0"
	if "!KEEP!"=="1" (
		echo formatting %%f
		clang-format -i "%%f" || (echo error: clang-format failed on %%f & exit /b 1)
		set /a COUNT+=1
	)
)
echo Formatted !COUNT! file^(s^). Review the result with: git diff
exit /b 0
