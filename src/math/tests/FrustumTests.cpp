/*
 * @file FrustumTests.cpp
 * @author PJ O Halloran
 * @date 16/12/2026
 *
 * Tests for Frustrum (the class keeps gameframework's spelling) and BoundingSphere. The camera looks
 * down -Z, the field of view is in degrees.
 */

#include <catch2/catch_test_macros.hpp>

#include "math/BoundingSphere.h"
#include "math/Frustum.h"
#include "math/Point3.h"

using namespace ember::core;
using namespace ember::math;

TEST_CASE( "BoundingSphere stores its centre and radius", "[math][bounding]" )
{
	BoundingSphere s;
	REQUIRE_FALSE( s.IsValid() );
	s.SetCentre( Point3( 1.0f, 2.0f, 3.0f ) );
	s.SetRadius( 2.0f );
	REQUIRE( s.IsValid() );
	REQUIRE( s.GetCentre() == Point3( 1.0f, 2.0f, 3.0f ) );
	REQUIRE( s.GetRadius() == 2.0f );
}

TEST_CASE( "BoundingSphere IsPointInside includes the surface", "[math][bounding]" )
{
	const BoundingSphere s( Point3( 0.0f, 0.0f, 0.0f ), 2.0f );
	REQUIRE( s.IsPointInside( Point3( 1.0f, 1.0f, 0.0f ) ) );
	REQUIRE( s.IsPointInside( Point3( 2.0f, 0.0f, 0.0f ) ) );
	REQUIRE_FALSE( s.IsPointInside( Point3( 2.1f, 0.0f, 0.0f ) ) );
}

TEST_CASE( "Frustrum Inside( point ) for a 90 degree frustum", "[math][frustum]" )
{
	Frustrum f;
	f.Init( 90.0f, 1.0f, 1.0f, 100.0f );
	REQUIRE( f.Inside( Point3( 0.0f, 0.0f, -50.0f ) ) );
	REQUIRE( f.Inside( Point3( 40.0f, 40.0f, -50.0f ) ) );
	REQUIRE_FALSE( f.Inside( Point3( 0.0f, 0.0f, -0.5f ) ) );	 // in front of the near plane
	REQUIRE_FALSE( f.Inside( Point3( 0.0f, 0.0f, -200.0f ) ) );	 // beyond the far plane
	REQUIRE_FALSE( f.Inside( Point3( 100.0f, 0.0f, -10.0f ) ) ); // far to the right
	REQUIRE_FALSE( f.Inside( Point3( -100.0f, 0.0f, -10.0f ) ) );
	REQUIRE_FALSE( f.Inside( Point3( 0.0f, 100.0f, -10.0f ) ) );
	REQUIRE_FALSE( f.Inside( Point3( 0.0f, -100.0f, -10.0f ) ) );
	REQUIRE_FALSE( f.Inside( Point3( 0.0f, 0.0f, 10.0f ) ) ); // behind the camera
}

TEST_CASE( "Frustrum Inside( sphere )", "[math][frustum]" )
{
	Frustrum f;
	f.Init( 90.0f, 1.0f, 1.0f, 100.0f );
	REQUIRE( f.Inside( BoundingSphere( Point3( 0.0f, 0.0f, -50.0f ), 1.0f ) ) );
	REQUIRE_FALSE( f.Inside( BoundingSphere( Point3( 0.0f, 0.0f, -500.0f ), 1.0f ) ) );
	REQUIRE_FALSE( f.Inside( BoundingSphere( Point3( 500.0f, 0.0f, -10.0f ), 1.0f ) ) );
}

TEST_CASE( "Frustrum Init near and far planes", "[math][frustum]" )
{
	Frustrum f;
	f.Init( 90.0f, 1.0f, 80.0f, 100.0f );
	REQUIRE_FALSE( f.Inside( BoundingSphere( Point3( 0.0f, 0.0f, -50.0f ), 0.5f ) ) ); // before the near plane
	REQUIRE( f.Inside( BoundingSphere( Point3( 0.0f, 0.0f, -90.0f ), 0.5f ) ) );
	REQUIRE_FALSE( f.Inside( BoundingSphere( Point3( 0.0f, 0.0f, -150.0f ), 0.5f ) ) ); // beyond the far plane
}

TEST_CASE( "Frustrum Init aspect ratio widens the frustum", "[math][frustum]" )
{
	const BoundingSphere side( Point3( 80.0f, 0.0f, -50.0f ), 0.5f );
	Frustrum f;
	f.Init( 90.0f, 1.0f, 1.0f, 100.0f );
	REQUIRE_FALSE( f.Inside( side ) );
	f.Init( 90.0f, 2.0f, 1.0f, 100.0f );
	REQUIRE( f.Inside( side ) );
}

TEST_CASE( "Frustrum SetFar moves the far plane", "[math][frustum]" )
{
	Frustrum f;
	f.Init( 90.0f, 1.0f, 1.0f, 100.0f );
	const BoundingSphere mid( Point3( 0.0f, 0.0f, -50.0f ), 0.5f );
	REQUIRE( f.Inside( mid ) );
	f.SetFar( 10.0f );
	REQUIRE_FALSE( f.Inside( mid ) );
}

TEST_CASE( "Frustrum setters keep the field of view", "[math][frustum]" )
{
	Frustrum f;
	f.Init( 90.0f, 1.0f, 1.0f, 100.0f );
	const BoundingSphere atEdge( Point3( 4.0f, 0.0f, -5.0f ), 0.1f ); // inside a 90 degree frustum
	REQUIRE( f.Inside( atEdge ) );
	f.SetFar( 50.0f );
	REQUIRE( f.Inside( atEdge ) );
}

TEST_CASE( "A default Frustrum is usable without calling Init", "[math][frustum]" )
{
	const Frustrum f; // 45 degrees, aspect 1, near 1, far 1000
	REQUIRE( f.Inside( Point3( 0.0f, 0.0f, -500.0f ) ) );
	REQUIRE_FALSE( f.Inside( Point3( 0.0f, 0.0f, -0.5f ) ) );
	REQUIRE_FALSE( f.Inside( Point3( 0.0f, 0.0f, -2000.0f ) ) );
	REQUIRE_FALSE( f.Inside( Point3( 500.0f, 0.0f, -100.0f ) ) );
}

TEST_CASE( "Frustrum SetFOV narrows and widens the frustum", "[math][frustum]" )
{
	Frustrum f;
	f.Init( 90.0f, 1.0f, 1.0f, 100.0f );
	const BoundingSphere atEdge( Point3( 4.0f, 0.0f, -5.0f ), 0.1f );
	REQUIRE( f.Inside( atEdge ) );
	f.SetFOV( 30.0f );
	REQUIRE_FALSE( f.Inside( atEdge ) );
	f.SetFOV( 120.0f );
	REQUIRE( f.Inside( atEdge ) );
}
