/*
 * @file Vector3Tests.cpp
 * @author PJ O Halloran
 * @date 16/12/2026
 *
 * Tests for Vector3. First of the tests to port from gameframework's Vector3TestSuite.
 */

#include <catch2/catch_test_macros.hpp>

#include "math/Point3.h"
#include "math/Random.h"
#include "math/Vector3.h"
#include "math/Vector4.h"

using namespace ember::core;
using namespace ember::math;

TEST_CASE( "Vector3 default constructs to zero", "[math][vector3]" )
{
	const Vector3 v;
	REQUIRE( v.X() == 0.0f );
	REQUIRE( v.Y() == 0.0f );
	REQUIRE( v.Z() == 0.0f );
}

TEST_CASE( "Vector3 addition, subtraction and negation", "[math][vector3]" )
{
	const Vector3 a( 1.0f, 2.0f, 3.0f );
	const Vector3 b( 4.0f, 5.0f, 6.0f );
	REQUIRE( ( a + b ) == Vector3( 5.0f, 7.0f, 9.0f ) );
	REQUIRE( ( b - a ) == Vector3( 3.0f, 3.0f, 3.0f ) );
	REQUIRE( -a == Vector3( -1.0f, -2.0f, -3.0f ) );
}

TEST_CASE( "Vector3 dot and cross products", "[math][vector3]" )
{
	const Vector3 x( 1.0f, 0.0f, 0.0f );
	const Vector3 y( 0.0f, 1.0f, 0.0f );
	REQUIRE( Compare( x.Dot( y ), 0.0f ) );
	REQUIRE( Compare( x.Dot( x ), 1.0f ) );

	Vector3 z;
	x.Cross( y, z );
	REQUIRE( z == Vector3( 0.0f, 0.0f, 1.0f ) );
}

TEST_CASE( "Vector3 magnitude and normalising", "[math][vector3]" )
{
	const Vector3 v( 3.0f, 4.0f, 0.0f );
	REQUIRE( Compare( v.Magnitude(), 5.0f ) );
	REQUIRE( Compare( v.MagnitudeSqr(), 25.0f ) );
	REQUIRE( IsNormalized( v.Normalized() ) );
}

TEST_CASE( "Vector3 xyz, scalar and array constructors", "[math][vector3]" )
{
	REQUIRE( Vector3( 1.0f, 2.0f, 3.0f ).Z() == 3.0f );
	REQUIRE( Vector3( 2.0f ) == Vector3( 2.0f, 2.0f, 2.0f ) );
	const F32 arr[3] = { 7.0f, 8.0f, 9.0f };
	REQUIRE( Vector3( arr ) == Vector3( 7.0f, 8.0f, 9.0f ) );
}

TEST_CASE( "Vector3 converts to and from Point3 and Vector4", "[math][vector3]" )
{
	const Vector3 v( 1.0f, 2.0f, 3.0f );
	Point3 p;
	p = v;
	REQUIRE( p == Point3( 1.0f, 2.0f, 3.0f ) );
	Vector3 fromPoint;
	fromPoint = p;
	REQUIRE( fromPoint == v );
	Vector3 fromVec4;
	fromVec4 = Vector4( 1.0f, 2.0f, 3.0f, 1.0f );
	REQUIRE( fromVec4 == v );
}

TEST_CASE( "Vector3 setters and compound assignment", "[math][vector3]" )
{
	Vector3 v;
	v.SetX( 1.0f );
	v.SetY( 2.0f );
	v.SetZ( 3.0f );
	REQUIRE( v == Vector3( 1.0f, 2.0f, 3.0f ) );
	v.Set( 4.0f, 5.0f, 6.0f );
	v += Vector3( 1.0f );
	REQUIRE( v == Vector3( 5.0f, 6.0f, 7.0f ) );
	v -= Vector3( 1.0f );
	REQUIRE( v == Vector3( 4.0f, 5.0f, 6.0f ) );
}

TEST_CASE( "Vector3 scalar multiply and divide", "[math][vector3]" )
{
	const Vector3 v( 1.0f, 2.0f, 3.0f );
	REQUIRE( ( v * 2.0f ) == Vector3( 2.0f, 4.0f, 6.0f ) );
	REQUIRE( ( 2.0f * v ) == Vector3( 2.0f, 4.0f, 6.0f ) );
	REQUIRE( ( v / 2.0f ) == Vector3( 0.5f, 1.0f, 1.5f ) );
	Vector3 w = v;
	w *= 3.0f;
	REQUIRE( w == Vector3( 3.0f, 6.0f, 9.0f ) );
	w /= 3.0f;
	REQUIRE( w == v );
}

TEST_CASE( "Vector3 Normalize makes a unit vector in place", "[math][vector3]" )
{
	Vector3 v( 0.0f, 0.0f, 5.0f );
	v.Normalize();
	REQUIRE( v == Vector3( 0.0f, 0.0f, 1.0f ) );
	REQUIRE( IsNormalized( v ) );
	REQUIRE_FALSE( IsNormalized( Vector3( 1.0f, 1.0f, 1.0f ) ) );
}

TEST_CASE( "Vector3 AngleBetween is in degrees", "[math][vector3]" )
{
	REQUIRE( Compare( AngleBetween( Vector3( 1.0f, 0.0f, 0.0f ), Vector3( 0.0f, 1.0f, 0.0f ) ), 90.0f, 0.001f ) );
	REQUIRE( Compare( AngleBetween( Vector3( 1.0f, 0.0f, 0.0f ), Vector3( 1.0f, 0.0f, 0.0f ) ), 0.0f, 0.001f ) );
}

TEST_CASE( "Vector3 Lerp interpolates linearly", "[math][vector3]" )
{
	Vector3 out;
	Lerp( Vector3( 0.0f ), Vector3( 10.0f, 20.0f, 30.0f ), 0.5f, out );
	REQUIRE( out == Vector3( 5.0f, 10.0f, 15.0f ) );
}

TEST_CASE( "Vector3 global axis vectors", "[math][vector3]" )
{
	REQUIRE( XAxis == Vector3( 1.0f, 0.0f, 0.0f ) );
	REQUIRE( YAxis == Vector3( 0.0f, 1.0f, 0.0f ) );
	REQUIRE( ZAxis == Vector3( 0.0f, 0.0f, 1.0f ) );
}


TEST_CASE( "RandomVector3 stays inside its bounds and repeats for the same seed", "[math][vector3][random]" )
{
	const Vector3 lo( -1.0f, -2.0f, -3.0f );
	const Vector3 hi( 1.0f, 2.0f, 3.0f );
	Random rng( 7 );
	Random same( 7 );
	for ( int i = 0; i < 100; ++i )
	{
		Vector3 out;
		Vector3 again;
		RandomVector3( lo, hi, out, rng );
		RandomVector3( lo, hi, again, same );
		REQUIRE( ( out.X() >= lo.X() && out.X() <= hi.X() ) );
		REQUIRE( ( out.Y() >= lo.Y() && out.Y() <= hi.Y() ) );
		REQUIRE( ( out.Z() >= lo.Z() && out.Z() <= hi.Z() ) );
		REQUIRE( out == again );
	}
}
