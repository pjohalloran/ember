# Compiler warnings for ember's own code.
#
#   ember_enable_warnings( <target> )
#
# Call it only on ember's own targets, never on third-party code, so vcpkg
# libraries stay quiet. Set -DEMBER_WARNINGS_AS_ERRORS=ON to make
# any warning fail the build (off by default).

option( EMBER_WARNINGS_AS_ERRORS "Treat warnings in ember's own code as errors" OFF )

function( ember_enable_warnings target )
	if( MSVC )
		# /W4 is the MSVC counterpart of -Wall -Wextra. /utf-8 reads sources as UTF-8 (like
		# Clang and GCC do). /MP builds several files at once (ignored by Ninja).
		target_compile_options( ${target} PRIVATE /W4 /utf-8 /MP )
		if( EMBER_WARNINGS_AS_ERRORS )
			target_compile_options( ${target} PRIVATE /WX )
		endif()
	else()
		# Clang and GCC.
		target_compile_options( ${target} PRIVATE
			-Wall -Wextra -Wpedantic       # the standard set
			-Wshadow                       # a local hides another name
			-Wconversion -Wsign-conversion # silent narrowing and signed/unsigned mixes
			-Wold-style-cast               # prefer static_cast and friends
			-Wnon-virtual-dtor             # virtual functions need a virtual destructor
			-Woverloaded-virtual           # a hidden virtual function
			-Wcast-align
			-Wnull-dereference
			-Wdouble-promotion             # float silently becomes double
			-Wformat=2                     # printf-style format checks (LOG_F)
			-Wimplicit-fallthrough
		)
		# Deliberately left out: -Weverything (it includes the C++98 compatibility
		# and -Wpadded, -Wweak-vtables, -Wglobal-constructors warnings, which are
		# noise here), -Wswitch-enum and -Wuseless-cast (typedef sizes differ per platform).
		if( EMBER_WARNINGS_AS_ERRORS )
			target_compile_options( ${target} PRIVATE -Werror )
			if( CMAKE_CXX_COMPILER_ID STREQUAL "GNU" )
				# GCC reports -Wnull-dereference on code it cannot prove safe once it optimises
				# (Release). Keep it as a warning there so strict builds stay usable.
				target_compile_options( ${target} PRIVATE -Wno-error=null-dereference )
			endif()
		endif()
	endif()
endfunction()
