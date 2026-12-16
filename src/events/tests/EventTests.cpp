/*
 * @file EventTests.cpp
 * @author PJ O Halloran
 * @date 16/12/2026
 *
 * Tests for Event. They pass the timestamp in, so no EmberApp is needed.
 */

#include <catch2/catch_test_macros.hpp>

#include "core/EmberStringHash.h"
#include "events/Event.h"

using namespace ember::core;
using namespace ember::events;

TEST_CASE( "Event keeps its id, argument count and timestamp", "[events]" )
{
	const Event e( StringHash( "jump"_id ), 2, 12.5 );
	REQUIRE( e.Id == StringHash( "jump"_id ) );
	REQUIRE( e.ArgCount == 2 );
	REQUIRE( e.Timestamp == 12.5 );
}

TEST_CASE( "Event arguments start empty and are found by handle", "[events]" )
{
	Event e( StringHash( "hit"_id ), 2, 0.0 );
	REQUIRE_FALSE( e[0].IsValid() );
	REQUIRE_FALSE( e[1].IsValid() );

	e[0].SetI32( 5 );
	e[0].handle = "damage"_id;
	e[1].SetF32( 2.5f );
	e[1].handle = "speed"_id;

	EmberVariant found;
	REQUIRE( e.TryGet( StringHash( "speed"_id ), found ) );
	F32 speed = 0.0f;
	REQUIRE( found.TryGetValue( speed ) );
	REQUIRE( speed == 2.5f );

	REQUIRE( e.TryGet( "damage"_id, found ) );
	REQUIRE_FALSE( e.TryGet( "missing"_id, found ) );
}

TEST_CASE( "Event copy and Clone keep the arguments", "[events]" )
{
	Event e( StringHash( "spawn"_id ), 1, 3.0 );
	e[0].SetU32( 9 );
	e[0].handle = "count"_id;

	const Event copy( e );
	REQUIRE( copy.Id == e.Id );
	REQUIRE( copy.Timestamp == 3.0 );
	U32 count = 0;
	REQUIRE( copy.Data[0].TryGetValue( count ) );
	REQUIRE( count == 9u );

	Event *clone = e.Clone();
	REQUIRE( clone->ArgCount == 1 );
	REQUIRE( clone->Timestamp == 3.0 );
	delete clone;
}
