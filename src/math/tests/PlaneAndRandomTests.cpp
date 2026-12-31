/*
 * @file PlaneAndRandomTests.cpp
 * @author PJ O Halloran
 * @date 16/12/2026
 *
 * Tests for Plane and Random. gameframework had no Plane or Random test suite, so these are new.
 */

#include <catch2/catch_test_macros.hpp>

#include "math/Plane.h"
#include "math/Point3.h"
#include "math/Random.h"
#include "math/Vector3.h"
#include "math/Matrix4.h"

using namespace ember::core;
using namespace ember::math;

TEST_CASE( "Plane from a normal and a point measures signed distance", "[math][plane]" )
{
	const Plane floor( Vector3( 0.0f, 1.0f, 0.0f ), Point3( 0.0f, 2.0f, 0.0f ) );
	REQUIRE( Compare( floor.Distance( Point3( 5.0f, 5.0f, 5.0f ) ), 3.0f ) );
	REQUIRE( Compare( floor.Distance( Point3( 0.0f, 2.0f, 0.0f ) ), 0.0f ) );
	REQUIRE( Compare( floor.Distance( Point3( 0.0f, 0.0f, 0.0f ) ), -2.0f ) );
	REQUIRE( floor.Inside( Point3( 0.0f, 3.0f, 0.0f ) ) );
	REQUIRE_FALSE( floor.Inside( Point3( 0.0f, 1.0f, 0.0f ) ) );
}

TEST_CASE( "Plane from three points uses the counterclockwise normal", "[math][plane]" )
{
	const Plane p( Point3( 0.0f, 0.0f, 0.0f ), Point3( 1.0f, 0.0f, 0.0f ), Point3( 0.0f, 1.0f, 0.0f ) );
	REQUIRE( p.GetUnitNormal() == Vector3( 0.0f, 0.0f, 1.0f ) );
	REQUIRE( Compare( p.GetD(), 0.0f ) );
}

TEST_CASE( "Plane nearest point lies on the plane", "[math][plane]" )
{
	const Plane floor( Vector3( 0.0f, 1.0f, 0.0f ), Point3( 0.0f, 2.0f, 0.0f ) );
	Point3 nearest;
	floor.GetNearestPoint( Point3( 4.0f, 9.0f, 1.0f ), nearest );
	REQUIRE( nearest == Point3( 4.0f, 2.0f, 1.0f ) );
}

TEST_CASE( "Plane transformation moves the plane with a translation", "[math][plane]" )
{
	const Plane floor( Vector3( 0.0f, 1.0f, 0.0f ), Point3( 0.0f, 2.0f, 0.0f ) );
	Matrix4 translation;
	translation.LoadIdentity();
	translation[Matrix4::M31] = 3.0f;
	Plane moved;
	floor.Transformed( translation, moved );
	REQUIRE( Compare( moved.Distance( Point3( 0.0f, 5.0f, 0.0f ) ), 0.0f ) );
	REQUIRE( Compare( moved.Distance( Point3( 0.0f, 8.0f, 0.0f ) ), 3.0f ) );
	REQUIRE( moved.GetUnitNormal() == Vector3( 0.0f, 1.0f, 0.0f ) );
	REQUIRE( Compare( floor.GetD(), -2.0f ) );

	Plane inPlace( floor );
	inPlace.Transform( translation );
	REQUIRE( inPlace == moved );
	Plane aliased( floor );
	aliased.Transformed( translation, aliased );
	REQUIRE( aliased == moved );
}

TEST_CASE( "Plane transformation keeps distances normalized after nonuniform scale", "[math][plane]" )
{
	const Plane plane( Vector3( 1.0f, 1.0f, 0.0f ), Point3( 2.0f, 0.0f, 0.0f ) );
	Matrix4 scale;
	BuildScaleMatrix4( Vector3( 2.0f, 3.0f, 4.0f ), scale );
	Plane scaled;
	plane.Transformed( scale, scaled );
	REQUIRE( Compare( scaled.GetUnitNormal().Magnitude(), 1.0f ) );
	REQUIRE( Compare( scaled.Distance( Point3( 4.0f, 0.0f, 0.0f ) ), 0.0f ) );
	REQUIRE( Compare( scaled.Distance( Point3( 0.0f, 6.0f, 0.0f ) ), 0.0f ) );
	REQUIRE( Compare( scaled.Distance( Point3( 4.0f, 3.0f, 0.0f ) ), 6.0f / std::sqrt( 13.0f ) ) );
	Point3 nearest;
	scaled.GetNearestPoint( Point3( 4.0f, 3.0f, 0.0f ), nearest );
	REQUIRE( Compare( scaled.Distance( nearest ), 0.0f ) );

	// An axis-aligned plane makes the sphere radius check exact after scaling.
	Plane floor( Vector3( 0.0f, 1.0f, 0.0f ), Point3( 0.0f, 2.0f, 0.0f ) );
	floor.Transform( scale );
	REQUIRE( floor.Inside( BoundingSphere( Point3( 0.0f, 8.0f, 0.0f ), 1.5f ) ) );
	REQUIRE_FALSE( floor.Inside( BoundingSphere( Point3( 0.0f, 7.0f, 0.0f ), 1.5f ) ) );
}

