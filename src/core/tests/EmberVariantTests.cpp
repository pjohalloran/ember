/*
 * @file EmberVariantTests.cpp
 * @author PJ O Halloran
 * @date 16/12/2026
 *
 * Tests for EmberVariant, the tagged value used for event arguments.
 */

#include <catch2/catch_test_macros.hpp>

#include "core/EmberVariant.h"
#include "math/Matrix4.h"
#include "math/Point2.h"
#include "math/Point3.h"
#include "math/Vector3.h"
#include "math/Vector4.h"

using namespace ember::core;
using namespace ember::math;

TEST_CASE( "EmberVariant starts undefined and Clear resets it", "[core][variant]" )
{
	EmberVariant v;
	REQUIRE_FALSE( v.IsValid() );
	REQUIRE( v.type == EmberVariant::TypeUndefined );
	v.SetI32( 5 );
	REQUIRE( v.IsValid() );
	v.Clear();
	REQUIRE_FALSE( v.IsValid() );
}

TEST_CASE( "EmberVariant round trips scalar values", "[core][variant]" )
{
	EmberVariant v;

	v.SetBool( true );
	bool b = false;
	REQUIRE( v.TryGetValue( b ) );
	REQUIRE( b );

	v.SetI32( -7 );
	I32 i32 = 0;
	REQUIRE( v.TryGetValue( i32 ) );
	REQUIRE( i32 == -7 );

	v.SetU32( 7u );
	U32 u32 = 0;
	REQUIRE( v.TryGetValue( u32 ) );
	REQUIRE( u32 == 7u );

	v.SetF32( 1.5f );
	F32 f32 = 0.0f;
	REQUIRE( v.TryGetValue( f32 ) );
	REQUIRE( f32 == 1.5f );

	v.SetF64( 2.5 );
	F64 f64 = 0.0;
	REQUIRE( v.TryGetValue( f64 ) );
	REQUIRE( f64 == 2.5 );
}

TEST_CASE( "EmberVariant refuses to read the wrong type", "[core][variant]" )
{
	EmberVariant v;
	v.SetI32( 3 );
	F32 f = 9.0f;
	REQUIRE_FALSE( v.TryGetValue( f ) );
	REQUIRE( f == 9.0f );
	bool b = false;
	REQUIRE_FALSE( v.TryGetValue( b ) );
}

TEST_CASE( "EmberVariant round trips the math types", "[core][variant]" )
{
	EmberVariant v;

	v.SetPoint2( Point2( 1.0f, 2.0f ) );
	Point2 p2;
	REQUIRE( v.TryGetValue( p2 ) );
	REQUIRE( p2 == Point2( 1.0f, 2.0f ) );

	v.SetPoint3( Point3( 1.0f, 2.0f, 3.0f ) );
	Point3 p3;
	REQUIRE( v.TryGetValue( p3 ) );
	REQUIRE( p3 == Point3( 1.0f, 2.0f, 3.0f ) );

	v.SetVector3( Vector3( 4.0f, 5.0f, 6.0f ) );
	Vector3 v3;
	REQUIRE( v.TryGetValue( v3 ) );
	REQUIRE( v3 == Vector3( 4.0f, 5.0f, 6.0f ) );

	v.SetVector4( Vector4( 1.0f, 2.0f, 3.0f, 4.0f ) );
	Vector4 v4;
	REQUIRE( v.TryGetValue( v4 ) );
	REQUIRE( v4 == Vector4( 1.0f, 2.0f, 3.0f, 4.0f ) );

	Matrix4 m;
	m.LoadIdentity();
	m[Matrix4::M30] = 9.0f;
	v.SetMatrix4( m );
	Matrix4 out;
	REQUIRE( v.TryGetValue( out ) );
	REQUIRE( out == m );
}

