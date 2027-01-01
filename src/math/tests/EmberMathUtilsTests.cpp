/*
 * @file EmberMathUtilsTests.cpp
 * @author PJ O Halloran
 * @date 23/12/2026
 */

#include <catch2/catch_test_macros.hpp>

#include "math/EmberMathUtils.h"

using namespace ember::core;
using namespace ember::math;

TEST_CASE( "Hour and degree macros use fifteen degrees per hour", "[math][utils]" )
{
	REQUIRE( Compare( HoursToDegrees( 0 ), 0.0 ) );
	REQUIRE( Compare( HoursToDegrees( 1 ), 15.0 ) );
	REQUIRE( Compare( HoursToDegrees( 1.5 ), 22.5 ) );
	REQUIRE( Compare( HoursToDegrees( 24 ), 360.0 ) );
	REQUIRE( Compare( HoursToDegrees( -2 ), -30.0 ) );
	REQUIRE( Compare( HoursToDegrees( 1 + 1 ), 30.0 ) );
	REQUIRE( Compare( DegreesToHours( 0 ), 0.0 ) );
	REQUIRE( Compare( DegreesToHours( 15 ), 1.0 ) );
	REQUIRE( Compare( DegreesToHours( 22.5 ), 1.5 ) );
	REQUIRE( Compare( DegreesToHours( 360 ), 24.0 ) );
	REQUIRE( Compare( DegreesToHours( -30 ), -2.0 ) );
	REQUIRE( Compare( 2.0 * DegreesToHours( 180 + 180 ) + 1.0, 49.0 ) );
}

TEST_CASE( "Hour and radian macros convert and round trip", "[math][utils]" )
{
	REQUIRE( Compare( HoursToRadians( 12 ), PI ) );
	REQUIRE( Compare( HoursToRadians( 24 ), 2.0 * PI ) );
	REQUIRE( Compare( HoursToRadians( 3 + 3 ), PI / 2.0 ) );
	REQUIRE( Compare( RadiansToHours( PI ), 12.0 ) );
	REQUIRE( Compare( RadiansToHours( PI + PI ), 24.0 ) );
	const F64 hours[] = { -24.0, -1.5, 0.0, 1.0, 6.0, 12.0, 24.0 };
	for ( const F64 value : hours )
	{
		REQUIRE( Compare( DegreesToHours( HoursToDegrees( value ) ), value ) );
		REQUIRE( Compare( RadiansToHours( HoursToRadians( value ) ), value ) );
	}
}

TEST_CASE( "TWO_PI preserves precedence in compound expressions", "[math][utils]" )
{
	const F64 fullTurn = 2.0 * PI;
	REQUIRE( Compare( TWO_PI, fullTurn ) );
	REQUIRE( Compare( 1.0 / TWO_PI, 1.0 / fullTurn ) );
	REQUIRE( Compare( 3.0 / TWO_PI + 1.0, 3.0 / fullTurn + 1.0 ) );
}
