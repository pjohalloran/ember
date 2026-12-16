# Helpers used by the CMakeLists.txt in each src/ folder.

# ember_sources( <folder> <file>... )
#
# Adds the listed source files of one folder to the "ember" library.
# Paths are relative to the calling CMakeLists.txt, so a folder's file is just
# a list of its .cpp files (headers are found through the src/ include path).
function( ember_sources folder )
	foreach( file IN LISTS ARGN )
		target_sources( ember PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/${file} )
	endforeach()
	source_group( ${folder} FILES ${ARGN} )
endfunction()

# ember_tests( <folder> <file>... )
#
# Adds the listed Catch2 test files of one folder (usually <folder>/tests/*.cpp) to the single
# "ember-tests" executable defined in the top-level CMakeLists.txt. Does nothing when
# EMBER_BUILD_TESTS is off, so each folder can call it unconditionally.
function( ember_tests folder )
	if( NOT EMBER_BUILD_TESTS )
		return()
	endif()
	foreach( file IN LISTS ARGN )
		target_sources( ember-tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/${file} )
	endforeach()
	source_group( ${folder}/tests FILES ${ARGN} )
endfunction()
