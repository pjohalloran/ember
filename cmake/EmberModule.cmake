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