TEST_CASE( "Plane transformation normalizes normals after a large scale", "[math][plane]" )
{
	// Use a plane through the origin to isolate normalization from large-coordinate rounding.
	Plane plane( Vector3( 0.0f, 1.0f, 0.0f ), Point3( 0.0f, 0.0f, 0.0f ) );
	Matrix4 scale;
	BuildScaleMatrix4( Vector3( 10000000.0f, 10000000.0f, 10000000.0f ), scale );
	plane.Transform( scale );
	REQUIRE( plane.GetUnitNormal() == Vector3( 0.0f, 1.0f, 0.0f ) );
	REQUIRE( Compare( plane.Distance( Point3( 0.0f, 1.0f, 0.0f ) ), 1.0f ) );
}

TEST_CASE( "Plane transformation preserves orientation under reflection", "[math][plane]" )
{
	Plane plane( Vector3( 1.0f, 0.0f, 0.0f ), Point3( 2.0f, 0.0f, 0.0f ) );
	Matrix4 scale;
	BuildScaleMatrix4( Vector3( -2.0f, 3.0f, 4.0f ), scale );
	plane.Transform( scale );
	REQUIRE( plane.GetUnitNormal() == Vector3( -1.0f, 0.0f, 0.0f ) );
	REQUIRE( Compare( plane.Distance( Point3( -4.0f, 0.0f, 0.0f ) ), 0.0f ) );
	REQUIRE( Compare( plane.Distance( Point3( -6.0f, 0.0f, 0.0f ) ), 2.0f ) );
}

TEST_CASE( "Plane transformation keeps the source plane for a singular matrix", "[math][plane]" )
{
	const Plane plane( Vector3( 0.0f, 1.0f, 0.0f ), Point3( 0.0f, 2.0f, 0.0f ) );
	Matrix4 singular;
	BuildScaleMatrix4( Vector3( 1.0f, 0.0f, 1.0f ), singular );
	Plane output;
	plane.Transformed( singular, output );
	REQUIRE( output == plane );
	Plane inPlace( plane );
	inPlace.Transform( singular );
	REQUIRE( inPlace == plane );
	inPlace.Transformed( singular, inPlace );
	REQUIRE( inPlace == plane );
}

TEST_CASE( "Plane transformation rejects a plane at infinity", "[math][plane]" )
{
	const Plane plane( Vector3( 1.0f, 0.0f, 0.0f ), Point3( 0.0f, 0.0f, 0.0f ) );
	Matrix4 projective;
	projective.LoadIdentity();
	projective[Matrix4::M00] = 0.0f;
	projective[Matrix4::M33] = 0.0f;
	projective[Matrix4::M03] = 1.0f;
	projective[Matrix4::M30] = 1.0f;
	Plane output;
	plane.Transformed( projective, output );
	REQUIRE( output == plane );
}

TEST_CASE( "Random integer and float ranges stay in bounds", "[math][random]" )
{
	Random rng;
	for ( int i = 0; i < 200; ++i )
	{
		const U32 u = rng.Range( 5u, 10u );
		REQUIRE( ( u >= 5u && u <= 10u ) );
		const F32 f = rng.Range( -1.0f, 1.0f );
		REQUIRE( ( f >= -1.0f && f <= 1.0f ) );
		const F32 f01 = rng.Range01();
		REQUIRE( ( f01 >= 0.0f && f01 <= 1.0f ) );
	}
}

TEST_CASE( "Random with the same seed gives the same sequence", "[math][random]" )
{
	Random a( 42 );
	Random b( 42 );
	for ( int i = 0; i < 50; ++i )
	{
		REQUIRE( a.Value() == b.Value() );
		REQUIRE( a.Range( 0u, 1000u ) == b.Range( 0u, 1000u ) );
		REQUIRE( a.Range( 0.0f, 1.0f ) == b.Range( 0.0f, 1.0f ) );
	}
}

TEST_CASE( "Random Range draws from one engine, so quick calls do not repeat", "[math][random]" )
{
	// Used to build a new clock seeded engine per call, so calls in the same tick matched.
	Random rng( 1 );
	int same = 0;
	U32 last = rng.Range( 0u, 1000000u );
	for ( int i = 0; i < 1000; ++i )
	{
		const U32 next = rng.Range( 0u, 1000000u );
		if ( next == last )
		{
			++same;
		}
		last = next;
	}
	REQUIRE( same < 5 );
}

// Known issue (roadmap.md): ValueF32() adds 0.5f, so it returns 0.5 to 1.5. When the intended range is
// decided and fixed, remove [!shouldfail] (Catch2 then fails this test while the bug is still there).
TEST_CASE( "Random ValueF32 is in 0 to 1", "[math][random][!shouldfail]" )
{
	Random rng;
	for ( int i = 0; i < 200; ++i )
	{
		const F32 v = rng.ValueF32();
		REQUIRE( ( v >= 0.0f && v <= 1.0f ) );
	}
}
