/*
 * @file StringHashTests.cpp
 * @author PJ O Halloran
 * @date 16/12/2026
 *
 * Tests for StringHash (64 bit FNV-1a).
 */

#include <catch2/catch_test_macros.hpp>

#include "core/EmberStringHash.h"

using namespace ember::core;

TEST_CASE( "StringHash of the empty string is the FNV-1a offset basis", "[core][hash]" )
{
	STATIC_REQUIRE( detail::HashBytes( "", 0 ) == 14695981039346656037ull );
}

TEST_CASE( "StringHash matches the published FNV-1a 64 bit test vectors", "[core][hash]" )
{
	STATIC_REQUIRE( detail::HashBytes( "a", 1 ) == 0xaf63dc4c8601ec8cull );
	STATIC_REQUIRE( detail::HashBytes( "foobar", 6 ) == 0x85944171f73967e8ull );
}

TEST_CASE( "the _id literal equals hashing at run time", "[core][hash]" )
{
	const char *text = "foobar";
	REQUIRE( "foobar"_id == detail::HashBytes( text, 6 ) );
	REQUIRE( "foobar"_id != "foobaz"_id );
	REQUIRE( StringHash( "foobar"_id ) == StringHash( detail::HashBytes( text, 6 ) ) );
}
