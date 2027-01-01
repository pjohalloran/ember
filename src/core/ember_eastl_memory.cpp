/*
 * @file ember_eastl_memory.cpp
 * @author PJ O Halloran
 * @date 23/12/2016
 *
 * File with simple allocator defines, required to link with and use EASTL.
 */

#include <cstddef>
#include <new>

// EASTL releases these blocks with delete[], so use the matching array allocator.
void *operator new[]( std::size_t size, const char * /*pName*/, int /*flags*/, unsigned /*debugFlags*/, const char * /*file*/, int /*line*/ )
{
	return ::operator new[]( size );
}

void *operator new[]( std::size_t size, std::size_t /*alignment*/, std::size_t /*alignmentOffset*/, const char * /*pName*/, int /*flags*/, unsigned /*debugFlags*/, const char * /*file*/, int /*line*/ )
{
	return ::operator new[]( size );
}
