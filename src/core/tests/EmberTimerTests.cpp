/*
 * @file EmberTimerTests.cpp
 * @author PJ O Halloran
 * @date 16/12/2026
 *
 * Tests for EmberTimer. They pass the time in, so no EmberApp is needed.
 */

#include <catch2/catch_test_macros.hpp>

#include "core/EmberTimer.h"

using namespace ember::core;

TEST_CASE( "EmberTimer measures the time between Start and Stop", "[core][timer]" )
{
	EmberTimer t;
	REQUIRE_FALSE( t.Running() );
	t.Start( 1.0 );
	REQUIRE( t.Running() );
	t.Stop( 3.5 );
	REQUIRE_FALSE( t.Running() );
	REQUIRE( t.Duration() == 2.5 );
}

TEST_CASE( "EmberTimer ignores a second Start and a Stop when not running", "[core][timer]" )
{
	EmberTimer t;
	t.Stop( 9.0 ); // not running, so nothing happens
	REQUIRE_FALSE( t.Running() );

	t.Start( 1.0 );
	t.Start( 5.0 ); // already running: the start time stays 1.0
	t.Stop( 4.0 );
	REQUIRE( t.Duration() == 3.0 );
}

TEST_CASE( "EmberTimer Reset stops it and clears the times", "[core][timer]" )
{
	EmberTimer t;
	t.Start( 2.0 );
	t.Reset();
	REQUIRE_FALSE( t.Running() );
	REQUIRE( t.Duration() == 0.0 );
	t.Start( 10.0 );
	t.Stop( 11.0 );
	REQUIRE( t.Duration() == 1.0 );
}