TEST_CASE( "EmberVariant stores strings and copies keep the value", "[core][variant]" )
{
	EmberVariant v;
	REQUIRE( v.SetString( "hello" ) );
	char buf[EmberVariant::MaxStringLen] = { 0 };
	REQUIRE( v.TryGetValue( buf, sizeof( buf ) ) );
	REQUIRE( std::string( buf ) == "hello" );

	EmberVariant copy;
	copy = v;
	REQUIRE( copy.type == EmberVariant::TypeString );
	char buf2[EmberVariant::MaxStringLen] = { 0 };
	REQUIRE( copy.TryGetValue( buf2, sizeof( buf2 ) ) );
	REQUIRE( std::string( buf2 ) == "hello" );
}

TEST_CASE( "EmberVariant string capacity includes the terminator", "[core][variant]" )
{
	char text[EmberVariant::MaxStringLen];
	memset( text, 'x', sizeof( text ) - 1 );
	text[sizeof( text ) - 1] = '\0';
	EmberVariant v;
	v.handle = 42;
	REQUIRE( v.SetString( text ) );
	char output[EmberVariant::MaxStringLen];
	REQUIRE( v.TryGetValue( output, sizeof( output ) ) );
	REQUIRE( strcmp( output, text ) == 0 );
	REQUIRE( v.handle == 42 );
	REQUIRE( v.type == EmberVariant::TypeString );

	REQUIRE( v.SetString( "" ) );
	char empty[1] = { 'x' };
	REQUIRE( v.TryGetValue( empty, sizeof( empty ) ) );
	REQUIRE( empty[0] == '\0' );
}

TEST_CASE( "EmberVariant rejects invalid strings without changing its value", "[core][variant]" )
{
	EmberVariant v;
	REQUIRE( v.SetString( "kept" ) );
	v.handle = 42;
	char oversized[EmberVariant::MaxStringLen + 1];
	memset( oversized, 'x', sizeof( oversized ) - 1 );
	oversized[sizeof( oversized ) - 1] = '\0';
	REQUIRE_FALSE( v.SetString( oversized ) );
	REQUIRE_FALSE( v.SetString( nullptr ) );
	char output[5];
	REQUIRE( v.TryGetValue( output, sizeof( output ) ) );
	REQUIRE( strcmp( output, "kept" ) == 0 );
	REQUIRE( v.handle == 42 );

	v.SetI32( 17 );
	REQUIRE_FALSE( v.SetString( oversized ) );
	I32 number = 0;
	REQUIRE( v.TryGetValue( number ) );
	REQUIRE( number == 17 );
}

TEST_CASE( "EmberVariant string reads respect destination capacity", "[core][variant]" )
{
	EmberVariant v;
	REQUIRE( v.SetString( "hello" ) );
	char smallBuffer[5] = "kept";
	REQUIRE_FALSE( v.TryGetValue( smallBuffer, sizeof( smallBuffer ) ) );
	REQUIRE( strcmp( smallBuffer, "kept" ) == 0 );
	REQUIRE_FALSE( v.TryGetValue( smallBuffer, 0 ) );
	REQUIRE_FALSE( v.TryGetValue( nullptr, 6 ) );
	char exact[6];
	REQUIRE( v.TryGetValue( exact, sizeof( exact ) ) );
	REQUIRE( strcmp( exact, "hello" ) == 0 );

	v.SetI32( 17 );
	REQUIRE_FALSE( v.TryGetValue( smallBuffer, sizeof( smallBuffer ) ) );
	REQUIRE( strcmp( smallBuffer, "kept" ) == 0 );

	// Public storage may be malformed; reading it must still stay within its bounds.
	v.type = EmberVariant::TypeString;
	memset( v.asString, 'x', sizeof( v.asString ) );
	REQUIRE_FALSE( v.TryGetValue( exact, sizeof( exact ) ) );
	REQUIRE( strcmp( exact, "hello" ) == 0 );
}

TEST_CASE( "EmberVariant string copies support overlapping storage", "[core][variant]" )
{
	EmberVariant v;
	REQUIRE( v.SetString( "hello" ) );
	REQUIRE( v.SetString( v.asString + 1 ) );
	REQUIRE( strcmp( v.asString, "ello" ) == 0 );
	REQUIRE( v.TryGetValue( v.asString, sizeof( v.asString ) ) );
	REQUIRE( strcmp( v.asString, "ello" ) == 0 );
}
