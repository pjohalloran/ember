# The ember engine library. Each folder below adds its own source files to it.

add_library( ember STATIC )

# Code includes headers rooted at src/, like "core/Ember.h".
target_include_directories( ember PUBLIC ${CMAKE_CURRENT_SOURCE_DIR} )

target_link_libraries( ember PUBLIC
	glfw
	EASTL
	loguru::loguru
	sol2::sol2
	${LUA_LIBRARIES}
	glad::glad
)
target_include_directories( ember PUBLIC ${LUA_INCLUDE_DIR} )

# ember's own switches (see the options in the top-level CMakeLists.txt).
if( EMBER_ENABLE_PROFILER )
	target_compile_definitions( ember PUBLIC EMBER_ENABLE_PROFILER=1 )
	target_link_libraries( ember PUBLIC Tracy::TracyClient )
else()
	target_compile_definitions( ember PUBLIC EMBER_ENABLE_PROFILER=0 )
endif()
if( EMBER_MATH_TO_STRING )
	target_compile_definitions( ember PUBLIC EMBER_MATH_TO_STRING )
endif()
if( EMBER_MATRIX_USE_CRAMER_INVERSE )
	target_compile_definitions( ember PUBLIC EMBER_MATRIX_USE_CRAMER_INVERSE )
endif()

# The engine code chooses its platform branch with these defines.
if( APPLE )
	target_compile_definitions( ember PUBLIC TARGET_OS_MAC=1 )
	find_library( COCOA Cocoa REQUIRED )
	find_library( IOKIT IOKit REQUIRED )
	find_library( COREVIDEO CoreVideo REQUIRED )
	find_library( OPENGL OpenGL REQUIRED )
	target_link_libraries( ember PUBLIC ${COCOA} ${IOKIT} ${COREVIDEO} ${OPENGL} )
elseif( WIN32 )
	# NOMINMAX: windows.h must not define min and max macros. _CRT_SECURE_NO_WARNINGS: no
	# "unsafe function" warnings (C4996) for standard C functions.
	target_compile_definitions( ember PUBLIC _WINDOWS NOMINMAX _CRT_SECURE_NO_WARNINGS )
	target_link_libraries( ember PUBLIC opengl32 )
elseif( UNIX )
	# Linux: glfw uses X11 or Wayland, and OpenGL comes from Mesa or the GPU driver.
	find_package( OpenGL REQUIRED )
	find_package( Threads REQUIRED )
	target_link_libraries( ember PUBLIC OpenGL::GL Threads::Threads ${CMAKE_DL_LIBS} )
endif()

target_compile_definitions( ember PUBLIC
	$<$<CONFIG:Debug>:DEBUG>
	$<$<CONFIG:Release>:NDEBUG RELEASE>
)

# Sanitizers (ASan + UBSan) for ember's own code. PUBLIC, so ember-tests and ember-demo get them
# through the link. Third-party libraries are not instrumented. Any UBSan finding stops the program.
if( EMBER_SANITIZE )
	if( MSVC )
		message( FATAL_ERROR "EMBER_SANITIZE is only supported with Clang and GCC" )
	endif()
	target_compile_options( ember PUBLIC -fsanitize=address,undefined -fno-sanitize-recover=undefined -fno-omit-frame-pointer )
	target_link_options( ember PUBLIC -fsanitize=address,undefined )
endif()

# Warnings apply to ember's own code only.
ember_enable_warnings( ember )

add_subdirectory( app )
add_subdirectory( core )
add_subdirectory( events )
add_subdirectory( file )
add_subdirectory( input )
add_subdirectory( math )
add_subdirectory( scripting )

add_subdirectory( ember-demo )
