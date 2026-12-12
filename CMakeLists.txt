# ember: top level build file.
#
# Configure with a preset, for example:  cmake --preset macos-ninja
# See CMakePresets.json for the list, and .ai/rules/build-and-test.md for the steps.

cmake_minimum_required( VERSION 3.25 )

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
option( EMBER_ENABLE_PROFILER "Build with the Remotery profiler" ON )

# ----- Dependencies -------------------------------------------------------
# From vcpkg (listed in vcpkg.json):
find_package( glfw3 CONFIG REQUIRED )
find_package( EASTL CONFIG REQUIRED )
find_package( loguru CONFIG REQUIRED )
find_package( sol2 CONFIG REQUIRED )
find_package( Lua REQUIRED )

# Not in vcpkg (git submodules / checked in): string_id, Remotery, flextGL.
include( cmake/ThirdParty.cmake )

# ----- Engine -------------------------------------------------------------
include( cmake/EmberModule.cmake )
include( cmake/Warnings.cmake )
add_subdirectory( src )
