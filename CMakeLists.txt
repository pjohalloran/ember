# ember: top level build file.
#
# Configure with a preset, for example:  cmake --preset macos-ninja
# See CMakePresets.json for the list, and .ai/rules/build-and-test.md for the steps.

cmake_minimum_required( VERSION 3.25 )

# The profiler option is read before project(): vcpkg runs at project() and, with it off, must
# skip the "profiler" feature of vcpkg.json (the tracy package), so Tracy is not even installed.
option( EMBER_ENABLE_PROFILER "Record profiler samples with Tracy (off: the EMBER_PROFILE_ macros are empty and Tracy is not linked)" ON )
if( NOT EMBER_ENABLE_PROFILER )
	set( VCPKG_MANIFEST_NO_DEFAULT_FEATURES ON )
endif()

project( ember
	VERSION 0.1.0
	LANGUAGES C CXX
)

# ----- Language and output settings ---------------------------------------
set( CMAKE_CXX_STANDARD 20 )
set( CMAKE_CXX_STANDARD_REQUIRED ON )
set( CMAKE_CXX_EXTENSIONS OFF )
set( CMAKE_EXPORT_COMPILE_COMMANDS ON ) # lets clangd and VS Code understand the code

# Executables go to <build dir>/bin, libraries to <build dir>/lib.
set( CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin )
set( CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib )

# ----- Options -----------------------------------------------------------
# These turn ember's own preprocessor defines on or off. They are documented, with
# every other define, in .ai/rules/defines.md. Presets in CMakePresets.json combine them.
option( EMBER_MATH_TO_STRING "Give the math types a working ToString() for debugging" ON )
option( EMBER_MATRIX_USE_CRAMER_INVERSE "Invert Matrix4 with Cramer's rule instead of Laplace expansion" OFF )

# ----- Dependencies -------------------------------------------------------
# From vcpkg (listed in vcpkg.json):
find_package( glfw3 CONFIG REQUIRED )
find_package( glad CONFIG REQUIRED )
find_package( EASTL CONFIG REQUIRED )
find_package( loguru CONFIG REQUIRED )
find_package( sol2 CONFIG REQUIRED )
find_package( Lua REQUIRED )
if( EMBER_ENABLE_PROFILER )
	if( EMBER_ENABLE_PROFILER )
	find_package( Tracy CONFIG REQUIRED )
endif()
endif()

# ----- Engine -------------------------------------------------------------
include( cmake/EmberModule.cmake )
include( cmake/Warnings.cmake )
add_subdirectory( src )
