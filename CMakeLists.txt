# ember: top level build file.
#
# Configure with a preset, for example:  cmake --preset macos-ninja
# See CMakePresets.json for the list, and .ai/rules/build-and-test.md for the steps.

cmake_minimum_required( VERSION 3.25 )

# The presets pass the vcpkg toolchain file. A configure without a preset (CLion's default "Debug"
# profile, or a plain "cmake -S . -B <dir>") gets it here instead, from VCPKG_ROOT or else ~/vcpkg.
# It has to be set before project(). A toolchain file given by the caller is left alone.
if( NOT DEFINED CMAKE_TOOLCHAIN_FILE AND NOT DEFINED ENV{CMAKE_TOOLCHAIN_FILE} )
	if( DEFINED ENV{VCPKG_ROOT} )
		file( TO_CMAKE_PATH "$ENV{VCPKG_ROOT}" ember_vcpkg_root )
	elseif( CMAKE_HOST_WIN32 )
		file( TO_CMAKE_PATH "$ENV{USERPROFILE}/vcpkg" ember_vcpkg_root )
	else()
		set( ember_vcpkg_root "$ENV{HOME}/vcpkg" )
	endif()
	if( EXISTS "${ember_vcpkg_root}/scripts/buildsystems/vcpkg.cmake" )
		set( CMAKE_TOOLCHAIN_FILE "${ember_vcpkg_root}/scripts/buildsystems/vcpkg.cmake" CACHE FILEPATH "vcpkg toolchain file" )
		message( STATUS "ember: using the vcpkg toolchain in ${ember_vcpkg_root}" )
	else()
		message( WARNING "ember: no vcpkg found in '${ember_vcpkg_root}'. Clone it there or set VCPKG_ROOT (see README.md)." )
	endif()
endif()

# The profiler option is read before project(): vcpkg runs at project() and, with it off, must
# skip the "profiler" feature of vcpkg.json (the tracy package), so Tracy is not even installed.
option( EMBER_ENABLE_PROFILER "Record profiler samples with Tracy (off: the EMBER_PROFILE_ macros are empty and Tracy is not linked)" ON )
if( NOT EMBER_ENABLE_PROFILER )
	set( VCPKG_MANIFEST_NO_DEFAULT_FEATURES ON )
endif()

# Unit tests: the "tests" vcpkg feature (Catch2) is added here, so it is installed even when the
# default features are off (see above).
option( EMBER_BUILD_TESTS "Build the unit tests in tests/ (needs Catch2 from vcpkg) and register them with CTest" ON )
if( EMBER_BUILD_TESTS )
	list( APPEND VCPKG_MANIFEST_FEATURES tests )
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
option( EMBER_SANITIZE "Build ember and its tests with AddressSanitizer and UndefinedBehaviorSanitizer (Clang or GCC; the sanitize presets turn it on)" OFF )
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
	find_package( Tracy CONFIG REQUIRED )
endif()

# ----- Engine -------------------------------------------------------------
include( cmake/EmberModule.cmake )
include( cmake/Warnings.cmake )
# ----- Tests: the target is defined before src/ so each folder can add its tests/ files ----
# (see ember_tests() in cmake/EmberModule.cmake); Catch2 test cases are registered after.
if( EMBER_BUILD_TESTS )
	find_package( Catch2 3 CONFIG REQUIRED )
	enable_testing()
	add_executable( ember-tests )
	target_link_libraries( ember-tests PRIVATE ember Catch2::Catch2WithMain )
endif()

add_subdirectory( src )

if( EMBER_BUILD_TESTS )
	ember_enable_warnings( ember-tests )
	include( Catch )
	# One CTest entry per Catch2 test case, so IDEs and ctest show them individually.
	catch_discover_tests( ember-tests DISCOVERY_MODE PRE_TEST )
endif()
