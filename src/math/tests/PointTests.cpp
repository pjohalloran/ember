/*
 * @file PointTests.cpp
 * @author PJ O Halloran
 * @date 16/12/2026
 *
 * Tests for Point2 and Point3, ported from gameframework's PointTestSuite and Point3TestSuite.
 */

#include <catch2/catch_test_macros.hpp>

#include "math/Point2.h"
#include "math/Point3.h"
#include "math/Random.h"
#include "math/Vector3.h"

using namespace ember::core;
using namespace ember::math;

TEST_CASE( "Point2 constructors, setters and equality", "[math][point2]" )
{
	REQUIRE( Point2() == Point2( 0.0f, 0.0f ) );
	REQUIRE( Point2( 3.0f ) == Point2( 3.0f, 3.0f ) );
	Point2 p( 1.0f, 2.0f );
	REQUIRE( p.X() == 1.0f );
	REQUIRE( p.Y() == 2.0f );
	p.SetX( 5.0f );
	p.SetY( 6.0f );
	REQUIRE( p == Point2( 5.0f, 6.0f ) );
	REQUIRE( p != Point2( 5.0f, 7.0f ) );
	REQUIRE( Point2( p ) == p );
}

TEST_CASE( "Point2 distance", "[math][point2]" )
{
	const Point2 a( 0.0f, 0.0f );
	const Point2 b( 3.0f, 4.0f );
	REQUIRE( Compare( a.DistanceSqr( b ), 25.0f ) );
	REQUIRE( Compare( a.Distance( b ), 5.0f ) );
	REQUIRE( Compare( b.Distance( a ), 5.0f ) );
}

TEST_CASE( "Point2 ordering and negation", "[math][point2]" )
{
	REQUIRE( Point2( 1.0f, 1.0f ) < Point2( 2.0f, 2.0f ) );
	REQUIRE( Point2( 2.0f, 2.0f ) > Point2( 1.0f, 1.0f ) );
	REQUIRE( Point2( 1.0f, 1.0f ) <= Point2( 1.0f, 1.0f ) );
	REQUIRE( Point2( 1.0f, 1.0f ) >= Point2( 1.0f, 1.0f ) );
	REQUIRE( -Point2( 1.0f, -2.0f ) == Point2( -1.0f, 2.0f ) );
}

TEST_CASE( "Point3 constructors and accessors", "[math][point3]" )
{
	REQUIRE( Point3() == Point3( 0.0f, 0.0f, 0.0f ) );
	REQUIRE( Point3( 2.0f ) == Point3( 2.0f, 2.0f, 2.0f ) );
	const F32 arr[3] = { 1.0f, 2.0f, 3.0f };
	Point3 p( arr );
	REQUIRE( p.Z() == 3.0f );
	p.Set( 4.0f, 5.0f, 6.0f );
	REQUIRE( p == Point3( 4.0f, 5.0f, 6.0f ) );
	p.SetX( 0.0f );
	p.SetY( 0.0f );
	p.SetZ( 0.0f );
	REQUIRE( p == Origin );
	REQUIRE( Point3( Vector3( 1.0f, 2.0f, 3.0f ) ) == Point3( 1.0f, 2.0f, 3.0f ) );
}

TEST_CASE( "Point3 and Vector3 arithmetic", "[math][point3]" )
{
	const Point3 a( 1.0f, 2.0f, 3.0f );
	const Point3 b( 4.0f, 6.0f, 8.0f );
	REQUIRE( ( b - a ) == Vector3( 3.0f, 4.0f, 5.0f ) );
	REQUIRE( ( a + Vector3( 1.0f ) ) == Point3( 2.0f, 3.0f, 4.0f ) );
	REQUIRE( ( a - Vector3( 1.0f ) ) == Point3( 0.0f, 1.0f, 2.0f ) );
	Point3 c = a;
	c += Vector3( 1.0f, 1.0f, 1.0f );
	REQUIRE( c == Point3( 2.0f, 3.0f, 4.0f ) );
	c -= Vector3( 1.0f, 1.0f, 1.0f );
	REQUIRE( c == a );
	REQUIRE( -a == Point3( -1.0f, -2.0f, -3.0f ) );
}

TEST_CASE( "Point3 distance", "[math][point3]" )
{
	const Point3 a( 0.0f, 0.0f, 0.0f );
	const Point3 b( 2.0f, 3.0f, 6.0f );
	REQUIRE( Compare( a.DistanceSqr( b ), 49.0f ) );
	REQUIRE( Compare( a.Distance( b ), 7.0f ) );
}

TEST_CASE( "Point2Lerp and Point3Lerp interpolate linearly", "[math][point2][point3]" )
{
	Point2 mid2;
	Point2Lerp( Point2( 0.0f, 0.0f ), Point2( 2.0f, 4.0f ), 0.5f, mid2 );
	REQUIRE( mid2 == Point2( 1.0f, 2.0f ) );

	Point3 mid3;
	Point3Lerp( Point3( 0.0f, 0.0f, 0.0f ), Point3( 2.0f, 3.0f, 6.0f ), 0.5f, mid3 );
	REQUIRE( mid3 == Point3( 1.0f, 1.5f, 3.0f ) );
	Point3Lerp( Point3( 0.0f ), Point3( 2.0f, 3.0f, 6.0f ), 0.0f, mid3 );
	REQUIRE( mid3 == Point3( 0.0f ) );
	Point3Lerp( Point3( 0.0f ), Point3( 2.0f, 3.0f, 6.0f ), 1.0f, mid3 );
	REQUIRE( mid3 == Point3( 2.0f, 3.0f, 6.0f ) );
}

TEST_CASE( "CalculateNormal gives the counterclockwise normal", "[math][point3]" )
{
	Vector3 n;
	CalculateNormal( Point3( 0.0f, 0.0f, 0.0f ), Point3( 1.0f, 0.0f, 0.0f ), Point3( 0.0f, 1.0f, 0.0f ), n );
	REQUIRE( n.Normalized() == Vector3( 0.0f, 0.0f, 1.0f ) );
}

TEST_CASE( "RandomPoint2 and RandomPoint3 stay inside their bounds", "[math][point2][point3][random]" )
{
	Random rng( 11 );
	for ( int i = 0; i < 100; ++i )
	{
		Point2 p2;
		RandomPoint2( Point2( -1.0f, 0.0f ), Point2( 1.0f, 5.0f ), p2, rng );
		REQUIRE( ( p2.X() >= -1.0f && p2.X() <= 1.0f ) );
		REQUIRE( ( p2.Y() >= 0.0f && p2.Y() <= 5.0f ) );

		Point3 p3;
		RandomPoint3( Point3( -1.0f ), Point3( 1.0f ), p3, rng );
		REQUIRE( ( p3.X() >= -1.0f && p3.X() <= 1.0f ) );
		REQUIRE( ( p3.Y() >= -1.0f && p3.Y() <= 1.0f ) );
		REQUIRE( ( p3.Z() >= -1.0f && p3.Z() <= 1.0f ) );
	}
}
