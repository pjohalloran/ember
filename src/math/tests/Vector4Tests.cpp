/*
 * @file Vector4Tests.cpp
 * @author PJ O Halloran
 * @date 16/12/2026
 *
 * Tests for Vector4, ported from gameframework's Vector4TestSuite.
 */

#include <catch2/catch_test_macros.hpp>

#include "math/EmberMathUtils.h"
#include "math/Random.h"
#include "math/Vector3.h"
#include "math/Vector4.h"

using namespace ember::core;
using namespace ember::math;

TEST_CASE( "Vector4 constructors", "[math][vector4]" )
{
	const Vector4 zero;
	REQUIRE( zero == Vector4( 0.0f, 0.0f, 0.0f, 0.0f ) );
	const Vector4 v( 1.0f, 2.0f, 3.0f, 4.0f );
	REQUIRE( v.X() == 1.0f );
	REQUIRE( v.Y() == 2.0f );
	REQUIRE( v.Z() == 3.0f );
	REQUIRE( v.W() == 4.0f );
	REQUIRE( Vector4( 2.0f ) == Vector4( 2.0f, 2.0f, 2.0f, 2.0f ) );
	const F32 arr[4] = { 5.0f, 6.0f, 7.0f, 8.0f };
	REQUIRE( Vector4( arr ) == Vector4( 5.0f, 6.0f, 7.0f, 8.0f ) );
	REQUIRE( Vector4( v ) == v );
}

TEST_CASE( "Vector4 setters, equality and ordering", "[math][vector4]" )
{
	Vector4 v;
	v.SetX( 1.0f );
	v.SetY( 2.0f );
	v.SetZ( 3.0f );
	v.SetW( 4.0f );
	REQUIRE( v == Vector4( 1.0f, 2.0f, 3.0f, 4.0f ) );
	REQUIRE( v != Vector4( 1.0f, 2.0f, 3.0f, 5.0f ) );
	v.Set( 9.0f, 8.0f, 7.0f, 6.0f );
	REQUIRE( v.GetComponentsConst()[3] == 6.0f );
}

TEST_CASE( "Vector4 arithmetic", "[math][vector4]" )
{
	const Vector4 a( 1.0f, 2.0f, 3.0f, 4.0f );
	const Vector4 b( 4.0f, 3.0f, 2.0f, 1.0f );
	REQUIRE( ( a + b ) == Vector4( 5.0f ) );
	REQUIRE( ( a - a ) == Vector4( 0.0f ) );
	REQUIRE( -a == Vector4( -1.0f, -2.0f, -3.0f, -4.0f ) );
	REQUIRE( ( a * 2.0f ) == Vector4( 2.0f, 4.0f, 6.0f, 8.0f ) );
	REQUIRE( ( 2.0f * a ) == ( a * 2.0f ) );
	REQUIRE( ( a / 2.0f ) == Vector4( 0.5f, 1.0f, 1.5f, 2.0f ) );

	Vector4 c = a;
	c += b;
	REQUIRE( c == Vector4( 5.0f ) );
	c -= b;
	REQUIRE( c == a );
	c *= 2.0f;
	c /= 2.0f;
	REQUIRE( c == a );
}

TEST_CASE( "Vector4 magnitude, normalise and dot", "[math][vector4]" )
{
	const Vector4 v( 1.0f, 2.0f, 2.0f, 4.0f );
	REQUIRE( Compare( v.MagnitudeSqr(), 25.0f ) );
	REQUIRE( Compare( v.Magnitude(), 5.0f ) );
	REQUIRE( Compare( v.Dot( Vector4( 1.0f, 0.0f, 0.0f, 0.0f ) ), 1.0f ) );

	Vector4 n = v;
	n.Normalize();
	REQUIRE( Compare( n.Magnitude(), 1.0f ) );
	Vector4 out;
	v.Normalized( out );
	REQUIRE( out == n );
}

TEST_CASE( "Vector4 converts from Vector3", "[math][vector4]" )
{
	Vector4 v;
	v = Vector3( 1.0f, 2.0f, 3.0f );
	REQUIRE( v.X() == 1.0f );
	REQUIRE( v.Y() == 2.0f );
	REQUIRE( v.Z() == 3.0f );
}

TEST_CASE( "Vector4 Lerp interpolates linearly and clamps the value to 0..1", "[math][vector4]" )
{
	Vector4 out;
	Lerp( Vector4( 0.0f ), Vector4( 10.0f, 20.0f, 30.0f, 40.0f ), 0.5f, out );
	REQUIRE( out == Vector4( 5.0f, 10.0f, 15.0f, 20.0f ) );
	Lerp( Vector4( 0.0f ), Vector4( 10.0f ), 2.0f, out );
	REQUIRE( out == Vector4( 10.0f ) );
	Lerp( Vector4( 0.0f ), Vector4( 10.0f ), -1.0f, out );
	REQUIRE( out == Vector4( 0.0f ) );
}

TEST_CASE( "Clamp01 returns the clamped value", "[math]" )
{
	F32 below = -0.5f;
	REQUIRE( Clamp01( below ) == 0.0f );
	F32 inside = 0.25f;
	REQUIRE( Clamp01( inside ) == 0.25f );
	F32 above = 3.0f;
	REQUIRE( Clamp01( above ) == 1.0f );
	F64 d = 0.75;
	REQUIRE( Clamp01( d ) == 0.75 );
}

TEST_CASE( "RandomVector4 stays inside its bounds", "[math][vector4][random]" )
{
	const Vector4 lo( 0.0f, 0.0f, 0.0f, 0.0f );
	const Vector4 hi( 1.0f, 2.0f, 3.0f, 4.0f );
	Random rng( 3 );
	for ( int i = 0; i < 100; ++i )
	{
		Vector4 out;
		RandomVector4( lo, hi, out, rng );
		REQUIRE( ( out.X() >= lo.X() && out.X() <= hi.X() ) );
		REQUIRE( ( out.Y() >= lo.Y() && out.Y() <= hi.Y() ) );
		REQUIRE( ( out.Z() >= lo.Z() && out.Z() <= hi.Z() ) );
		REQUIRE( ( out.W() >= lo.W() && out.W() <= hi.W() ) );
	}
}
