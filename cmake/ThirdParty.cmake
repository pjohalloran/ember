# Third party code that is not provided by vcpkg.
# Defines the targets: flextGL, string_id and (when enabled) Remotery.

# ----- flextGL: generated OpenGL 4.1 core loader, checked in ---------------
add_library( flextGL STATIC ${PROJECT_SOURCE_DIR}/src/flextGL/flextGL.c )
target_include_directories( flextGL PUBLIC ${PROJECT_SOURCE_DIR}/src )
# flextGL.c includes the GLFW header.
target_link_libraries( flextGL PUBLIC glfw )

# ----- string_id: git submodule with its own CMake file --------------------
# Its CMake file asks for a very old CMake version, which CMake 4 refuses
# without this setting.
set( CMAKE_POLICY_VERSION_MINIMUM 3.5 )
add_subdirectory( ${PROJECT_SOURCE_DIR}/src/thirdparty/string_id string_id EXCLUDE_FROM_ALL )
add_library( string_id INTERFACE )
target_link_libraries( string_id INTERFACE foonathan_string_id )
# The headers sit next to the sources, which its CMake file does not export.
target_include_directories( string_id SYSTEM INTERFACE ${PROJECT_SOURCE_DIR}/src/thirdparty/string_id )

# ----- Remotery: git submodule, plain C files -------------------------------
if( EMBER_ENABLE_PROFILER )
	set( REMOTERY_DIR ${PROJECT_SOURCE_DIR}/src/thirdparty/Remotery/lib )
	add_library( Remotery STATIC ${REMOTERY_DIR}/Remotery.c )
	target_include_directories( Remotery SYSTEM PUBLIC ${REMOTERY_DIR} )
	target_compile_definitions( Remotery PUBLIC RMT_ENABLED=1 RMT_USE_OPENGL=1 )
	if( UNIX AND NOT APPLE )
		find_package( Threads REQUIRED )
		target_link_libraries( Remotery PUBLIC Threads::Threads ${CMAKE_DL_LIBS} )
	endif()
endif()
