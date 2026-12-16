/*
 * @file CoreTypesTests.cpp
 * @author PJ O Halloran
 * @date 16/12/2026
 *
 * Checks the basic types (and that the test setup itself works: Catch2 is found, the engine library links).
 */

#include <catch2/catch_test_macros.hpp>

#include "core/EmberTypes.h"

using namespace ember::core;

TEST_CASE( "ember types have the expected sizes", "[core]" )
{
	REQUIRE( sizeof( I32 ) == 4 );
	REQUIRE( sizeof( U32 ) == 4 );
	REQUIRE( sizeof( I64 ) == 8 ); // 8 on every platform, including Windows where long is 32 bit
	REQUIRE( sizeof( U64 ) == 8 );
	REQUIRE( sizeof( F32 ) == 4 );
	REQUIRE( sizeof( F64 ) == 8 );
}
